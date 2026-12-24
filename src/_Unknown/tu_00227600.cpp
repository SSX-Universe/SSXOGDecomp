#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("_Unknown/tu_00227600", SNDSTRM_queuerequestid);
#ifdef SKIP_ASM
// Queues a request that the file stream already has.
extern "C" int SNDSTRM_queuerequestid(int handle, int holdtime, long id)
{
    return SNDSTRMI_queue(handle, holdtime, 0, id, 2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00227600", SNDSTRM_createtap);
#ifdef SKIP_ASM
// Creates a stream that takes its data from a file stream's tap.
extern "C" int SNDSTRM_createtap(int tap, SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size)
{
    return SNDSTRMI_create(opts, requests, packets, buffer, size, tap, 1);
}
#endif
