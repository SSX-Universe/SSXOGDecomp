#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("_Unknown/tu_00228A10", SNDover);
#ifdef SKIP_ASM
extern "C" int SNDover(int handle)
{
    int voice;

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    voice = SNDVOICEI_get(handle) < 0;
    SNDSYS_leavecritical();
    return voice;
}
#endif
