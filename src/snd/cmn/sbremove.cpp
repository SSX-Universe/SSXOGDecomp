#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/sbremove", SNDbankremove);
#ifdef SKIP_ASM
// Unloads a bank (or every bank, for -1): stops its sounds, tells the user-data clients about each of its timbres
// and frees its memory. Returns 0, -8 for a bank that isn't loaded, or -10 when the library isn't installed.
extern "C" int SNDbankremove(int bank)
{
    BANKVER5* header;
    SNDIPATCHHEADER patch;
    void* cursor;
    int i;
    int more;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    if (bank == -1) {
        for (i = 0; i < sndgs.sso.set.maxbanks; i++) {
            SNDbankremove(i);
        }
        return 0;
    }
    if (SNDBANKI_valid(bank) != 0) {
        return SNDERR_BADPARAM;
    }
    SNDSYS_entercritical();
    header = sndgs.banklist[bank].phdr;
    for (i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];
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
                SNDBANKI_userdatacallback(&patch, USERDATA_BANKREMOVED);
            } while (more);
        }
    }
    if (sndgs.banklist[bank].pspumem != 0) {
        SNDPLATFORM_memfree(sndgs.banklist[bank].pspumem);
    }
    sndgs.banklist[bank].phdr = 0;
    sndgs.banklist[bank].locked = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif
