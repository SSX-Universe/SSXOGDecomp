#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/ssthold", SNDSTRM_modifyhold);
#ifdef SKIP_ASM
// Changes the hold time of a request.
extern "C" int SNDSTRM_modifyhold(int handle, int hold)
{
    int result = SNDERR_BADPARAM;
    SNDSTREAMREQUEST* request;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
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
