#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "bankmanager.h"
#endif
#include "filesys.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "sound/bankmanager.h"

// The sound library and the memory library (unnamed here). By their use against Tricky's code: SNDbankadd
// is SNDBANK_add, SNDbankheadersize SNDBANK_headersize, SNDbankheadercopy SNDBANK_moveheader, SNDbankremove
// SNDBANK_remove and MEM_size the size of a memory block.
extern "C" {
int SNDbankadd(int* handle, void* data);
int SNDbankheadersize(int bank);
int SNDbankheadercopy(void* dest, int bank);
int SNDbankremove(int bank);
int MEM_size(void* block);
}

INCLUDE_ASM("sound/bankmanager", __13cBankInstance);
#ifdef SKIP_ASM
cBankInstance::cBankInstance()
{
    mBankStatus = EMPTY;
    mBankHandle = -1;
    mpMainMemData = 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", _$_13cBankInstance);
#ifdef SKIP_ASM
cBankInstance::~cBankInstance()
{
}
#endif

INCLUDE_ASM("sound/bankmanager", OnBeginAsyncLoad__13cBankInstance);
#ifdef SKIP_ASM
// The bank is dropped as soon as the load of the next one is queued.
void cBankInstance::OnBeginAsyncLoad()
{
    Unload();
    mBankStatus = LOADING;
}
#endif

INCLUDE_ASM("sound/bankmanager", GetChecksum__13cBankInstance);
#ifdef SKIP_ASM
// A checksum of the bank that BANK_Validate compares; always 0 in this build.
int cBankInstance::GetChecksum()
{
    return 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", AddBank__13cBankInstancePvii);
#ifdef SKIP_ASM
// Gives a loaded bank to the sound library. When the library has taken the samples (7) only the header is kept; when
// it plays them from where they are (8) all of it is.
void cBankInstance::AddBank(void* Data, int memflags, int size)
{
    mKeepData = 0;
    switch (SNDbankadd(&mBankHandle, Data)) {
    case 7:
        mMainMemDataSize = SNDbankheadersize(mBankHandle);
        mpMainMemData = (char*)REAL__MEM_alloc("SndBankHeader", mMainMemDataSize, memflags);
        SNDbankheadercopy(mpMainMemData, mBankHandle);
        REAL__MEM_free(Data);
        mChecksum = GetChecksum();
        mBankStatus = USED;
        break;
    case 8:
        mpMainMemData = (char*)Data;
        mMainMemDataSize = size;
        mKeepData = 1;
        mChecksum = GetChecksum();
        mBankStatus = USED;
        break;
    default:
        REAL__MEM_free(Data);
        mBankStatus = EMPTY;
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", OnEndAsyncLoad__13cBankInstancePvi);
#ifdef SKIP_ASM
void cBankInstance::OnEndAsyncLoad(void* pBuffer, int dataSize)
{
    AddBank(pBuffer, 0x10, dataSize);
}
#endif

INCLUDE_ASM("sound/bankmanager", SyncLoad__13cBankInstancePci);
#ifdef SKIP_ASM
// Loads a bank and waits for it.
void cBankInstance::SyncLoad(char* Filename, int mainMemFlag)
{
    Unload();
    void* Data = REAL__loadfileadr_(Filename, mainMemFlag);
    SoundSys->SndAssert((int)Data, "(int)Data", "source/sound/newsound/bankmanager.cpp", 82);
    AddBank(Data, mainMemFlag ? 0 : 0x10, MEM_size(Data));
}
#endif

INCLUDE_ASM("sound/bankmanager", Unload__13cBankInstance);
#ifdef SKIP_ASM
// Takes the bank from the sound library.
void cBankInstance::Unload()
{
    switch (mBankStatus) {
    case EMPTY:
        break;
    case USED:
        mBankStatus = EMPTY;
        SNDbankremove(mBankHandle);
        if (!mKeepData) {
            REAL__MEM_free(mpMainMemData);
        }
        break;
    case LOADING:
        mBankStatus = EMPTY;
        break;
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", __12cBankManageri);
#ifdef SKIP_ASM
cBankManager::cBankManager(int MaxBanks)
    : cBankMonitor()
{
    mMaxBanks = MaxBanks;
    mBank = new ("BankInstances", 0) cBankInstance[MaxBanks];
}
#endif

INCLUDE_ASM("sound/bankmanager", _$_12cBankManager);
#ifdef SKIP_ASM
cBankManager::~cBankManager()
{
    delete[] mBank;
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnBeginAsyncLoad__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::ASYNCSYS_OnBeginAsyncLoad(int userHandle)
{
    SoundSys->SndAssert(userHandle < mMaxBanks, "Bank < mMaxBanks", "source/sound/newsound/bankmanager.cpp", 129);
    mBank[userHandle].OnBeginAsyncLoad();
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_Add__12cBankManageriPvii);
#ifdef SKIP_ASM
void cBankManager::BANK_Add(int Bank, void* Data, int memflags, int size)
{
    SoundSys->SndAssert(Bank < mMaxBanks, "Bank < mMaxBanks", "source/sound/newsound/bankmanager.cpp", 136);
    mBank[Bank].AddBank(Data, memflags, size);
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnEndAsyncLoad__12cBankManageriPvi);
#ifdef SKIP_ASM
void cBankManager::ASYNCSYS_OnEndAsyncLoad(int userHandle, void* pBuffer, int dataSize)
{
    SoundSys->SndAssert(userHandle < mMaxBanks, "Bank < mMaxBanks", "source/sound/newsound/bankmanager.cpp", 143);
    mBank[userHandle].OnEndAsyncLoad(pBuffer, dataSize);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_SyncLoad__12cBankManageriPci);
#ifdef SKIP_ASM
void cBankManager::BANK_SyncLoad(int Bank, char* Filename, int mainMemFlag)
{
    SoundSys->SndAssert(Bank < mMaxBanks, "Bank < mMaxBanks", "source/sound/newsound/bankmanager.cpp", 150);
    mBank[Bank].SyncLoad(Filename, mainMemFlag);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_UnLoad__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_UnLoad(int Bank)
{
    SoundSys->SndAssert(Bank < mMaxBanks, "Bank < mMaxBanks", "source/sound/newsound/bankmanager.cpp", 157);
    mBank[Bank].Unload();
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_Validate__12cBankManager);
#ifdef SKIP_ASM
// Whether a bank's checksum is still what it was at load. Descriptive name: an inline of this file (retail has no
// copy of it; a member of the class would get one from #pragma implementation).
static inline int BankValid(cBankInstance* bank)
{
    return bank->mChecksum == bank->GetChecksum();
}

void cBankManager::BANK_Validate()
{
    for (int i = 0; i < mMaxBanks; i++) {
        if (BANK_InUse(i)) {
            int bankvalid = BankValid(&mBank[i]);
            if (!bankvalid) {
                SoundSys->SndAssert(bankvalid, "bankvalid", "source/sound/newsound/bankmanager.cpp", 175);
            }
        }
    }
}
#endif

// The copies of the header's inline functions.
INCLUDE_ASM("sound/bankmanager", BANK_Handle__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", BANK_InUse__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", BANK_Used__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", BANK_Status__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", bankManagerFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls
// either copy: the destructors call __builtin_delete and __builtin_vec_delete.
void bankManagerFreeBlock(void* block)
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

INCLUDE_ASM("sound/bankmanager", bankManagerFreeArray__FPv);
#ifdef SKIP_ASM
void bankManagerFreeArray(void* block)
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
