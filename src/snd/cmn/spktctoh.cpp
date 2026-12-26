#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#include "snd_internal.h"

#endif

INCLUDE_ASM("snd/cmn/spktctoh", SNDPKTPLAYI_voicetopackethandle);
#ifdef SKIP_ASM
// The slot whose stream has this handle, or -1.
extern "C" int SNDPKTPLAYI_voicetopackethandle(int handle)
{
    for (int i = 0; i < 8; i++) {
        if (sndpps[i] != 0 && SNDVOICEI_get(*reinterpret_cast<volatile int*>(sndpps[i])) == handle) {
            return i;
        }
    }
    return -1;
}
#endif
