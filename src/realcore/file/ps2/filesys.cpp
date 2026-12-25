#include "common.h"

#include "filesys_state.h"

#ifdef SKIP_ASM
#include "cdvd_internal.h"
#include "filesys_internal.h"
#include "realthread.h"
#include "string.h"

extern "C" {
int libc__strlen__FPCc(const char* text); // strlen
char* func_0025B910(const char* text, int ch); // strchr
}
extern "C" int func_0025BF10(const char* a, const char* b, int length); // strncmp
#endif

#ifdef SKIP_ASM
// The queued file system. This game's layouts differ from SSX Tricky's: 0x40-byte names and a 0x10-byte big file
// entry (include/filesys_state.h).
#include "filesys_state.h"
#include "filesys_internal.h"

// The host read FILEDEV_readreq queued (filedev.cpp).
struct FILEDEV_READREQ {
    /* 0x00 */ int pending;
    /* 0x04 */ int fd;
    /* 0x08 */ void* data;
    /* 0x0C */ int offset;
    /* 0x10 */ int size;
};
extern volatile FILEDEV_READREQ gReadRequest;
extern int hostreadfd; // the host file last read
extern int gHostReadPos; // and where its read position is
extern int gNoDiscFileSystem; // nonzero: no disc file system
extern const char* kDiscPrefix; // "cd:"
extern const char* REAL_filedevice; // "host0:"

extern "C" {
int func_00267C80(int fd, int offset, int whence);      // sceLseek
int func_00267DF0(int fd, void* data, int size);        // sceRead
int func_0025BF10(const char* a, const char* b, int n); // strncmp
char* func_0025C0C8(char* dest, const char* src, int n); // strncpy
void MEM_fill(void* dest, unsigned int value, int size);
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);
int MEM_size(void* block); // an allocated block's size
int createThreadLock(void);
int initDiscFileSystem__FiiP9tDiscFilePFi_v(int maxopen, int names, void* files, void (*callback)(int));
int FILESYS_overhead(int handles, int names, int ops);
int FILESYS_initadr(int handles, int names, int ops, void* buffer);
}

// A finished operation's value: what FILESYS_completeop returns. It frees the operation (and the handle of an open
// or addbig that failed). Retail inlines it into every completion.
inline int finishop(int op)
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[((OP_def*)&op)->sep.index];
    int result = 0;

    switch (fop->status) {
    case 0:
        break;
    case 1:
        switch (fop->op.sep.type) {
        case FOPTYPE_open:
        case FOPTYPE_addbig:
            result = reinterpret_cast<int>(fop->handle);
            break;
        case FOPTYPE_close:
        case FOPTYPE_null:
        case FOPTYPE_delbig:
            result = fop->status;
            break;
        case FOPTYPE_size:
        case FOPTYPE_exist:
            result = fop->value;
            break;
        case FOPTYPE_read:
        case FOPTYPE_write:
            result = fop->amount;
            break;
        }
        break;
    case -1:
    case -2:
        if (fop->op.sep.type == FOPTYPE_open || fop->op.sep.type == FOPTYPE_addbig) {
            FILESYSI_freehandle(fop->handle);
        }
        break;
    }
    FILESYSI_freeop(fop);
    return result;
}

// FILESYS_callbackop, inlined.
inline void setcallback(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[((OP_def*)&op)->sep.index];

    fop->callback = callback;
    if (fop->status != 0) {
        callback(op, fop->status, fop->userdata);
    }
}

// FILESYS_open, FILESYS_close and FILESYS_read, which retail also inlines into the big file calls.
inline int openfile(const char* name, int mode, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();

    fop->op.sep.type = FOPTYPE_open;
    fop->userdata = userdata;
    fop->value = mode;
    fop->priority = priority;
    fop->handle = reservehandle();
    if (fop->handle == 0) {
        fop->error = 2;
        iFILE_perror(fop);
    }
    func_0025C0C8(fop->handle->name, name, 0x40);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}

