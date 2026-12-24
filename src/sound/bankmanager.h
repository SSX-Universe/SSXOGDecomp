// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef SOUND_BANKMANAGER_H
#define SOUND_BANKMANAGER_H

#include "common.h"
#include "snd.h"
#include "snd2.h"
#include "sound/asyncsys.h"

// The values of cBankInstance::mBankStatus (SSX 3's PSP names).
enum eBankStatus {
    EMPTY = 0,
    USED = 1,
    LOADING = 2,
};

// Where a bank's data was allocated (SSX 3's PSP names).
enum eSoundMemLocation {
    keSoundMemLocation_Dynamic = 0,
    keSoundMemLocation_Main = 1,
    keSoundMemLocation_Sound = 2,
};

// One loaded sound bank. Size 0x60. The layout is SSX 3's.
class cBankInstance {
public:
    cBankInstance();
    ~cBankInstance();
    int IsBankLoaded(char* pFilename);
    void DeallocMem();
    void* OnAsyncMainMemAlloc(int size, int memflags);
    void AllocMem(int mainMemSize, int soundMemSize, int memflags);
    void Unload();
    void SharedUnload();
    void UnshareBank();
    void ShareBank(cBankInstance* other);
    void OnBeginAsyncLoad();
    void SyncLoad(char* Filename, int mainMemFlag);
    void OnEndAsyncLoad(int soundHandle, eAsyncSysEndState endState, char* pFilename, void* pBuffer, int dataSize);
    // SSX 3's PSP names; inline.
    int GetStatus() { return mBankStatus; }
    int Handle() { return mBankHandle; }

    /* 0x00 */ int mBankStatus; // eBankStatus
    /* 0x04 */ int mBankHandle;
    /* 0x08 */ eSoundMemLocation mAllocLocation;
    /* 0x0C */ int mSoundMemHandle;
    /* 0x10 */ char* mpMainMemData;
    /* 0x14 */ int mMainMemDataSize;
    /* 0x18 */ cBankInstance* mpNext;
    // This game's instance is 0x1C bytes (sound/musicsys indexes the table by that); Tricky's goes on with
    // mpPrev and a 64-byte file name. Only mBankStatus is checked here.
};

// The sound banks. Only the members used by decompiled code are declared.
class cBankManager : public cAsyncSys {
public:
    cBankManager(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cBankManager();
    void BANK_ShareBank(int Bank, int otherBank);
    void BANK_UnshareBank(int Bank);
    // Not virtual in this game (see cAsyncSys).
    void ASYNCSYS_OnBeginAsyncLoad(int userHandle);
    void* ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags);
    void ASYNCSYS_OnEndAsyncLoad(int userHandle, int soundHandle, eAsyncSysEndState endState, char* pFilename,
                                         void* pBuffer, int dataSize);
    void BANK_AllocMem(int Bank, int mainMemSize, int soundMemSize, int memflags);
    void BANK_UnLoad(int Bank);
    void BANK_SyncLoad(int Bank, char* Filename, int mainMemFlag);
    void BANK_DeallocMem(int Bank);
    void BANK_AsyncLoad(int Bank, char* pFilename, int memflags);
    int BANK_Status(int Bank) { return mBank[Bank].mBankStatus; } // SSX 3's PSP name; inline
    int BANK_Used(int Bank) { return mBank[Bank].GetStatus() == USED; } // SSX 3's PSP name; inline
    int BANK_Loading(int Bank) { return mBank[Bank].mBankStatus == LOADING; } // SSX 3's PSP name; inline
    // Whether a sound of the loaded bank is still playing (SSX 3's PSP name; inline). It comes before BANK_Handle, as
    // in SSX 3: retail calls BANK_Handle from it instead of inlining it.
    // This game's version has no critical section around it (checked in sound/musicsys).
    int BANK_InUse(int Bank)
    {
        int inUse = 0;
        if (BANK_Used(Bank)) {
            inUse = SNDbankinuse(BANK_Handle(Bank)) == 1;
        }
        return inUse;
    }
    // The bank's handle, or -1 while it isn't loaded (inline: retail's copy follows sound/bankmanager).
    int BANK_Handle(int Bank)
    {
        if (BANK_Used(Bank)) {
            return mBank[Bank].Handle();
        }
        return -1;
    }
    // Members of this game that sound/musicsys calls (unnamed; the class is a guess from Tricky's calls in the
    // same places: BANK_AsyncLoad, here with a buffer and its size, and a call the song's destructor makes).
    void func_001F3640(char* pFilename, int Bank, void* buffer, int size);
    void func_001F4AE8(int Bank);

    // Tricky's members of the classes between cMonitor and here end 0x26A8 bytes short of this game's
    // (0x32B18 for 0x351C0): the layouts of cBankMonitor and cAsyncSys are not checked yet.
    char Unknown32B18[0x26A8];
    /* 0x351C0 */ int mMaxBanks;
    /* 0x351C4 */ cBankInstance* mBank;
};

// The one bank manager (set by its constructor).
extern cBankManager* D_00342C44;

#endif /* SOUND_BANKMANAGER_H */
