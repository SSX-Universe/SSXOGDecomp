#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

extern int D_0029A7B8[]; // whether SNDREAL_systemtask is added yet
extern "C" void func_0023E6E0(int (*task)(void), int, int); // REAL's SYNCTASK_add
extern "C" int SNDREAL_systemtask(void);
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDSYS_inited);
#ifdef SKIP_ASM
extern "C" int SNDSYS_inited(void)
{
    return D_0029A808.installed;
}
#endif

INCLUDE_ASM("snd/cmn/ssysreal", SNDSYS_vectortoreal);
#ifdef SKIP_ASM
extern "C" int SNDSYS_vectortoreal(void)
{
    if (D_0029A7B8[0] == 0) {
        func_0023E6E0(SNDREAL_systemtask, 0, 1);
        D_0029A7B8[0] = 1;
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

INCLUDE_ASM("snd/cmn/ssysreal", func_00224D38);
#ifdef SKIP_ASM
extern "C" void func_00224D38(void)
{
}
#endif
