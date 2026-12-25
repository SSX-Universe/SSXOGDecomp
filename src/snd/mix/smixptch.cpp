#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_setpitch);
#ifdef SKIP_ASM
// the two of sndgs's settings the resampler is made from
struct SNDGSRESAMPLE {
    unsigned char Unknown00[0x2E];
    unsigned char resamplequality;
    unsigned char Unknown2F[0x87 - 0x2F];
    unsigned char cputypes;
};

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
        method = reinterpret_cast<SNDGSRESAMPLE*>(&sndgs)->resamplequality >= 50;
        psmv->prss->restorefn = 0;
        psmv->prss->priority = 3;
        SFILTER_rsfinit(psmv->prss, reinterpret_cast<SNDGSRESAMPLE*>(&sndgs)->cputypes, method);
        SFILTER_add(&psmv->filterhead, psmv->prss);
    }
    SFILTER_rsfsetpitch(psmv->prss, pitch);
}
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_settimemult);
#ifdef SKIP_ASM
extern "C" void MIX_settimemult(int voice, int timemult)
{
}
#endif
