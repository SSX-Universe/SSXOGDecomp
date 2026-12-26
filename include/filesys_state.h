// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef FILESYS_STATE_H
#define FILESYS_STATE_H

// FILEOPERATION_def::status, and what FILESYS_opstatus and FILESYS_waitop return. Descriptive names.
#define FOPSTATUS_PENDING 0
#define FOPSTATUS_DONE 1
#define FOPSTATUS_CANCELLED -1
#define FOPSTATUS_FAILED -2
#define FOPSTATUS_INVALID -3 // only returned: not an operation, or one that has been completed

// FILEOPERATION_def::error. Descriptive names.
#define FOPERROR_BIGFILE 1      // FILESYS_delbig: not a big file, or a file in it is open
#define FOPERROR_NOHANDLES 2    // too many open files
#define FOPERROR_CLOSEBIG 3     // FILESYS_close: a big file's own handle
#define FOPERROR_BIGNOTFOUND 4  // FILESYS_addbig: the open failed
#define FOPERROR_NOHANDLE 6     // a null handle

// The file system's own types and internal calls (realcore/file/ps2/filesys.cpp). Names from SSX 3; the layouts are
// Tricky's.

// What an operation does (PSP names and values, through SSX 3).
enum FILEOPTYPE {
    FOPTYPE_unused = 0,
    FOPTYPE_used = 1,
    FOPTYPE_open = 2,
    FOPTYPE_close = 3,
    FOPTYPE_read = 4,
    FOPTYPE_write = 5,
    FOPTYPE_size = 6,
    FOPTYPE_null = 7,
    FOPTYPE_exist = 8,
    FOPTYPE_addbig = 9,
    FOPTYPE_delbig = 10
};

// An operation's handle: its slot in the operation table in the top byte, its type, and a use count.
union OP_def {
    struct {
        unsigned int count : 20;
        FILEOPTYPE type : 4;
        unsigned int index : 8;
    } sep;
    int id;
};

struct HANDLE_def;

// A queued file system operation (SSX 3's name and layout). Size 0x30.
// status is volatile, as in SSX 3: iFILESYS_CommandCompleteCallback sets it, on the disc reader thread for a disc read,
// and the asm reads it again after storing it there and after FILESYS_waitop's loop.
struct FILEOPERATION_def {
    /* 0x00 */ OP_def op;
    /* 0x04 */ int cancelled;
    /* 0x08 */ volatile int status;
    /* 0x0C */ int error;
    /* 0x10 */ int priority;
    /* 0x14 */ void* userdata;
    /* 0x18 */ int value;
    /* 0x1C */ int amount;
    /* 0x20 */ void* data;
    /* 0x24 */ HANDLE_def* handle;
    /* 0x28 */ void (*callback)(int, int, void*);
    /* 0x2C */ FILEOPERATION_def* next;
};

// A big file added with FILESYS_addbig. Size 0x14 (SSX 3 also keeps the memory flags).
struct FILEBIG_def {
    /* 0x00 */ void* header;
    /* 0x04 */ HANDLE_def* handle;     // the big file's own open file
    /* 0x08 */ FILEOPERATION_def* fop; // the addbig operation
    /* 0x0C */ FILEBIG_def* next;
};

// This game's size is 0x4C.
// An open file. A file on the device keeps its device handle in info.fh; a member of a big file keeps the big file in
// info.pBig and its offset there in bigoffset. Size 0x10C (SSX 3 also keeps the start sector).
struct HANDLE_def {
    /* 0x000 */ union {
        int fh;
        FILEBIG_def* pBig;
    } info;
    /* 0x004 */ int length;
    /* 0x008 */ int bigoffset; // 0 for a file on the device
    /* 0x00C */ char name[0x40];
};

// The file system's state (SSX 3's gFileDevice). Size 0x34.
// waitlevel is volatile, as in SSX 3: iFILESYS_CommandCompleteCallback changes it on the disc reader thread, and its asm
// reads it again straight after storing it. exec points to a volatile operation in the PSP debug info.
struct FILE_FILEDEVICE {
    /* 0x00 */ int maxfileops;  // operation slots
    /* 0x04 */ int maxopen;     // open-file slots
    /* 0x08 */ int minpriority; // the lowest priority (highest number) an operation may start with
    /* 0x0C */ int numopsqueued;
    /* 0x10 */ volatile int waitlevel;
    /* 0x14 */ int mutex;
    /* 0x18 */ volatile FILEOPERATION_def* exec; // the operation being run
    /* 0x1C */ FILEOPERATION_def* oplist;        // maxfileops operations, then maxopen handles
    /* 0x20 */ HANDLE_def* handlelist;           // maxopen handles
    /* 0x24 */ FILEOPERATION_def* opqhead;       // queued operations, by priority
    /* 0x28 */ FILEBIG_def* bigfilelist;         // the added big files
};
extern FILE_FILEDEVICE gFileDevice;
extern char currentdirectory[];      // the current directory
extern const char* kCdPrefix; // the disc prefix, "cd:"
extern const char* kHostPrefix; // the host prefix
extern int opcount;         // the next operation's count, 1 to 0xFFFFF
extern int mb_default;         // the default memory flags
extern int currentfilesystem;         // the file system in use: 1 the disc, 2 the host
extern int availablefilesystems;         // the ones that can be used: bit 0 the disc, bit 1 the host

// The host read that FILEDEV_readreq queues for the sync task.
struct FILEDEV_READREQ {
    /* 0x00 */ int pending;
    /* 0x04 */ int fd;
    /* 0x08 */ void* data;
    /* 0x0C */ int offset;
    /* 0x10 */ int size;
};
extern volatile FILEDEV_READREQ gReadRequest;
extern int hostreadfd; // the host file last read, or -1
extern "C" {
void iFILESYS_ExecCommand(FILEOPERATION_def* command);
void bigheadercallback(int op, int result, void* userdata); // the addbig header has been read
void bigopencallback(int op, int result, void* userdata); // the big file has been opened
void bigclosecallback(int op, int result, void* userdata); // the big file has been closed
FILEOPERATION_def* reserveop(void);          // reserves an operation
void FILESYSI_freeop(FILEOPERATION_def* op);       // frees it
HANDLE_def* reservehandle(void);                 // reserves a handle
void FILESYSI_freehandle(HANDLE_def* handle);          // frees it
void iFILE_perror(FILEOPERATION_def* fop);      // reports an error (empty here)
void takeThreadLock(int mutex);
void releaseThreadLock(int mutex);
}
#define reserveop reserveop
#define freeop FILESYSI_freeop
#define reservehandle reservehandle
#define freehandle FILESYSI_freehandle
#define iFILE_perror iFILE_perror

#define OPVALID(op) (((op) & 0xFFFFF) == (gFileDevice.oplist[((OP_def*)&(op))->sep.index].op.id & 0xFFFFF))

extern int gNoDiscFileSystem; // nonzero: no disc file system

#endif /* FILESYS_STATE_H */
