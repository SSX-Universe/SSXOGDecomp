#ifndef SND_STREAM_H
#define SND_STREAM_H

#include "snd_internal.h"
#include "snd.h"

// The sound library's streams (snd/cmn/sst*.cpp) and what they use: the packet player and REAL's file streams.

#define memcmp libc__memcmp

struct SNDSAMPLEFORMAT {
    /* 0x0 */ unsigned short samplerate;
    /* 0x2 */ unsigned char channels;
    /* 0x3 */ unsigned char samplerep; // the codec
};

// Sample attributes (0x40 bytes in this game).
struct SNDSAMPLEATTR {
    /* 0x00 */ short detune;
    /* 0x02 */ unsigned char priority;
    /* 0x03 */ signed char vol;
    /* 0x04 */ signed char pan;
    /* 0x05 */ signed char fxlevel0;
    /* 0x06 */ signed char bendrange;
    /* 0x07 */ unsigned char platformver;
    /* 0x08 */ unsigned char rendermode;
    /* 0x09 */ char Unknown09[3];
    /* 0x0C */ unsigned short azimuth[2];
    /* 0x10 */ void* ptsdata[2];
    /* 0x18 */ int tsdatasize[2];
    /* 0x20 */ void* puserdata[4];
    /* 0x30 */ int userdatasize[4];
};

struct SNDSAMPLEDESC {
    /* 0x0 */ unsigned int totalframes;
    /* 0x4 */ void* psamples[6];
};

struct SNDPACKET {
    /* 0x00 */ SNDSAMPLEFORMAT ssf;
    /* 0x04 */ int numframes;
    /* 0x08 */ int sizeofsamples;
    /* 0x0C */ void* psamples[4];
};

// SNDSTREAMCHANNEL::state. Descriptive names.
#define STREAMSTATE_IDLE 0
#define STREAMSTATE_PLAYING 1
#define STREAMSTATE_RESTART 2 // the next request has another format: starts again once this one has played

// A queued stream request (0x2C bytes).
struct SNDSTREAMREQUEST {
    /* 0x00 */ volatile int streamrequestid;  // the file stream's request
    /* 0x04 */ volatile int sndrequesthandle; // the low byte is the stream
    /* 0x08 */ volatile int firstpacket;        // the first packet submitted, -1 before that
    /* 0x0C */ volatile int lastpacket;         // the last one
    /* 0x10 */ volatile unsigned int avgdatarate; // bytes a second
    /* 0x14 */ volatile unsigned int currentframe;
    /* 0x18 */ volatile unsigned int totalframes;
    /* 0x1C */ volatile unsigned int outstandingframes;
    /* 0x20 */ volatile int numchunks;  // the data chunks parsed
    /* 0x24 */ volatile int totalchunks;  // the value of the request's SCCl chunk
    /* 0x28 */ volatile short holdtime; // plays once this many milliseconds are buffered; negative: held
    /* 0x2A */ char Unknown2A[2];
};

// A stream (0xBC bytes, its requests follow).
struct SNDSTREAMCHANNEL {
    /* 0x00 */ SNDSTREAMREQUEST* prequests;       // the requests, in the order they play
    /* 0x04 */ int streamhandle;                  // the file stream, or its tap
    /* 0x08 */ volatile int shandle;              // the sound, -1 before it starts
    /* 0x0C */ volatile int packetinstancehandle; // the packet player
    /* 0x10 */ volatile int lastsndrequesthandle;
    /* 0x14 */ volatile signed char state;     // 1 playing, 2 waiting to restart with a new format
    /* 0x15 */ volatile signed char maxrequests; // how many requests there is room for
    /* 0x16 */ volatile signed char numrequests; // how many there are
    /* 0x17 */ volatile signed char parsingrequest; // the index of the one being parsed
    /* 0x18 */ volatile signed char fromtap;   // the file stream isn't this one's to destroy
    /* 0x19 */ char Unknown19[3];
    /* 0x1C */ SNDSAMPLEFORMAT cursf;
    /* 0x20 */ SNDSAMPLEFORMAT newsf;
    /* 0x24 */ SNDSAMPLEATTR cursa;
    /* 0x64 */ SNDSAMPLEATTR newsa;
    /* 0xA4 */ SNDPLAYOPTS po;
};

