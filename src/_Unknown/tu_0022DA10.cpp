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
    sndgs.serverclient[sndgs.numserverclients] = callback;
    sndgs.numserverclients++;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022DA10", iSNDserverremoveclient);
#ifdef SKIP_ASM
extern "C" void iSNDserverremoveclient(void (*client)(void))
{
    for (int i = 0; i < sndgs.numserverclients; i++) {
        if (sndgs.serverclient[i] == client) {
            sndgs.numserverclients--;
            for (; i < sndgs.numserverclients; i++) {
                sndgs.serverclient[i] = sndgs.serverclient[i + 1];
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022DA10", SNDI_validrendermode);
#ifdef SKIP_ASM
// 91.5%: retail keeps the address of the mode list in a register and sets the result up in another order
extern "C" int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    const unsigned char* globals = reinterpret_cast<const unsigned char*>(&sndgs);
    int result = 0;

    for (; *index < globals[0x2F]; (*index)++) {
        int kind = globals[0x30 + *index] & 0x1C;
        if (patch->rendermode & 0x1C) {
            result = patch->rendermode & kind;
            if (result == 0) {
                continue;
            }
        } else {
            result = kind;
        }
        int format = globals[0x30 + *index] & 0xE0;
        if (patch->rendermode & 0xE0) {
            int match = patch->rendermode & format;
            result |= match;
            if (match == 0) {
                result = 0;
                continue;
            }
        } else {
            result |= format;
        }
        if (patch->numchan != 1 && (result & 0xC0)) {
            result = 0;
            continue;
        }
        if (result != 0) {
            (*index)++;
            break;
        }
    }
    return result;
}
#endif
