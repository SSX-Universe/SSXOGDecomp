#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstqreqi", SNDSTRM_queuerequestid);
#ifdef SKIP_ASM
// Queues a request that the file stream already has.
extern "C" int SNDSTRM_queuerequestid(int handle, int holdtime, long id)
{
    return SNDSTRMI_queue(handle, holdtime, 0, id, STREAMSOURCE_REQUEST);
}
#endif
