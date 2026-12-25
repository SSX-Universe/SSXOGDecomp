#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sststat", SNDSTRM_status);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_status(int handle, SNDSTREAMSTATUS* status)
{
    SNDSTREAMCHANNEL* stream;

    status->timebuffered = 0;
    status->currentrequest = 0;
    status->outstandingrequests = 0;
    if (!D_0029A808.installed) {
        return -10;
    }
    stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    SNDSYS_entercritical();
    status->outstandingrequests = stream->Unknown16;
    if (stream->Unknown16 != 0) {
        status->currentrequest = stream->Unknown00->sndrequesthandle;
        if (stream->cursf.samplerate != 0) {
            status->timebuffered =
                SNDPKTPLAY_hardwareframesoutstanding(stream->packetinstancehandle) * 1000u / stream->cursf.samplerate;
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
