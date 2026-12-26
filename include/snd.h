// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef SND_H
#define SND_H

#include "sndsysopts.h"

// EA's sound library (SND), plain C. Prototypes are added as decompiled code needs them.
#ifdef __cplusplus
extern "C" {
#endif

// The library's per-voice play options (names from the PSP debug info). Size 0x18.
struct SNDPLAYOPTS {
    /* 0x00 */ signed char vol;
    /* 0x01 */ signed char bend;
    /* 0x02 */ signed char fxlevel0;
    // This game's order of the next bytes (sound/sndplayopts): Tricky has keynum at 3 and velocity at 4.
    /* 0x03 */ signed char use3dpos; // descriptive: azimuth and elevation place the sound, not pan
    /* 0x04 */ signed char pan;      // descriptive: 0 to 127, 64 is the middle
    /* 0x05 */ signed char keynum;
    /* 0x06 */ signed char velocity;
    /* 0x07 */ char Unknown07;
    /* 0x08 */ unsigned short azimuth;
    /* 0x0A */ short elevation;
    /* 0x0C */ unsigned short pitchmult;
    /* 0x0E */ unsigned short timemult;
    /* 0x10 */ unsigned short tempomult;
    /* 0x12 */ unsigned short pad2;
    /* 0x14 */ unsigned short lowpasscutoff;
    /* 0x16 */ unsigned short highpasscutoff;
};

int SNDplaysetdef(SNDPLAYOPTS* opts);

// SNDREQUESTSTATUS::state. Descriptive names.
#define REQUESTSTATE_WAITING 0 // none of it has been read yet
#define REQUESTSTATE_QUEUED 1
#define REQUESTSTATE_PLAYING 2
#define REQUESTSTATE_FINISHED 3

// A stream request's state (SSX 3's PSP layout). Only the members used by decompiled code are named.
struct SNDREQUESTSTATUS {
    /* 0x0 */ int state;
    /* 0x4 */ int currenttime;
    /* 0x8 */ int timetoend;
    /* 0xC */ int timebuffered;
};

// A stream's status, filled by the library's stream status call (unnamed; 0x002D2B08).
struct SNDSTREAMSTATUS {
    /* 0x0 */ int outstandingrequests; // zero while there is no current request
    /* 0x4 */ int currentrequest;
    /* 0x8 */ int timebuffered;
};

int SNDSYS_getopts(struct SNDSYSOPTS* options); // fills options with the library's current settings
int SNDSYS_setopts(struct SNDSYSOPTS* options); // applies options

// Unregisters a function the library calls at 100 Hz.
void SNDSYS_remove100hzclient(void (*callback)(void));

// Sets the library's master volume.
int SNDmastervol(int volume);

// Sound memory calls.
int SNDSYS_restore(void);            // shuts the library down; returns the most of its heap that was used, in percent

int SNDSYS_vectortoreal(void); // sets up the library's vectors

// Stream and voice calls. The game makes them inside the critical section.
void SNDSYS_entercritical(void); // enter the critical section
void SNDSYS_leavecritical(void); // leave it
int SNDover(int handle); // whether the sound is over
int SNDSTRM_destroy(int stream);
int SNDSTRM_queuefile(int stream, int holdtime, const char* name, int offset);
int SNDSTRM_purge(int stream);
int SNDSTRM_status(int stream, SNDSTREAMSTATUS* status);
int SNDSTRM_requeststatus(int request, SNDREQUESTSTATUS* status);
int SNDSTRM_modifyhold(int request, int hold);
int SNDSTRM_vol(int stream, int volume);
int SNDSTRM_setazimuth(int stream, int azimuth, int elevation);
int SNDSTRM_pitchmult(int stream, int pitch);
int SNDSTRM_setgreedylevel(int stream, int value);
// Queues a request that the file stream already has.
int SNDSTRM_queuerequestid(int stream, int holdtime, long id);
// Creates a stream that takes its data from a file stream's tap.
int SNDSTRM_createtap(int tap, SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size);
int SNDSTRM_overheadtap(int requests, int packets); // what a stream needs without a file stream
int SNDvol(int handle, int volume);
int SND3dpos(int handle, int azimuth, int elevation);
void SNDstopall(void);

#ifdef __cplusplus
}

extern "C" int SNDSYSI_init(void* heap, int size, int flags); // starts the library on a heap
#endif

#endif /* SND_H */
