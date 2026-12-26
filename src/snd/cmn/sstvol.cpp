#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstvol", SNDSTRM_vol);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_vol(int handle, int volume)
{
    SNDSTREAMCHANNEL* stream;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    stream->po.vol = volume;
    SNDvol(stream->shandle, volume);
    return 0;
}
#endif
