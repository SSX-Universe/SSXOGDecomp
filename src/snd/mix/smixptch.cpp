#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_setpitch);
#ifdef SKIP_ASM
// 57.4%: same logic, checked against the assembly; register choice and instruction order differ
// Sets a voice's pitch (0x40000 at most), creating its resampler on first use.
extern "C" void MIX_setpitch(int voice, int pitch)
{
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];

    if (pitch > 0x40000) {
        pitch = 0x40000;
    }
    if (psmv->prss == 0) {
        const unsigned char* globals = reinterpret_cast<const unsigned char*>(&D_0029A808);

        psmv->prss = static_cast<SFILTERNODE*>(SNDMEMI_allocz(0x30));
        psmv->prss->priority = 3;
        psmv->prss->restorefn = 0;
        func_00233790(psmv->prss, globals[0x87], globals[0x2E] >= 50);
        SFILTER_add(&psmv->filterhead, psmv->prss);
    }
    func_00233800(psmv->prss, pitch);
}
#endif

INCLUDE_ASM("snd/mix/smixptch", MIX_settimemult);
#ifdef SKIP_ASM
extern "C" void MIX_settimemult(int voice, int timemult)
{
}
#endif
