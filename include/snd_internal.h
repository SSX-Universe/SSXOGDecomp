#ifndef SND_INTERNAL_H
#define SND_INTERNAL_H

#include "sndsysopts.h"

// The insides of EA's sound library (SND), for the files in src/snd/. Struct and member names are the ones SSX Tricky's
// decomp has from EA's PSP debug info; the offsets are this game's (an older version of the library), read from its code.

struct SNDPLAYOPTS;
struct SNDIPATCHHEADER;

struct BANKVER5 {
    /* 0x00 */ int id;
    /* 0x04 */ unsigned char ver;
    /* 0x05 */ char resolved;
    /* 0x06 */ unsigned short numpatches;
    /* 0x08 */ int hdrsize; // the SPU part follows the header at this offset
    /* 0x0C */ int spusize;
    /* 0x10 */ int iopcpusize;
    /* 0x14 */ int patch[1];
};

struct BANKLIST {
    /* 0x00 */ BANKVER5* phdr;
    /* 0x04 */ char* pspumem; // the bank's samples in SPU memory
    /* 0x08 */ signed char locked;
    /* 0x09 */ char Unknown09[3];
};

struct SNDMEMREC {
    /* 0x00 */ unsigned int addr;
    /* 0x04 */ int size;
};

struct SNDMEMSTATE {
    /* 0x00 */ char* pheap;
    /* 0x04 */ SNDMEMREC* r;
    /* 0x08 */ int heapsize;
    /* 0x0C */ int endaddr;
    /* 0x10 */ int lowmark;
    /* 0x14 */ int nummallocs; // counts down from 0
};

// A user data block of a patch, as the user-data clients get it.
struct SNDUSERDATACBINFO {
    /* 0x00 */ int type;
    /* 0x04 */ void* pdata;
    /* 0x08 */ int size;
    /* 0x0C */ int shandle;
    /* 0x10 */ int sndstrmrequest; // the stream request the data came with
    /* 0x14 */ char Unknown14[0xC];
};

// One step of a volume envelope.
struct ENVELOPE {
    /* 0x0 */ int duration; // 100 Hz ticks
    /* 0x4 */ int targetvol;
};

// One effect bus record.
struct SNDFXBUS {
    /* 0x0 */ int type;
    /* 0x4 */ signed char spulevel;
    /* 0x5 */ signed char maincpulevel;
    /* 0x6 */ signed char iopcpulevel; // nothing uses it: the PS2 driver mixes on the EE
    /* 0x7 */ char Unknown07;
    /* 0x8 */ int param1; // the reverb's delay, or the SNDFXCONFIG of the custom type
    /* 0xC */ int param2; // the reverb's feedback
};

// A table a level or an entry number looks its value up in (the PSP version's name).
struct SCALINGTABLE {
    /* 0x0 */ signed char value[1];
};

