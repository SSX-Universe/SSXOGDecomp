#include "common.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realthread.h"
#include "snd_stream.h"
#include "string.h"
#include "synctask.h"

#ifdef SKIP_ASM
// The stream library. This game's is older than SSX Tricky's: 0x40-byte file names (0x64-byte requests, a 0xAC
// header) and no separate "actual" buffer start.

// STREAMHEADERtag::id while the stream is valid: "STRM". Descriptive name.
#define STREAMID 0x4D525453

// STREAMCHUNKHDR::type of the stream's own marks. Descriptive names.
#define STREAMCHUNK_WRAP -1 // the data goes on at the start of the buffer
#define STREAMCHUNK_FREE -2 // released, or meant for no tap

// The parts of STREAMCHUNKHDR::size while the chunk waits for its tap. Descriptive names.
#define STREAMCHUNK_SIZE 0xFFFFFF
#define STREAMCHUNK_TAP 0xFF000000 // the tap's number

// One queued request.
// The state of a request (descriptive names). An enum: STREAM_kill's code only comes out if a store to it can't touch
// an int or a pointer.
enum tRequestState { kRequestFree, kRequestQueued, kRequestReading, kRequestRead, kRequestCancelled };

struct REQUESTSTRUCTtag {
    /* 0x00 */ int id;                    // the index in the low byte, a count above it
    /* 0x04 */ tRequestState active;
    /* 0x08 */ REQUESTSTRUCTtag* prevreq;
    /* 0x0C */ REQUESTSTRUCTtag* nextreq; // in the request list or the free list
    /* 0x10 */ int fromMemory;            // 1: the chunks are copied from memory
    /* 0x14 */ char name[0x40];
    /* 0x54 */ char* memory;
    /* 0x58 */ int offset;                // the file offset, or the memory block's size
    /* 0x5C */ int endType;               // the chunk type that ends the request
    /* 0x60 */ char* datastart;           // where its data starts in the buffer
};

struct FILTERSTRUCTtag {
    /* 0x00 */ int mask;
    /* 0x04 */ int value;
    /* 0x08 */ int tapnum;
};

struct STREAMHEADERtag;
struct TAPSTRUCTtag {
    /* 0x00 */ STREAMHEADERtag* stream;
    /* 0x04 */ int tapnum;
    /* 0x08 */ int gettable; // the bytes of its chunks in the buffer
    /* 0x0C */ char* getptr; // its next chunk
};

struct STREAMHEADERtag {
    /* 0x00 */ int id; // 'STRM'
    /* 0x04 */ int mutex;
    /* 0x08 */ REQUESTSTRUCTtag* request;
    /* 0x0C */ int requests;
    /* 0x10 */ FILTERSTRUCTtag* filter;
    /* 0x14 */ int filters;
    /* 0x18 */ TAPSTRUCTtag* tap;
    /* 0x1C */ int taps;
    /* 0x20 */ char* bufferstart;
    /* 0x24 */ char* bufferend;
    /* 0x28 */ int state; // 0 idle, 1 reading, 2 stopped on a full buffer
    /* 0x2C */ int prioritylow;
    /* 0x30 */ int priorityhigh;
    /* 0x34 */ int greedylevel;
    /* 0x38 */ int greedystate;
    /* 0x3C */ int bufferusage;
    /* 0x40 */ char* datastart;
    /* 0x44 */ char* datatail; // the end of the parsed chunks
    /* 0x48 */ char* dataend;  // the end of the data read
    /* 0x4C */ REQUESTSTRUCTtag* firstreq;
    /* 0x50 */ REQUESTSTRUCTtag* curreq;
    /* 0x54 */ REQUESTSTRUCTtag* lastreq;
    /* 0x58 */ REQUESTSTRUCTtag* freereq;
    /* 0x5C */ char fname[0x40];
    /* 0x9C */ int fhandle;
    /* 0xA0 */ int foffset;
    /* 0xA4 */ int fop;
    /* 0xA8 */ int readsize;
};

struct STREAMCHUNKHDR {
    int type; // STREAMCHUNK_WRAP, STREAMCHUNK_FREE or the data's own
    int size; // the tap number in the top byte while the tap has not taken it
};

extern volatile int gStreamRequestIds; // counts the request ids given out, in steps of 0x100

