#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_setpitch);
#ifdef SKIP_ASM
// Sets a mixer voice's pitch (16.16 fixed point, 4.0 at most), creating its resampler on first use.
extern "C" void MIX_setpitch(int voice, int pitch)
{
    SNDMIXVOICE* psmv;

    if (pitch > 4 << 16) {
        pitch = 4 << 16;
    }
    psmv = &sndmix.smv[voice];
    if (psmv->prss == 0) {
        int method;

        psmv->prss = static_cast<SFILTERNODE*>(SNDMEMI_allocz(0x30));
        method = sndgs.sso.set.resamplequality >= 50;
        psmv->prss->restorefn = 0;
        psmv->prss->priority = 3;
        SFILTER_rsfinit(psmv->prss, sndgs.cputypes, method);
        SFILTER_add(&psmv->filterhead, psmv->prss);
    }
    SFILTER_rsfsetpitch(psmv->prss, pitch);
}
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_settimemult);
#ifdef SKIP_ASM
// Would set the time stretching, which this version of the mixer has none of.
extern "C" void MIX_settimemult(int voice, int timemult)
{
}
#endif