// A voice (0x6C bytes).
struct CHANPUB {
    /* 0x00 */ int handle;
    /* 0x04 */ short voices[2];    // of the master: the sound's voices
    /* 0x08 */ short patnum;
    /* 0x0A */ signed char bhandle;
    /* 0x0B */ signed char status; // 0 free, 1 playing, 2 kept for the others of its patch
    /* 0x0C */ int frames;
    /* 0x10 */ unsigned short azimuth;
    /* 0x12 */ short elevation;
    /* 0x14 */ unsigned short samplerate;
    /* 0x16 */ unsigned char priority;
    /* 0x17 */ unsigned char ismaster;
    /* 0x18 */ short masterchan;
    /* 0x1A */ unsigned char patchkey; // nonzero for the voices of a multi-key patch
    /* 0x1B */ signed char progpan;
    /* 0x1C */ unsigned int timestamp; // audiotick when the voice was last taken or freed
    /* 0x20 */ int fadePer100Hz;
    /* 0x24 */ int fadeTargetVol; // 16.16 fixed point
    /* 0x28 */ int programmedVol; // 16.16 fixed point
    /* 0x2C */ int envpertick;
    /* 0x30 */ int envvol;      // 16.16 fixed point
    /* 0x34 */ int envduration; // 100 Hz ticks left in the current envelope step
    /* 0x38 */ signed char builtinvol;
    /* 0x39 */ signed char finalvol;
    /* 0x3A */ signed char builtinpan;
    /* 0x3B */ signed char pitchbend;
    /* 0x3C */ signed char numenvelopes;
    /* 0x3D */ signed char curenvelope;
    /* 0x3E */ signed char releaseenvelope;
    /* 0x3F */ signed char panmult;
    /* 0x40 */ signed char builtinfxlevel[1]; // the patch's fx level, per bus
    /* 0x41 */ signed char progfxlevel[1]; // per fx bus (one)
    /* 0x42 */ signed char spufxlevel[1];     // what SNDI_calcfxlevel works out for each kind of voice
    /* 0x43 */ signed char maincpufxlevel[1];
    /* 0x44 */ unsigned char vollfolength;
    /* 0x45 */ unsigned char pitchlfolength;
    /* 0x46 */ unsigned char curvollfoentry;
    /* 0x47 */ unsigned char curpitchlfoentry;
    /* 0x48 */ unsigned short timemult;
    /* 0x4A */ short Unknown4A;
    /* 0x4C */ ENVELOPE* paenvelope;
    /* 0x50 */ SCALINGTABLE* pvoltable;
    /* 0x54 */ SCALINGTABLE* pbendtable;
    /* 0x58 */ SCALINGTABLE* pvollfo;
    /* 0x5C */ SCALINGTABLE* ppitchlfo;
    /* 0x60 */ short pitchlfodepth;
    /* 0x62 */ short bendrange;
    /* 0x64 */ short initialdetune;
    /* 0x66 */ unsigned short detunepitch; // iSNDcalcpitch caches the linear detune here
    /* 0x68 */ unsigned short progpitch;
    /* 0x6A */ unsigned short finalpitch; // detunepitch * progpitch >> 12
};

// The constants' names are descriptive, by what the code does with them; SSX Tricky's decomp has the same.

// How the samples are packed (samplerep).
#define SAMPLEREP_MICROTALK 4 // speech
#define SAMPLEREP_VAG 5       // the SPU's own ADPCM, the default
#define SAMPLEREP_16BIT 8
#define SAMPLEREP_8BIT 9
#define SAMPLEREP_XA 10 // EA-XA ADPCM
#define SAMPLEREP_MPEG 15

// The library's negative results. The names are descriptive.
#define SNDERR_NOMEMORY -6
#define SNDERR_BADPARAM -8  // a handle, number or address that isn't valid (any more)
#define SNDERR_NONEFREE -9  // every channel, bank, stream or sequence is taken
#define SNDERR_NOTINSTALLED -10 // the library is not up
#define SNDERR_QUEUEFULL -13
#define SNDERR_BANKLOCKED -18

// CHANPUB::priority: a packet player's channel, which no other sound may take. The others' are at most 100. Descriptive name.
#define PRIORITY_NEVERTAKEN 101

// SNDFXBUS::type. Descriptive names; the reverbs are the SPU's, which SNDDRV_reverbmode turns into Sony's mode numbers.
#define FXTYPE_NONE 0
#define FXTYPE_CUSTOM 1 // param1 points to the settings

