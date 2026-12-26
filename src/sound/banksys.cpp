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
extern float gSfxVolumeScale;

INCLUDE_ASM("sound/banksys", __8cBankSysi);
#ifdef SKIP_ASM
cBankSys::cBankSys(int MaxBanks)
    : cBankManager(MaxBanks)
{
    gBankSys = this;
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
// Monitor callback: plays patch mData2 of bank mData1 at volume mData3, under the volume control mPtr. The delayed
// sounds and the echoes use it.
int cBankSys::Play2DCallback(cMonitorInstance* Inst)
{
    gBankSys->SFX_Begin(Inst->mData1, Inst->mData2);
    gBankSys->OPTS_VolControl(static_cast<float*>(Inst->mPtr));
    gBankSys->OPTS_Vol(Inst->mData3);
    gBankSys->SFX_End();
    return 1;
}
#endif

INCLUDE_ASM("sound/banksys", SFX_End__8cBankSys);
#ifdef SKIP_ASM
// Plays the sound that SFX_Begin opened, gives it a monitor instance and posts its echoes. A sound with a place
// starts silent: the monitor sets its volume. Returns the handle, or -1.
int cBankSys::SFX_End()
{
    int baseVol = OPTS_GetVol();
    if (OPTS_GetPos()) {
        OPTS_Vol(0);
    } else if (OPTS_GetVolControl()) {
        OPTS_ScaleVol(*OPTS_GetVolControl());
        OPTS_ScaleVol(gSfxVolumeScale);
    }
    int handle = -1;
    int inst = mInst;
    // A sound with a radius is started by its monitor instance once the listener is inside it.
    if (OPTS_GetRadius() == 0.0f) {
        int bankHandle = BANK_Handle(mBank[inst]);
        ASSERT(bankHandle && this);
        handle = SNDBANK_play(bankHandle, mPatch[inst], OPTS_Current());
    }
    cBankMonitorInstance* monitor = BANKMONITOR_Create(handle, baseVol, MONITOR_BANK);
    if (monitor) {
        int bankHandle = BANK_Handle(mBank[inst]);
        ASSERT(bankHandle && this);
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
// Plays a sound at a volume.
int cBankSys::SFX_Play2DVol(int Bank, int Patch, int Vol)
{
    SFX_Begin(Bank, Patch);
    OPTS_Vol(Vol);
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/banksys", SFX_Play2D__8cBankSysii);
#ifdef SKIP_ASM
// Plays a sound with the options as they stand.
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

// Two curves of 128 entries (Tricky has them in this file too). Nothing in the program refers to them.
int D_002980A0[2][128] = {
    {
        35, 37, 38, 40, 41, 41, 43, 44, 45, 46, 47, 48, 49, 49, 50, 51, 51, 52, 53, 55, 57, 57, 58, 59, 60, 62, 63,
        63, 66, 67, 69, 71, 72, 72, 73, 73, 74, 75, 75, 75, 76, 76, 76, 78, 78, 78, 79, 79, 79, 79, 80, 80, 80, 81,
        81, 81, 81, 81, 82, 82, 82, 82, 82, 82, 83, 83, 83, 83, 83, 83, 83, 83, 83, 82, 82, 82, 82, 82, 82, 82, 82,
        82, 82, 82, 82, 82, 82, 83, 83, 83, 83, 83, 83, 84, 83, 84, 84, 84, 84, 84, 85, 85, 86, 86, 87, 89, 89, 91,
        92, 93, 94, 97, 98, 100, 101, 103, 105, 107, 110, 112, 115, 117, 120, 122, 123, 124, 127, 127,
    },
    {
        0, 1, 3, 5, 7, 9, 13, 15, 16, 16, 18, 20, 21, 22, 23, 24, 24, 25, 26, 26, 26, 26, 26, 26, 25, 25, 24, 24, 23,
        23, 22, 22, 21, 20, 20, 19, 18, 17, 17, 16, 15, 14, 13, 12, 11, 10, 10, 10, 9, 9, 8, 8, 8, 7, 7, 7, 6, 6, 6,
        6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
cBankSys* gBankSys;
#endif
