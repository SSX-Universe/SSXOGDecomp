#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/sbremove", SNDbankremove);
#ifdef SKIP_ASM
// 95.9%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Unloads a bank (or every bank, for -1): stops its sounds, tells the user-data clients about each of its timbres
// and frees its memory. Returns 0, -8 for a bank that isn't loaded, or -10 when the library isn't installed.
extern "C" int SNDbankremove(int bank)
{
    BANKVER5* header;
    SNDIPATCHHEADER patch;
    void* cursor;
    int i;
    int more;

    if (!D_0029A808.installed) {
        return -10;
    }
    if (bank == -1) {
        for (i = 0; i < D_0029A808.sso.set.maxbanks; i++) {
            SNDbankremove(i);
        }
        return 0;
    }
    if (SNDBANKI_valid(bank) != 0) {
        return -8;
    }
    SNDSYS_entercritical();
    header = D_0029A808.banklist[bank].phdr;
    for (i = 0; i < D_0029A808.voicestotal; i++) {
        CHANPUB* chan = &D_0029A808.chan[i];
        if (chan->bhandle == bank) {
            SNDstop(chan->handle);
        }
    }
    for (i = 0; i < header->numpatches; i++) {
        cursor = SNDBANKI_getppatch(header, i);
        if (cursor != 0) {
            cursor = static_cast<char*>(cursor) + 4;
            do {
                more = SNDI_parsetimbre(&cursor, &patch);
                SNDBANKI_userdatacallback(&patch, 2);
            } while (more);
        }
    }
    if (D_0029A808.banklist[bank].Unknown04 != 0) {
        SNDPLATFORM_memfree(D_0029A808.banklist[bank].Unknown04);
    }
    D_0029A808.banklist[bank].locked = 0;
    D_0029A808.banklist[bank].phdr = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif
