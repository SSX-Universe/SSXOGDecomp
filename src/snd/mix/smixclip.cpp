#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"
#endif

INCLUDE_ASM("snd/mix/smixclip", MIX_setclip);
#ifdef SKIP_ASM
// A positive level gives the voice a clipping filter and sets it; 0 or less takes the filter away.
extern "C" void MIX_setclip(int voice, int level)
{
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];

    if (level > 0) {
        if (psmv->pclip == 0) {
            psmv->pclip = static_cast<SFILTERNODE*>(SNDMEMI_allocz(0x40));
            psmv->pclip->priority = 2;
            psmv->pclip->restorefn = 0;
            func_00233260(psmv->pclip);
            SFILTER_add(&psmv->filterhead, psmv->pclip);
        }
        func_00233270(psmv->pclip, level);
    } else if (psmv->pclip != 0) {
        SFILTER_remove(&psmv->filterhead, psmv->pclip);
        SNDMEMI_free(psmv->pclip);
        psmv->pclip = 0;
    }
}
#endif
