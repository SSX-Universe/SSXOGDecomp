#include "common.h"

#ifdef SKIP_ASM
#include "snd_stream.h"
#include "snd_patch.h"
#include "snd_voice.h"

// A queued packet (0x10 bytes).
struct SNDPACKETENTRY {
    /* 0x0 */ int handle;
    /* 0x4 */ int numframes;
    /* 0x8 */ void* psamples[2];
};

// A packet player: plays the packets submitted to it as one sound. Its memory holds the queue too.
struct SNDPACKETCHAN {
    /* 0x00 */ volatile int shandle;
    /* 0x04 */ int lastpackethandle;
    /* 0x08 */ volatile short playpacket[2];
    /* 0x0C */ volatile short outstandingpackets[2];
    /* 0x10 */ short maxpackets;
    /* 0x12 */ signed char masterpacketchan;
    /* 0x13 */ volatile unsigned char pending; // the master channel still has a packet to finish
    /* 0x14 */ volatile short releasepacket;
    /* 0x16 */ short submitpacket;
    /* 0x18 */ volatile int totalframes;
    /* 0x1C */ volatile int outstandingframes;
    /* 0x20 */ void* pplatformmem;
    /* 0x24 */ void (*preleasefunc)(void* frames);
    /* 0x28 */ void (*pframesfunc)(int chan, int frames);
    /* 0x2C */ SNDSAMPLEFORMAT sampleformat;
    /* 0x30 */ void* ptsdata[2];
    /* 0x38 */ SNDPACKETENTRY pe[1];
};

extern SNDPACKETCHAN* D_002A1B10[8];

