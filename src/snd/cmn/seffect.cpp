#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxrestore);
#ifdef SKIP_ASM
// Sets an effect bus up again: the low bits of flags are the bus, bits 5 to 7 say which parts (all when none are set).
extern "C" int SNDI_fxrestore(int flags, int value, int type, int param1, int param2)
{
    int bus = flags & ~FXFLAG_ALL;
    if (!(flags & FXFLAG_ALL)) {
        flags |= FXFLAG_ALL;
    }
    SNDFXBUS* fx = &sndgs.fxbus[bus];
    fx->type = type;
    fx->param1 = param1;
    fx->param2 = param2;
    SNDDRV_resetfx(flags);
    return SNDI_fxbuslevel(flags, type ? value : 0);
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxbuslevel);
#ifdef SKIP_ASM
// Sets the levels of an effect bus that the flags select (all of them without any), and applies them to every
// channel.
extern "C" int SNDI_fxbuslevel(int flags, int value)
{
    int bus = flags & ~FXFLAG_ALL;
    int result;
    int i;

    if (!(flags & FXFLAG_ALL)) {
        flags |= FXFLAG_ALL;
    }
    if (flags & FXFLAG_SPU) {
        sndgs.fxbus[bus].spulevel = value;
    }
    if (flags & FXFLAG_MAINCPU) {
        sndgs.fxbus[bus].maincpulevel = value;
    }
    result = SNDDRV_setfxbuslevel(flags, value);
    if (result < 0) {
        return result;
    }
    if (sndgs.installed) {
        for (i = 0; i < sndgs.voicestotal; i++) {
            CHANPUB* chan = &sndgs.chan[i];
            SNDfxlevel(chan->handle, bus, chan->progfxlevel[bus]);
        }
    }
    return 0;
}
#endif
