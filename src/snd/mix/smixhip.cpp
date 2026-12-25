#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"
#endif

INCLUDE_ASM("snd/mix/smixhip", MIX_sethighpass);
#ifdef SKIP_ASM
// Sets a voice's high-pass cutoff, adding or removing the filter.
extern "C" void MIX_sethighpass(int voice, int cutoff)
{
    SNDMIXVOICE* psmv = &sndmix.smv[voice];

    if (cutoff > 0) {
        if (psmv->phps == 0) {
            psmv->phps = static_cast<SFILTERNODE*>(SNDMEMI_allocz(0x40));
            psmv->phps->priority = 1;
            psmv->phps->restorefn = 0;
            SFILTER_highpassinit(psmv->phps);
            SFILTER_add(&psmv->filterhead, psmv->phps);
        }
        SFILTER_highpasscutoff(psmv->phps, cutoff,
                      *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(&sndgs) + 0x1E));
    } else if (psmv->phps != 0) {
        SFILTER_remove(&psmv->filterhead, psmv->phps);
        SNDMEMI_free(psmv->phps);
        psmv->phps = 0;
    }
}
#endif