// The tags of a patch: a number, the size, then the value or the data. The common ones are below SNDTAG_PLATFORM. The names
// are descriptive, after the members that get the values; the numbers are the bank format's.
#define SNDTAG_VELMIN 1
#define SNDTAG_VELMAX 2
#define SNDTAG_KEYMIN 3
#define SNDTAG_KEYMAX 4
#define SNDTAG_PRIORITY 6
#define SNDTAG_BASEKEY 7
#define SNDTAG_RELEASEENVELOPE 8
#define SNDTAG_NUMENVELOPES 9
#define SNDTAG_BENDRANGE 10
#define SNDTAG_PAN 12
#define SNDTAG_RANDPAN 13
#define SNDTAG_VOL 14
#define SNDTAG_RANDVOL 15
#define SNDTAG_DETUNE 16
#define SNDTAG_RANDDETUNE 17
#define SNDTAG_VOLTABLE 18
#define SNDTAG_FXLEVEL 19
#define SNDTAG_USERDATA 20
#define SNDTAG_BENDTABLE 23
#define SNDTAG_ENVELOPE 25
#define SNDTAG_INITIALENVVOL 28
#define SNDTAG_LFOVOL 29
#define SNDTAG_LFOVOLLENGTH 30
#define SNDTAG_LFOVOLRAND 31
#define SNDTAG_LFOPITCH 32
#define SNDTAG_LFOPITCHLENGTH 33
#define SNDTAG_LFOPITCHDEPTH 34
#define SNDTAG_LFOPITCHRAND 35
#define SNDTAG_MASTERRANDDETUNE 36
#define SNDTAG_PANMULT 37
#define SNDTAG_PLATFORM 0x80
#define SNDTAG_PLATFORMVER 0x80
#define SNDTAG_CHANNELS 0x82
#define SNDTAG_SAMPLERATE 0x84
#define SNDTAG_TOTALFRAMES 0x85
#define SNDTAG_RENDERMODE 0x8C
#define SNDTAG_TSDATA0 0x98 // each channel's time stretching data
#define SNDTAG_TSDATA1 0x99
#define SNDTAG_AZIMUTH0 0x9C // each channel's, added to the usual one
#define SNDTAG_AZIMUTH1 0x9D
#define SNDTAG_SAMPLEREP 0xA0
#define SNDTAG_OLDRENDERMODES 0xA1 // an older version's, OLDRENDERMODE_...

// These have no size and no value.
#define SNDTAG_NEXTTIMBRE 0xFE

// How many tags SNDI_parsetimbre has room for: the common ones, and those from SNDTAG_PLATFORM on.
#define NUMCOMMONTAGS 38
#define NUMPLATFORMTAGS 40

// SNDTAG_OLDRENDERMODES' bits
#define OLDRENDERMODE_SPU 0x1
#define OLDRENDERMODE_MAINCPU 0x2
#define OLDRENDERMODE_SURROUND 0x40
#define OLDRENDERMODE_PAN 0x80

// The chunks of a stream's file, each with its size after it.
#define CHUNK_HEADER 0x6C484353 // "SCHl"
#define CHUNK_COUNT 0x6C434353  // "SCCl"
#define CHUNK_DATA 0x6C444353   // "SCDl"
#define CHUNK_END 0x6C454353    // "SCEl"

// What SNDSTRMI_queue queues. Descriptive names.
#define STREAMSOURCE_FILE 0
#define STREAMSOURCE_MEM 1
#define STREAMSOURCE_REQUEST 2

// The most bytes that times are worked out from: more, times 1000, wouldn't fit 32 bits. Descriptive name.
#define STREAM_MAXTIMEDBYTES 4000000

// CHANPUB::status
#define CHANSTATUS_FREE 0
#define CHANSTATUS_PLAYING 1
#define CHANSTATUS_ENDED 2 // the master of a multi-key patch, kept until the patch's other channels have ended

// SNDUSERDATACBINFO::type: what happened to the data's owner
#define USERDATA_BANKADDED 0
#define USERDATA_PATCHPLAYED 1
#define USERDATA_BANKREMOVED 2
#define USERDATA_STREAM 3

// Which voices an effect call is for; the bits below them are the bus. This game's calls mask 0x80 off too.
#define FXFLAG_MAINCPU 0x20 // the software mixer's
#define FXFLAG_SPU 0x40
#define FXFLAG_ALL 0xE0

