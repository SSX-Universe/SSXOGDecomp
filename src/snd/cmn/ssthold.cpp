#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/ssthold", SNDSTRM_modifyhold);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_modifyhold(int handle, int hold)
{
    int result = -8;
    SNDSTREAMREQUEST* request;

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    request = SNDSTRMI_getrequestptr(handle);
    if (request != 0) {
        request->holdtime = hold;
        result = 0;
    }
    SNDSYS_leavecritical();
    return result;
}
#endif