struct SNDSTREAMSTATE {
    /* 0x00 */ SNDSTREAMCHANNEL* stream[8];
    /* 0x20 */ signed char packetstream[8]; // the stream each packet player plays for
};

extern SNDSTREAMSTATE sndss; // the streams

// The stream of a handle, or 0.
static inline SNDSTREAMCHANNEL* getstream(int handle)
{
    if (static_cast<unsigned int>(handle) >= 8) {
        return 0;
    }
    return sndss.stream[handle];
}

#include "smath64.h"

extern "C" {
int STREAM_queuefile(int handle, const char* name, int offset, int id);
int STREAM_create(int requests, int files, int priority, void* buffer, int size);
void* STREAM_get(int handle);
void STREAM_release(int handle, void* chunk);
int STREAM_overhead(int requests, int files, int priority);
void STREAM_kill(int handle);
void STREAM_destroy(int handle);
void STREAM_setgreedylevel(int handle, int level);
int STREAM_queuemem(int handle, void* data, int size, int id);
int STREAM_gettable(int handle);
int STREAM_state(int handle);

// What STREAM_state returns. Descriptive names.
#define STREAM_IDLE 0
#define STREAM_READING 1
#define STREAM_FULL 2 // waits until enough of the buffer has been released
int STREAM_buffersize(int handle);
int memcmp(const void* a, const void* b, int size);

int SNDPKTPLAY_overhead(int packets);
int SNDPKTPLAY_create(void (*preleasefunc)(void* frames), void (*pframesfunc)(int chan, int frames), void* mem,
                      int memsize);
int SNDPKTPLAY_start(int channel, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDPLAYOPTS* options);
int SNDPKTPLAY_submit(int chan, SNDPACKET* packet);
int SNDPKTPLAY_submitspace(int chan);
int SNDPKTPLAY_stop(int chan);
int SNDPKTPLAY_destroy(int chan);
int SNDPKTPLAY_framesoutstanding(int chan);
int SNDPKTPLAY_hardwareframesoutstanding(int chan);
void SNDI_patchtohdr(void* patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDSAMPLEDESC* desc);
void iSNDserveraddclient(void (*callback)(void));
void iSNDserverremoveclient(void (*callback)(void));

void SNDSTRMI_releasecallback(void* frames);
void SNDSTRMI_framescallback(int chan, int frames);
int SNDSTRMI_calcdatarate(SNDSAMPLEFORMAT* format);
int SNDSTRMI_destroyall(void);
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int handle);
void SNDSTRMI_removerequest(int request);
int SNDSTRMI_parseheader(int handle, void* chunk);
void SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream, void* chunk);
void SNDSTRMI_parsecount(SNDSTREAMCHANNEL* stream, void* chunk);
void SNDSTRMI_parseend(SNDSTREAMCHANNEL* stream, void* chunk);
int SNDSTRMI_parsechunk(int handle, void* chunk);
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream);
void SNDSTRMI_service(void);
int SNDSTRMI_numcreated(void);
int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size, int tap, int fromtap);
int SNDSTRMI_queue(int handle, int holdtime, const char* name, int offset, int type);
SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int request);
int SNDSTRM_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size);
int SNDSTRM_destroy(int handle);
int SNDSTRM_setgreedylevel(int handle, int level);
int SNDSTRM_purge(int handle);
}

// The platform's part of a packet player: the memory it takes (none here), its set-up and end, and its start.
extern "C" {
int SNDPLATFORM_packetoverhead(void);
int SNDPLATFORM_packetplaycreate(int handle, void* mem);
int SNDPLATFORM_packetplaydestroy(int handle);
int SNDPLATFORM_packetplay(int chan, int voice, int rendermode, int timemult, int pad2, int lowpass, int highpass,
                           SNDSAMPLEFORMAT* format, unsigned short* azimuth, void** ptsdata);
int SNDDRV_getmastervoice(int voice); // the voice that owns a software voice
int SNDDRV_getsamplechan(int voice);  // which of the sound's channels it is
int SNDPKTPLAYI_voicetopackethandle(int handle); // the packet player that plays a sound
}

extern "C" int STREAM_isendofstream(int handle);
extern "C" int STREAM_taphandle(int handle, int tapnum);
extern "C" void STREAM_setfilter(int handle, int filternum, int mask, int value, int tapnum);

#endif /* SND_STREAM_H */
