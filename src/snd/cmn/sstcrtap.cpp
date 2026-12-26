#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstcrtap", SNDSTRM_createtap);
#ifdef SKIP_ASM
// Creates a stream that takes its data from a file stream's tap.
extern "C" int SNDSTRM_createtap(int tap, SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size)
{
    return SNDSTRMI_create(opts, requests, packets, buffer, size, tap, 1);
}
#endif
