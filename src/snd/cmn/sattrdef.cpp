#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/sattrdef", SND_attrsetdef);
#ifdef SKIP_ASM
// Fills a sample attribute record with the defaults: full volume, centre pan, render mode 8, nothing else.
extern "C" int SND_attrsetdef(SNDSAMPLEATTR* attr)
{
    int i;
    reinterpret_cast<signed char*>(attr)[3] = 0x7F;
    reinterpret_cast<signed char*>(attr)[4] = 0x40;
    attr->rendermode = 8;
    attr->priority = 0;
    *reinterpret_cast<unsigned short*>(attr) = 0;
    attr->fxlevel0 = 0;
    attr->bendrange = 0;
    attr->platformver = 0;
    for (i = 0; i < 4; i++) {
        attr->puserdata[i] = 0;
        attr->userdatasize[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        attr->azimuth[i] = 0;
        attr->ptsdata[i] = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sattrdef", SNDI_calcfxlevel);
#ifdef SKIP_ASM
// 78.8%: same logic, checked against the assembly; register choice and instruction order differ
// Works out a channel's effect levels on a bus from its patch and programmed levels and the bus's own.
extern "C" void SNDI_calcfxlevel(int bus, int voice)
{
    CHANPUB* chan = &D_0029A808.chan[voice];
    int level = (&chan->Unknown40)[bus] * (&chan->progfxlevel)[bus];

    (&chan->fxlevel)[bus] = level * D_0029A808.fxbus[bus].Unknown04 / 0x3F01;
    (&chan->drylevel)[bus] = level * D_0029A808.fxbus[bus].Unknown05 / 0x3F01;
}
#endif
