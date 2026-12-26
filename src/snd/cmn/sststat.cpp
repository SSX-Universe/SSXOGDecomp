#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sststat", SNDSTRM_status);
#ifdef SKIP_ASM
// How many requests a stream has, the first one's handle, and how many milliseconds are buffered.
extern "C" int SNDSTRM_status(int handle, SNDSTREAMSTATUS* status)
{
    SNDSTREAMCHANNEL* stream;

    status->timebuffered = 0;
    status->currentrequest = 0;
    status->outstandingrequests = 0;
    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    SNDSYS_entercritical();
    status->outstandingrequests = stream->numrequests;
    if (stream->numrequests != 0) {
        status->currentrequest = stream->prequests->sndrequesthandle;
        if (stream->cursf.samplerate != 0) {
            status->timebuffered =
                SNDPKTPLAY_hardwareframesoutstanding(stream->packetinstancehandle) * 1000u / stream->cursf.samplerate;
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
