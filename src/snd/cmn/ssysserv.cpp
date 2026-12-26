#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/ssysserv", SNDSYS_service);
#ifdef SKIP_ASM
extern "C" void SNDSYS_service(void)
{
    for (int i = 0; i < sndgs.numserverclients; i++) {
        sndgs.serverclient[i]();
    }
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserveraddclient);
#ifdef SKIP_ASM
extern "C" void iSNDserveraddclient(void (*callback)(void))
{
    sndgs.serverclient[sndgs.numserverclients] = callback;
    sndgs.numserverclients++;
}
#endif

INCLUDE_ASM("snd/cmn/ssysserv", iSNDserverremoveclient);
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
