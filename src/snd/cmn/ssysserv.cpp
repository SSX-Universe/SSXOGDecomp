#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/ssysserv", SNDSYS_service);
#ifdef SKIP_ASM
extern "C" void SNDSYS_service(void)
{
    for (int i = 0; i < D_0029A808.numserverclients; i++) {
        D_0029A808.serverclient[i]();
    }
}
#endif
