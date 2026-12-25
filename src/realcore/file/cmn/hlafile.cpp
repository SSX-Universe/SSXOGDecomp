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

extern REQUESTSTRUCTtag* D_002C5998; // the request array
extern int D_002C5BD0;               // the number of requests in it
extern REQUESTQUEUE D_002C5BD8;      // the free requests
extern int D_002C5BE0;               // counts the ids given out, in steps of 0x100
extern int D_002C5BE4;               // the mutex that guards the requests
extern int (*D_002C599C)(const void* data, void* dest); // unpacks type 0x1E, when set

extern "C" {
void takeThreadLock(int mutex);
void func_0023EA60(int mutex);
int createThreadLock(void);
void func_0023EA58(int mutex);
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);
int FILESYS_open(const char* name, int mode, int priority, void* userdata);                    // FILESYS_open
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata);  // read
int FILESYS_size(int handle, int priority, void* userdata);                                    // size
int FILESYS_close(int handle, int priority, void* userdata);
int FILESYS_completeop(int op);
void FILESYS_waitop(int op);
void FILESYS_cancelop(int op);
void FILESYS_callbackop(int op, void (*callback)(int, int, void*));
int THREAD_iscurrent(void* thread);
int SYNCTASK_run(int arg);
void THREAD_yield(int ms);
int unpackRefPack__FPCUcPci(const void* data, void* dest, int flag);
int func_0023F310(const void* data, void* dest, int flag);
int func_0023F678(const void* data, void* dest, int flag);
int func_0023F100(const void* data, void* dest);
unsigned int func_0023B9EC(const void* data, int bytes);

void func_00235630(REQUESTQUEUE* queue, REQUESTSTRUCTtag* req);
void releaserequest(REQUESTSTRUCTtag* req);
void func_002356E0(REQUESTSTRUCTtag* req);
void func_00235778(int op, int result, void* data);
void loadfileopencallback(int op, int result, void* data);
void func_002360E8(int op, int result, void* data);
void loadfilesizecallback(int op, int result, void* data);
void readfilereadcallback(int op, int result, void* data);
}
int ASYNCFILE_cancel(int handle);

// queuefetch, locaterequest and newrequestid are inlined into every user.
inline REQUESTSTRUCTtag* queuefetch(REQUESTQUEUE* queue)
{
    REQUESTSTRUCTtag* req;

    takeThreadLock(D_002C5BE4);
    req = 0;
    if (queue->head != 0) {
        req = queue->head;
        queue->head = req->nextreq;
    }
    func_0023EA60(D_002C5BE4);
    return req;
}
inline void newrequestid(REQUESTSTRUCTtag* req)
{
    D_002C5BE0 += 0x100;
    if (D_002C5BE0 == 0) {
        D_002C5BE0 = 0x100;
    }
    req->id = (req->id & 0xFF) | D_002C5BE0;
}
inline REQUESTSTRUCTtag* locaterequest(int id)
{
    int index = id & 0xFF;
    REQUESTSTRUCTtag* req;

    if (id < 0x100 || index >= D_002C5BD0) {
        return 0;
    }
    req = &D_002C5998[index];
    if (req->id != id) {
        req = 0;
    }
    return req;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235630);
