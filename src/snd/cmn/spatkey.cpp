#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/spatkey", iSNDpatchkey);
#ifdef SKIP_ASM
// Steps key over the voices of the patch that voice belongs to; 0 after the last.
extern "C" int iSNDpatchkey(int voice, int* key)
{
    CHANPUB* first = sndgs.chan + voice;
    int patchkey = first->patchkey;

    if (patchkey != 0) {
        for (++*key; *key < sndgs.voicestotal; ++*key) {
            CHANPUB* chan = &sndgs.chan[*key];

            if (chan->patchkey == patchkey && chan->status == CHANSTATUS_PLAYING && chan->handle >= 0) {
                return 1;
            }
        }
    } else if (*key < 0) {
        *key = voice;
        return 1;
    }
    return 0;
}
#endif
