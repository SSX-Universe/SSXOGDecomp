#include "common.h"

#ifdef SKIP_ASM
// A transfer syncblockio runs in blocks; the completion callback updates it. Size 0x24. The names are EA's
// (PSP debug info), through SSX Tricky.
struct SYNC_TRANSFER_OP {
    /* 0x00 */ volatile int priority;
    /* 0x04 */ volatile int handle;
    /* 0x08 */ volatile int offset;    // where the next block goes
    /* 0x0C */ volatile int amount;    // bytes still to move; 0 ends the transfer
    /* 0x10 */ volatile int result;    // bytes moved so far
    /* 0x14 */ volatile int requested; // the size of the block in flight
    /* 0x18 */ volatile void* buffer;
    /* 0x1C */ int (*opfunc)(int handle, int offset, void* data, int size, int priority, void* userdata);
    /* 0x20 */ int fileop; // the operation in flight, or 0
};

extern int gDefaultBlockName; // the name of MEM_allocsize's blocks
extern int D_002C5AC0; // the default memory flags

extern "C" {
int BIG_locateentryz(void* a0, void* a1, void* a2, void* a3);
unsigned int func_0023B9EC(const void* data, int bytes);
int FILESYS_open(const char* name, int mode, int priority, void* userdata);          // FILESYS_open
int FILESYS_read(int handle, int offset, void* data, int size, int priority, void* userdata); // read
int FILESYS_write(int handle, int offset, void* data, int size, int priority, void* userdata); // write
int FILESYS_size(int handle, int priority, void* userdata);                          // size
int FILESYS_addbig(const char* name, int a1, int priority, void* userdata);            // addbig
int FILESYS_delbig(int handle, int priority, void* userdata);                          // delbig
int returnZero(int a0, int a1, int a2, void* userdata);                            // always 0 here
int FILESYS_close(int handle, int priority, void* userdata);
int FILESYS_exists(const char* name, int priority, void* userdata);
int FILESYS_opstatus(int op);
int FILESYS_completeop(int op);
void FILESYS_waitop(int op);
void FILESYS_callbackop(int op, void (*callback)(int, int, void*));
void* REAL__MEM_alloc(int name, int size, int flags);
void func_00239EA0(int op, int status, void* userdata);
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", func_00239EA0);
#ifdef SKIP_ASM
// Called when one block of a synchronous transfer finishes: advances past the bytes moved and queues the next
// block of at most 0x8000 bytes, or ends the transfer (on a failure or a short block).
extern "C" void func_00239EA0(int op, int status, void* userdata)
{
    SYNC_TRANSFER_OP* io = static_cast<SYNC_TRANSFER_OP*>(userdata);
    int size = FILESYS_completeop(op);

    io->fileop = 0;
    if (status == 1) {
        io->offset += size;
        io->buffer = static_cast<volatile char*>(io->buffer) + size;
        io->result += size;
        if (size < io->requested) {
            io->amount = 0;
        } else {
            io->amount -= size;
        }
        if (io->amount <= 0) {
            return;
        }
        if (io->amount > 0x8000) {
            io->requested = 0x8000;
        } else {
            io->requested = io->amount;
        }
        io->fileop = io->opfunc(io->handle, io->offset, const_cast<void*>(io->buffer), io->requested, io->priority, io);
        if (io->fileop != 0) {
            FILESYS_callbackop(io->fileop, func_00239EA0);
            return;
        }
    }
    io->amount = 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_opensync);
#ifdef SKIP_ASM
// 99.8%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int FILESYS_opensync(const char* name, int mode, int priority, int* handle)
{
    int result = 0;
    int op = FILESYS_open(name, mode, priority, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_opstatus(op) == 1;
        *handle = FILESYS_completeop(op);
    } else {
        *handle = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_readsync);
#ifdef SKIP_ASM
// 84.3%: same calls, offsets and constants; registers, instruction order or layout differ
// Reads size bytes in blocks of at most 0x8000 and waits for the whole transfer; returns the bytes read.
extern "C" int FILESYS_readsync(int handle, int offset, void* data, int size, int priority)
{
    SYNC_TRANSFER_OP io;

    io.priority = priority;
    io.handle = handle;
    io.offset = offset;
    io.amount = size;
    io.result = 0;
    io.requested = size;
    io.buffer = data;
    io.opfunc = FILESYS_read;
    if (io.requested > 0x8000) {
        io.requested = 0x8000;
    }
    int op = io.opfunc(handle, offset, const_cast<void*>(io.buffer), io.requested, priority, &io);
    io.fileop = op;
    if (op != 0) {
        FILESYS_callbackop(op, func_00239EA0);
        while (io.amount != 0 || io.fileop != 0) {
            FILESYS_waitop(io.fileop);
        }
    }
    return io.result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_writesync);
#ifdef SKIP_ASM
// 84.3%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int FILESYS_writesync(int handle, int offset, void* data, int size, int priority)
{
    SYNC_TRANSFER_OP io;

    io.priority = priority;
    io.handle = handle;
    io.offset = offset;
    io.amount = size;
    io.result = 0;
    io.requested = size;
    io.buffer = data;
    io.opfunc = FILESYS_write;
    if (io.requested > 0x8000) {
        io.requested = 0x8000;
    }
    int op = io.opfunc(handle, offset, const_cast<void*>(io.buffer), io.requested, priority, &io);
    io.fileop = op;
    if (op != 0) {
        FILESYS_callbackop(op, func_00239EA0);
        while (io.amount != 0 || io.fileop != 0) {
            FILESYS_waitop(io.fileop);
        }
    }
    return io.result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_closesync);
#ifdef SKIP_ASM
extern "C" int FILESYS_closesync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_close(handle, priority, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_sizesync);
#ifdef SKIP_ASM
// 95.2%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int FILESYS_sizesync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_size(handle, priority, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", func_0023A230);
#ifdef SKIP_ASM
// An operation this build leaves out: returnZero always returns 0.
extern "C" int func_0023A230(int a0, int a1, int a2)
{
    int result = 0;
    int op = returnZero(a0, a1, a2, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_addbigsync);
#ifdef SKIP_ASM
// 99.8%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int FILESYS_addbigsync(const char* name, int a1, int priority, int* handle)
{
    int result = 0;
    int op = FILESYS_addbig(name, a1, priority, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_opstatus(op) == 1;
        *handle = FILESYS_completeop(op);
    } else {
        *handle = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_delbigsync);
#ifdef SKIP_ASM
// 95.2%: same calls, offsets and constants; registers, instruction order or layout differ
extern "C" int FILESYS_delbigsync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_delbig(handle, priority, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_existssync);
#ifdef SKIP_ASM
extern "C" int FILESYS_existssync(const char* name, int priority)
{
    int result = 0;
    int op = FILESYS_exists(name, priority, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", func_0023A3A8);
#ifdef SKIP_ASM
// 90.9%: same calls, offsets and constants; registers, instruction order or layout differ
// Another operation this build leaves out.
extern "C" int func_0023A3A8(int a0, int a1)
{
    int result = 0;
    int op = returnZero(a0, a1, 0, 0);

    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op);
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", MEM_allocsize);
#ifdef SKIP_ASM
extern "C" void* MEM_allocsize(int size)
{
    return REAL__MEM_alloc(gDefaultBlockName, size, D_002C5AC0);
}
#endif
