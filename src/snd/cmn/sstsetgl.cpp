#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstsetgl", SNDSTRM_setgreedylevel);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_setgreedylevel(int handle, int level)
{
    SNDSTREAMCHANNEL* stream;

    if (!D_0029A808.installed) {
        return -10;
    }
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    STREAM_setgreedylevel(stream->streamhandle, level);
    return 0;
}
#endif
