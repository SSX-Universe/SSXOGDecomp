#include "common.h"

#include "filesys_state.h"

#ifdef SKIP_ASM
#include "cdvd_internal.h"
#include "filesys_internal.h"
#include "realthread.h"
#include "string.h"

extern "C" {
int func_0025BCF8__FPCc(const char* text); // strlen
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
extern volatile FILEDEV_READREQ D_002D0400;
extern int D_002C59CC; // the host file last read
extern int D_002C59D0; // and where its read position is
extern int D_002C5A50; // nonzero: no disc file system

extern "C" {
int func_00267C80(int fd, int offset, int whence);      // sceLseek
int func_00267DF0(int fd, void* data, int size);        // sceRead
int func_0025BF10(const char* a, const char* b, int n); // strncmp
char* func_0025C0C8(char* dest, const char* src, int n); // strncpy
void MEM_fill(void* dest, unsigned int value, int size);
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);
int func_0023B460(void* block); // an allocated block's size
int func_0023EE10(void);
int func_0018B8A8__FiiP9tDiscFilePFi_v(int maxopen, int names, void* files, void (*callback)(int));
int func_00238DB8(int handles, int names, int ops);
int FILESYS_initadr(int handles, int names, int ops, void* buffer);
}

// A finished operation's value: what FILESYS_completeop returns. It frees the operation (and the handle of an open
// or addbig that failed). Retail inlines it into every completion.
inline int finishop(int op)
{
    FILEOPERATION_def* fop = &D_002A3358.oplist[((OP_def*)&op)->sep.index];
    int result = 0;

    if (fop->status != 0) {
        if (fop->status > 0) {
            if (fop->status == 1) {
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
                case FOPTYPE_read:
                case FOPTYPE_write:
                    result = fop->amount;
                    break;
                case FOPTYPE_size:
                case FOPTYPE_exist:
                    result = fop->value;
                    break;
                }
            }
        } else if (fop->status >= -2) {
            if (fop->op.sep.type == FOPTYPE_open || fop->op.sep.type == FOPTYPE_addbig) {
                func_00238BC8(fop->handle);
            }
        }
    }
    func_00238B78(fop);
    return result;
}

