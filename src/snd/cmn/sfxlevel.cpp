#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#include "snd_patch.h"

extern "C" int func_0022BD38(int key, int bus);
#endif

INCLUDE_ASM("snd/cmn/sfxlevel", SNDfxlevel);
#ifdef SKIP_ASM
// 98.0%: same logic, checked against the assembly; register choice and instruction order differ
// Sets the level a playing sound sends to an fx bus, on each of its channels.
extern "C" int SNDfxlevel(int handle, int bus, int value)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    int voice = SNDVOICEI_get(handle);

    if (voice >= 0) {
        int key = -1;
        while (iSNDpatchkey(voice, &key)) {
            (&D_0029A808.chan[key].progfxlevel)[bus] = value;
            SNDI_calcfxlevel(bus, key);
            func_0022BD38(key, bus);
        }
    }
    SNDSYS_leavecritical();
    return voice;
}
#endif
