#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#endif

INCLUDE_ASM("snd/cmn/splysdef", SNDplaysetdef);
#ifdef SKIP_ASM
extern "C" int SNDplaysetdef(SNDPLAYOPTS* opts)
{
    opts->keynum = 60;
    opts->pitchmult = 0x1000;
    opts->timemult = 0x1000;
    opts->pad2 = 0;
    opts->tempomult = 0x1000;
    opts->lowpasscutoff = 0xFFFF;
    opts->highpasscutoff = 0;
    opts->velocity = 127;
    opts->Unknown04 = 64;
    opts->vol = 127;
    opts->bend = 64;
    opts->fxlevel0 = 127;
    opts->Unknown03 = 0;
    opts->azimuth = 0;
    opts->elevation = 0;
    return 0;
}
#endif