void decbufferusage(STREAMHEADERtag* stream, int size);
void queuerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req);
int parsechunks(STREAMHEADERtag* stream);
void opencallback(int op, int result, void* data);
void closecallback(int op, int result, void* data);
void readcallback(int op, int result, void* data);
void startnextrequest(STREAMHEADERtag* stream, int priority);
void restartstream(STREAMHEADERtag* stream, int priority);

extern "C" {
void STREAM_setgreedystate(int handle, int greedy);
void STREAM_cancelrequest(int handle, int request);
}

// A stream handle is its tap's address; returns nonzero when the handle is bad. Retail inlines it everywhere.
inline int validatehandle(int handle, STREAMHEADERtag** stream, TAPSTRUCTtag** tap)
{
    TAPSTRUCTtag* t = reinterpret_cast<TAPSTRUCTtag*>(handle);
    STREAMHEADERtag* s;
    if (t == 0) {
        return 1;
    }
    s = t->stream;
    if (s->id != STREAMID) {
        return 1;
    }
    *tap = t;
    *stream = s;
    return 0;
}

// Whether ptr lies in [start, end) of a circular buffer; end may have wrapped below start.
inline int inbetween(char* start, char* end, char* ptr)
{
    if (start <= end) {
        return ptr >= start && ptr < end;
    }
    return ptr >= start || ptr < end;
}

// Takes a request off the stream's free list and gives it a new id.
inline REQUESTSTRUCTtag* getfreerequest(STREAMHEADERtag* stream)
{
    REQUESTSTRUCTtag* req = 0;
    takeThreadLock(stream->mutex);
    REQUESTSTRUCTtag* head = stream->freereq;
    if (head != 0) {
        req = head;
        stream->freereq = head->nextreq;
        head = 0; // dead, but without it the uses of req below read the other register
        int id = gStreamRequestIds + 0x100;
        if (id != 0) {
            gStreamRequestIds = id;
        } else {
            gStreamRequestIds = id = 0x100;
        }
        req->id = (req->id & 0xFF) | id;
    }
    releaseThreadLock(stream->mutex);
    return req;
}

inline REQUESTSTRUCTtag* locaterequest(STREAMHEADERtag* stream, int id)
{
    int index = id & 0xFF;
    REQUESTSTRUCTtag* req;
    if (index >= stream->requests) {
        return 0;
    }
    req = &stream->request[index];
    if (id != req->id) {
        return 0;
    }
    if (req->active == kRequestFree) {
        req = 0;
    }
    return req;
}

// Unlinks a request from the request list and puts it on the free list.
inline void freerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req)
{
    if (req == stream->firstreq) {
        stream->firstreq = req->nextreq;
    } else {
        req->prevreq->nextreq = req->nextreq;
    }
    if (req == stream->lastreq) {
        stream->lastreq = req->prevreq;
    } else {
        req->nextreq->prevreq = req->prevreq;
    }
    if (req == stream->curreq) {
        if (req->nextreq) {
            stream->curreq = req->nextreq;
        } else {
            stream->curreq = req->prevreq;
        }
    }
    req->active = kRequestFree;
    req->nextreq = stream->freereq;
    stream->freereq = req;
}

// The tap a chunk goes to: the first filter whose mask and value match its type, or -2 for none.
inline int filterchunk(STREAMHEADERtag* stream, STREAMCHUNKHDR* chunk)
{
    int i = 0;
    int type = chunk->type;
    while (i < stream->filters) {
        FILTERSTRUCTtag* filter = &stream->filter[i];
        if ((type & filter->mask) == filter->value) {
            return filter->tapnum;
        }
        i++;
    }
    return -2;
}