#ifdef SKIP_ASM
// Adds a request to the end of a queue.
extern "C" void func_00235630(REQUESTQUEUE* queue, REQUESTSTRUCTtag* req)
{
    takeThreadLock(D_002C5BE4);
    if (queue->head == 0) {
        queue->head = req;
    } else {
        queue->tail->nextreq = req;
    }
    queue->tail = req;
    req->nextreq = 0;
    func_0023EA60(D_002C5BE4);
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
    func_00235630(&D_002C5BD8, req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002356E0);
#ifdef SKIP_ASM
// 86.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Ends a request's file work: a cancelled request is released (unless its owner is releasing it), otherwise its
// callback is told.
extern "C" void func_002356E0(REQUESTSTRUCTtag* req)
{
    req->fop = 0;
    takeThreadLock(D_002C5BE4);
    int cancelflag = req->cancelflag;
    void (*callback)(int id) = req->callback;
    int releaseflag = req->releaseflag;
    func_0023EA60(D_002C5BE4);
    if (cancelflag != 0) {
        if (releaseflag == 0) {
            releaserequest(req);
            return;
        }
    } else if (callback != 0) {
        callback(req->id);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235778);
#ifdef SKIP_ASM
// The close that ends a load has finished.
extern "C" void func_00235778(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);

    FILESYS_completeop(req->fop);
    func_002356E0(req);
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
        func_002356E0(req);
        return;
    }
    if (req->cancelflag != 0) {
        req->fop = FILESYS_close(handle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, func_00235778);
        }
    } else if (req->loadaddr == 0) {
        req->fop = FILESYS_read(handle, req->foffset, req->destaddr,
                                 req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, func_002360E8);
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
// 77.3%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Allocates the requests, 256 at most.
void ASYNCFILE_init(int requests, int memtype)
{
    int i;

    if (D_002C5998 == 0 && requests <= 0x100) {
        D_002C5BD0 = requests;
        D_002C5998 = static_cast<REQUESTSTRUCTtag*>(
            REAL__MEM_alloc("ASYNCFILE", requests * sizeof(REQUESTSTRUCTtag), memtype));
        D_002C5BD8.head = D_002C5998;
        D_002C5BD8.tail = &D_002C5998[requests - 1];
        D_002C5BE4 = createThreadLock();
        for (i = 0; i < requests; i++) {
            REQUESTSTRUCTtag* req = &D_002C5998[i];
            req->id = i;
            req->nextreq = &D_002C5998[i + 1];
            req->fop = 0;
        }
        D_002C5998[requests - 1].nextreq = 0;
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

    if (D_002C5998 != 0) {
        for (i = 0; i < D_002C5BD0; i++) {
            ASYNCFILE_cancel(D_002C5998[i].id);
        }
        do {
            busy = 0;
            for (i = 0; i < D_002C5BD0; i++) {
                if (D_002C5998[i].fop != 0) {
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
        REAL__MEM_free(D_002C5998);
        func_0023EA58(D_002C5BE4);
        D_002C5998 = 0;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load__FPCci);
#ifdef SKIP_ASM
// 84.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Starts a load of a whole file into a new buffer; returns the request's id, or 0.
int ASYNCFILE_load(const char* name, int memtype)
{
    REQUESTSTRUCTtag* req = queuefetch(&D_002C5BD8);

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
// 92.3%: checked against the assembly; the same logic. Registers, instruction order or layout differ
int ASYNCFILE_loadat(const char* name, void* address, int maxsize)
{
    REQUESTSTRUCTtag* req = queuefetch(&D_002C5BD8);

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
// 86.5%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Reads size bytes at offset from a file that is already open, as a request.
int ASYNCFILE_read(int handle, int offset, void* data, int size)
{
    REQUESTSTRUCTtag* req = queuefetch(&D_002C5BD8);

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
        takeThreadLock(D_002C5BE4);
        int done = req->fop == 0;
        req->callback = callback;
        func_0023EA60(D_002C5BE4);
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
    takeThreadLock(D_002C5BE4);
    REQUESTSTRUCTtag* req = locaterequest(handle);
    int status = req != 0 ? req->fop == 0 : -1;
    func_0023EA60(D_002C5BE4);
    return status;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release__FiPPvPi);
#ifdef SKIP_ASM
// 93.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Waits for a request, hands over its buffer and size, and frees the request. Returns 1, or -1 when the handle is
// unknown or the request was cancelled.
int ASYNCFILE_release(int handle, void** address, int* size)
{
    int cancelflag = 0;

    takeThreadLock(D_002C5BE4);
    REQUESTSTRUCTtag* req = locaterequest(handle);
    if (req != 0) {
        cancelflag = req->cancelflag;
        if (cancelflag == 0) {
            req->releaseflag = 1;
        }
    }
    func_0023EA60(D_002C5BE4);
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
// 93.7%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Cancels a request: stops its file operation, or frees it at once if nothing is running and nobody is releasing
// it. Returns 1, or -1 when the handle is unknown or already cancelled.
int ASYNCFILE_cancel(int handle)
{
    int fop = 0;
    int cancelflag = 0;
    int releaseflag = 0;

    takeThreadLock(D_002C5BE4);
    REQUESTSTRUCTtag* req = locaterequest(handle);
    if (req != 0) {
        fop = req->fop;
        cancelflag = req->cancelflag;
        releaseflag = req->releaseflag;
        if (fop != 0 || releaseflag == 0) {
            req->cancelflag = 1;
        }
    }
    func_0023EA60(D_002C5BE4);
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

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002360E8);
#ifdef SKIP_ASM
// 81.1%: checked against the assembly; the same logic. Ours ends in tail calls of FILESYS_callbackop where retail calls it
// One block of a load has been read: queues the next block of at most 0x8000 bytes, or closes the file after a
// short block or a cancel.
extern "C" void func_002360E8(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);
    int size = FILESYS_completeop(req->fop);

    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        req->fop = FILESYS_close(req->fhandle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, func_00235778);
        }
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                 req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, func_002360E8);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", loadfilesizecallback);
#ifdef SKIP_ASM
// 80.0%: checked against the assembly; the same logic. Ours ends in tail calls of FILESYS_callbackop where retail calls it
// The file's size is known: allocates the buffer (readsize held the memory type until now) and starts reading.
extern "C" void loadfilesizecallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);
    int size = FILESYS_completeop(req->fop);

    if (req->cancelflag != 0) {
        req->fop = FILESYS_close(req->fhandle, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, func_00235778);
        }
    } else {
        int memtype = req->readsize;
        req->readsize = 0x7FFFFFFF;
        char* buffer = static_cast<char*>(REAL__MEM_alloc("ASYNCFILEBUF", size, memtype));
        req->loadaddr = buffer;
        req->destaddr = buffer;
        req->fop = FILESYS_read(req->fhandle, req->foffset, buffer, 0x8000, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, func_002360E8);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", readfilereadcallback);
#ifdef SKIP_ASM
// 78.7%: checked against the assembly; the same logic. Ours ends in tail calls of FILESYS_callbackop where retail calls it
// func_002360E8 for a read from a file that stays open: finishes instead of closing.
extern "C" void readfilereadcallback(int op, int result, void* data)
{
    REQUESTSTRUCTtag* req = static_cast<REQUESTSTRUCTtag*>(data);
    int size = FILESYS_completeop(req->fop);

    req->bytesread += size;
    req->destaddr += size;
    if (size < 0x8000 || req->cancelflag != 0) {
        func_002356E0(req);
    } else {
        req->foffset += size;
        req->readsize -= size;
        req->fop = FILESYS_read(req->fhandle, req->foffset, req->destaddr,
                                 req->readsize > 0x8000 ? 0x8000 : req->readsize, 99, req);
        if (req->fop != 0) {
            FILESYS_callbackop(req->fop, readfilereadcallback);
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
            result = func_0023F310(data, dest, 1);
            break;
        case 0x1E:
            if (D_002C599C != 0) {
                result = D_002C599C(data, dest);
            }
            break;
        case 0x30:
        case 0x32:
        case 0x34:
            result = func_0023F678(data, dest, 1);
            break;
        case 0x46:
            result = func_0023F100(data, dest);
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00236440);
#ifdef SKIP_ASM
// The same as REAL__unpack_wrapper_.
extern "C" int func_00236440(const unsigned char* data, void* dest)
{
    int result = 0;

    if (data[1] == 0xFB || data[1] == 0x32) {
        switch (data[0] & 0xFE) {
        case 0x10:
            result = unpackRefPack__FPCUcPci(data, dest, 1);
            break;
        case 0x18:
            result = func_0023F310(data, dest, 1);
            break;
        case 0x1E:
            if (D_002C599C != 0) {
                result = D_002C599C(data, dest);
            }
            break;
        case 0x30:
        case 0x32:
        case 0x34:
            result = func_0023F678(data, dest, 1);
            break;
        case 0x46:
            result = func_0023F100(data, dest);
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", REAL__unpacksize_wrapper_);
#ifdef SKIP_ASM
// 42.4%: checked against the assembly; the same logic. Retail compiles the switch to compares, ours to a jump table; agrees with retail when run (100 trials, 22% covered)
// The unpacked size from the header of packed data, 0 when it is not packed.
extern "C" int REAL__unpacksize_wrapper_(const unsigned char* data)
{
    int result = 0;

    if (data[1] == 0xFB || data[1] == 0x32) {
        switch (data[0] & 0xFE) {
        case 0x1E:
            if (D_002C599C == 0) {
                break;
            }
        case 0x10:
        case 0x18:
        case 0x30:
        case 0x32:
        case 0x34:
        case 0x46:
            result = func_0023B9EC(data + 2, 3);
            break;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002365E8);
#ifdef SKIP_ASM
// 42.4%: checked against the assembly; the same logic. Retail compiles the switch to compares, ours to a jump table; agrees with retail when run (100 trials, 22% covered)
// The same as REAL__unpacksize_wrapper_.
extern "C" int func_002365E8(const unsigned char* data)
{
    int result = 0;

    if (data[1] == 0xFB || data[1] == 0x32) {
        switch (data[0] & 0xFE) {
        case 0x1E:
            if (D_002C599C == 0) {
                break;
            }
        case 0x10:
        case 0x18:
        case 0x30:
        case 0x32:
        case 0x34:
        case 0x46:
            result = func_0023B9EC(data + 2, 3);
            break;
        }
    }
    return result;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
REQUESTSTRUCTtag* D_002C5998 = 0;
int (*D_002C599C)(const void* data, void* dest) = 0;
int D_002C5BD0;
REQUESTQUEUE D_002C5BD8;
int D_002C5BE0;
int D_002C5BE4;
#endif
