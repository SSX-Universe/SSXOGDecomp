#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "banksys.h"
#endif
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "sound/banksys.h"
#include "sound/controller.h"

// The sound library's call that plays a bank's patch (unnamed here; Tricky's SNDBANK_play by its use).
extern "C" int SNDBANK_play(int bank, int patch, SNDPLAYOPTS* opts);

// What every bank sound's volume is scaled by (unnamed; 1.0f in the executable).
extern float D_002C5528;

INCLUDE_ASM("sound/banksys", __8cBankSysii);
#ifdef SKIP_ASM
cBankSys::cBankSys(int MaxBanks, int numStreams)
    : cBankManager(MaxBanks, numStreams)
{
    D_002C5BC0 = this;
}
#endif

INCLUDE_ASM("sound/banksys", _$_8cBankSys);
#ifdef SKIP_ASM
cBankSys::~cBankSys()
{
}
#endif

INCLUDE_ASM("sound/banksys", Play2DCallback__8cBankSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cBankSys::Play2DCallback(cMonitorInstance* Inst)
{
    D_002C5BC0->SFX_Begin(Inst->mData1, Inst->mData2);
    D_002C5BC0->OPTS_VolControl(static_cast<float*>(Inst->mPtr));
    D_002C5BC0->OPTS_Vol(Inst->mData3);
    D_002C5BC0->SFX_End();
    return 1;
}
#endif

INCLUDE_ASM("sound/banksys", SFX_End__8cBankSys);
#ifdef SKIP_ASM
// 95%: the same code with 'this' and the level in each other's registers (s3 and s4). Retail works out
// this + 0x30000 again after each inlined BANK_Handle (and keeps a copy of the level's index times four made
// before its branch); here the first address is reused. Binding the handles to locals does not change it.
int cBankSys::SFX_End()
{
    int baseVol = OPTS_GetVol();
    if (OPTS_GetPos()) {
        OPTS_Vol(0);
    } else if (OPTS_GetVolControl()) {
        OPTS_ScaleVol(*OPTS_GetVolControl());
        OPTS_ScaleVol(D_002C5528);
    }
    int handle = -1;
    int inst = mInst;
    // A sound with a radius is started by its monitor instance once the listener is inside it.
    if (OPTS_GetRadius() == 0.0f) {
        int bankHandle = BANK_Handle(mBank[inst]);
        handle = SNDBANK_play(bankHandle, mPatch[inst], OPTS_Current());
    }
    cBankMonitorInstance* monitor = BANKMONITOR_Create(handle, baseVol, MONITOR_BANK);
    if (monitor) {
        int bankHandle = BANK_Handle(mBank[inst]);
        monitor->SetBank(bankHandle, mPatch[inst]);
    }
    cDelayOpts* delay = OPTS_GetDelay();
    int delayTime = 0;
    int vol = baseVol * delay->mLevel / 100;
    while (delay->mCount > 0) {
        delay->mCount--;
        delayTime += delay->mTime;
        MONITOR_Create(delayTime, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), OPTS_GetVolControl(),
                       mBank[inst], mPatch[inst], vol, 0);
        vol = vol * delay->mFeedback / 100;
        vol = vol < 128 ? vol : 127;
        vol = vol > -1 ? vol : 0;
        if (vol == 0) {
            break;
        }
    }
    OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/banksys", SFX_Play2DVol__8cBankSysiii);
#ifdef SKIP_ASM
int cBankSys::SFX_Play2DVol(int Bank, int Patch, int Vol)
{
    SFX_Begin(Bank, Patch);
    OPTS_Vol(Vol);
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/banksys", SFX_Play2D__8cBankSysii);
#ifdef SKIP_ASM
int cBankSys::SFX_Play2D(int Bank, int Patch)
{
    OPTS_Open();
    mBank[mInst] = Bank;
    mPatch[mInst] = Patch;
    return SFX_End();
}
#endif

// The copies of the header's inline functions.
INCLUDE_ASM("sound/banksys", SFX_Begin__8cBankSysii);

INCLUDE_ASM("sound/banksys", SFX_Begin__8cBankSysi);

INCLUDE_ASM("sound/banksys", SFX_Begin__8cBankSys);

INCLUDE_ASM("sound/banksys", SFX_Patch__8cBankSysi);

INCLUDE_ASM("sound/banksys", SFX_Bank__8cBankSysi);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
cSoundSys* SoundSys = 0;
#endif

#ifdef SKIP_ASM
// The unit's small variables.
cBankSys* D_002C5BC0;
#endif
