#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "asyncsys.h"
#endif
#include "realmem.h"
#include "string.h"
#include "sound/asyncsys.h"

// The asynchronous file loader (bx/asyncbigfile). ASYNCFILE_loadat starts a load of a file into a buffer and
// ASYNCFILE_getstatus gives a load's state (unnamed here).
int ASYNCFILE_loadat(const char* name, void* buffer, int size);
int ASYNCFILE_getstatus(int handle);
int ASYNCFILE_cancel(int handle);
int ASYNCFILE_release(int handle, void** out, int* size);

// A block for asynchronous loads, allocated by allocAsyncData (unnamed).
extern void* gAsyncData;

INCLUDE_ASM("sound/asyncsys", __9cAsyncSysi);
#ifdef SKIP_ASM
// Room for four loads to wait.
cAsyncSys::cAsyncSys(int MaxBanks)
    : cBankSys(MaxBanks), mBusy(0), mFileIndex(0), mBankID(4), mFilenameIndex(4), mBufferPtr(4),
      mBufferSize(4)
{
}
#endif

INCLUDE_ASM("sound/asyncsys", _$_9cAsyncSys);
#ifdef SKIP_ASM
cAsyncSys::~cAsyncSys()
{
}
#endif

INCLUDE_ASM("sound/asyncsys", allocAsyncData__Fi);
#ifdef SKIP_ASM
// Gets the block for asynchronous loads. Nothing calls it.
void* allocAsyncData(int size)
{
    return gAsyncData = REAL__MEM_alloc("AsyncData", size, 0x10);
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_StartLoad__9cAsyncSys);
#ifdef SKIP_ASM
// Starts the next queued load, if none is in progress.
void cAsyncSys::ASYNCSYS_StartLoad()
{
    if (!mBusy && !mBankID.Empty()) {
        mBusy = 1;
        ASYNCSYS_OnBeginAsyncLoad(mBankID.Peek());
        mHandle = ASYNCFILE_loadat(mFilename[mFilenameIndex.Peek()], (void*)mBufferPtr.Peek(), mBufferSize.Peek());
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_QueueLoad__9cAsyncSysPciPvi);
#ifdef SKIP_ASM
// Queues the load of a bank into the given memory, unless the bank is already being loaded.
void cAsyncSys::ASYNCSYS_QueueLoad(char* pFilename, int bankID, void* buffer, int size)
{
    if (cBankManager::mBank[bankID].mBankStatus == LOADING) {
        return;
    }
    SoundSys->SndAssert(
        mBankID.Used() == mFilenameIndex.Used() && mBankID.Used() == mBufferPtr.Used() &&
            mBankID.Used() == mBufferSize.Used(),
        "mBankID.Used() == mFilenameIndex.Used() && mBankID.Used() == mBufferPtr.Used() && mBankID.Used() == "
        "mBufferSize.Used()",
        "source/sound/newsound/asyncsys.cpp", 60);
    SoundSys->SndAssert(!mBankID.Full(), "!mBankID.Full()", "source/sound/newsound/asyncsys.cpp", 61);
    SoundSys->SndAssert(!mFilenameIndex.Full(), "!mFilenameIndex.Full()", "source/sound/newsound/asyncsys.cpp",
                          62);
    SoundSys->SndAssert(!mBufferPtr.Full(), "!mBufferPtr.Full()", "source/sound/newsound/asyncsys.cpp", 63);
    SoundSys->SndAssert(!mBufferSize.Full(), "!mBufferSize.Full()", "source/sound/newsound/asyncsys.cpp", 64);
    BANK_UnLoad(bankID);
    ASYNCSYS_OnBeginAsyncLoad(bankID);
    mBankID.Push(bankID);
    libc__strcpy_newlib_(mFilename[mFileIndex], pFilename);
    mFilenameIndex.Push(mFileIndex++);
    mBufferPtr.Push((int)buffer);
    mBufferSize.Push(size);
    if (mFileIndex >= 4) {
        mFileIndex = 0;
    }
    ASYNCSYS_StartLoad();
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_CancelCurrent__9cAsyncSys);
#ifdef SKIP_ASM
// Cancels the load in progress and starts the next one.
void cAsyncSys::ASYNCSYS_CancelCurrent()
{
    if (mBusy) {
        ASYNCFILE_cancel(mHandle);
        int bankID = mBankID.Pop();
        BANK_UnLoad(bankID);
        mFilenameIndex.Pop();
        mBufferPtr.Pop();
        mBufferSize.Pop();
        mBusy = 0;
        ASYNCSYS_StartLoad();
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Cancel__9cAsyncSysi);
#ifdef SKIP_ASM
// Cancels a bank's load, in progress or queued.
void cAsyncSys::ASYNCSYS_Cancel(int bankID)
{
    if (mBusy && mBankID.Peek() == bankID) {
        ASYNCFILE_cancel(mHandle);
        BANK_UnLoad(bankID);
        mBusy = 0;
    }
    int count = mBankID.Used();
    for (int i = 0; i < count; i++) {
        int id = mBankID.Pop();
        if (id == bankID) {
            mFilenameIndex.Pop();
            mBufferPtr.Pop();
            mBufferSize.Pop();
        } else {
            mBankID.Push(id);
            mFilenameIndex.Push(mFilenameIndex.Pop());
            mBufferPtr.Push(mBufferPtr.Pop());
            mBufferSize.Push(mBufferSize.Pop());
        }
    }
    if (!mBusy) {
        ASYNCSYS_StartLoad();
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Update__9cAsyncSys);
#ifdef SKIP_ASM
// Hands a finished load to its bank and starts the next one.
void cAsyncSys::ASYNCSYS_Update()
{
    if (mBusy) {
        switch (ASYNCFILE_getstatus(mHandle)) {
        case 0: // still loading
            break;
        case 1: {
            void* Address = 0;
            int Size = 0;
            ASYNCFILE_release(mHandle, &Address, &Size);
            SoundSys->SndAssert(Address && Size, "Address && Size", "source/sound/newsound/asyncsys.cpp", 158);
            SoundSys->SndAssert(Size <= mBufferSize.Peek(), "Size <= mBufferSize.Peek()",
                                  "source/sound/newsound/asyncsys.cpp", 159);
            if (Address && Size) {
                ASYNCSYS_OnEndAsyncLoad(mBankID.Pop(), Address, Size);
            } else {
                BANK_UnLoad(mBankID.Pop());
            }
            mFilenameIndex.Pop();
            mBufferPtr.Pop();
            mBufferSize.Pop();
            mBusy = 0;
            ASYNCSYS_StartLoad();
            break;
        }
        case -1: // failed
        default:
            ASYNCSYS_CancelCurrent();
            break;
        }
    }
}
#endif

// The copies of the header's inline functions.
INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Busy__9cAsyncSys);

INCLUDE_ASM("sound/asyncsys", _$_11cCircBuffer);

INCLUDE_ASM("sound/asyncsys", asyncSysFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls
// either copy: the destructors call __builtin_delete and __builtin_vec_delete.
void asyncSysFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", asyncSysFreeArray__FPv);
#ifdef SKIP_ASM
void asyncSysFreeArray(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
void* gAsyncData;
#endif