// The library's globals.
struct SNDGLOBALSTATE {
    /* 0x000 */ SNDSYSOPTS sso;
    /* 0x050 */ SNDSYSSET prevset; // the settings before the last change
    /* 0x080 */ signed char installed;
    /* 0x081 */ signed char mastervol;
    /* 0x082 */ volatile unsigned char inserver; // set while the timer service runs
    /* 0x083 */ volatile unsigned char incritical;
    /* 0x084 */ signed char numserverclients100hz;
    /* 0x085 */ signed char numserverclients;
    /* 0x086 */ signed char numuserdataclients;
    /* 0x087 */ unsigned char cputypes; // the software mixer's inner loops look at it
    /* 0x088 */ short voicestotal;
    /* 0x08A */ char Unknown8A[2];
    /* 0x08C */ volatile unsigned int audiotick; // counts the 100 Hz server's runs
    /* 0x090 */ void (*server100hz)(void);         // what the timer service calls
    /* 0x094 */ void (*serverclient100hz[6])(void);
    /* 0x0AC */ void (*serverclient[6])(void);
    /* 0x0C4 */ void (*userdataclient[4])(SNDUSERDATACBINFO* info);
    /* 0x0D4 */ void (*aemsrestore)(void); // SNDSYS_restore calls it
    /* 0x0D8 */ int (*bankremove)(int handle);
    /* 0x0DC */ void (*midirestore)(void);
    /* 0x0E0 */ void (*aemsstreamrestore)(void); // SNDSYS_restore calls it
    /* 0x0E4 */ void (*streamrestore)(void);
    /* 0x0E8 */ CHANPUB* chan;
    /* 0x0EC */ BANKLIST* banklist;
    /* 0x0F0 */ SNDFXBUS fxbus[1];
    /* 0x100 */ SNDMEMSTATE* mm;
    /* 0x104 */ unsigned short srcchancfg3d[2][2]; // azimuths of a sound's channels, by channel count - 1
    /* 0x10C */ void (*profileenter)(void);         // the server thread calls it before the timer service
    /* 0x110 */ void (*profileleave)(void);         // and after
    /* 0x114 */ volatile unsigned int servertick;  // counts the timer service's runs
    /* 0x118 */ volatile short currenttimerhz;     // the rate servertick counts at
    /* 0x11A */ volatile short numskipped; // how often the timer service found the library in its critical section
};

extern SNDGLOBALSTATE sndgs; // the library's globals

// Retail works the address of the globals out again for each statement, which an inline function like this one does.
static inline SNDGLOBALSTATE* getSndGlobals()
{
    return &sndgs;
}

extern "C" {
int SNDSYS_getopts(SNDSYSOPTS* options);
int SNDSYS_setopts(SNDSYSOPTS* options);
int SNDSYSI_init(void* heap, int size, int flags);
int SNDSYS_restore(void);
void SNDSYS_entercritical(void);
void SNDSYS_leavecritical(void);
void SNDSYS_service(void);
void SNDSYSI_100hzserver(void);
void SNDMEMI_init(void* heap, int size);
void* SNDMEMI_allocz(int size);
int SNDMEMI_free(void* mem);
int SNDMEMI_percentused(void);
void SNDMEMI_constrain(unsigned int* addr, int* size);
int SNDbankadd(int* handle, void* data);
int SNDbankremove(int bank);
int SNDbankheadersize(int bank);
int SNDBANKI_valid(int bank);
int SNDBANKI_alloc(void);
void* SNDBANKI_getppatch(BANKVER5* header, int patch);
void SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int type);
int SNDBANKI_asyncresolvepatch(void* patch, char* mem, int* state);
int SNDBANKI_playpatch(BANKVER5* bank, void* patch, int bhandle, int patnum, SNDPLAYOPTS* options);
int SNDI_parsetimbre(void** cursor, SNDIPATCHHEADER* patch);
int SNDstop(int handle);
int SNDover(int handle);
void SNDstopall(void);
void iSNDserve(void);
void iSNDcalcpitch(int voice);
void iSNDcalcvol(int voice);
void SNDI_memcpy(void* dest, const void* src, int size); // copies memory
void SNDI_memclear(void* dest, int size);                  // clears memory
void SNDI_mutexalloc(void);
void SNDI_mutexfree(void);
void SNDI_mutexlock(void);
void SNDI_mutexunlock(void);
int SNDPLATFORM_outputcaps(void);
int SNDPLATFORM_outputset(void);
int SNDPLATFORM_init(void);
int SNDPLATFORM_restore(void);
int SNDPLATFORM_setpitch(int voice);
void SNDPLATFORM_setvol(int voice);
void* SNDPLATFORM_memalloc(int size);
int SNDPLATFORM_memfree(void* mem);
int SNDPLATFORM_download(const void* src, void* dest, int size);
int SNDPLATFORM_downloadcomplete(int transfer);
int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* state);
}

extern "C" int SNDI_fxrestore(int flags, int value, int type, int second, int third);
extern "C" void SNDSYSI_timerservice(int hz);

struct SNDPACKETCHAN;
extern SNDPACKETCHAN* sndpps[8]; // the packet players; each starts with its sound's handle
#endif /* SND_INTERNAL_H */