extern "C" {
int func_00233F78(void);                     // the platform's part of a packet player's memory
int func_00233F80(int channel, void* mem);   // sets it up
int func_00233F88(int channel, int voice, int rendermode, int timemult, int pad2, int lowpass, int highpass,
                  SNDSAMPLEFORMAT* format, unsigned short* azimuth, void** ptsdata); // starts it
void func_00234160(int channel);             // and takes it down
int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end);
int SNDPKTPLAYI_gethighchannel(int key, int numchan);
int SNDPKTPLAYI_overhead(int packets);
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDBANKI_getppatch);
#ifdef SKIP_ASM
// 45.7%: registers and instruction order (behaviour_diff.py lists no difference)
extern "C" void* SNDBANKI_getppatch(BANKVER5* header, int patch)
{
    if (patch < header->numpatches && header->patch[patch] != 0) {
        return reinterpret_cast<char*>(&header->patch[patch]) + header->patch[patch];
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_start);
#ifdef SKIP_ASM
// 78.0%: retail inlines, unrolls or names some calls differently; registers and order differ too
// Sets a voice up for the player's packets and starts it, trying each render mode until one plays.
// Returns the sound's handle, or a negative error.
extern "C" int SNDPKTPLAY_start(int channel, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDPLAYOPTS* options)
{
    SNDIPATCHHEADER patch;
    int first;
    int end;
    int handle;
    int index;
    int rendermode;
    int i;
    int numchan;

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDPACKETCHAN* pc = D_002A1B10[channel];

    numchan = format->channels;
    SNDSYS_entercritical();
    patch.rendermode = attr->rendermode;
    patch.numchan = format->channels;
    index = 0;
    pc->sampleformat = *format;
    pc->lastpackethandle = 0;
    pc->totalframes = 0;
    pc->outstandingframes = 0;
    pc->submitpacket = 0;
    pc->releasepacket = 0;
    pc->pending = 1;
    for (i = 0; i < pc->sampleformat.channels; i++) {
        pc->outstandingpackets[i] = 0;
        pc->playpacket[i] = 0;
        pc->ptsdata[i] = attr->ptsdata[i];
    }
    while ((rendermode = SNDI_validrendermode(&index, &patch)) != 0) {
        SNDPLATFORM_getvoicerange(rendermode, &first, &end);
        int voice = SNDVOICEI_alloc(numchan, 0x65, &handle, first, end);
        if (voice < 0) {
            pc->shandle = -9;
            continue;
        }
        pc->shandle = handle;
        pc->masterpacketchan = SNDPKTPLAYI_gethighchannel(voice, format->channels);
        CHANPUB* chan = &D_0029A808.chan[voice];
        chan->azimuth = options->Unknown03 != 0 ? options->azimuth
                                                : static_cast<unsigned short>((options->Unknown04 - 0x40) << 8);
        chan->bhandle = -1;
        chan->fadePer100Hz = 0;
        chan->initialdetune = *reinterpret_cast<unsigned short*>(attr);
        chan->progpitch = options->pitchmult;
        chan->programmedVol = options->vol << 16;
        chan->envduration = 0x7FFFFFFF;
        chan->envvol = 0x7F0000;
        chan->envpertick = 0;
        chan->builtinvol = reinterpret_cast<signed char*>(attr)[3];
        chan->builtinpan = reinterpret_cast<signed char*>(attr)[4];
        chan->numenvelopes = 1;
        chan->pitchbend = options->bend;
        chan->curenvelope = 0;
        chan->releaseenvelope = 0;
        chan->panmult = 1;
        chan->Unknown40 = attr->fxlevel0;
        chan->progfxlevel = options->fxlevel0;
        chan->bendrange = attr->bendrange * 100;
        chan->patchkey = 0;
        chan->ismaster = 0;
        chan->paenvelope = 0;
        chan->progpan = options->Unknown04;
        chan->pvoltable = 0;
        chan->detunepitch = 0;
        chan->pbendtable = 0;
        chan->pvollfo = 0;
        chan->ppitchlfo = 0;
        iSNDcalcpitch(voice);
        iSNDcalcvol(voice);
        SNDI_calcfxlevel(0, voice);
        int error = func_00233F88(channel, voice, rendermode, options->timemult, options->pad2,
                                  options->lowpasscutoff, options->highpasscutoff, format, attr->azimuth,
                                  attr->ptsdata);
        if (error >= 0) {
            break;
        }
        for (i = 0; i < numchan; i++) {
            SNDVOICEI_free(D_0029A808.chan[voice].voices[i]);
        }
        pc->shandle = error;
    }
    SNDSYS_leavecritical();
    return pc->shandle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submit);
#ifdef SKIP_ASM
// 71.2%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Queues a packet. Returns its handle, or -13 when the queue is full.
extern "C" int SNDPKTPLAY_submit(int chan, SNDPACKET* packet)
{
    int handle;

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDPACKETCHAN* pc = D_002A1B10[chan];

    SNDSYS_entercritical();
    if (pc->outstandingpackets[0] >= pc->maxpackets - 1) {
        handle = -13;
    } else {
        SNDPACKETENTRY* pe = &pc->pe[pc->submitpacket];
        pe->numframes = packet->numframes;
        pe->handle = pc->lastpackethandle;
        for (int i = 0; i < pc->sampleformat.channels; i++) {
            pe->psamples[i] = packet->psamples[i];
            pc->outstandingpackets[i]++;
        }
        pc->totalframes += packet->numframes;
        handle = pc->lastpackethandle;
        pc->lastpackethandle++;
        pc->submitpacket++;
        pc->pending = 1;
        if (pc->submitpacket >= pc->maxpackets) {
            pc->submitpacket = 0;
        }
    }
    SNDSYS_leavecritical();
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_get);
#ifdef SKIP_ASM
// 85.6%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Gives the platform channel its next packet's samples and length, 0 when nothing is queued. The master channel also
// releases the packet it has finished with.
extern "C" void* SNDPKTPLAYI_get(int chan, int platchan, int* numframes)
{
    SNDPACKETCHAN* pc = D_002A1B10[chan];

    if (pc->outstandingpackets[platchan] == 0) {
        if (platchan == pc->masterpacketchan && pc->pending == 0 && pc->playpacket[platchan] != pc->releasepacket) {
            SNDPACKETENTRY* old = &pc->pe[pc->releasepacket];
            if (pc->preleasefunc != 0) {
                pc->preleasefunc(old->psamples[0]);
            }
            pc->releasepacket++;
            if (pc->releasepacket >= pc->maxpackets) {
                pc->releasepacket = 0;
            }
        }
        return 0;
    }
    SNDPACKETENTRY* pe = &pc->pe[pc->playpacket[platchan]];
    *numframes = pe->numframes;
    if (platchan == pc->masterpacketchan) {
        if (pc->playpacket[platchan] != pc->releasepacket) {
            SNDPACKETENTRY* old = &pc->pe[pc->releasepacket];
            if (pc->preleasefunc != 0) {
                pc->preleasefunc(old->psamples[0]);
            }
            pc->releasepacket++;
            if (pc->releasepacket >= pc->maxpackets) {
                pc->releasepacket = 0;
            }
        }
        pc->totalframes -= pe->numframes;
        pc->outstandingframes += pe->numframes;
    }
    pc->playpacket[platchan]++;
    if (pc->playpacket[platchan] >= pc->maxpackets) {
        pc->playpacket[platchan] = 0;
    }
    pc->outstandingpackets[platchan]--;
    if (pc->outstandingpackets[platchan] == 0 && platchan == pc->masterpacketchan) {
        pc->pending = 0;
    }
    return pe->psamples[platchan];
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_overhead);
#ifdef SKIP_ASM
// 61.2%: retail inlines, unrolls or names some calls differently; registers and order differ too
extern "C" int SNDPKTPLAY_overhead(int packets)
{
    return SNDPKTPLAYI_overhead(packets) + func_00233F78();
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_create);
#ifdef SKIP_ASM
// 64.6%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Sets a packet player up in the caller's memory: the platform's part, then this one and its queue.
extern "C" int SNDPKTPLAY_create(void (*preleasefunc)(void* frames), void (*pframesfunc)(int chan, int frames),
                                 void* mem, int memsize)
{
    int handle;

    if (!D_0029A808.installed) {
        return -10;
    }
    for (handle = 0; handle < 8; handle++) {
        if (D_002A1B10[handle] == 0) {
            if (func_00233F80(handle, mem) < 0) {
                return -6;
            }
            void* platformmem = mem;
            mem = static_cast<char*>(mem) + func_00233F78();
            memsize -= func_00233F78();
            SNDPACKETCHAN* pc = static_cast<SNDPACKETCHAN*>(mem);
            pc->pplatformmem = platformmem;
            pc->maxpackets = static_cast<unsigned int>(memsize - 0x48) >> 4;
            pc->shandle = -1;
            pc->preleasefunc = preleasefunc;
            pc->pframesfunc = pframesfunc;
            D_002A1B10[handle] = pc;
            return handle;
        }
    }
    return -9;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_destroy);
#ifdef SKIP_ASM
extern "C" int SNDPKTPLAY_destroy(int chan)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    func_00234160(chan);
    D_002A1B10[chan] = 0;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_stop);
