#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#include "snd2.h"
#endif

INCLUDE_ASM("snd/cmn/sstpmult", SNDSTRM_pitchmult);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_pitchmult(int handle, int pitch)
{
    SNDSTREAMCHANNEL* stream;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    stream->po.pitchmult = pitch;
    SNDpitchmult(stream->shandle, pitch);
    return 0;
}
#endif
