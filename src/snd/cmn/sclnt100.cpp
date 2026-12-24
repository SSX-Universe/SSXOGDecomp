#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sclnt100", SNDSYS_remove100hzclient);
#ifdef SKIP_ASM
extern "C" void SNDSYS_remove100hzclient(void (*client)(void))
{
    int i;
    if (D_0029A808.installed) {
        SNDSYS_entercritical();
        for (i = 0; i < D_0029A808.numserverclients100hz; i++) {
            if (D_0029A808.serverclient100hz[i] == client) {
                D_0029A808.numserverclients100hz--;
                for (; i < D_0029A808.numserverclients100hz; i++) {
                    D_0029A808.serverclient100hz[i] = D_0029A808.serverclient100hz[i + 1];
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
    if (D_0029A808.installed) {
        D_0029A808.serverclient100hz[D_0029A808.numserverclients100hz] = callback;
        D_0029A808.numserverclients100hz++;
    }
}
#endif
