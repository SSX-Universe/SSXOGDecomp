#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sst3dpos", SNDSTRM_setazimuth);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_setazimuth(int handle, int azimuth, int elevation)
{
    SNDSTREAMCHANNEL* stream;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    stream->po.use3dpos = 1;
    stream->po.azimuth = azimuth;
    stream->po.elevation = elevation;
    SND3dpos(stream->shandle, azimuth, elevation);
    return 0;
}
#endif
