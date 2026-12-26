#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstsetgl", SNDSTRM_setgreedylevel);
#ifdef SKIP_ASM
// Sets the greedy level of a stream's file stream.
extern "C" int SNDSTRM_setgreedylevel(int handle, int level)
{
    SNDSTREAMCHANNEL* stream;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    STREAM_setgreedylevel(stream->streamhandle, level);
    return 0;
}
#endif
