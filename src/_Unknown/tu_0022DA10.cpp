#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#include "snd_patch.h"
#include "snd_stream.h"
#endif

INCLUDE_ASM("_Unknown/tu_0022DA10", iSNDserveraddclient);
#ifdef SKIP_ASM
extern "C" void iSNDserveraddclient(void (*callback)(void))
{
    D_0029A808.serverclient[D_0029A808.numserverclients] = callback;
    D_0029A808.numserverclients++;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022DA10", iSNDserverremoveclient);
#ifdef SKIP_ASM
extern "C" void iSNDserverremoveclient(void (*client)(void))
{
    for (int i = 0; i < D_0029A808.numserverclients; i++) {
        if (D_0029A808.serverclient[i] == client) {
            D_0029A808.numserverclients--;
            for (; i < D_0029A808.numserverclients; i++) {
                D_0029A808.serverclient[i] = D_0029A808.serverclient[i + 1];
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022DA10", SNDI_validrendermode);
#ifdef SKIP_ASM
// 39.9%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Finds the next output that can play the patch's render mode, from *index on: returns the mode to use there, 0 when
// there is none. Bits 2-4 and 5-7 of a mode are two groups that must each be shared, where the patch asks for them.
extern "C" int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    const unsigned char* globals = reinterpret_cast<const unsigned char*>(&D_0029A808);
    int mode = 0;

    while (*index < globals[0x2F]) {
        int output = globals[0x30 + *index];
        int wanted = patch->rendermode;

        if (wanted & 0x1C) {
            mode = wanted & output & 0x1C;
            if (mode == 0) {
                (*index)++;
                continue;
            }
        } else {
            mode = output & 0x1C;
        }
        if (wanted & 0xE0) {
            if ((wanted & output & 0xE0) == 0) {
                mode = 0;
                (*index)++;
                continue;
            }
            mode |= wanted & output & 0xE0;
        } else {
            mode |= output & 0xE0;
        }
        if (patch->numchan != 1 && (mode & 0xC0)) {
            mode = 0;
        }
        (*index)++;
        if (mode != 0) {
            break;
        }
    }
    return mode;
}
#endif
