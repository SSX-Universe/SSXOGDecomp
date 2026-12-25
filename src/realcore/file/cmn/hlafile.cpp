#include "common.h"

#ifdef SKIP_ASM
// Asynchronous file loads and the unpacker dispatch.

// An asynchronous load request (names from SSX 3 through SSX Tricky). Size 0x30.
struct REQUESTSTRUCTtag {
    /* 0x00 */ int id; // low byte: index in the request array; above it a counter, so stale ids don't match
    /* 0x04 */ REQUESTSTRUCTtag* nextreq;
    /* 0x08 */ int bytesread;
    /* 0x0C */ int releaseflag;
    /* 0x10 */ int cancelflag;
    /* 0x14 */ char* loadaddr;
    /* 0x18 */ void (*callback)(int id); // told the request's id when it finishes
    /* 0x1C */ volatile int fop;         // the running file operation, 0 once done
    /* 0x20 */ int fhandle;
    /* 0x24 */ int foffset;
    /* 0x28 */ int readsize;
    /* 0x2C */ char* destaddr;
};
struct REQUESTQUEUE {
    /* 0x0 */ REQUESTSTRUCTtag* head;
    /* 0x4 */ REQUESTSTRUCTtag* tail;
};

extern REQUESTSTRUCTtag* request; // the request array
extern int numrequests;               // the number of requests in it
extern REQUESTQUEUE freequeue;      // the free requests
extern int requestidcounter;               // counts the ids given out, in steps of 0x100
extern int mutex;               // the mutex that guards the requests
extern int (*gType1EUnpacker)(const void* data, void* dest); // unpacks type 0x1E, when set

extern "C" {
void takeThreadLock(int mutex);
void releaseThreadLock(int mutex);
int createThreadLock(void);
void destroyThreadLock(int mutex);
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);
int FILESYS_open(const char* name, int mode, int priority, void* userdata);                    // FILESYS_open
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata);  // read
int FILESYS_size(int handle, int priority, void* userdata);                                    // size
int FILESYS_close(int handle, int priority, void* userdata);
int FILESYS_completeop(int op);
int FILESYS_waitop(int op);
void FILESYS_cancelop(int op);
void FILESYS_callbackop(int op, void (*callback)(int, int, void*));
int THREAD_iscurrent(void* thread);
int SYNCTASK_run(int arg);
void THREAD_yield(int ms);
int unpackRefPack__FPCUcPci(const void* data, void* dest, int flag);
int UNDXT_decode(const void* data, unsigned int dest, int flag);
int UNHUFF_decode(const void* data, void* dest, int flag);
int UNBTREE_decode(const void* data, void* dest);
unsigned int getm(const void* data, int bytes);

void filequeuerequest(REQUESTQUEUE* queue, REQUESTSTRUCTtag* req);
void releaserequest(REQUESTSTRUCTtag* req);
void finishrequest(REQUESTSTRUCTtag* req);
void loadclosecallback(int op, int result, void* data);
void loadfileopencallback(int op, int result, void* data);
void loadreadcallback(int op, int result, void* data);
void loadfilesizecallback(int op, int result, void* data);
void readfilereadcallback(int op, int result, void* data);
}
int ASYNCFILE_cancel(int handle);

// queuefetch, locaterequest and newrequestid are inlined into every user.
inline REQUESTSTRUCTtag* queuefetch(REQUESTQUEUE* queue)
{
    REQUESTSTRUCTtag* req;

    takeThreadLock(mutex);
    req = 0;
    if (queue->head != 0) {
        req = queue->head;
        queue->head = req->nextreq;
    }
    releaseThreadLock(mutex);
    return req;
}
inline void newrequestid(REQUESTSTRUCTtag* req)
{
    int id = requestidcounter + 0x100;
    if (id != 0) {
        requestidcounter = id;
    } else {
        requestidcounter = id = 0x100;
    }
    req->id = (req->id & 0xFF) | id;
}
inline REQUESTSTRUCTtag* locaterequest(int id)
{
    int index = id & 0xFF;
    REQUESTSTRUCTtag* req;

    if (id < 0x100 || index >= numrequests) {
        return 0;
    }
    req = &request[index];
    if (req->id != id) {
        req = 0;
    }
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", filequeuerequest);
#ifdef SKIP_ASM
// Adds a request to the end of a queue.
extern "C" void filequeuerequest(REQUESTQUEUE* queue, REQUESTSTRUCTtag* req)
{
    takeThreadLock(mutex);
    if (queue->head == 0) {
        queue->head = req;
    } else {
        queue->tail->nextreq = req;
    }
    queue->tail = req;
    req->nextreq = 0;
    releaseThreadLock(mutex);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", releaserequest);
#ifdef SKIP_ASM
// Frees a cancelled request's buffer and returns the request to the free queue.
extern "C" void releaserequest(REQUESTSTRUCTtag* req)
{
    if (req->cancelflag != 0 && reinterpret_cast<unsigned int>(req->loadaddr) >= 2) {
        REAL__MEM_free(req->loadaddr);
    }
    req->fop = 0;
    req->id &= 0xFF;
    filequeuerequest(&freequeue, req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", finishrequest);
#ifdef SKIP_ASM
// Ends a request's file work: a cancelled request is released (unless its owner is releasing it), otherwise its
// callback is told.
extern "C" void finishrequest(REQUESTSTRUCTtag* req)
{
    int cancelflag;
    void (*callback)(int id);
    int releaseflag;

    takeThreadLock(mutex);
    req->fop = 0;
    cancelflag = req->cancelflag;
    callback = req->callback;
    releaseflag = req->releaseflag;
    releaseThreadLock(mutex);
    if (cancelflag != 0) {
        if (releaseflag == 0) {
            releaserequest(req);
        }
    } else if (callback != 0) {
        callback(req->id);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadclosecallback);
#ifdef SKIP_ASM
// The close that ends a load has finished.
extern "C" void loadclosecallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);

    FILESYS_completeop(req->fop);
    finishrequest(req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfileopencallback);
#ifdef SKIP_ASM
// The file is open: a load into a new buffer asks for the size first, a load at an address starts reading.
extern "C" void loadfileopencallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);
    int handle = FILESYS_completeop(req->fop);

    req->fhandle = handle;
    if (handle == 0) {
        finishrequest(req);
        return;
    }
    if (req->cancelflag != 0) {
        req->fop = FILESYS_close(handle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadclosecallback);
        }
    } else if (req->loadaddr == 0) {
        req->fop = FILESYS_read(handle, req->foffset, req->destaddr,
                                 req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadreadcallback);
        }
    } else {
        req->fop = FILESYS_size(handle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadfilesizecallback);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_init__Fii);
#ifdef SKIP_ASM
// 94.0%: retail copies the thread lock to a second register before the loop
// Allocates the requests, 256 at most.
void ASYNCFILE_init(int requests, int memtype)
{
    int i;

    if (request == 0 && requests <= 0x100) {
        numrequests = requests;
        request = static_cast<REQUESTSTRUCTtag*>(
            REAL__MEM_alloc("ASYNCFILE", requests * sizeof(REQUESTSTRUCTtag), memtype));
        freequeue.head = request;
        freequeue.tail = &request[requests - 1];
        int lock = createThreadLock();
        i = 0;
        // A goto loop, and mutex set on both paths of its guard: retail has no loop optimisation here.
        if (i < requests) {
            mutex = lock;
        loop:
            REQUESTSTRUCTtag* req = &request[i];
            req->id = i;
            req->nextreq = &request[i + 1];
            req->fop = 0;
            i++;
            if (i < requests) {
                goto loop;
            }
        } else {
            mutex = lock;
        }
        request[requests - 1].nextreq = 0;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_restore__Fv);
#ifdef SKIP_ASM
// Cancels every request, waits for their file operations to end, and frees the request array.
void ASYNCFILE_restore(void)
{
    int i;
    int busy;

    if (request != 0) {
        for (i = 0; i < numrequests; i++) {
            ASYNCFILE_cancel(request[i].id);
        }
        do {
            busy = 0;
            for (i = 0; i < numrequests; i++) {
                if (request[i].fop != 0) {
                    busy = 1;
                }
            }
            if (busy) {
                if (THREAD_iscurrent(0)) {
                    SYNCTASK_run(0);
                }
                THREAD_yield(0);
            }
        } while (busy);
        REAL__MEM_free(request);
        destroyThreadLock(mutex);
        request = 0;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load__FPCci);
#ifdef SKIP_ASM
// 85.1%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Starts a load of a whole file into a new buffer; returns the request's id, or 0.
int ASYNCFILE_load(const char* name, int memtype)
{
    REQUESTSTRUCTtag* req = queuefetch(&freequeue);

    if (req == 0) {
        return 0;
    }
    newrequestid(req);
    req->readsize = memtype;
    req->bytesread = 0;
    req->releaseflag = 0;
    req->cancelflag = 0;
    req->callback = 0;
    req->foffset = 0;
    req->loadaddr = reinterpret_cast<char*>(1);
    req->fop = FILESYS_open(name, 1, 100, req);
    if (req->fop == 0) {
        return 0;
    }
    FILESYS_callbackop(req->fop, loadfileopencallback);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_loadat__FPCcPvi);
#ifdef SKIP_ASM
// 96.7%: checked against the assembly; the same logic. Registers, instruction order or layout differ
int ASYNCFILE_loadat(const char* name, void* address, int maxsize)
{
    REQUESTSTRUCTtag* req = queuefetch(&freequeue);

    if (req == 0) {
        return 0;
    }
    newrequestid(req);
    req->bytesread = 0;
    req->releaseflag = 0;
    req->cancelflag = 0;
    req->loadaddr = 0;
    req->callback = 0;
    req->foffset = 0;
    req->readsize = maxsize;
    if (maxsize <= 0) {
        req->readsize = 0x7FFFFFFF;
    }
    req->destaddr = static_cast<char*>(address);
    req->fop = FILESYS_open(name, 1, 100, req);
    if (req->fop == 0) {
        return 0;
    }
    FILESYS_callbackop(req->fop, loadfileopencallback);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_read__FiiPvi);
#ifdef SKIP_ASM
// 89.4%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Reads size bytes at offset from a file that is already open, as a request.
int ASYNCFILE_read(int handle, int offset, void* data, int size)
{
    REQUESTSTRUCTtag* req = queuefetch(&freequeue);

    if (req == 0) {
        return 0;
    }
    newrequestid(req);
    req->bytesread = 0;
    req->releaseflag = 0;
    req->cancelflag = 0;
    req->loadaddr = 0;
    req->callback = 0;
    req->fhandle = handle;
    req->foffset = offset;
    req->readsize = size;
    req->destaddr = static_cast<char*>(data);
    req->fop = FILESYS_read(handle, offset, data, size > 0x8000 ? 0x8000 : size, 100, req);
    if (req->fop == 0) {
        return 0;
    }
    FILESYS_callbackop(req->fop, readfilereadcallback);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_setcallback__FiPFi_v);
#ifdef SKIP_ASM
// Sets a request's callback (if it has none); calls it now if the request has already finished.
void ASYNCFILE_setcallback(int id, void (*callback)(int id))
{
    REQUESTSTRUCTtag* req = locaterequest(id);

    if (req != 0 && req->callback == 0) {
        takeThreadLock(mutex);
        int done = req->fop == 0;
        req->callback = callback;
        releaseThreadLock(mutex);
        if (done) {
            callback(id);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_getstatus__Fi);
#ifdef SKIP_ASM
// 1 when the request has finished, 0 while it runs, -1 for an unknown handle.
int ASYNCFILE_getstatus(int handle)
{
    takeThreadLock(mutex);
    REQUESTSTRUCTtag* req = locaterequest(handle);
    int status = req != 0 ? req->fop == 0 : -1;
    releaseThreadLock(mutex);
    return status;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release__FiPPvPi);
#ifdef SKIP_ASM
// Waits for a request, hands over its buffer and size, and frees the request. Returns 1, or -1 when the handle is
// unknown or the request was cancelled.
int ASYNCFILE_release(int handle, void** address, int* size)
{
    int cancelflag;

    takeThreadLock(mutex);
    REQUESTSTRUCTtag* req = locaterequest(handle);
    if (req != 0) {
        cancelflag = req->cancelflag;
        if (cancelflag == 0) {
            req->releaseflag = 1;
        }
    }
    releaseThreadLock(mutex);
    if (req == 0 || cancelflag != 0) {
        return -1;
    }
    while (req->fop != 0) {
        FILESYS_waitop(req->fop);
    }
    if (req->cancelflag != 0) {
        if (address != 0) {
            *address = 0;
        }
        if (size != 0) {
            *size = 0;
        }
        releaserequest(req);
        return -1;
    }
    if (address != 0) {
        *address = req->destaddr - req->bytesread;
    }
    if (size != 0) {
        *size = req->bytesread;
    }
    releaserequest(req);
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_cancel__Fi);
#ifdef SKIP_ASM
// Cancels a request: stops its file operation, or frees it at once if nothing is running and nobody is releasing
// it. Returns 1, or -1 when the handle is unknown or already cancelled.
int ASYNCFILE_cancel(int handle)
{
    int fop;
    int cancelflag;
    int releaseflag;

    takeThreadLock(mutex);
    REQUESTSTRUCTtag* req = locaterequest(handle);
    if (req != 0) {
        fop = req->fop;
        cancelflag = req->cancelflag;
        releaseflag = req->releaseflag;
        if (fop != 0 || releaseflag == 0) {
            req->cancelflag = 1;
        }
    }
    releaseThreadLock(mutex);
    if (req == 0 || cancelflag != 0 || req->cancelflag == 0) {
        return -1;
    }
    if (fop != 0) {
        FILESYS_cancelop(fop);
    } else if (releaseflag == 0) {
        releaserequest(req);
    }
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadreadcallback);
#ifdef SKIP_ASM
// The dead "req = 0" after FILESYS_callbackop keeps the call from becoming a tail call, as retail has it.
// One block of a load has been read: queues the next block of at most 0x8000 bytes, or closes the file after a
// short block or a cancel.
extern "C" void loadreadcallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);
    int size = FILESYS_completeop(req->fop);

    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        req->fop = FILESYS_close(req->fhandle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadclosecallback);
            req = 0;
        }
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                 req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadreadcallback);
            req = 0;
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilesizecallback);
#ifdef SKIP_ASM
// The dead "req = 0" after FILESYS_callbackop keeps the call from becoming a tail call, as retail has it.
// The file's size is known: allocates the buffer (readsize held the memory type until now) and starts reading.
extern "C" void loadfilesizecallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);
    int size = FILESYS_completeop(req->fop);

    if (req->cancelflag != 0) {
        req->fop = FILESYS_close(req->fhandle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadclosecallback);
            req = 0;
        }
    } else {
        int memtype = req->readsize;
        req->readsize = 0x7FFFFFFF;
        char* buffer = static_cast<char*>(REAL__MEM_alloc("ASYNCFILEBUF", size, memtype));
        req->loadaddr = buffer;
        req->destaddr = buffer;
        req->fop = FILESYS_read(req->fhandle, req->foffset, buffer, 0x8000, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, loadreadcallback);
            req = 0;
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", readfilereadcallback);
#ifdef SKIP_ASM
// The dead "req = 0" after FILESYS_callbackop keeps the call from becoming a tail call, as retail has it.
// loadreadcallback for a read from a file that stays open: finishes instead of closing.
extern "C" void readfilereadcallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);
    int size = FILESYS_completeop(req->fop);

    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        finishrequest(req);
        req = 0;
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                 req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, readfilereadcallback);
            req = 0;
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", REAL__unpack_wrapper_);
#ifdef SKIP_ASM
// Unpacks data by its two-byte type into dest; returns the unpacker's result, 0 for anything unknown.
extern "C" int REAL__unpack_wrapper_(const unsigned char* data, void* dest)
{
    int result = 0;

    if (data[1] == 0xFB || data[1] == 0x32) {
        switch (data[0] & 0xFE) {
        case 0x10:
            result = unpackRefPack__FPCUcPci(data, dest, 1);
            break;
        case 0x18:
            result = UNDXT_decode(data, reinterpret_cast<unsigned int>(dest), 1);
            break;
        case 0x1E:
            if (gType1EUnpacker != 0) {
                result = gType1EUnpacker(data, dest);
            }
            break;
        case 0x30:
        case 0x32:
        case 0x34:
            result = UNHUFF_decode(data, dest, 1);
            break;
        case 0x46:
            result = UNBTREE_decode(data, dest);
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", FILE_unpack);
#ifdef SKIP_ASM
// The same as REAL__unpack_wrapper_.
extern "C" int FILE_unpack(const unsigned char* data, void* dest)
{
    int result = 0;

    if (data[1] == 0xFB || data[1] == 0x32) {
        switch (data[0] & 0xFE) {
        case 0x10:
            result = unpackRefPack__FPCUcPci(data, dest, 1);
            break;
        case 0x18:
            result = UNDXT_decode(data, reinterpret_cast<unsigned int>(dest), 1);
            break;
        case 0x1E:
            if (gType1EUnpacker != 0) {
                result = gType1EUnpacker(data, dest);
            }
            break;
        case 0x30:
        case 0x32:
        case 0x34:
            result = UNHUFF_decode(data, dest, 1);
            break;
        case 0x46:
            result = UNBTREE_decode(data, dest);
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", REAL__unpacksize_wrapper_);
#ifdef SKIP_ASM
// The unpacked size from the header of packed data, 0 when it is not packed.
extern "C" int REAL__unpacksize_wrapper_(const unsigned char* data)
{
    int result = 0;

    if (data[1] == 0xFB || data[1] == 0x32) {
        switch (data[0] & 0xFE) {
        case 0x1E:
            if (gType1EUnpacker == 0) {
                break;
            }
        case 0x10:
        case 0x18:
        case 0x30:
        case 0x32:
        case 0x34:
        case 0x46:
            result = getm(data + 2, 3);
            break;
        // No such value: it only makes the range too wide for a jump table, and its test is optimised away.
        case 0x100:
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", FILE_unpacksizebytype);
#ifdef SKIP_ASM
// The same as REAL__unpacksize_wrapper_.
extern "C" int FILE_unpacksizebytype(const unsigned char* data)
{
    int result = 0;

    if (data[1] == 0xFB || data[1] == 0x32) {
        switch (data[0] & 0xFE) {
        case 0x1E:
            if (gType1EUnpacker == 0) {
                break;
            }
        case 0x10:
        case 0x18:
        case 0x30:
        case 0x32:
        case 0x34:
        case 0x46:
            result = getm(data + 2, 3);
            break;
        // No such value: it only makes the range too wide for a jump table, and its test is optimised away.
        case 0x100:
            break;
        }
    }
    return result;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
REQUESTSTRUCTtag* request = 0;
int (*gType1EUnpacker)(const void* data, void* dest) = 0;
int numrequests;
REQUESTQUEUE freequeue;
int requestidcounter;
int mutex;
#endif
