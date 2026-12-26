#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"

extern int* sndpps[8]; // the packet players: each starts with its sound's handle
#endif

INCLUDE_ASM("snd/cmn/spktctoh", SNDPKTPLAYI_voicetopackethandle);
#ifdef SKIP_ASM
// The slot whose stream has this handle, or -1.
extern "C" int SNDPKTPLAYI_voicetopackethandle(int handle)
{
    for (int i = 0; i < 8; i++) {
        if (sndpps[i] != 0 && SNDVOICEI_get(*static_cast<volatile int*>(sndpps[i])) == handle) {
            return i;
        }
    }
    return -1;
}
#endif
