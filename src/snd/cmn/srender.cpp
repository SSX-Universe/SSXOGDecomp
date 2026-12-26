#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/srender", SNDI_validrendermode);
#ifdef SKIP_ASM
// Steps *index through the render modes of the sound options and returns the next one the patch can be played
// in (its players and speaker bits must agree with the patch's), 0 when there are no more.
extern "C" int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    int result = 0;

    while (*index < sndgs.sso.set.numrendermodes) {
        int kind = sndgs.sso.set.rendermode[*index] & RENDERMODE_PLAYERS;
        if (patch->rendermode & RENDERMODE_PLAYERS) {
            result = patch->rendermode & kind;
            if (result != 0) {
                goto kindOk;
            }
            goto next;
        } else {
            result = kind;
        }
    kindOk : {
        int format = sndgs.sso.set.rendermode[*index] & RENDERMODE_SPEAKERS;
        if (patch->rendermode & RENDERMODE_SPEAKERS) {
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