// FILESYS_callbackop, inlined.
inline void setcallback(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &D_002A3358.oplist[((OP_def*)&op)->sep.index];

    fop->callback = callback;
    if (fop->status != 0) {
        callback(op, fop->status, fop->userdata);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_00237A40);
#ifdef SKIP_ASM
// The synchronous task: does the host read FILEDEV_readreq queued.
extern "C" int func_00237A40(void)
{
    if (D_002D0400.pending != 0) {
        if (D_002C59CC != D_002D0400.fd || D_002C59D0 != D_002D0400.offset) {
            func_00267C80(D_002D0400.fd, D_002D0400.offset, 0);
        }
        int ok = func_00267DF0(D_002D0400.fd, D_002D0400.data, D_002D0400.size) == D_002D0400.size;
        D_002C59CC = D_002D0400.fd;
        D_002C59D0 = D_002D0400.offset + D_002D0400.size;
        D_002D0400.pending = 0;
        iFILESYS_CommandCompleteCallback(ok);
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_priorityop);
#ifdef SKIP_ASM
// 86.5%: the offsets still differ (scripts/behaviour_diff.py)
// Changes a queued operation's priority and moves it to its new place in the queue.
extern "C" void FILESYS_priorityop(int op, int priority)
{
    FILEOPERATION_def* fop = &D_002A3358.oplist[((OP_def*)&op)->sep.index];

    if (!OPVALID(op)) {
        return;
    }
    func_0023EE58(D_002A3358.mutex);
    int old = fop->priority;
    fop->priority = priority;
    if (D_002A3358.numopsqueued > 1 && fop != D_002A3358.exec && fop->status == 0 && old != priority) {
        FILEOPERATION_def* prev = D_002A3358.opqhead;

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
            D_002A3358.opqhead = fop->next;
        }
        prev = 0;
        for (fop->next = D_002A3358.opqhead; fop->next != 0 && fop->priority >= fop->next->priority;
             fop->next = prev->next) {
            prev = fop->next;
        }
        if (prev != 0) {
            prev->next = fop;
        } else {
            D_002A3358.opqhead = fop;
        }
    }
    func_0023EA60(D_002A3358.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_00237C50);
#ifdef SKIP_ASM
// 80.4%: the constants and offsets still differ (scripts/behaviour_diff.py)
// The added big file's header has been read: reads the rest of a header larger than the block, else links the big
// file in and finishes the addbig operation.
extern "C" void func_00237C50(int op, int result, void* userdata)
{
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    FILEOPERATION_def* fop = &D_002A3358.oplist[((OP_def*)&op)->sep.index];
    int priority = fop->priority;

    big->handle = fop->handle;
    big->fop->handle = fop->handle;
    finishop(op);
    if (!BIG_typeofheader(big->header)) {
        REAL__MEM_free(big->header);
    }
    int size = BIG_sizeofheader(big->header);
    if (func_0023B460(big->header) < size) {
        REAL__MEM_free(big->header);
        void* header = REAL__MEM_alloc("bigfile buf", size, D_002C5AC0);
        HANDLE_def* handle = big->handle;
        big->header = header;
        FILEOPERATION_def* read = func_00238A38();
        read->op.sep.type = FOPTYPE_read;
        read->userdata = big;
        read->priority = priority;
        if (handle == 0) {
            read->error = 6;
            func_002396C8(read);
        }
        int length = handle->length;
        read->data = header;
        read->handle = handle;
        read->value = 0;
        read->amount = length < size ? length : size;
        iFILESYS_ExecCommand(read);
        setcallback(read->op.id, func_00237C50);
    } else {
        big->next = D_002A3358.bigfilelist;
        D_002A3358.bigfilelist = big;
        iFILESYS_ExecCommand(big->fop);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_00237EB8);
#ifdef SKIP_ASM
// 75.5%: the constants and offsets still differ (scripts/behaviour_diff.py)
// The big file of an addbig has been opened: reads its header.
extern "C" void func_00237EB8(int op, int result, void* userdata)
{
    FILEBIG_def* big = static_cast<FILEBIG_def*>(userdata);
    FILEOPERATION_def* fop = &D_002A3358.oplist[((OP_def*)&op)->sep.index];
    int priority = fop->priority;
    HANDLE_def* handle = reinterpret_cast<HANDLE_def*>(finishop(op));

    if (result != 1) {
        big->fop->error = 4;
        iFILESYS_ExecCommand(big->fop);
        return;
    }
    void* header = big->header;
    FILEOPERATION_def* read = func_00238A38();
    read->op.sep.type = FOPTYPE_read;
    read->userdata = big;
    read->priority = priority;
    if (handle == 0) {
        read->error = 6;
        func_002396C8(read);
    }
    int length = handle->length;
    read->data = header;
    read->handle = handle;
    read->value = 0;
    read->amount = length > 0x7FF ? 0x800 : length;
    iFILESYS_ExecCommand(read);
    setcallback(read->op.id, func_00237C50);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_addbig);
#ifdef SKIP_ASM
// 96.7%: same calls, offsets and constants; registers, instruction order or layout differ
// Queues the addition of a big file: opens it and reads its header. One already added just finishes.
extern "C" int FILESYS_addbig(const char* name, int flags, int priority, void* userdata)
{
    FILEBIG_def* big = D_002A3358.bigfilelist;
    FILEOPERATION_def* fop = func_00238A38();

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
    big->header = REAL__MEM_alloc("bigfile buf", 0x800, D_002C5AC0);
    FILEOPERATION_def* open = func_00238A38();
    open->op.sep.type = FOPTYPE_open;
    open->userdata = big;
    open->value = 1;
    open->priority = priority;
    open->handle = func_002396D0();
    if (open->handle == 0) {
        open->error = 2;
        func_002396C8(open);
    }
    func_0025C0C8(open->handle->name, name, 0x40);
    iFILESYS_ExecCommand(open);
    setcallback(open->op.id, func_00237EB8);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_delbig);
#ifdef SKIP_ASM
// 91.1%: the constants and offsets still differ (scripts/behaviour_diff.py)
// Queues the removal of an added big file and the close of its own file. Fails with error 1 while one of its
// members is open.
extern "C" int FILESYS_delbig(int handle, int priority, void* userdata)
{
    FILEBIG_def* big = D_002A3358.bigfilelist;
    FILEBIG_def* prev = 0;
    FILEOPERATION_def* fop = func_00238A38();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_delbig;
    fop->priority = priority;
    fop->userdata = userdata;
    if (file->bigoffset != 0) {
        fop->error = 1;
    }
    for (int i = 0; i < D_002A3358.maxopen; i++) {
        HANDLE_def* open = &D_002A3358.handlelist[i];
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
        D_002A3358.bigfilelist = D_002A3358.bigfilelist->next;
    }
    REAL__MEM_free(big->header);
    REAL__MEM_free(big);
    FILEOPERATION_def* close = func_00238A38();
    close->op.sep.type = FOPTYPE_close;
    close->priority = priority;
    close->userdata = fop;
    close->handle = file;
    for (FILEBIG_def* other = D_002A3358.bigfilelist; other != 0; other = other->next) {
        if (other->handle == file) {
            close->error = 3;
            func_002396C8(close);
            break;
        }
    }
    iFILESYS_ExecCommand(close);
    setcallback(close->op.id, func_002397B8);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setminpriority);
#ifdef SKIP_ASM
extern "C" void FILESYS_setminpriority(int priority)
{
    D_002A3358.minpriority = priority;
    iFILESYS_ExecCommand(0);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setcurrentpath);
#ifdef SKIP_ASM
// 75.2%: the calls and constants and offsets still differ (scripts/behaviour_diff.py)
// Sets the current directory. A leading disc or host prefix also selects that device, and nothing changes when
// that device can't be used. A '/' is added at the end when there is none.
void FILESYS_setcurrentpath(const char* path)
{
    int length = func_0025BCF8__FPCc(D_002C59C8);

    if (func_0025BF10(path, D_002C59BC, 3) == 0) {
        if ((D_002C5A58 & 3) == 2) {
            return;
        }
        D_002C5A54 = 1;
        path += 3;
    } else if (func_0025BF10(path, D_002C59C8, length) == 0) {
        if (!(D_002C5A58 & 2)) {
            return;
        }
        D_002C5A54 = 2;
        path += length;
    }
    libc__strcpy_newlib_(D_002A3388, path);
    if (D_002A3388[0x3F] == 0) {
        int end = func_0025BCF8__FPCc(D_002A3388);
        if (end > 0 && D_002A3388[end - 1] != '/') {
            libc__strcat(D_002A3388, "/");
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_getcurrentpath);
#ifdef SKIP_ASM
extern "C" void FILESYS_getcurrentpath(char* dest)
{
    func_0025C0C8(dest, D_002A3388, 0x40);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);
#ifdef SKIP_ASM
// 99.3%: the constants and offsets still differ (scripts/behaviour_diff.py)
// Queues command (if not null) by priority, then, unless an operation is running or the system is paused (waitlevel),
// starts the first queued operation whose priority is within minpriority. Opens and existence checks look the file
// up on the device and in the added big files as FILESYS_bypassqueuefileinfo does; reads and writes go to the
// device (a read of a big file's member reads the big file at its offset). Operations that finish here report
// through iFILESYS_CommandCompleteCallback.
void iFILESYS_ExecCommand(FILEOPERATION_def* command)
{
    FILEOPERATION_def* prev;
    func_0023EE58(D_002A3358.mutex);
    if (command != 0) {
        prev = 0;
        for (command->next = D_002A3358.opqhead; command->next != 0 && command->priority >= command->next->priority;
             command->next = prev->next) {
            prev = command->next;
        }
        if (prev != 0) {
            prev->next = command;
        } else {
            D_002A3358.opqhead = command;
        }
        D_002A3358.numopsqueued++;
    }
    if (D_002A3358.exec != 0 || D_002A3358.waitlevel != 0) {
        func_0023EA60(D_002A3358.mutex);
        return;
    }
    command = D_002A3358.opqhead;
    if (command != 0 && command->priority <= D_002A3358.minpriority) {
        D_002A3358.opqhead = command->next;
        D_002A3358.numopsqueued--;
    } else {
        command = 0;
    }
    D_002A3358.exec = command;
    func_0023EA60(D_002A3358.mutex);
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
        char bigName[0x100];
        char memberName[0x100];
        int offset;
        int size;
        int found;
        int type;
        FILEBIG_def* big;
        memberName[0] = 0;
        if (func_0025B910(command->handle->name, '|') != 0) {
            if (command->handle->name[0] == '|') {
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
            big = D_002A3358.bigfilelist;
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

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238A38);
#ifdef SKIP_ASM
// 81.3%: the constants and offsets still differ (scripts/behaviour_diff.py)
// Reserves a free operation slot and gives it a new count. Hangs when there is none.
extern "C" FILEOPERATION_def* func_00238A38(void)
{
    int i;

    func_0023EE58(D_002A3358.mutex);
    for (i = 0; i < D_002A3358.maxfileops; i++) {
        FILEOPERATION_def* fop = &D_002A3358.oplist[i];
        if (fop->op.sep.type == FOPTYPE_unused) {
            fop->op.sep.type = FOPTYPE_used;
            fop->op.sep.index = i;
            fop->op.sep.count = D_002C59FC++;
            if (D_002C59FC > 0xFFFFF) {
                D_002C59FC = 0;
            }
            break;
        }
    }
    func_0023EA60(D_002A3358.mutex);
    if (i == D_002A3358.maxfileops) {
        for (;;) {
        }
    }
    return &D_002A3358.oplist[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238B78);
#ifdef SKIP_ASM
extern "C" void func_00238B78(FILEOPERATION_def* op)
{
    func_0023EE58(D_002A3358.mutex);
    MEM_fill(op, 0, sizeof(FILEOPERATION_def));
    func_0023EA60(D_002A3358.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238BC8);
#ifdef SKIP_ASM
extern "C" void func_00238BC8(HANDLE_def* handle)
{
    func_0023EE58(D_002A3358.mutex);
    MEM_fill(handle, 0, sizeof(HANDLE_def));
    func_0023EA60(D_002A3358.mutex);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_init);
#ifdef SKIP_ASM
// 15.7%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int FILESYS_init(int handles, int names, int ops)
{
    if (D_002A3358.maxfileops != 0) {
        return 0;
    }
    void* buffer = REAL__MEM_alloc("File Sys", func_00238DB8(handles, names, ops), 0x10);
    return FILESYS_initadr(handles, names, ops, buffer);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_initadr);
#ifdef SKIP_ASM
// 17.7%: the constants still differ (scripts/behaviour_diff.py)
extern "C" int FILESYS_initadr(int handles, int names, int ops, void* buffer)
{
    int maxopen = handles != 0 ? handles : 8;
    int maxnames = names != 0 ? names : 1000;
    int maxops = ops != 0 ? ops : 0x20;

    if (D_002A3358.maxfileops != 0) {
        return 0;
    }
    D_002A3358.maxfileops = maxops;
    D_002A3358.minpriority = 0xFF;
    D_002A3358.maxopen = maxopen;
    D_002A3358.mutex = func_0023EE10();
    D_002A3358.oplist = static_cast<FILEOPERATION_def*>(buffer);
    MEM_fill(D_002A3358.oplist, 0, func_00238DB8(maxopen, maxnames, maxops));
    D_002A3358.handlelist = reinterpret_cast<HANDLE_def*>(&D_002A3358.oplist[D_002A3358.maxfileops]);
    int disc = 0;
    if (D_002C5A50 == 0) {
        unsigned int files = reinterpret_cast<unsigned int>(&D_002A3358.handlelist[D_002A3358.maxopen]);
        disc = func_0018B8A8__FiiP9tDiscFilePFi_v(D_002A3358.maxopen, maxnames,
                                                  reinterpret_cast<void*>((files + 0x3F) & ~0x3F),
                                                  iFILESYS_CommandCompleteCallback);
    }
    FILEDEV_init(maxopen, disc);
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238DB8);
#ifdef SKIP_ASM
// 54.9%: same calls, offsets and constants; registers, instruction order or layout differ
// The bytes the file system needs for its tables.
extern "C" int func_00238DB8(int handles, int names, int ops)
{
    int maxnames = names != 0 ? names : 1000;
    int maxopen = handles != 0 ? handles : 8;
    int maxops = ops != 0 ? ops : 0x20;

    return maxops * sizeof(FILEOPERATION_def) + 0x40 + (maxopen + maxnames) * sizeof(HANDLE_def);
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);
#ifdef SKIP_ASM
extern "C" int FILESYS_opstatus(int op)
{
    OP_def* id = (OP_def*)&op;
    if (id->sep.count != D_002A3358.oplist[id->sep.index].op.sep.count) {
        return -3;
    }
    return D_002A3358.oplist[id->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_operror);
#ifdef SKIP_ASM
extern "C" int FILESYS_operror(int op)
{
    return D_002A3358.oplist[((OP_def*)&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opuserdata);
#ifdef SKIP_ASM
extern "C" void* FILESYS_opuserdata(int op)
{
    return D_002A3358.oplist[((OP_def*)&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);
#ifdef SKIP_ASM
// Sets the function called when an operation finishes; calls it at once if the operation has already finished.
void FILESYS_callbackop(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &D_002A3358.oplist[((OP_def*)&op)->sep.index];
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
            D_002A3358.oplist[((OP_def*)&op)->sep.index].cancelled = 1;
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
    FILEOPERATION_def* fop = &D_002A3358.oplist[((OP_def*)&op)->sep.index];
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
// 3.1%: the constants and offsets still differ (scripts/behaviour_diff.py)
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
    FILEOPERATION_def* fop = func_00238A38();

    fop->op.sep.type = FOPTYPE_open;
    fop->userdata = userdata;
    fop->value = mode;
    fop->priority = priority;
    fop->handle = func_002396D0();
    if (fop->handle == 0) {
        fop->error = 2;
        func_002396C8(fop);
    }
    func_0025C0C8(fop->handle->name, name, 0x40);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);
#ifdef SKIP_ASM
// Queues a close. Closing an added big file's own handle fails with error 3 (FILESYS_delbig closes it).
int FILESYS_close(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    FILEBIG_def* big = D_002A3358.bigfilelist;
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
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_read);
#ifdef SKIP_ASM
// 88.8%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = func_00238A38();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_read;
    fop->userdata = userdata;
    fop->priority = priority;
    if (file == 0) {
        fop->error = 6;
        func_002396C8(fop);
    }
    int length = file->length;
    fop->data = data;
    fop->value = offset;
    fop->handle = file;
    fop->amount = length < offset + size ? length - offset : size;
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_write);
#ifdef SKIP_ASM
extern "C" int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata)
{
    FILEOPERATION_def* fop = func_00238A38();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_write;
    fop->userdata = userdata;
    if (file == 0) {
        fop->error = 6;
        func_002396C8(fop);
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
    FILEOPERATION_def* fop = func_00238A38();
    HANDLE_def* file = reinterpret_cast<HANDLE_def*>(handle);

    fop->op.sep.type = FOPTYPE_size;
    fop->userdata = userdata;
    fop->priority = priority;
    if (file == 0) {
        fop->error = 6;
        func_002396C8(fop);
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
    FILEOPERATION_def* fop = func_00238A38();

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
    int old = D_002A3358.minpriority;

    D_002A3358.minpriority = priority;
    int result = atom(priority, data);
    D_002A3358.minpriority = old;
    iFILESYS_ExecCommand(0);
    return result;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);
#ifdef SKIP_ASM
// 89.8%: same calls, offsets and constants; registers, instruction order or layout differ
// Finishes the running operation: sets its status (1, -2 on failure, -1 if cancelled), calls its callback and,
// when no completion is still being handled, starts the next operation.
void iFILESYS_CommandCompleteCallback(int success)
{
    FILEOPERATION_def* fop;

    D_002A3358.waitlevel++;
    fop = const_cast<FILEOPERATION_def*>(D_002A3358.exec);
    if (fop != 0) {
        if (fop->cancelled) {
            fop->status = -1;
        } else {
            fop->status = success ? 1 : -2;
        }
        D_002A3358.exec = 0;
        if (fop->callback != 0) {
            fop->callback(fop->op.id, fop->status, fop->userdata);
        }
        D_002A3358.waitlevel--;
        if (D_002A3358.waitlevel == 0) {
            iFILESYS_ExecCommand(0);
        }
    }
}
#endif


INCLUDE_ASM("realcore/file/ps2/filesys", func_002396C8);
#ifdef SKIP_ASM
extern "C" void func_002396C8(FILEOPERATION_def* fop)
{
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002396D0);
#ifdef SKIP_ASM
// Reserves a free file handle. Hangs when there is none.
extern "C" HANDLE_def* func_002396D0(void)
{
    int i;

    func_0023EE58(D_002A3358.mutex);
    for (i = 0; i < D_002A3358.maxopen; i++) {
        if (D_002A3358.handlelist[i].info.fh == 0) {
            D_002A3358.handlelist[i].info.fh = 1;
            break;
        }
    }
    func_0023EA60(D_002A3358.mutex);
    if (i == D_002A3358.maxopen) {
        for (;;) {
        }
    }
    return &D_002A3358.handlelist[i];
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002397B8);
#ifdef SKIP_ASM
// 15.1%: the constants and offsets still differ (scripts/behaviour_diff.py)
// The big file's own file has been closed: finishes the delbig operation.
extern "C" void func_002397B8(int op, int result, void* userdata)
{
    finishop(op);
    iFILESYS_ExecCommand(static_cast<FILEOPERATION_def*>(userdata));
}
#endif
