#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"

// Retail has these bodies inside their callers as well as in functions of their own.
static inline void removerequest(int request)
{
    SNDSTREAMCHANNEL* stream = sndss.stream[request & 0xFF];
    int kept = 0;
    int i;

    for (i = 0; i < stream->numrequests; i++) {
        SNDSTREAMREQUEST* candidate = &stream->prequests[i];

        if (candidate->sndrequesthandle != request) {
            if (stream->parsingrequest == i) {
                stream->parsingrequest = kept;
            }
            stream->prequests[kept++] = *candidate;
        }
    }
    stream->numrequests--;
    if (stream->parsingrequest > stream->numrequests) {
        stream->parsingrequest--;
    }
}

static inline void startstream(SNDSTREAMCHANNEL* stream)
{
    stream->shandle = SNDPKTPLAY_start(stream->packetinstancehandle, &stream->cursf, &stream->cursa, &stream->po);
    stream->state = STREAMSTATE_PLAYING;
}

static inline int calcdatarate(SNDSAMPLEFORMAT* format)
{
    int channels = format->channels;
    int bytes = 0;
    int codec = format->samplerep;
    int rate = format->samplerate;

    rate *= channels;
    if (codec == SAMPLEREP_VAG) {
        bytes = 0x92;
    } else if (codec == SAMPLEREP_XA) {
        bytes = 0x88;
    } else if (codec == SAMPLEREP_MICROTALK) {
        bytes = 0x33;
    } else if (codec == SAMPLEREP_16BIT) {
        bytes = 0x200;
    } else if (codec == 0xE) {
        return channels * 12;
    } else if (codec == SAMPLEREP_MPEG) {
        return channels * 8;
    }
    return (rate * bytes) >> 8;
}

static inline void parsedata(SNDSTREAMCHANNEL* stream, void* chunk)
{
    SNDSTREAMREQUEST* request;
    SNDPACKET packet;
    int* words = static_cast<int*>(chunk);
    int* offsets;
    char* samples;
    int channels;
    int i;

    packet.numframes = words[2];
    channels = stream->cursf.channels;
    offsets = &words[3];
    samples = reinterpret_cast<char*>(&offsets[channels]);
    for (i = 0; i < stream->cursf.channels; i++) {
        packet.psamples[i] = samples + offsets[i];
    }
    request = &stream->prequests[stream->parsingrequest];
    if (packet.numframes == 0) {
        request->numchunks++;
        STREAM_release(stream->streamhandle, chunk);
        return;
    }
    // For SNDSTRMI_releasecallback: the word before the samples points at the chunk, and the chunk has the handle.
    offsets = static_cast<int*>(packet.psamples[0]); // the offsets' local is used again: it is retail's register
    offsets[-1] = reinterpret_cast<int>(chunk);
    words[0] = request->sndrequesthandle;
    request->outstandingframes += packet.numframes;
    request->numchunks++;
    request->lastpacket = SNDPKTPLAY_submit(stream->packetinstancehandle, &packet);
    if (request->firstpacket < 0) {
        request->firstpacket = request->lastpacket;
    }
}

static inline int isheld(SNDSTREAMCHANNEL* stream)
{
    SNDSTREAMREQUEST* request;
    unsigned int bytes;

    if (stream->parsingrequest >= stream->maxrequests) {
        return 0;
    }
    request = &stream->prequests[stream->parsingrequest];
    if (request->avgdatarate == 0) {
        return 0;
    }
    if (request->holdtime < 0) {
        return 1;
    }
    if (request->holdtime == 0) {
        return 0;
    }
    bytes = STREAM_gettable(stream->streamhandle);
    if (bytes > STREAM_MAXTIMEDBYTES) {
        bytes = STREAM_MAXTIMEDBYTES;
    }
    if (bytes * 1000 / request->avgdatarate >= static_cast<unsigned int>(request->holdtime)) {
    clear:
        request->holdtime = 0;
        return 0;
    }
    if (STREAM_state(stream->streamhandle) == STREAM_FULL) {
        goto clear;
    }
    return 1;
}

static inline int numcreated(void)
{
    int count = 0;
    int i;

    for (i = 0; i < 8; i++) {
        if (sndss.stream[i] != 0) {
            count++;
        }
    }
    return count;
}

