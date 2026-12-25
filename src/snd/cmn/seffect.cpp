#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxrestore);
#ifdef SKIP_ASM
// Sets an effect bus up again: the low bits of flags are the bus, bits 5 to 7 say which parts (all when none are set).
extern "C" int SNDI_fxrestore(int flags, int value, int type, int second, int third)
{
    int bus = flags & ~0xE0;
    if (!(flags & 0xE0)) {
        flags |= 0xE0;
    }
    SNDFXBUS* fx = &D_0029A808.fxbus[bus];
    fx->Unknown00 = type;
    fx->Unknown08 = second;
    fx->Unknown0C = third;
    func_0022C878(flags);
    return SNDI_fxbuslevel(flags, type ? value : 0);
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxbuslevel);
#ifdef SKIP_ASM
// 99.8%: same logic, checked against the assembly; register choice and instruction order differ
extern "C" int SNDI_fxbuslevel(int flags, int value)
{
    int bus = flags & ~0xE0;
    int result;
    int i;

    if (!(flags & 0xE0)) {
        flags |= 0xE0;
    }
    if (flags & 0x40) {
        D_0029A808.fxbus[bus].Unknown04 = value;
    }
    if (flags & 0x20) {
        D_0029A808.fxbus[bus].Unknown05 = value;
    }
    result = func_0022C8E0(flags, value);
    if (result < 0) {
        return result;
    }
    if (D_0029A808.installed) {
        for (i = 0; i < D_0029A808.voicestotal; i++) {
            CHANPUB* chan = &D_0029A808.chan[i];
            SNDfxlevel(chan->handle, bus, (&chan->progfxlevel)[bus]);
        }
    }
    return 0;
}
#endif
