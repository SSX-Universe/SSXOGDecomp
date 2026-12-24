#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstovrhd", SNDSTRM_overhead);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_overhead(int requests, int packets)
{
    int size = requests * sizeof(SNDSTREAMREQUEST) + sizeof(SNDSTREAMCHANNEL);

    size += SNDPKTPLAY_overhead(packets);
    size += STREAM_overhead(requests + 1, 1, 1);
    return size;
}
#endif

INCLUDE_ASM("snd/cmn/sstovrhd", SNDSTRM_overheadtap);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_overheadtap(int requests, int packets)
{
    int size = requests * sizeof(SNDSTREAMREQUEST) + sizeof(SNDSTREAMCHANNEL);

    size += SNDPKTPLAY_overhead(packets);
    return size;
}
#endif