// Steps to the next request. Returns 1 when there is none.
inline int advancerequest(STREAMHEADERtag* stream)
{
    REQUESTSTRUCTtag* cur = stream->curreq;
    if (cur == 0) {
        return 1;
    }
    if (cur->active == kRequestQueued) {
        return 0;
    }
    if (cur->nextreq == 0) {
        return 1;
    }
    stream->curreq = cur->nextreq;
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", decbufferusage__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Takes size bytes off the stream's buffer usage. When that drops it below the greedy level, the stream turns
// greedy again and a running read goes back to the high priority.
void decbufferusage(STREAMHEADERtag* stream, int size)
{
    takeThreadLock(stream->mutex);
    int oldusage = stream->bufferusage;
    int usage = oldusage - size;
    stream->bufferusage = usage;
    releaseThreadLock(stream->mutex);
    if (oldusage >= stream->greedylevel && usage < stream->greedylevel) {
        stream->greedystate = 1;
        if (stream->state == STREAM_READING) {
            FILESYS_priorityop(stream->fop, stream->priorityhigh);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", queuerequest__FP15STREAMHEADERtagP16REQUESTSTRUCTtag);
#ifdef SKIP_ASM
// Appends a request to the stream's request list.
void queuerequest(STREAMHEADERtag* stream, REQUESTSTRUCTtag* req)
{
    int mutex = stream->mutex; // read first: retail's order
    req->nextreq = 0;
    req->active = kRequestQueued;
    takeThreadLock(mutex);
    if (stream->lastreq == 0) {
        req->prevreq = 0;
        stream->firstreq = req;
        stream->curreq = req;
        stream->lastreq = req;
    } else {
        req->prevreq = stream->lastreq;
        stream->lastreq->nextreq = req;
        stream->lastreq = req;
    }
    releaseThreadLock(stream->mutex);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", parsechunks__FP15STREAMHEADERtag);
#ifdef SKIP_ASM
// Hands the complete chunks that have been read to their taps. Returns 1 after the chunk that ends the current
// request.
int parsechunks(STREAMHEADERtag* stream)
{
    REQUESTSTRUCTtag* req = stream->curreq;
    STREAMCHUNKHDR* chunk;
    int size;
    int tapnum;
    int cancelled;
    while (stream->dataend - stream->datatail >= 8
           && ((size = (chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datatail))->size) & STREAMCHUNK_TAP) == 0
           && stream->datatail + size <= stream->dataend) {
        tapnum = filterchunk(stream, chunk);
        if (tapnum < 0) {
            takeThreadLock(stream->mutex);
            cancelled = req->active == kRequestCancelled;
            if (!cancelled) {
                chunk->type = STREAMCHUNK_FREE;
                stream->datatail += size;
            }
            releaseThreadLock(stream->mutex);
        } else {
            chunk->size = size | (tapnum << 24);
            takeThreadLock(stream->mutex);
            cancelled = req->active == kRequestCancelled;
            if (!cancelled) {
                TAPSTRUCTtag* tap = &stream->tap[tapnum - 1];
                tap->gettable += size;
                if (tap->gettable == size) {
                    tap->getptr = reinterpret_cast<char*>(chunk);
                }
                int oldusage = stream->bufferusage;
                int usage = oldusage + size;
                stream->bufferusage = usage;
                stream->datatail += size;
                if (oldusage < stream->greedylevel && usage >= stream->greedylevel) {
                    stream->greedystate = 0;
                }
            }
            releaseThreadLock(stream->mutex);
        }
        if (cancelled) {
            break;
        }
        if (chunk->type == req->endType) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", opencallback__FiiPv);
#ifdef SKIP_ASM
// The request's file is open: starts to read it.
void opencallback(int op, int result, void* data)
{
    STREAMHEADERtag* stream = static_cast<STREAMHEADERtag*>(data);
    stream->fhandle = FILESYS_completeop(stream->fop);
    if (stream->fhandle != 0) {
        restartstream(stream, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", closecallback__FiiPv);
#ifdef SKIP_ASM
// The stream's file was closed: opens the next one.
void closecallback(int op, int result, void* data)
{
    STREAMHEADERtag* stream = static_cast<STREAMHEADERtag*>(data);
    FILESYS_completeop(stream->fop);
    stream->fop = FILESYS_open(stream->fname, FILEMODE_READ, stream->priorityhigh, stream);
    if (stream->fop != 0) {
        FILESYS_callbackop(stream->fop, opencallback);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", readcallback__FiiPv);
#ifdef SKIP_ASM
// A read finished: accounts for the bytes, parses the chunks, then reads more or moves to the next request.
void readcallback(int op, int result, void* data)
{
    STREAMHEADERtag* stream = static_cast<STREAMHEADERtag*>(data);
    REQUESTSTRUCTtag* req = stream->curreq;
    int size;
    int done;
    int parsed;
    if (req->fromMemory == 1) {
        size = stream->readsize;
        done = stream->foffset + size >= req->offset;
    } else {
        size = FILESYS_completeop(stream->fop);
        done = size < stream->readsize;
    }
    stream->foffset += size;
    stream->dataend += size;
    parsed = parsechunks(stream);
    if (req->active == kRequestCancelled) {
        startnextrequest(stream, stream->priorityhigh);
    } else if (done || parsed != 0) {
        takeThreadLock(stream->mutex);
        if (req->active != kRequestCancelled) {
            req->active = kRequestRead;
        }
        releaseThreadLock(stream->mutex);
        startnextrequest(stream, stream->priorityhigh);
    } else {
        restartstream(stream, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", startnextrequest__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Moves to the next request; with none left the stream goes idle. A request from memory restarts the stream at
// offset 0. Any other starts at its offset: at once if its file is already open, and otherwise when it is (the old
// file is closed first).
void startnextrequest(STREAMHEADERtag* stream, int priority)
{
    REQUESTSTRUCTtag* req;
    int done;
    takeThreadLock(stream->mutex);
    done = advancerequest(stream);
    if (done != 0) {
        stream->state = STREAM_IDLE;
    } else {
        req = stream->curreq;
        req->active = kRequestReading;
        req->datastart = stream->datatail;
    }
    releaseThreadLock(stream->mutex);
    if (done != 0) {
        return;
    }
    stream->dataend = stream->datatail;
    if (req->fromMemory == 1) {
        stream->foffset = 0;
    } else {
        stream->foffset = req->offset;
        if (libc__strcmp(req->name, stream->fname) != 0) {
            libc__strcpy_newlib_(stream->fname, req->name);
            if (stream->fhandle == 0) {
                stream->fop = FILESYS_open(stream->fname, FILEMODE_READ, priority, stream);
                if (stream->fop != 0) {
                    FILESYS_callbackop(stream->fop, opencallback);
                }
            } else {
                stream->fop = FILESYS_close(stream->fhandle, priority, stream);
                if (stream->fop != 0) {
                    FILESYS_callbackop(stream->fop, closecallback);
                }
            }
            return;
        }
    }
    restartstream(stream, priority);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", restartstream__FP15STREAMHEADERtagi);
#ifdef SKIP_ASM
// Reclaims the released chunks and the requests behind them, then reads the next block. When too little is left at
// the end of the buffer, the unparsed bytes move back to its start.
void restartstream(STREAMHEADERtag* stream, int priority)
{
    REQUESTSTRUCTtag* req;
    REQUESTSTRUCTtag* next;
    int space;
    STREAMCHUNKHDR* chunk;
    while (stream->datastart != stream->datatail) {
        chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datastart);
        if (chunk->type == STREAMCHUNK_WRAP) {
            stream->datastart = stream->bufferstart;
        } else if (chunk->type == STREAMCHUNK_FREE) {
            stream->datastart += chunk->size;
        } else {
            break;
        }
    }
    takeThreadLock(stream->mutex);
    while (req = stream->firstreq, req->nextreq != 0 && req->nextreq->active != kRequestQueued
           && !inbetween(stream->datastart, stream->dataend, req->nextreq->datastart - 1)) {
        freerequest(stream, req);
    }
    releaseThreadLock(stream->mutex);
    if (stream->datastart > stream->dataend) {
        space = stream->datastart - stream->dataend - 1;
    } else {
        space = stream->bufferend - stream->dataend - 8;
        if (space < FILEBLOCKSIZE) {
            int partial = stream->dataend - stream->datatail;
            if (stream->datastart - stream->bufferstart < partial + 1) {
                stream->state = STREAM_FULL;
                return;
            }
            libc__memcpy(stream->bufferstart, stream->datatail, partial);
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datatail);
            chunk->type = STREAMCHUNK_WRAP;
            chunk->size = 8;
            stream->datatail = stream->bufferstart;
            stream->dataend = stream->datatail + partial;
            space = stream->datastart - stream->dataend - 1;
        }
    }
    if (space < FILEBLOCKSIZE) {
        stream->state = STREAM_FULL;
        return;
    }
    req = stream->curreq;
    if (req->fromMemory == 1) {
        if (req->offset < stream->foffset + space) {
            stream->readsize = req->offset - stream->foffset;
        } else {
            stream->readsize = space;
        }
        libc__memcpy(stream->dataend, req->memory, stream->readsize);
        req->memory += stream->readsize;
        readcallback(0, 0, stream);
    } else {
        stream->readsize = FILEBLOCKSIZE;
        stream->fop = FILESYS_read(stream->fhandle, stream->foffset, stream->dataend, stream->readsize, priority,
                                   stream);
        if (stream->fop != 0) {
            FILESYS_callbackop(stream->fop, readcallback);
        }
    }
}

#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_create);
#ifdef SKIP_ASM
// Builds a stream in the caller's buffer: the header, its requests, filters and taps, then the data buffer on a
// 0x80 boundary. Returns the first tap's handle, or 0 when the arguments are out of range.
extern "C" int STREAM_create(int requests, int filters, int taps, void* buffer, int bufferSize)
{
    STREAMHEADERtag* stream;
    char* data;
    int i;
    int overhead = sizeof(STREAMHEADERtag) + requests * sizeof(REQUESTSTRUCTtag) + filters * sizeof(FILTERSTRUCTtag)
                 + taps * sizeof(TAPSTRUCTtag) + 0x80;
    if (bufferSize - overhead < 0x18000) {
        return 0;
    }
    if (requests < 2) {
        return 0;
    }
    if (requests > 0x100) {
        return 0;
    }
    if (filters < 1 || filters > 16) {
        return 0;
    }
    if (taps < 1 || taps > filters) {
        return 0;
    }
    stream = static_cast<STREAMHEADERtag*>(buffer);
    stream->id = STREAMID;
    stream->mutex = createThreadLock();
    stream->requests = requests;
    stream->filters = filters;
    stream->taps = taps;
    stream->request = reinterpret_cast<REQUESTSTRUCTtag*>(stream + 1);
    stream->filter = reinterpret_cast<FILTERSTRUCTtag*>(stream->request + requests);
    stream->tap = reinterpret_cast<TAPSTRUCTtag*>(stream->filter + filters);
    stream->bufferend = static_cast<char*>(buffer) + bufferSize;
    stream->state = STREAM_IDLE;
    stream->prioritylow = 150;
    stream->priorityhigh = 50;
    stream->greedylevel = 0;
    stream->greedystate = 0;
    stream->bufferusage = 0;
    stream->firstreq = 0;
    stream->curreq = 0;
    stream->lastreq = 0;
    data = reinterpret_cast<char*>((reinterpret_cast<int>(stream->tap + taps) & ~0x7F) + 0x80);
    stream->bufferstart = data;
    stream->datastart = data;
    stream->datatail = data;
    stream->dataend = data;
    stream->freereq = stream->request;
    memset(stream->fname, 0, sizeof(stream->fname));
    stream->fhandle = 0;
    for (i = 0; i < requests; i++) {
        REQUESTSTRUCTtag* req = &stream->request[i];
        req->id = i;
        req->nextreq = &stream->request[i + 1];
        req->active = kRequestFree;
    }
    stream->request[requests - 1].nextreq = 0;
    for (i = 0; i < filters; i++) {
        FILTERSTRUCTtag* f = &stream->filter[i];
        f->tapnum = 1;
        f->value = 0;
        f->mask = 0;
    }
    for (i = 0; i < taps; i++) {
        TAPSTRUCTtag* t = &stream->tap[i];
        t->stream = stream;
        t->tapnum = i + 1;
        t->gettable = 0;
    }
    return reinterpret_cast<int>(stream->tap);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_queuefile);
#ifdef SKIP_ASM
// Queues a file on the stream and starts the stream if it was idle; returns the request's id (0 on failure).
extern "C" int STREAM_queuefile(int handle, const char* fileName, int offset, int endType)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    int state;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    REQUESTSTRUCTtag* req = getfreerequest(stream);
    if (req == 0) {
        return 0;
    }
    req->fromMemory = 0;
    libc__strncpy(req->name, fileName, 0x3F);
    req->offset = offset;
    req->endType = endType;
    queuerequest(stream, req);
    takeThreadLock(stream->mutex);
    state = stream->state;
    if (state == STREAM_IDLE) {
        stream->state = STREAM_READING;
    }
    releaseThreadLock(stream->mutex);
    if (state == STREAM_IDLE) {
        if (stream->greedystate != 0) {
            startnextrequest(stream, stream->priorityhigh);
        } else {
            startnextrequest(stream, stream->prioritylow);
        }
    }
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_cancelrequest);
#ifdef SKIP_ASM
// Cancels a request. One that is only queued is freed; otherwise it is marked cancelled and the chunks it has
// already put in the buffer are dropped from every tap.
extern "C" void STREAM_cancelrequest(int handle, int request)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    char* datastart;
    char* reqstart;
    char* reqend;
    int done;
    int i;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    takeThreadLock(stream->mutex);
    req = locaterequest(stream, request);
    if (req == 0 || req->active == kRequestCancelled) {
        done = 1;
    } else if (req->active == kRequestQueued) {
        freerequest(stream, req);
        done = 1;
    } else {
        req->active = kRequestCancelled;
        datastart = stream->datastart;
        reqstart = req == stream->firstreq ? datastart : req->datastart;
        REQUESTSTRUCTtag* next = req->nextreq;
        reqend = next == 0 || next->active == kRequestQueued ? stream->datatail : next->datastart;
        done = 0;
    }
    releaseThreadLock(stream->mutex);
    if (done != 0) {
        return;
    }
    for (i = 0; i < stream->taps; i++) {
        tap = &stream->tap[i];
        if (tap->gettable > 0) {
            if (inbetween(datastart, reqstart, tap->getptr)) {
                STREAMCHUNKHDR* chunk = reinterpret_cast<STREAMCHUNKHDR*>(reqstart);
                int mask = tap->tapnum << 24;
                while (reinterpret_cast<char*>(chunk) != reqend) {
                    if (chunk->type == STREAMCHUNK_WRAP) {
                        chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->bufferstart);
                    } else {
                        int size = chunk->size & STREAMCHUNK_SIZE;
                        if ((chunk->size & STREAMCHUNK_TAP) == mask) {
                            takeThreadLock(stream->mutex);
                            tap->gettable -= size;
                            releaseThreadLock(stream->mutex);
                            decbufferusage(stream, size);
                            chunk->size = size;
                            chunk->type = STREAMCHUNK_FREE;
                        }
                        chunk = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + size);
                    }
                }
            } else if (inbetween(reqstart, reqend, tap->getptr)) {
                do {
                    void* got = STREAM_get(reinterpret_cast<int>(tap));
                    STREAM_release(reinterpret_cast<int>(tap), got);
                } while (tap->gettable > 0 && inbetween(reqstart, reqend, tap->getptr));
            }
        }
    }
}

#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_kill);
#ifdef SKIP_ASM
// Cancels every running request, frees the finished ones and empties the buffer. A stream stopped on a full
// buffer goes idle.
extern "C" void STREAM_kill(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* chunk;
    REQUESTSTRUCTtag* req;
    int i;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    req = stream->lastreq;
    if (req == 0) {
        return;
    }
    while (req->active == kRequestQueued || req->active == kRequestReading) {
        STREAM_cancelrequest(handle, req->id);
        req = stream->lastreq;
    }
    while (stream->firstreq != stream->curreq) {
        freerequest(stream, stream->firstreq);
    }
    stream->curreq->active = kRequestCancelled;
    for (i = 0; i < stream->taps; i++) {
        stream->tap[i].gettable = 0;
    }
    decbufferusage(stream, stream->bufferusage);
    chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->datastart);
    while (reinterpret_cast<char*>(chunk) != stream->datatail) {
        if (chunk->type == STREAMCHUNK_WRAP) {
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(stream->bufferstart);
        } else {
            int size = chunk->size & STREAMCHUNK_SIZE;
            chunk->type = STREAMCHUNK_FREE;
            chunk->size = size;
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + size);
        }
    }
    if (stream->state == STREAM_FULL) {
        stream->state = STREAM_IDLE;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_get);
#ifdef SKIP_ASM
// Takes the tap's next chunk and moves the tap on to the next one tagged with its number.
extern "C" void* STREAM_get(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* chunk;
    STREAMCHUNKHDR* next;
    int size;
    int left;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    if (tap->gettable == 0) {
        return 0;
    }
    chunk = reinterpret_cast<STREAMCHUNKHDR*>(tap->getptr);
    size = chunk->size & STREAMCHUNK_SIZE;
    chunk->size = size;
    takeThreadLock(stream->mutex);
    left = tap->gettable - size;
    tap->gettable = left;
    releaseThreadLock(stream->mutex);
    if (left > 0) {
        next = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + size);
        unsigned int tag = tap->tapnum << 24;
        while ((next->size & 0xFF000000) != tag) {
            if (next->type == STREAMCHUNK_WRAP) {
                next = reinterpret_cast<STREAMCHUNKHDR*>(stream->bufferstart);
            } else {
                size = next->size & STREAMCHUNK_SIZE;
                next = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(next) + size);
            }
        }
        tap->getptr = reinterpret_cast<char*>(next);
    }
    return reinterpret_cast<unsigned char*>(chunk);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_release);
#ifdef SKIP_ASM
// Hands a chunk taken with STREAM_get back. A stream that stopped on a full buffer starts reading again.
extern "C" void STREAM_release(int handle, void* chunk)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    STREAMCHUNKHDR* hdr = static_cast<STREAMCHUNKHDR*>(chunk);
    int state;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    if (reinterpret_cast<char*>(hdr) < stream->bufferstart
        || stream->bufferend - 8 < reinterpret_cast<char*>(hdr)) {
        return;
    }
    if (hdr->type == STREAMCHUNK_FREE) {
        return;
    }
    int size = hdr->size;
    hdr->type = STREAMCHUNK_FREE;
    decbufferusage(stream, size);
    takeThreadLock(stream->mutex);
    state = stream->state;
    if (state == STREAM_FULL) {
        stream->state = STREAM_READING;
    }
    releaseThreadLock(stream->mutex);
    if (state == STREAM_FULL) {
        if (stream->greedystate != 0) {
            restartstream(stream, stream->priorityhigh);
        } else {
            restartstream(stream, stream->prioritylow);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_taprequestid);
#ifdef SKIP_ASM
// The id of the request the tap's next chunk belongs to (0 when the tap has nothing to get).
extern "C" int STREAM_taprequestid(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    char* start;
    char* ptr;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    if (tap->gettable == 0) {
        return 0;
    }
    takeThreadLock(stream->mutex);
    ptr = tap->getptr;
    req = stream->firstreq;
    start = stream->datastart;
    while (req->nextreq != 0 && req->nextreq->active != kRequestQueued) {
        char* end = req->nextreq->datastart;
        if (inbetween(start, end, ptr)) {
            break;
        }
        start = end;
        req = req->nextreq;
    }
    releaseThreadLock(stream->mutex);
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_overhead);
#ifdef SKIP_ASM
// The bytes a stream needs besides its buffer.
extern "C" int STREAM_overhead(int requests, int filters, int taps)
{
    return sizeof(STREAMHEADERtag) + requests * sizeof(REQUESTSTRUCTtag) + filters * sizeof(FILTERSTRUCTtag)
         + taps * sizeof(TAPSTRUCTtag) + 0x80;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setfilter);
#ifdef SKIP_ASM
// Sets filter number filternum (from 1) while the stream is idle: chunks whose type has these bits go to the tap.
// Tap numbers -1 and -2 drop them. The last filter has to take every chunk, with a mask and value of 0.
extern "C" void STREAM_setfilter(int handle, int filternum, int mask, int value, int tapnum)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    if (filternum > 0 && filternum <= stream->filters && (filternum != stream->filters || (mask | value) == 0)
        && (tapnum > 0 || tapnum == -1 || tapnum == -2) && tapnum <= stream->taps && stream->state == STREAM_IDLE) {
        FILTERSTRUCTtag* filter = &stream->filter[filternum - 1];
        filter->mask = mask;
        filter->value = value;
        filter->tapnum = tapnum;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_destroy);
#ifdef SKIP_ASM
// Drops the stream's requests, waits for its read to stop, then frees its lock and closes its file.
extern "C" void STREAM_destroy(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) == 0) {
        STREAM_kill(handle);
        while (stream->state == STREAM_READING) {
            if (THREAD_iscurrent(0)) {
                SYNCTASK_run(0);
            }
            THREAD_yield(0);
        }
        stream->id = 0;
        destroyThreadLock(stream->mutex);
        FILESYS_closesync(stream->fhandle, 100);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setpriority);
#ifdef SKIP_ASM
// Sets the priorities that the stream reads with: high while it is greedy, or else low.
extern "C" void STREAM_setpriority(int handle, int low, int high)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    stream->prioritylow = low;
    stream->priorityhigh = high;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setgreedylevel);
#ifdef SKIP_ASM
// Sets the buffer usage below which the stream reads greedily, and switches the greedy state when the current
// usage is on the other side of the new level.
extern "C" void STREAM_setgreedylevel(int handle, int level)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    int old = stream->greedylevel;
    stream->greedylevel = level;
    if ((stream->bufferusage < old) != (stream->bufferusage < level)) {
        STREAM_setgreedystate(handle, stream->bufferusage < level);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_setgreedystate);
#ifdef SKIP_ASM
// Makes the stream greedy or not; a read that is under way gets the high priority at once.
extern "C" void STREAM_setgreedystate(int handle, int greedy)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return;
    }
    stream->greedystate = greedy;
    if (greedy != 0 && stream->state == STREAM_READING) {
        FILESYS_priorityop(stream->fop, stream->priorityhigh);
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_taphandle);
#ifdef SKIP_ASM
// The handle of the stream's tap number `tapnum` (1-based); 0 when there is no such tap.
extern "C" int STREAM_taphandle(int handle, int tapnum)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    if (tapnum <= 0 || stream->taps < tapnum) {
        return 0;
    }
    return reinterpret_cast<int>(&stream->tap[tapnum - 1]);
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_tapnum);
#ifdef SKIP_ASM
extern "C" int STREAM_tapnum(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->tapnum;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_queuemem);
#ifdef SKIP_ASM
// Queues chunks already in memory; returns the request's id (0 on failure). A size of 0 is worked out by walking
// the chunks up to the one of type endType.
extern "C" int STREAM_queuemem(int handle, void* data, int size, int endType)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    int state;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    REQUESTSTRUCTtag* req = getfreerequest(stream);
    if (req == 0) {
        return 0;
    }
    if (size == 0) {
        STREAMCHUNKHDR* chunk = static_cast<STREAMCHUNKHDR*>(data);
        while (chunk->type != endType) {
            size += chunk->size;
            chunk = reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk) + chunk->size);
        }
        size += chunk->size;
    }
    req->offset = size;
    req->memory = static_cast<char*>(data);
    req->endType = endType;
    req->fromMemory = 1;
    queuerequest(stream, req);
    takeThreadLock(stream->mutex);
    state = stream->state;
    if (state == STREAM_IDLE) {
        stream->state = STREAM_READING;
    }
    releaseThreadLock(stream->mutex);
    if (state == STREAM_IDLE) {
        startnextrequest(stream, 0);
    }
    return req->id;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_gettable);
