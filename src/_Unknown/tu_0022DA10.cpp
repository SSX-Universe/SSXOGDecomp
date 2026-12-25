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
// Steps *index through the render modes of the sound options and returns the next one the patch can be played
// in (its players and speaker bits must agree with the patch's), 0 when there are no more.
extern "C" int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    int result = 0;

    while (*index < sndgs.sso.set.numrendermodes) {
        int kind = sndgs.sso.set.rendermode[*index] & 0x1C;
        if (patch->rendermode & 0x1C) {
            result = patch->rendermode & kind;
            if (result != 0) {
                goto kindOk;
            }
            goto next;
        } else {
            result = kind;
        }
    kindOk : {
        int format = sndgs.sso.set.rendermode[*index] & 0xE0;
        if (patch->rendermode & 0xE0) {
            int match = patch->rendermode & format;
            result |= match;
            if (match == 0) {
                result = 0;
                goto next;
            }
        } else {
            result |= format;
        }
    }
        if (patch->numchan != 1 && (result & 0xC0)) {
            result = 0;
            goto next;
        }
        if (result) {
            (*index)++;
            break;
        }
    next:
        (*index)++;
    }
    return result;
}

#endif
