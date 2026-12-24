// Started from the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24) and
// rewritten for this game from sound/asyncsys (0x1F32B0-0x1F4490): the layout, the members and the signatures
// are this game's. The four queue names are the original ones, from the file's assertions.
#ifndef SOUND_ASYNCSYS_H
#define SOUND_ASYNCSYS_H

// The inline functions have out-of-line copies in sound/asyncsys (#pragma implementation in the .cpp).
#pragma interface

#include "common.h"
#include "realmem.h"
#include "sound/banksys.h"

// A circular FIFO of ints (SSX 3's cCircBuffer). Size 0x10.
class cCircBuffer {
public:
    // Retail has this string once for every file that includes the header. In the build made of retail's asm those
    // copies are in the data already, so the body is left out there.
#ifdef SKIP_ASM
    cCircBuffer(int Size)
    {
        ArraySize = Size;
        Head = 0;
        Tail = 0;
        Array = new ("CircFIFOBuff", 0) int[ArraySize];
    }
#else
    cCircBuffer(int Size);
#endif
    ~cCircBuffer() { delete[] Array; }
    bool Empty() const { return Head == Tail; }
    bool Full() const { return (Head + 1) % ArraySize == Tail; }
    int Used() const { return (Head - Tail + ArraySize) % ArraySize; }
    void Push(int value)
    {
        if (!Full()) {
            Array[Head] = value;
            if (++Head >= ArraySize) {
                Head = 0;
            }
        }
    }
    int Peek() const
    {
        if (Empty()) {
            return -1;
        }
        return Array[Tail];
    }
    int Peek(int index) const
    {
        if (Empty()) {
            return -1;
        }
        if (index >= Used()) {
            return -1;
        }
        return Array[(Tail + index) % ArraySize];
    }
    int Pop()
    {
        if (Empty()) {
            return -1;
        }
        int value = Array[Tail];
        if (++Tail >= ArraySize) {
            Tail = 0;
        }
        return value;
    }

    /* 0x0 */ int ArraySize;
    /* 0x4 */ int* Array;
    /* 0x8 */ int Head;
    /* 0xC */ int Tail;
};

// Asynchronous sound bank loading. In this game it derives from cBankSys (Tricky has it below cBankManager,
// which it reaches through virtual callbacks) and loads into a buffer the caller gives.
class cAsyncSys : public cBankSys {
public:
    cAsyncSys(int MaxBanks, int numStreams);
    ~cAsyncSys();
    void ASYNCSYS_StartLoad();
    // Queues a bank's file to be loaded into the buffer. Tricky's function with this role takes the handle,
    // the file name, where to allocate and the memory flags.
    void ASYNCSYS_QueueLoad(char* pFilename, int bankID, void* buffer, int size);
    void ASYNCSYS_CancelCurrent();
    void ASYNCSYS_Cancel(int bankID);
    void ASYNCSYS_Update();
    int ASYNCSYS_Busy() { return mBusy; }

    /* 0x351F0 */ int mHandle; // the load's file handle (SSX 3's name)
    /* 0x351F4 */ int mBusy; // SSX 3's name
    /* 0x351F8 */ int mFileIndex; // SSX 3's name
    /* 0x351FC */ char mFilename[4][64]; // SSX 3's name
    /* 0x352FC */ cCircBuffer mBankID;
    /* 0x3530C */ cCircBuffer mFilenameIndex;
    /* 0x3531C */ cCircBuffer mBufferPtr;
    /* 0x3532C */ cCircBuffer mBufferSize;
};

#endif /* SOUND_ASYNCSYS_H */