static inline int queue(int handle, int holdtime, const char* name, int offset, int type)
{
    SNDSTREAMCHANNEL* stream;
    SNDSTREAMREQUEST* request;
    int id;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = getstream(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    if (stream->numrequests >= stream->maxrequests) {
        return SNDERR_QUEUEFULL;
    }
    if (type == STREAMSOURCE_FILE) {
        id = STREAM_queuefile(stream->streamhandle, name, offset, 0x6C454353); // up to the "SCEl" chunk
    } else if (type == STREAMSOURCE_MEM) {
        id = STREAM_queuemem(stream->streamhandle, const_cast<char*>(name), 0, 0x6C454353);
    } else {
        id = offset;
    }
    if (id == 0) {
        return -1;
    }
    SNDSYS_entercritical();
    request = &stream->prequests[stream->numrequests];
    request->streamrequestid = id;
    stream->lastsndrequesthandle += 0x100;
    if (stream->lastsndrequesthandle < 0) {
        stream->lastsndrequesthandle = 0;
    }
    request->sndrequesthandle = stream->lastsndrequesthandle | handle;
    request->holdtime = holdtime;
    stream->numrequests++;
    request->avgdatarate = 0;
    request->firstpacket = -1;
    request->lastpacket = -1;
    request->currentframe = 0;
    request->outstandingframes = 0;
    request->numchunks = 0;
    request->totalchunks = 0;
    SNDSYS_leavecritical();
    return request->sndrequesthandle;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_releasecallback);
#ifdef SKIP_ASM
// The packet player's callback for a packet it has finished with. The word before the frames points at their chunk,
// whose first byte then holds the stream's handle.
extern "C" void SNDSTRMI_releasecallback(void* frames)
{
    unsigned char* chunk = static_cast<unsigned char**>(frames)[-1];

    STREAM_release(sndss.stream[*chunk]->streamhandle, chunk);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_framescallback);
#ifdef SKIP_ASM
// The packet player's callback for frames it has played: counts them off the requests, and removes those that are done.
extern "C" void SNDSTRMI_framescallback(int chan, int frames)
{
    SNDSTREAMCHANNEL* stream = sndss.stream[sndss.packetstream[chan]];
    unsigned int played = frames;
    unsigned int extra = 0;

again: // a label and a goto, not a loop: retail hoists only the high half of &sndss
    {
        SNDSTREAMREQUEST* request = stream->prequests;
        if (request->outstandingframes < played) {
            extra = played - request->outstandingframes;
            played -= extra;
        }
        request->currentframe += played;
        request->outstandingframes -= played;
        if (request->currentframe >= request->totalframes) {
            removerequest(request->sndrequesthandle);
        }
        if (extra != 0) {
            played = extra;
            extra = 0;
            goto again;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parseheader);
#ifdef SKIP_ASM
// Reads a request's header chunk: the format, the attributes and the length, and passes its user data on. The stream
// restarts when the format or the attributes change; if it is playing, once it has run dry.
extern "C" int SNDSTRMI_parseheader(int handle, void* chunk)
{
    SNDSTREAMCHANNEL* stream = sndss.stream[handle];
    SNDSTREAMREQUEST* request = &stream->prequests[stream->parsingrequest];
    SNDUSERDATACBINFO info;
    unsigned int totalframes; // retail keeps only the first word of the description here
    int i = 0;
    int j;

    SNDI_patchtohdr(static_cast<char*>(chunk) + 8, &stream->newsf, &stream->newsa, reinterpret_cast<SNDSAMPLEDESC*>(&totalframes));
    request->totalframes = totalframes;
    while (stream->newsa.puserdata[i] != 0) {
        info.type = USERDATA_STREAM;
        info.pdata = stream->newsa.puserdata[i];
        info.size = stream->newsa.userdatasize[i];
        info.sndstrmrequest = request->sndrequesthandle;
        i++;
        for (j = 0; j < sndgs.numuserdataclients; j++) {
            sndgs.userdataclient[j](&info);
        }
    }
    STREAM_release(stream->streamhandle, chunk);
    request->avgdatarate = calcdatarate(&stream->newsf);
    if (memcmp(&stream->cursf, &stream->newsf, sizeof(SNDSAMPLEFORMAT)) != 0 ||
        memcmp(&stream->cursa, &stream->newsa, sizeof(SNDSAMPLEATTR)) != 0 || stream->newsa.ptsdata[0] != 0) {
        if (stream->cursf.samplerate != 0) {
            stream->state = STREAMSTATE_RESTART;
            return 0;
        }
        stream->cursf = stream->newsf;
        stream->cursa = stream->newsa;
        stream->newsa.ptsdata[0] = 0;
    }
    if (stream->state != STREAMSTATE_PLAYING) {
        startstream(stream);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsechunk);
#ifdef SKIP_ASM
// Handles one chunk of a stream's file; 0 when it was a header.
extern "C" int SNDSTRMI_parsechunk(int handle, void* chunk)
{
    SNDSTREAMCHANNEL* stream = sndss.stream[handle];
    int type = *static_cast<int*>(chunk);

    if (type == CHUNK_DATA) { // "SCDl", data
        parsedata(stream, chunk);
    } else if (type == CHUNK_HEADER) { // "SCHl", a header
        SNDSTRMI_parseheader(handle, chunk);
        return 0;
    } else if (type == CHUNK_END) { // "SCEl", the end
        STREAM_release(stream->streamhandle, chunk);
        stream->parsingrequest++;
    } else if (type == CHUNK_COUNT) { // "SCCl"
        STREAM_release(stream->streamhandle, chunk);
        stream->prequests[stream->parsingrequest].totalchunks = static_cast<int*>(chunk)[2];
    } else {
        STREAM_release(stream->streamhandle, chunk);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_service);
#ifdef SKIP_ASM
// The streams' server: restarts those that waited for a new format, and feeds the chunks that have arrived to the
// packet players that have room.
extern "C" void SNDSTRMI_service(void)
{
    int i;

    SNDSYS_entercritical();
    for (i = 0; i < 8; i++) {
        SNDSTREAMCHANNEL* stream = sndss.stream[i];
        int space;
        int more;

        if (stream == 0 || stream->numrequests == 0) {
            continue;
        }
        if (stream->state == STREAMSTATE_RESTART) {
            if (SNDPKTPLAY_framesoutstanding(stream->packetinstancehandle) > 0) {
                continue;
            }
            stream->cursf = stream->newsf;
            stream->cursa = stream->newsa;
            stream->newsa.ptsdata[0] = 0;
            SNDPKTPLAY_stop(stream->packetinstancehandle);
            startstream(stream);
        }
        if (isheld(stream)) {
            continue;
        }
        if (stream->state == STREAMSTATE_PLAYING) {
            space = SNDPKTPLAY_submitspace(stream->packetinstancehandle);
            if (space == 0) {
                continue;
            }
        } else {
            space = 10;
        }
        more = 0;
        do {
            void* chunk = STREAM_get(stream->streamhandle);

            space--;
            if (chunk != 0) {
                more = SNDSTRMI_parsechunk(i, chunk);
            }
        } while (more != 0 && space > 0);
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_create);
#ifdef SKIP_ASM
// Creates a stream in a buffer that holds the stream, its requests, the packet player and, unless it reads from a file
// stream's tap, a file stream of its own. Returns its handle; negative when that fails.
extern "C" int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size, int tap,
                               int fromtap)
{
    SNDSTREAMCHANNEL* stream;
    char* packetmem;
    int packetsize;
    int i;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    for (i = 0; i < 8; i++) {
        if (sndss.stream[i] == 0) {
            stream = static_cast<SNDSTREAMCHANNEL*>(buffer);
            buffer = stream + 1;
            size -= sizeof(SNDSTREAMCHANNEL);
            stream->prequests = static_cast<SNDSTREAMREQUEST*>(buffer);
            packetsize = requests * sizeof(SNDSTREAMREQUEST);
            buffer = static_cast<char*>(buffer) + packetsize;
            size -= packetsize;
            packetsize = SNDPKTPLAY_overhead(packets);
            packetmem = static_cast<char*>(buffer);
            buffer = static_cast<char*>(buffer) + packetsize;
            size -= packetsize;
            stream->packetinstancehandle = SNDPKTPLAY_create(SNDSTRMI_releasecallback, SNDSTRMI_framescallback,
                                                             packetmem, SNDPKTPLAY_overhead(packets));
            if (stream->packetinstancehandle >= 0) {
                goto made;
            }
            return stream->packetinstancehandle;
        }
    }
    return SNDERR_NONEFREE;
made:
    sndss.packetstream[stream->packetinstancehandle] = i;
    if (fromtap != 0) {
        stream->fromtap = 1;
        stream->streamhandle = tap;
    } else {
        stream->streamhandle = STREAM_create(requests + 2, 1, 1, buffer, size);
        stream->fromtap = 0;
        // Retail passes the file stream's handle here, not the sound stream's.
        SNDSTRM_setgreedylevel(stream->streamhandle, STREAM_buffersize(stream->streamhandle) / 3);
    }
    stream->lastsndrequesthandle = 0;
    stream->shandle = -1;
    stream->maxrequests = requests;
    stream->po = *opts;
    if (numcreated() == 0) {
        iSNDserveraddclient(SNDSTRMI_service);
        sndgs.streamrestore = reinterpret_cast<void (*)()>(SNDSTRMI_destroyall);
    }
    stream->newsa.ptsdata[0] = 0;
    sndss.stream[i] = stream;
    SNDSTRM_purge(i);
    return i;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_purge);
#ifdef SKIP_ASM
// Stops a stream and drops everything queued on it.
extern "C" int SNDSTRM_purge(int handle)
{
    SNDSTREAMCHANNEL* stream;
    int i;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = getstream(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    if (stream->shandle >= 0) {
        SNDPKTPLAY_stop(stream->packetinstancehandle);
    }
    stream->shandle = -1;
    if (stream->fromtap == 0) {
        STREAM_kill(stream->streamhandle);
    }
    if (stream->newsa.ptsdata[0] != 0) {
        for (i = 0; i < stream->newsf.channels; i++) {
            SNDMEMI_free(stream->newsa.ptsdata[i]);
        }
    }
    stream->numrequests = 0;
    stream->parsingrequest = 0;
    stream->state = STREAMSTATE_IDLE;
    SNDI_memclear(&stream->cursf, sizeof(SNDSAMPLEFORMAT));
    SNDI_memclear(&stream->newsf, sizeof(SNDSAMPLEFORMAT));
    SNDI_memclear(&stream->cursa, sizeof(SNDSAMPLEATTR));
    SNDI_memclear(&stream->newsa, sizeof(SNDSAMPLEATTR));
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_create);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size)
{
    return SNDSTRMI_create(opts, requests, packets, buffer, size, 0, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_destroy);
#ifdef SKIP_ASM
// Drops the stream's requests and frees its channel. The file stream goes too, unless the stream was made on a tap
// of somebody else's. The last one takes the streams' server away.
extern "C" int SNDSTRM_destroy(int handle)
{
    SNDSTREAMCHANNEL* stream;
    int fromtap;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    stream = getstream(handle);
    if (stream == 0) {
        return SNDERR_BADPARAM;
    }
    SNDSTRM_purge(handle);
    if (numcreated() == 1) {
        iSNDserverremoveclient(SNDSTRMI_service);
        sndgs.streamrestore = 0;
    }
    SNDPKTPLAY_destroy(stream->packetinstancehandle);
    fromtap = stream->fromtap;
    if (fromtap == 0) {
        STREAM_destroy(stream->streamhandle);
    }
    sndss.stream[handle] = 0;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_queuefile);
#ifdef SKIP_ASM
extern "C" int SNDSTRM_queuefile(int handle, int holdtime, const char* name, int offset)
{
    return queue(handle, holdtime, name, offset, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_queue);
#ifdef SKIP_ASM
// Queues a file (type 0), a block of memory (1) or a file stream's request (2, its id in offset) on a stream. Returns
// the request's handle; negative when that fails.
extern "C" int SNDSTRMI_queue(int handle, int holdtime, const char* name, int offset, int type)
{
    return queue(handle, holdtime, name, offset, type);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_getstreamptr);
#ifdef SKIP_ASM
extern "C" SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int handle)
{
    return getstream(handle);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_removerequest);
#ifdef SKIP_ASM
// Takes a request out of its stream's array, closing the gap it leaves.
extern "C" void SNDSTRMI_removerequest(int request)
{
    removerequest(request);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_calcdatarate);
#ifdef SKIP_ASM
// How many bytes a second a format takes, from the bytes that 256 frames of its codec take.
extern "C" int SNDSTRMI_calcdatarate(SNDSAMPLEFORMAT* format)
{
    return calcdatarate(format);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_destroyall);
#ifdef SKIP_ASM
extern "C" int SNDSTRMI_destroyall(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        SNDSTRM_destroy(i);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsecount);
#ifdef SKIP_ASM
// An "SCCl" chunk: its value goes to the request being parsed.
extern "C" void SNDSTRMI_parsecount(SNDSTREAMCHANNEL* stream, void* chunk)
{
    STREAM_release(stream->streamhandle, chunk);
    stream->prequests[stream->parsingrequest].totalchunks = static_cast<int*>(chunk)[2];
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsedata);
#ifdef SKIP_ASM
// Submits a data chunk to the packet player. The chunk has its length in frames, each channel's offset, then the
// samples.
extern "C" void SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream, void* chunk)
{
    parsedata(stream, chunk);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parseend);
#ifdef SKIP_ASM
// The end chunk: on to the next request.
extern "C" void SNDSTRMI_parseend(SNDSTREAMCHANNEL* stream, void* chunk)
{
    STREAM_release(stream->streamhandle, chunk);
    stream->parsingrequest++;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_isheld);
#ifdef SKIP_ASM
// Retail has the STREAM_state test laid out after the return 0. Tried one || condition, two nested forms and
// other return types for STREAM_state (bool scores higher but cannot hold the 2).
// Whether the request being parsed has to wait: until its hold time is buffered, or the file stream has nothing to add.
extern "C" int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream)
{
    return isheld(stream);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_numcreated);
#ifdef SKIP_ASM
extern "C" int SNDSTRMI_numcreated(void)
{
    return numcreated();
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
#endif

#ifdef SKIP_ASM
SNDSTREAMSTATE sndss = { { 0 } };
#endif
