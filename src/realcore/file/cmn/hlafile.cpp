#include "common.h"
#include "filesys_internal.h"
#include "mutex.h"
#include "realthread.h"

#ifdef SKIP_ASM
// An asynchronous load request (names from SSX 3). Size 0x30. stream.cpp has a different struct of the same name.
// fop is volatile, as in SSX 3: the disc reader thread runs the completion callbacks that change it
// (iFILESYS_CommandCompleteCallback), and the asm reads it again after each store and on each turn of the wait loops.
struct REQUESTSTRUCTtag {
    /* 0x00 */ int id; // low byte: index in the request array; above it a counter, so stale ids don't match
    /* 0x04 */ REQUESTSTRUCTtag* nextreq;
    /* 0x08 */ int bytesread;
    /* 0x0C */ int releaseflag;
    /* 0x10 */ int cancelflag;
    /* 0x14 */ char* loadaddr;
    /* 0x18 */ void (*callback)(int id); // told the request's id when it finishes
    /* 0x1C */ volatile int fop;                  // the running file operation, 0 once done
    /* 0x20 */ int fhandle;
    /* 0x24 */ int foffset;
    /* 0x28 */ int readsize;
    /* 0x2C */ char* destaddr;
};

// A singly linked list of requests. Size 0x8.
struct REQUESTQUEUE {
    /* 0x0 */ REQUESTSTRUCTtag* head;
    /* 0x4 */ REQUESTSTRUCTtag* tail;
};

extern MUTEX D_004039D8; // guards the requests

REQUESTSTRUCTtag* locaterequest(int id);
void releaserequest(REQUESTSTRUCTtag* req);
int ASYNCFILE_cancel(int handle);
void loadfilesizecallback(int op, int result, void* data);
extern void* (*D_003BB958)(const char* name, int size, int flags); // the file library's allocator
extern int (*D_003BB95C)(void* block);                              // and its free
extern REQUESTSTRUCTtag* D_003BB92C;                                // the request array
extern int D_003BBB18;                                              // the number of requests in it
extern REQUESTQUEUE D_003BBB20;                                     // the free requests
extern int D_003BBB28;                                              // counts the ids given out, in steps of 0x100

void loadfileclosecallback(int op, int result, void* data);
void loadfilereadcallback(int op, int result, void* data);
void loadfileopencallback(int op, int result, void* data);
void readfilereadcallback(int op, int result, void* data);
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235630);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235688);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002356E0);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235778);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002357A8);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002358B0);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_restore);
#ifdef SKIP_ASM
// Cancels every request, waits for their file operations to end, and frees the request array.
void ASYNCFILE_restore(void)
{
    int i;
    int busy;
    if (D_003BB92C != 0) {
        for (i = 0; i < D_003BBB18; i++) {
            ASYNCFILE_cancel(D_003BB92C[i].id);
        }
        for (;;) {
            busy = 0;
            for (i = 0; i < D_003BBB18; i++) {
                if (D_003BB92C[i].fop != 0) {
                    busy = 1;
                }
            }
            if (!busy) {
                break;
            }
            if (THREAD_iscurrent(0)) {
                SYNCTASK_run(0);
            }
            THREAD_yield(0);
        }
        D_003BB95C(D_003BB92C);
        MUTEX_destroy(&D_004039D8);
        D_003BB92C = 0;
    }
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_load__FPCci);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235B58);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235C58);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_setcallback__FiPFi_v);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00235E28);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_release__FiPPvPi);

INCLUDE_ASM("realcore/file/cmn/hlafile", ASYNCFILE_cancel__Fi);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002360E8);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002361D8);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002362A8);

INCLUDE_ASM("realcore/file/cmn/hlafile", REAL__unpack_wrapper_);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_00236440);

INCLUDE_ASM("realcore/file/cmn/hlafile", REAL__unpacksize_wrapper_);

INCLUDE_ASM("realcore/file/cmn/hlafile", func_002365E8);