inline int closefile(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    FILEBIG_def* big = gFileDevice.bigfilelist;
    fop->op.sep.type = FOPTYPE_close;
    fop->priority = priority;
    fop->userdata = userdata;
    fop->handle = reinterpret_cast<HANDLE_def*>(handle);
    while (big != 0) {
        if (big->handle == reinterpret_cast<HANDLE_def*>(handle)) {
            fop->error = 3;
            iFILE_perror(fop);
            break;
        }
        big = big->next;
    }
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}

inline int readfile(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_read;
    fop->userdata = userdata;
    fop->priority = priority;
    if (file == 0) {
        fop->error = 6;
        iFILE_perror(fop);
    }
    int length = file->length;
    fop->data = data;
    fop->value = offset;
    fop->handle = file;
    if (length < offset + size) {
        size = length - offset;
    }
    fop->amount = size;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILEDEV_readexec);
#ifdef SKIP_ASM
// The synchronous task: does the host read FILEDEV_readreq queued.
extern "C" int FILEDEV_readexec(void)
{
    if (gReadRequest.pending != 0) {
        if (hostreadfd != gReadRequest.fd || gHostReadPos != gReadRequest.offset) {
            func_00267C80(gReadRequest.fd, gReadRequest.offset, 0);
        }
        int ok = func_00267DF0(gReadRequest.fd, gReadRequest.data, gReadRequest.size) == gReadRequest.size;
        hostreadfd = gReadRequest.fd;
        gHostReadPos = gReadRequest.offset + gReadRequest.size;
        gReadRequest.pending = 0;
        iFILESYS_CommandCompleteCallback(ok);
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);
#ifdef SKIP_ASM
// 86.5%: checked against the assembly; the same logic. Registers and instruction order differ
// Changes a queued operation's priority and moves it to its new place in the queue.
extern "C" void FILESYS_priorityop(int op, int priority)
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[((OP_def*)&op)->sep.index];

    if (!OPVALID(op)) {
        return;
    }
    takeThreadLock(gFileDevice.mutex);
    int old = fop->priority;
    fop->priority = priority;
    if (gFileDevice.numopsqueued > 1 && fop != gFileDevice.exec && fop->status == 0 && old != priority) {
        FILEOPERATION_def* prev = gFileDevice.opqhead;

        if (prev != 0 && prev != fop) {
            while (prev->next != 0 && prev->next != fop) {
                prev = prev->next;
            }
        } else {
            prev = 0;
        }
        if (prev != 0) {
            prev->next = fop->next;
        } else {
            gFileDevice.opqhead = fop->next;
        }
        prev = 0;
        for (fop->next = gFileDevice.opqhead; fop->next != 0 && fop->priority >= fop->next->priority;
             fop->next = prev->next) {
            prev = fop->next;
        }
        if (prev != 0) {
            prev->next = fop;
        } else {
            gFileDevice.opqhead = fop;
        }
    }
    releaseThreadLock(gFileDevice.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", bigheadercallback);
#ifdef SKIP_ASM
// 94.6%: checked against the assembly; the same logic. Registers and instruction order differ
// The added big file's header has been read: reads the rest of a header larger than the block, else links the big
// file in and finishes the addbig operation.
extern "C" void bigheadercallback(int op, int result, void* userdata)
{
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    FILEOPERATION_def* fop = &gFileDevice.oplist[((OP_def*)&op)->sep.index];
    int priority = fop->priority;

    big->handle = fop->handle;
    big->fop->handle = fop->handle;
    finishop(op);
    if (!BIG_typeofheader(big->header)) {
        REAL__MEM_free(big->header);
    }
    int size = BIG_sizeofheader(big->header);
    if (MEM_size(big->header) < size) {
        REAL__MEM_free(big->header);
        void* header = REAL__MEM_alloc("bigfile buf", size, mb_default);
        big->header = header;
        int read = readfile(reinterpret_cast<int>(big->handle), 0, header, size, priority, big);
        setcallback(read, bigheadercallback);
    } else {
        big->next = gFileDevice.bigfilelist;
        gFileDevice.bigfilelist = big;
        iFILESYS_ExecCommand(big->fop);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", bigopencallback);
#ifdef SKIP_ASM
// 91.9%: checked against the assembly; the same logic. Retail keeps one more register across the inlined read
// The big file of an addbig has been opened: reads its header.
extern "C" void bigopencallback(int op, int result, void* userdata)
{
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    FILEOPERATION_def* fop = &gFileDevice.oplist[((OP_def*)&op)->sep.index];
    int priority = fop->priority;
    HANDLE_def* handle = reinterpret_cast<HANDLE_def*>(finishop(op));

    if (result != 1) {
        big->fop->error = 4;
        iFILESYS_ExecCommand(big->fop);
        return;
    }
    int read = readfile(reinterpret_cast<int>(handle), 0, big->header, 0x800, priority, big);
    setcallback(read, bigheadercallback);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_addbig);
#ifdef SKIP_ASM
// Queues the addition of a big file: opens it and reads its header. One already added just finishes.
extern "C" int FILESYS_addbig(const char* name, int flags, int priority, void* userdata)
{
    FILEBIG_def* big = gFileDevice.bigfilelist;
    FILEOPERATION_def* fop = reserveop();

    fop->op.sep.type = FOPTYPE_addbig;
    fop->userdata = userdata;
    fop->priority = priority;
    for (; big != 0; big = big->next) {
        if (func_0025BF10(name, big->handle->name, 0x40) == 0) {
            fop->handle = big->handle;
            iFILESYS_ExecCommand(fop);
            return reinterpret_cast<int>(fop); // the original returns the pointer here, not the operation's handle
        }
    }
    big = static_cast<FILEBIG_def*>(REAL__MEM_alloc(name, sizeof(FILEBIG_def), flags));
    big->fop = fop;
    big->header = REAL__MEM_alloc("bigfile buf", 0x800, mb_default);
    int open = openfile(name, 1, priority, big);
    setcallback(open, bigopencallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);
#ifdef SKIP_ASM
// 93.8%: checked against the assembly; the same logic. Registers and instruction order differ
// Queues the removal of an added big file and the close of its own file. Fails with error 1 while one of its
// members is open.
extern "C" int FILESYS_delbig(int handle, int priority, void* userdata)
{
    FILEBIG_def* big = gFileDevice.bigfilelist;
    FILEBIG_def* prev = 0;
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_delbig;
    fop->priority = priority;
    fop->userdata = userdata;
    if (file->bigoffset != 0) {
        fop->error = 1;
    }
    for (int i = 0; i < gFileDevice.maxopen; i++) {
        HANDLE_def* open = &gFileDevice.handlelist[i];
        if (open != 0 && open->bigoffset != 0 && open->info.pBig->handle == file) {
            fop->status = -2;
            fop->error = 1;
            break;
        }
    }
    for (; big != 0; big = big->next) {
        if (big->handle == file) {
            break;
        }
        prev = big;
    }
    if (big == 0) {
        fop->error = 1; // the original then unlinks and frees anyway
    }
    if (prev != 0) {
        prev->next = big->next;
    } else {
        gFileDevice.bigfilelist = gFileDevice.bigfilelist->next;
    }
    REAL__MEM_free(big->header);
    REAL__MEM_free(big);
    int close = closefile(handle, priority, fop);
    setcallback(close, bigclosecallback);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setminpriority);
#ifdef SKIP_ASM
extern "C" void FILESYS_setminpriority(int priority)
{
    gFileDevice.minpriority = priority;
    iFILESYS_ExecCommand(0);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setcurrentpath);
#ifdef SKIP_ASM
// Sets the current directory. A leading disc or host prefix also selects that device, and nothing changes when
// that device can't be used. A '/' is added at the end when there is none.
void FILESYS_setcurrentpath(const char* path)
{
    if (func_0025BF10(path, kDiscPrefix, 3) == 0) {
        if ((availablefilesystems & 3) == 2) {
            return;
        }
        currentfilesystem = 1;
        path += 3;
    } else if (func_0025BF10(path, REAL_filedevice, 6) == 0) {
        if (!(availablefilesystems & 2)) {
            return;
        }
        currentfilesystem = 2;
        path += 6;
    }
    libc__strcpy_newlib_(currentdirectory, path);
    unsigned char* current = reinterpret_cast<unsigned char*>(currentdirectory);
    if (current[0x3F] == 0) {
        int end = libc__strlen__FPCc(currentdirectory);
        if (end > 0 && current[end - 1] != '/') {
            libc__strcat(currentdirectory, "/");
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_getcurrentpath);
#ifdef SKIP_ASM
extern "C" void FILESYS_getcurrentpath(char* dest)
{
    func_0025C0C8(dest, currentdirectory, 0x40);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);
#ifdef SKIP_ASM
// 99.5%: checked against the assembly; the same logic. Registers and instruction order differ
// Queues command (if not null) by priority, then, unless an operation is running or the system is paused (waitlevel),
// starts the first queued operation whose priority is within minpriority. Opens and existence checks look the file
// up on the device and in the added big files as FILESYS_bypassqueuefileinfo does; reads and writes go to the
// device (a read of a big file's member reads the big file at its offset). Operations that finish here report
// through iFILESYS_CommandCompleteCallback.
void iFILESYS_ExecCommand(FILEOPERATION_def* command)
{
    FILEOPERATION_def* prev;
    takeThreadLock(gFileDevice.mutex);
    if (command != 0) {
        prev = 0;
        for (command->next = gFileDevice.opqhead; command->next != 0 && command->priority >= command->next->priority;
             command->next = prev->next) {
            prev = command->next;
        }
        if (prev != 0) {
            prev->next = command;
        } else {
            gFileDevice.opqhead = command;
        }
        gFileDevice.numopsqueued++;
    }
    if (gFileDevice.exec != 0 || gFileDevice.waitlevel != 0) {
        releaseThreadLock(gFileDevice.mutex);
        return;
    }
    command = gFileDevice.opqhead;
    if (command != 0 && command->priority <= gFileDevice.minpriority) {
        gFileDevice.opqhead = command->next;
        gFileDevice.numopsqueued--;
    } else {
        command = 0;
    }
    gFileDevice.exec = command;
    releaseThreadLock(gFileDevice.mutex);
    if (command == 0) {
        return;
    }
    if (command->cancelled) {
        iFILESYS_CommandCompleteCallback(0);
        return;
    }
    switch (command->op.sep.type) {
    case FOPTYPE_open:
    case FOPTYPE_exist: {
        char bigName[0x40];
        char memberName[0x40];
        int offset;
        int size;
        int found;
        int type;
        FILEBIG_def* big;
        memberName[0] = 0;
        if (func_0025B910(command->handle->name, '|') != 0) {
            if (static_cast<unsigned char>(command->handle->name[0]) == '|') {
                type = 2;
            } else {
                int length = func_0025B910(command->handle->name, '|') - command->handle->name;
                type = 4;
                bigName[0] = 0;
                func_0025C0C8(bigName, command->handle->name, length);
                bigName[length] = 0;
            }
            libc__strcpy_newlib_(memberName, func_0025B910(command->handle->name, '|') + 1);
        } else {
            type = 1;
            if (command->value & 1) {
                type |= 2;
                libc__strcpy_newlib_(memberName, command->handle->name);
            }
        }
        found = 0;
        if (type & 1) {
            if (FILEDEV_open(command->handle->name, command->value, &command->handle->info.fh) != 0) {
                found = 1;
                if (static_cast<int>(command->op.sep.type) == FOPTYPE_exist) {
                    FILEDEV_close(command->handle->info.fh);
                } else {
                    command->handle->length = FILEDEV_getsize(command->handle->info.fh);
                }
            }
        }
        if (!found && (type & 6)) {
            big = gFileDevice.bigfilelist;
            while (big != 0 && !found) {
                if ((type & 4) && libc__strcmp(big->handle->name, bigName) != 0) {
                    big = big->next;
                    continue;
                }
                if (BIG_locateentryz(big->header, memberName, 0, &offset, &size) != 0) {
                    found = 1;
                    command->handle->info.pBig = big;
                    command->handle->length = size;
                    command->handle->bigoffset = offset;
                }
                big = big->next;
            }
        }
        if (static_cast<int>(command->op.sep.type) == FOPTYPE_exist) {
            freehandle(command->handle);
            command->value = found;
        }
        iFILESYS_CommandCompleteCallback(found);
        break;
    }
    case FOPTYPE_close:
        command->error = 0;
        if (command->handle != 0) {
            if (command->handle->bigoffset == 0) {
                command->error = FILEDEV_close(command->handle->info.fh);
            }
            freehandle(command->handle);
            command->handle = 0;
        }
        iFILESYS_CommandCompleteCallback(command->error == 0);
        break;
    case FOPTYPE_read:
        if (command->amount > 0) {
            if (command->handle->bigoffset != 0) {
                FILEDEV_readreq(command->handle->info.pBig->handle->info.fh, command->data,
                              command->handle->bigoffset + command->value, command->amount);
            } else {
                FILEDEV_readreq(command->handle->info.fh, command->data, command->value, command->amount);
            }
        } else {
            iFILESYS_CommandCompleteCallback(1);
        }
        break;
    case FOPTYPE_write:
        FILEDEV_write(command->handle->info.fh, command->data, command->value, command->amount);
        break;
    case FOPTYPE_size:
        command->value = command->handle->length;
        iFILESYS_CommandCompleteCallback(1);
        break;
    case FOPTYPE_null:
    case FOPTYPE_addbig:
    case FOPTYPE_delbig:
        iFILESYS_CommandCompleteCallback(command->error == 0);
        break;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", reserveop);
#ifdef SKIP_ASM
// 90.2%: checked against the assembly; the same logic. Registers and instruction order differ
// Reserves a free operation slot and gives it a new count. Hangs when there is none.
extern "C" FILEOPERATION_def* reserveop(void)
{
    int i;

    takeThreadLock(gFileDevice.mutex);
    for (i = 0; i < gFileDevice.maxfileops; i++) {
        if (gFileDevice.oplist[i].op.sep.type == FOPTYPE_unused) {
            gFileDevice.oplist[i].op.sep.type = FOPTYPE_used;
            gFileDevice.oplist[i].op.sep.index = i;
            gFileDevice.oplist[i].op.sep.count = opcount++;
            if (opcount > 0xFFFFF) {
                opcount = 0;
            }
            break;
        }
    }
    releaseThreadLock(gFileDevice.mutex);
    if (i == gFileDevice.maxfileops) {
        for (;;) {
        }
    }
    return &gFileDevice.oplist[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYSI_freeop);
#ifdef SKIP_ASM
extern "C" void FILESYSI_freeop(FILEOPERATION_def* op)
{
    takeThreadLock(gFileDevice.mutex);
    MEM_fill(op, 0, sizeof(FILEOPERATION_def));
    releaseThreadLock(gFileDevice.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYSI_freehandle);
#ifdef SKIP_ASM
extern "C" void FILESYSI_freehandle(HANDLE_def* handle)
{
    takeThreadLock(gFileDevice.mutex);
    MEM_fill(handle, 0, sizeof(HANDLE_def));
    releaseThreadLock(gFileDevice.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);
#ifdef SKIP_ASM
extern "C" int FILESYS_init(int handles, int names, int ops)
{
    if (gFileDevice.maxfileops == 0) {
        void* buffer = REAL__MEM_alloc("File Sys", FILESYS_overhead(handles, names, ops), 0x10);
        return FILESYS_initadr(handles, names, ops, buffer);
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);
#ifdef SKIP_ASM
// 92.6%: checked against the assembly; the same logic. Registers and instruction order differ
extern "C" int FILESYS_initadr(int handles, int names, int ops, void* buffer)
{
    int maxopen = handles != 0 ? handles : 8;
    int maxnames = names != 0 ? names : 1000;
    int maxops = ops != 0 ? ops : 0x20;

    if (gFileDevice.maxfileops == 0) {
        gFileDevice.maxfileops = maxops;
        gFileDevice.minpriority = 0xFF;
        gFileDevice.maxopen = maxopen;
        gFileDevice.mutex = createThreadLock();
        gFileDevice.oplist = static_cast<FILEOPERATION_def*>(buffer);
        MEM_fill(gFileDevice.oplist, 0, FILESYS_overhead(maxopen, maxnames, maxops));
        gFileDevice.handlelist = reinterpret_cast<HANDLE_def*>(&gFileDevice.oplist[gFileDevice.maxfileops]);
        int disc = 0;
        if (gNoDiscFileSystem == 0) {
            int files = reinterpret_cast<int>(&gFileDevice.handlelist[gFileDevice.maxopen]);
            disc = initDiscFileSystem__FiiP9tDiscFilePFi_v(gFileDevice.maxopen, maxnames,
                                                      reinterpret_cast<void*>((files + 0x3F) & -0x40),
                                                      iFILESYS_CommandCompleteCallback);
        }
        FILEDEV_init(maxopen, disc);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_overhead);
#ifdef SKIP_ASM
// 54.9%: checked against the assembly; the same logic. The defaults are chosen in another order
// The bytes the file system needs for its tables.
extern "C" int FILESYS_overhead(int handles, int names, int ops)
{
    if (names == 0) {
        names = 1000;
    }
    if (handles == 0) {
        handles = 8;
    }
    if (ops == 0) {
        ops = 0x20;
    }
    return ops * static_cast<int>(sizeof(FILEOPERATION_def)) + 0x40 +
           (handles + names) * static_cast<int>(sizeof(HANDLE_def));
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);
#ifdef SKIP_ASM
extern "C" int FILESYS_opstatus(int op)
{
    OP_def* id = (OP_def*)&op;
    if (id->sep.count != gFileDevice.oplist[id->sep.index].op.sep.count) {
        return -3;
    }
    return gFileDevice.oplist[id->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_operror);
#ifdef SKIP_ASM
extern "C" int FILESYS_operror(int op)
{
    return gFileDevice.oplist[((OP_def*)&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opuserdata);
#ifdef SKIP_ASM
extern "C" void* FILESYS_opuserdata(int op)
{
    return gFileDevice.oplist[((OP_def*)&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);
#ifdef SKIP_ASM
// Sets the function called when an operation finishes; calls it at once if the operation has already finished.
void FILESYS_callbackop(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[((OP_def*)&op)->sep.index];
    fop->callback = callback;
    if (fop->status != 0) {
        callback(op, fop->status, fop->userdata);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_cancelop);
#ifdef SKIP_ASM
// Marks a live operation cancelled (closes and big-file removals can't be cancelled).
void FILESYS_cancelop(int op)
{
    if (OPVALID(op)) {
        switch (((OP_def*)&op)->sep.type) {
        case FOPTYPE_close:
        case FOPTYPE_delbig:
            break;
        default:
            gFileDevice.oplist[((OP_def*)&op)->sep.index].cancelled = 1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_waitop);
#ifdef SKIP_ASM
// Waits for an operation to finish, running the synchronous tasks meanwhile.
// Returns its status, or -3 if op is not (or stops being) a live operation.
int FILESYS_waitop(int op)
{
    FILEOPERATION_def* fop = &gFileDevice.oplist[((OP_def*)&op)->sep.index];
    if (!OPVALID(op)) {
        return -3;
    }
    if (fop->status == 0) {
        do {
            SYNCTASK_run(0);
            if (!OPVALID(op)) {
                return -3;
            }
        } while (fop->status == 0);
    }
    return fop->status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_completeop);
#ifdef SKIP_ASM
extern "C" int FILESYS_completeop(int op)
{
    return finishop(op);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_exists);
#ifdef SKIP_ASM
// Queues a check that name exists.
int FILESYS_exists(const char* name, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_exist;
    fop->userdata = userdata;
    fop->value = 1;
    fop->priority = priority;
    fop->handle = reservehandle();
    if (fop->handle == 0) {
        fop->error = 2;
        iFILE_perror(fop);
    }
    func_0025C0C8(fop->handle->name, name, 0x40);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_open);
#ifdef SKIP_ASM
extern "C" int FILESYS_open(const char* name, int mode, int priority, void* userdata)
{
    return openfile(name, mode, priority, userdata);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);
#ifdef SKIP_ASM
// Queues a close. Closing an added big file's own handle fails with error 3 (FILESYS_delbig closes it).
int FILESYS_close(int handle, int priority, void* userdata)
{
    return closefile(handle, priority, userdata);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);
#ifdef SKIP_ASM
extern "C" int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    fop->op.sep.type = FOPTYPE_read;
    fop->userdata = userdata;
    fop->priority = priority;
    if (handle == 0) {
        fop->error = 6;
        iFILE_perror(fop);
    }
    fop->handle = (HANDLE_def*)handle;
    if (fop->handle->length < offset + size) {
        size = fop->handle->length - offset;
    }
    fop->amount = size;
    fop->data = data;
    fop->value = offset;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);
#ifdef SKIP_ASM
extern "C" int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_write;
    fop->userdata = userdata;
    if (file == 0) {
        fop->error = 6;
        iFILE_perror(fop);
    }
    fop->handle = file;
    fop->priority = priority;
    fop->amount = size;
    fop->value = offset;
    fop->data = data;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_size);
#ifdef SKIP_ASM
extern "C" int FILESYS_size(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_size;
    fop->userdata = userdata;
    fop->priority = priority;
    if (file == 0) {
        fop->error = 6;
        iFILE_perror(fop);
    }
    fop->handle = file;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_null);
#ifdef SKIP_ASM
extern "C" int FILESYS_null(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();

    fop->op.sep.type = FOPTYPE_null;
    fop->userdata = userdata;
    fop->priority = priority;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);
#ifdef SKIP_ASM
// Runs atom(priority, data) with only operations of that priority allowed to start.
extern "C" int FILESYS_atomic(int (*atom)(int priority, void* data), int unused, int priority, void* data)
{
    int old = gFileDevice.minpriority;

    gFileDevice.minpriority = priority;
    int result = atom(priority, data);
    gFileDevice.minpriority = old;
    iFILESYS_ExecCommand(0);
    return result;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);
#ifdef SKIP_ASM
// 89.8%: checked against the assembly; the same logic. Registers and instruction order differ
// Finishes the running operation: sets its status (1, -2 on failure, -1 if cancelled), calls its callback and,
// when no completion is still being handled, starts the next operation.
void iFILESYS_CommandCompleteCallback(int success)
{
    FILEOPERATION_def* fop;

    gFileDevice.waitlevel++;
    fop = const_cast<FILEOPERATION_def*>(gFileDevice.exec);
    if (fop != 0) {
        if (fop->cancelled) {
            fop->status = -1;
        } else {
            fop->status = success ? 1 : -2;
        }
        gFileDevice.exec = 0;
        if (fop->callback != 0) {
            fop->callback(fop->op.id, fop->status, fop->userdata);
        }
        gFileDevice.waitlevel--;
        if (gFileDevice.waitlevel == 0) {
            iFILESYS_ExecCommand(0);
        }
    }
}
#endif


INCLUDE_ASM("realcore/file/ps2/filesys", iFILE_perror);
#ifdef SKIP_ASM
extern "C" void iFILE_perror(FILEOPERATION_def* fop)
{
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", reservehandle);
#ifdef SKIP_ASM
// Reserves a free file handle. Hangs when there is none.
extern "C" HANDLE_def* reservehandle(void)
{
    int i;

    takeThreadLock(gFileDevice.mutex);
    for (i = 0; i < gFileDevice.maxopen; i++) {
        if (gFileDevice.handlelist[i].info.fh == 0) {
            gFileDevice.handlelist[i].info.fh = 1;
            break;
        }
    }
    releaseThreadLock(gFileDevice.mutex);
    if (i == gFileDevice.maxopen) {
        for (;;) {
        }
    }
    return &gFileDevice.handlelist[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", bigclosecallback);
#ifdef SKIP_ASM
// The big file's own file has been closed: finishes the delbig operation.
extern "C" void bigclosecallback(int op, int result, void* userdata)
{
    finishop(op);
    iFILESYS_ExecCommand(static_cast<FILEOPERATION_def*>(userdata));
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int hostreadfd = -1;

int opcount = 0;

int currentfilesystem = 0;

int availablefilesystems = 0;

char currentdirectory[64] = { 0 };

FILE_FILEDEVICE gFileDevice = { 0 };
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gHostReadPos = 0;
const char* kDiscPrefix = "cd:";
const char* REAL_filedevice = "host0:";
int gNoDiscFileSystem = 1;
#endif
