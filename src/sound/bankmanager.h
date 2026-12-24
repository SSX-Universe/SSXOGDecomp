// Started from the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24) and
// rewritten for this game from sound/bankmanager (0x1F4490-0x1F4E40): the layouts, the members and the
// signatures are this game's. The names are Tricky's and SSX 3's where the code has a counterpart there.
#ifndef SOUND_BANKMANAGER_H
#define SOUND_BANKMANAGER_H

// The inline functions have out-of-line copies in sound/bankmanager (#pragma implementation in the .cpp).
#pragma interface

#include "common.h"
#include "snd.h"
#include "snd2.h"
#include "sound/bankmonitor.h"

// The values of cBankInstance::mBankStatus (SSX 3's PSP names).
enum eBankStatus {
    EMPTY = 0,
    USED = 1,
    LOADING = 2,
};

// One loaded sound bank. Size 0x1C (Tricky's is 0x60: this game's has no list links and no file name).
class cBankInstance {
public:
    cBankInstance();
    ~cBankInstance();
    void OnBeginAsyncLoad();
    // What the bank is checked against while it is in use ("bankvalid"); always 0 in this build. (Unnamed.)
    int func_001F44F8();
    // Gives the loaded file to the sound library. A bank whose header can be moved gets a copy of it under
    // memflags and the file is freed; otherwise the file itself is kept. (Unnamed.)
    void func_001F4500(void* Data, int memflags, int size);
    // The end of an asynchronous load: the buffer holds the file. Tricky's function with this role takes the
    // sound handle, the end state and the file name too.
    void OnEndAsyncLoad(void* pBuffer, int dataSize);
    void SyncLoad(char* Filename, int mainMemFlag);
    void Unload();

    /* 0x00 */ int mBankStatus; // eBankStatus
    /* 0x04 */ int mBankHandle;
    /* 0x08 */ int mKeepData; // descriptive name: set when the file's own block is the bank's data, which Unload then leaves alone
    /* 0x0C */ char* mpMainMemData;
    /* 0x10 */ int mMainMemDataSize;
    /* 0x14 */ int mChecksum; // descriptive name: what func_001F44F8 returned when the bank was loaded
    /* 0x18 */ char Unknown18[0x4];
};

// The sound banks. In this game it sits directly on cBankMonitor, and cBankSys and cAsyncSys derive from it
// (Tricky has cAsyncSys below it): the loader calls the bank functions directly, so none of them is virtual.
class cBankManager : public cBankMonitor {
public:
    cBankManager(int MaxBanks, int numStreams);
    ~cBankManager();
    void ASYNCSYS_OnBeginAsyncLoad(int userHandle);
    void func_001F4910(int Bank, void* Data, int memflags, int size); // (unnamed; nothing calls it)
    void ASYNCSYS_OnEndAsyncLoad(int userHandle, void* pBuffer, int dataSize);
    void BANK_SyncLoad(int Bank, char* Filename, int mainMemFlag);
    void BANK_UnLoad(int Bank);
    // Asserts that every bank in use still has the checksum it was loaded with. (Unnamed.)
    void func_001F4B60();
    // SSX 3's PSP names. Inline: retail's copies follow the file's functions, in the reverse of this order.
    int BANK_Status(int Bank) { return mBank[Bank].mBankStatus; }
    int BANK_Used(int Bank) { return mBank[Bank].mBankStatus == USED; }
    // Whether a sound of the loaded bank is still playing. It comes before BANK_Handle, as in SSX 3: retail calls
    // BANK_Handle from it instead of inlining it.
    int BANK_InUse(int Bank)
    {
        int inUse = 0;
        if (BANK_Used(Bank)) {
            if (SNDbankinuse(BANK_Handle(Bank)) == 1) {
                inUse = 1;
            }
        }
        return inUse;
    }
    // The bank's handle, or -1 while it isn't loaded.
    int BANK_Handle(int Bank)
    {
        if (BANK_Used(Bank)) {
            return mBank[Bank].mBankHandle;
        }
        return -1;
    }

    /* 0x351C0 */ int mMaxBanks;
    /* 0x351C4 */ cBankInstance* mBank; // "BankInstances"
};

#endif /* SOUND_BANKMANAGER_H */
