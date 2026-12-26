#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#include "snd2.h"
#endif

INCLUDE_ASM("snd/cmn/sstautov", SNDSTRM_autovol);
#ifdef SKIP_ASM
// Fades a stream to a volume over fadetime milliseconds.
extern "C" int SNDSTRM_autovol(int handle, int fadetime, int volume)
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
    SNDautovol(stream->shandle, fadetime / 10, volume);
    return 0;
}
#endif
