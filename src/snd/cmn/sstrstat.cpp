#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/cmn/sstrstat", SNDSTRM_requeststatus);
#ifdef SKIP_ASM
// A stream request's state (0 not started, 1 waiting, 2 playing, 3 gone) and its times in milliseconds.
extern "C" int SNDSTRM_requeststatus(int handle, SNDREQUESTSTATUS* status)
{
    SNDSTREAMCHANNEL* stream;
    SNDSTREAMREQUEST* request;

    status->state = REQUESTSTATE_WAITING;
    status->currenttime = 0;
    status->timetoend = 0;
    status->timebuffered = 0;
    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    if (handle < 0) {
        return SNDERR_BADPARAM;
    }
    stream = SNDSTRMI_getstreamptr(handle & 0xFF);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    SNDSYS_entercritical();
    request = SNDSTRMI_getrequestptr(handle);
    if (request != 0) {
        if (request->firstpacket < 0) {
            status->state = REQUESTSTATE_WAITING;
        } else {
            unsigned int rate;

            if (stream->prequests == request) {
                status->state = REQUESTSTATE_PLAYING;
                rate = stream->cursf.samplerate;
            } else {
                status->state = REQUESTSTATE_QUEUED;
                rate = stream->newsf.samplerate;
            }
            status->currenttime = iSNDdivu64(iSNDmulu64(request->currentframe, 1000), rate);
            status->timetoend = iSNDdivu64(iSNDmulu64(request->totalframes - request->currentframe, 1000), rate);
            status->timebuffered = request->outstandingframes * 1000 / rate;
        }
    } else {
        status->state = REQUESTSTATE_FINISHED;
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
