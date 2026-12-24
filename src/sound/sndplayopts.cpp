#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "sndplayopts.h"
#endif
#include "realmem.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/sndplayopts", __12cSndPlayOptsii);
#ifdef SKIP_ASM
// 95.7%: the same instructions with $v0 and $v1 exchanged from the first read of mInst on (and the vtable's
// address in $a0 for retail's $v1), which swaps the two zero stores of mPosition and mPosStatic.
// Takes the sound library's defaults as the class's own.
cSndPlayOpts::cSndPlayOpts(int MaxBanks, int numStreams)
    : cSoundSys(MaxBanks, numStreams), mInst(-1)
{
    OPTS_Open();
    OPTS_LibDefault();
    OPTS_SetDefault();
    OPTS_Close();
}
#endif

INCLUDE_ASM("sound/sndplayopts", _$_12cSndPlayOpts);
#ifdef SKIP_ASM
cSndPlayOpts::~cSndPlayOpts()
{
}
#endif

// The rest of the unit is the out-of-line copies of the header's inline members.
INCLUDE_ASM("sound/sndplayopts", OPTS_Callback__12cSndPlayOptsPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);

INCLUDE_ASM("sound/sndplayopts", OPTS_VolControl__12cSndPlayOptsPf);

INCLUDE_ASM("sound/sndplayopts", OPTS_Ptr__12cSndPlayOptsPv);

INCLUDE_ASM("sound/sndplayopts", OPTS_Viewport__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_StaticPos__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Radius__12cSndPlayOptsf);

INCLUDE_ASM("sound/sndplayopts", OPTS_Vanish__12cSndPlayOptsf);

INCLUDE_ASM("sound/sndplayopts", OPTS_Position__12cSndPlayOptsPCv);

INCLUDE_ASM("sound/sndplayopts", OPTS_Elevation__12cSndPlayOptss);

INCLUDE_ASM("sound/sndplayopts", OPTS_Azimuth__12cSndPlayOptsUs);

INCLUDE_ASM("sound/sndplayopts", func_00207BD0__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", func_00207BF8__12cSndPlayOptsSc);

INCLUDE_ASM("sound/sndplayopts", func_00207C20__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayLevel__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayFeedback__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayTime__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_DelayCount__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_Bend__12cSndPlayOptsSc);

INCLUDE_ASM("sound/sndplayopts", OPTS_ScaleVol__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_ScaleVol__12cSndPlayOptsf);

INCLUDE_ASM("sound/sndplayopts", OPTS_Vol__12cSndPlayOptsi);

INCLUDE_ASM("sound/sndplayopts", OPTS_Velocity__12cSndPlayOptsSc);

INCLUDE_ASM("sound/sndplayopts", OPTS_Key__12cSndPlayOptsSc);

INCLUDE_ASM("sound/sndplayopts", OPTS_Close__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Open__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Reset__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_SetDefault__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_LibDefault__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetRadius__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVanish__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetViewport__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetPtr__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetDelay__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetElevation__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetAzimuth__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetCallback__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVolControl__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetVol__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetStaticPos__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_GetPos__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Current__12cSndPlayOpts);

INCLUDE_ASM("sound/sndplayopts", OPTS_Instance__12cSndPlayOpts);
