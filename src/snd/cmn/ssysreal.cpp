#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

extern int systaskadded[]; // whether SNDREAL_systemtask is added yet
extern "C" void SYNCTASK_add(int (*task)(void), int, int);
extern "C" int SNDREAL_systemtask(void);
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDSYS_inited);
#ifdef SKIP_ASM
extern "C" int SNDSYS_inited(void)
{
    return sndgs.installed;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDSYS_vectortoreal);
#ifdef SKIP_ASM
extern "C" int SNDSYS_vectortoreal(void)
{
    if (systaskadded[0] == 0) {
        SYNCTASK_add(SNDREAL_systemtask, 0, 1);
        systaskadded[0] = 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDREAL_systemtask);
#ifdef SKIP_ASM
// The task SNDSYS_vectortoreal adds: runs the sound system's server clients.
extern "C" int SNDREAL_systemtask(void)
{
    SNDSYS_service();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDREAL_abortmsg);
#ifdef SKIP_ASM
extern "C" void SNDREAL_abortmsg(void)
{
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int systaskadded[2] = { 0 };
#endif
