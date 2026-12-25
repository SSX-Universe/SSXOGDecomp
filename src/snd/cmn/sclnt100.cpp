#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_remove100hzclient);
#ifdef SKIP_ASM
extern "C" void SNDSYS_remove100hzclient(void (*client)(void))
{
    int i;
    if (sndgs.installed) {
        SNDSYS_entercritical();
        for (i = 0; i < sndgs.numserverclients100hz; i++) {
            if (sndgs.serverclient100hz[i] == client) {
                sndgs.numserverclients100hz--;
                for (; i < sndgs.numserverclients100hz; i++) {
                    sndgs.serverclient100hz[i] = sndgs.serverclient100hz[i + 1];
                }
                break;
            }
        }
        SNDSYS_leavecritical();
    }
}
#endif

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_add100hzclient);
#ifdef SKIP_ASM
extern "C" void SNDSYS_add100hzclient(void (*callback)(void))
{
    if (sndgs.installed) {
        sndgs.serverclient100hz[sndgs.numserverclients100hz] = callback;
        sndgs.numserverclients100hz++;
    }
}
#endif
