#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbplay", SNDBANK_play);
#ifdef SKIP_ASM
extern "C" int SNDBANK_play(int bank, int patch, SNDPLAYOPTS* opts)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    if (SNDBANKI_valid(bank) < 0) {
        return -8;
    }
    BANKVER5* header = D_0029A808.banklist[bank].phdr;
    if (patch < 0 || patch >= header->numpatches) {
        return -8;
    }
    return SNDBANKI_playpatch(header, SNDBANKI_getppatch(header, patch), bank, patch, opts);
}
#endif