#ifdef SKIP_ASM
extern "C" int SNDPKTPLAY_stop(int chan)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    SNDPACKETCHAN* pc = D_002A1B10[chan];

    SNDSYS_entercritical();
    SNDstop(pc->shandle);
    pc->shandle = -1;
    for (int i = 0; i < pc->sampleformat.channels; i++) {
        if (pc->ptsdata[i] != 0) {
            SNDMEMI_free(pc->ptsdata[i]);
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_purge);
#ifdef SKIP_ASM
extern "C" int SNDPKTPLAY_purge(int chan, int first, int last)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submitspace);
#ifdef SKIP_ASM
// 79.2%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// How many more packets can be submitted.
extern "C" int SNDPKTPLAY_submitspace(int chan)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    SNDPACKETCHAN* pc = D_002A1B10[chan];
    return pc->maxpackets - pc->outstandingpackets[0] - 1;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_framesoutstanding);
#ifdef SKIP_ASM
extern "C" int SNDPKTPLAY_framesoutstanding(int chan)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    int frames = D_002A1B10[chan]->totalframes + D_002A1B10[chan]->outstandingframes;
    SNDSYS_leavecritical();
    return frames;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", func_0022E820);
#ifdef SKIP_ASM
extern "C" int func_0022E820(int chan)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    return D_002A1B10[chan]->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_hardwareframesoutstanding);
#ifdef SKIP_ASM
extern "C" int SNDPKTPLAY_hardwareframesoutstanding(int chan)
{
    return D_002A1B10[chan]->totalframes + D_002A1B10[chan]->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_freeframes);
#ifdef SKIP_ASM
// 85.0%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// The platform played frames: counted, and passed to pframesfunc, for the master channel only.
extern "C" void SNDPKTPLAYI_freeframes(int chan, int platchan, int frames)
{
    SNDPACKETCHAN* pc = D_002A1B10[chan];

    if (platchan == pc->masterpacketchan) {
        pc->outstandingframes -= frames;
        if (pc->pframesfunc != 0) {
            pc->pframesfunc(chan, frames);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_gethighchannel);
#ifdef SKIP_ASM
extern "C" int SNDPKTPLAYI_gethighchannel(int key, int numchan)
{
    int high = -1;
    int index = -1;

    for (int i = 0; i < numchan; i++) {
        if (D_0029A808.chan[key].voices[i] > high) {
            high = D_0029A808.chan[key].voices[i];
            index = i;
        }
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_overhead);
#ifdef SKIP_ASM
extern "C" int SNDPKTPLAYI_overhead(int packets)
{
    return packets * 0x10 + 0x48;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDSTRMI_getrequestptr);
#ifdef SKIP_ASM
extern "C" SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int request)
{
    if (request >= 0) {
        SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(request & 0xFF);

        if (stream != 0) {
            for (int i = 0; i < stream->Unknown16; i++) {
                if (stream->Unknown00[i].sndrequesthandle == request) {
                    return &stream->Unknown00[i];
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", func_0022E9E0);
#ifdef SKIP_ASM
// Replaces whatever the stream has queued with a file.
extern "C" int func_0022E9E0(int stream, int holdtime, const char* name, int offset)
{
    SNDSTRM_purge(stream);
    return SNDSTRM_queuefile(stream, holdtime, name, offset);
}
#endif