#ifdef SKIP_ASM
// How many bytes of the tap's chunks are in the buffer.
extern "C" int STREAM_gettable(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return tap->gettable;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_state);
#ifdef SKIP_ASM
extern "C" int STREAM_state(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->state;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_isendofstream);
#ifdef SKIP_ASM
// Whether every request has been read and the tap has nothing left.
extern "C" int STREAM_isendofstream(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    int result = 0;
    if (stream->state == STREAM_IDLE) {
        result = tap->gettable == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_buffersize);
#ifdef SKIP_ASM
extern "C" int STREAM_buffersize(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->bufferend - stream->bufferstart;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_bufferusage);
#ifdef SKIP_ASM
// How many bytes of the buffer are in use.
extern "C" int STREAM_bufferusage(int handle)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    return stream->bufferusage;
}
#endif

INCLUDE_ASM("realcore/file/cmn/stream", STREAM_requeststate);
#ifdef SKIP_ASM
// The state of a request (0 when the id is not queued).
extern "C" int STREAM_requeststate(int handle, int request)
{
    STREAMHEADERtag* stream;
    TAPSTRUCTtag* tap;
    REQUESTSTRUCTtag* req;
    if (validatehandle(handle, &stream, &tap) != 0) {
        return 0;
    }
    req = locaterequest(stream, request);
    if (req == 0) {
        return 0;
    }
    return req->active;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
volatile int gStreamRequestIds;
#endif
