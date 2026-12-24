#include "common.h"

#include "filesys_state.h"

#ifdef SKIP_ASM
#include "cdvd_internal.h"
#include "filesys_internal.h"
#include "realthread.h"
#include "string.h"

int func_0025BCF8(const char* text);                         // strlen
int func_0025BF10(const char* a, const char* b, int length); // strncmp
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_00237A40);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00237AE8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00237C50);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00237EB8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002380D8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238298);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002384F8);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_setcurrentpath);
#ifdef SKIP_ASM
// Sets the current directory. A leading disc or host prefix also selects that device, and nothing changes when
// that device can't be used. A '/' is added at the end when there is none.
void FILESYS_setcurrentpath(const char* path)
{
    int length = func_0025BCF8(D_003BBA58);

    if (func_0025BF10(path, D_003BB94C, 3) == 0) {
        if ((D_003BBA64 & 3) == 2) {
            return;
        }
        D_003BBA60 = 1;
        path += 3;
    } else if (func_0025BF10(path, D_003BBA58, length) == 0) {
        if (!(D_003BBA64 & 2)) {
            return;
        }
        D_003BBA60 = 2;
        path += length;
    }
    libc__strcpy_newlib_(D_0034EEF8, path);
    if (D_0034EEF8[0xFF] == 0) {
        int end = func_0025BCF8(D_0034EEF8);
        if (end > 0 && D_0034EEF8[end - 1] != '/') {
            libc__strcat(D_0034EEF8, "/");
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002385D0);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_ExecCommand);
#ifdef SKIP_ASM
// Queues command (if not null) by priority, then, unless an operation is running or the system is paused (waitlevel),
// starts the first queued operation whose priority is within minpriority. Opens and existence checks look the file
// up on the device and in the added big files as FILESYS_bypassqueuefileinfo does; reads and writes go to the
// device (a read of a big file's member reads the big file at its offset). Operations that finish here report
// through iFILESYS_CommandCompleteCallback.
void iFILESYS_ExecCommand(FILEOPERATION_def* command)
{
    FILEOPERATION_def* prev;
    MUTEX_lock(&D_0034EEC0.mutex);
    if (command != 0) {
        prev = 0;
        for (command->next = D_0034EEC0.opqhead; command->next != 0 && command->priority >= command->next->priority;
             command->next = prev->next) {
            prev = command->next;
        }
        if (prev != 0) {
            prev->next = command;
        } else {
            D_0034EEC0.opqhead = command;
        }
        D_0034EEC0.numopsqueued++;
    }
    if (D_0034EEC0.exec != 0 || D_0034EEC0.waitlevel != 0) {
        MUTEX_unlock(&D_0034EEC0.mutex);
        return;
    }
    command = D_0034EEC0.opqhead;
    if (command != 0 && command->priority <= D_0034EEC0.minpriority) {
        D_0034EEC0.opqhead = command->next;
        D_0034EEC0.numopsqueued--;
    } else {
        command = 0;
    }
    D_0034EEC0.exec = command;
    MUTEX_unlock(&D_0034EEC0.mutex);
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
        if (func_002FCE78(command->handle->name, '|') != 0) {
            if (command->handle->name[0] == '|') {
                type = 2;
            } else {
                int length = func_002FCE78(command->handle->name, '|') - command->handle->name;
                type = 4;
                bigName[0] = 0;
                strncpy(bigName, command->handle->name, length);
                bigName[length] = 0;
            }
            libc__strcpy_newlib_(memberName, func_002FCE78(command->handle->name, '|') + 1);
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
            big = D_0034EEC0.bigfilelist;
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

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238B78);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238BC8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238C18);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238CA0);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00238DB8);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opstatus);
#ifdef SKIP_ASM
int FILESYS_opstatus(int op)
{
    OP_def* id = (OP_def*)&op;
    if (id->sep.count != D_0034EEC0.oplist[id->sep.index].op.sep.count) {
        return -3;
    }
    return D_0034EEC0.oplist[id->sep.index].status;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_operror);
#ifdef SKIP_ASM
int FILESYS_operror(int op)
{
    return D_0034EEC0.oplist[((OP_def*)&op)->sep.index].error;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_opuserdata);
#ifdef SKIP_ASM
void* FILESYS_opuserdata(int op)
{
    return D_0034EEC0.oplist[((OP_def*)&op)->sep.index].userdata;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_callbackop);
#ifdef SKIP_ASM
// Sets the function called when an operation finishes; calls it at once if the operation has already finished.
void FILESYS_callbackop(int op, void (*callback)(int, int, void*))
{
    FILEOPERATION_def* fop = &D_0034EEC0.oplist[((OP_def*)&op)->sep.index];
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
            D_0034EEC0.oplist[((OP_def*)&op)->sep.index].cancelled = 1;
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
    FILEOPERATION_def* fop = &D_0034EEC0.oplist[((OP_def*)&op)->sep.index];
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
    strncpy(fop->handle->name, name, 0x100);
    iFILESYS_ExecCommand(fop);
    return fop->op.id;
}
#endif

INCLUDE_ASM("realcore/file/ps2/filesys", func_002391D0);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_close);
#ifdef SKIP_ASM
// Queues a close. Closing an added big file's own handle fails with error 3 (FILESYS_delbig closes it).
int FILESYS_close(int handle, int priority, void* userdata)
{
    FILEOPERATION_def* fop = reserveop();
    FILEBIG_def* big = D_0034EEC0.bigfilelist;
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

INCLUDE_ASM("realcore/file/ps2/filesys", func_00239330);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00239408);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002394C8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_00239558);

INCLUDE_ASM("realcore/file/ps2/filesys", FILESYS_atomic);

INCLUDE_ASM("realcore/file/ps2/filesys", iFILESYS_CommandCompleteCallback);
#ifdef SKIP_ASM
// Finishes the running operation: sets its status (1, -2 on failure, -1 if cancelled), calls its callback and,
// when no completion is still being handled, starts the next operation.
void iFILESYS_CommandCompleteCallback(int success)
{
    FILEOPERATION_def* fop;

    D_0034EEC0.waitlevel++;
    fop = const_cast<FILEOPERATION_def*>(D_0034EEC0.exec);
    if (fop != 0) {
        if (fop->cancelled) {
            fop->status = -1;
        } else {
            fop->status = success ? 1 : -2;
        }
        D_0034EEC0.exec = 0;
        if (fop->callback != 0) {
            fop->callback(fop->op.id, fop->status, fop->userdata);
        }
        D_0034EEC0.waitlevel--;
        if (D_0034EEC0.waitlevel == 0) {
            iFILESYS_ExecCommand(0);
        }
    }
}
#endif


INCLUDE_ASM("realcore/file/ps2/filesys", func_002396C8);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002396D0);

INCLUDE_ASM("realcore/file/ps2/filesys", func_002397B8);
