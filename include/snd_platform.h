#ifndef SND_PLATFORM_H
#define SND_PLATFORM_H

#include "snd_voice.h"

// The PS2 side of the sound library: the SPU2's hardware voices (driven by the IOP module) and the software mixed
// voices that follow them.

// The library's capabilities and settings (sndgs.sso) as the driver reads them. One struct, because the speaker table
// runs past the end of SNDSYSSET: its row for four channels lies over SNDSYSVEC.
struct SNDPLATSETTINGS {
    /* 0x00 */ unsigned short outputratemin;
    /* 0x02 */ unsigned short outputratemax;
    /* 0x04 */ unsigned char outputchannelsmin;
    /* 0x05 */ unsigned char outputchannelsmax;
    /* 0x06 */ unsigned char voicesmaincpumax;
    /* 0x07 */ unsigned char voicesspumax;
    /* 0x08 */ char Unknown08;
    /* 0x09 */ unsigned char Unknown09;
    /* 0x0A */ unsigned char capnumrendermodes;
    /* 0x0B */ unsigned char caprendermode[4];
    /* 0x0F */ char Unknown0F[0xF];
    /* 0x1E */ unsigned short outputrate;
    /* 0x20 */ unsigned char outputchannels;
    /* 0x21 */ unsigned char voicesmaincpu;
    /* 0x22 */ unsigned char voicesspu; // voices [0, voicesspu) are the SPU2's, the rest are mixed in software
    /* 0x23 */ char Unknown23[4];
    /* 0x27 */ unsigned char Unknown27;
    /* 0x28 */ const char* iopmodulepath; // where the IOP modules are loaded from
    /* 0x2C */ unsigned char loadiopmodules;
    /* 0x2D */ unsigned char Unknown2D;
    /* 0x2E */ unsigned char resamplequality;
    /* 0x2F */ unsigned char numrendermodes;
    /* 0x30 */ unsigned char rendermode[2]; // 4: fed by the software mixer
    /* 0x32 */ char Unknown32[2];
    /* 0x34 */ unsigned short speaker[1]; // azimuths, the row for n channels starts at [2 * n]
};

static inline SNDPLATSETTINGS* platsettings()
{
    return reinterpret_cast<SNDPLATSETTINGS*>(&sndgs);
}

// What the IOP module is told about one hardware voice.
struct SNDHWVOICE {
    /* 0x0 */ int active;
    /* 0x4 */ unsigned short pitch;
    /* 0x6 */ signed char volright;
    /* 0x7 */ signed char volleft;
};

// One voice's PS2 data (0x14 bytes). The fields from spuaddr on are volatile: retail reads them again where a plain
// member would be kept in a register, and twelve functions only match with it.
struct SNDPLATVOICE {
    /* 0x00 */ signed char left; // the levels its azimuth gives
    /* 0x01 */ signed char right;
    /* 0x02 */ char Unknown02[2];
    /* 0x04 */ int azimuth[2];
    /* 0x0C */ volatile int spuaddr;
    /* 0x10 */ volatile unsigned char rendermode; // 8: hardware, 4: software
    /* 0x11 */ volatile unsigned char numchan;
    /* 0x12 */ volatile signed char prevright;
    /* 0x13 */ volatile signed char prevleft;
};

struct SNDSIFDMA {
    const void* src;
    void* dest;
    int size;
    int attr;
};

// A block of SPU2 memory and a transfer waiting for it; both count the state's own tables.
struct SNDSPUBLOCK {
    unsigned short addr; // in units of 64 bytes, as are the sizes
    unsigned short size;
};

struct SNDSPUTRANSFER {
    int id; // 0 for a free slot
    const void* src;
    int dest;
    unsigned short size;
    unsigned short priority;
};

struct SNDPLATSTATE {
    /* 0x0000 */ unsigned long fxvoices; // the hardware voices that feed the effect
    /* 0x0008 */ unsigned char reverbmode;
    /* 0x0009 */ unsigned char reverbdepth;
    /* 0x000A */ unsigned char reverbparam;
    /* 0x000B */ unsigned char reverblevel;
    /* 0x000C */ char Unknown000C[4];
    /* 0x0010 */ SNDHWVOICE hw[48];
    /* 0x0190 */ int curaddr[48]; // where each hardware voice plays in SPU2 memory; the IOP reports it, 0 once it is over
    /* 0x0250 */ char Unknown0250[0x30];
    /* 0x0280 */ volatile int transferid;
    /* 0x0284 */ volatile signed char numtransfers;
    /* 0x0285 */ volatile signed char curtransfer;
    /* 0x0286 */ volatile unsigned char busy;
    /* 0x0287 */ char Unknown0287;
    /* 0x0288 */ volatile SNDSPUTRANSFER queue[8];
    /* 0x0308 */ SNDSIFDMA transferdma; // to the IOP's buffer
    /* 0x0318 */ char Unknown0318[0x68];
    /* 0x0380 */ char bounce[0x3000]; // for data that is not 16-byte aligned
    /* 0x3380 */ SNDPLATVOICE voice[80];
    /* 0x39C0 */ unsigned short numblocks;
    /* 0x39C2 */ unsigned short start; // of the memory that sounds may take
    /* 0x39C4 */ unsigned short end;
    /* 0x39C6 */ unsigned short reverbstart;
    /* 0x39C8 */ SNDSPUBLOCK block[128];
    /* 0x3BC8 */ void (*initfx)(int flags, int type);
    /* 0x3BCC */ int callbackid; // what sceSdRemoteCallbackInit returned
    /* 0x3BD0 */ unsigned char outputchannels; // the channels the voices' levels were set for
    /* 0x3BD1 */ unsigned char fxflags[3]; // each effect bus's
    /* 0x3BD4 */ int keyoncount; // the hardware voices started, in the upper bits of the active word
    /* 0x3BD8 */ char* iopbuffer;  // the software mix's two halves on the IOP
    /* 0x3BDC */ short* mix[2];    // where the mixer writes, uncached
    /* 0x3BE4 */ int mixhalf;
    /* 0x3BE8 */ SNDSIFDMA dma;
    /* 0x3BF8 */ volatile int mutex;
    /* 0x3BFC */ volatile int mutexowner;
    /* 0x3C00 */ volatile int mutexcount;
    /* 0x3C04 */ char Unknown3C04[0x7C]; // zeros nothing reads, up to the next object
};

extern SNDPLATSTATE SndDrvPs2;

// Retail works the address of the state out and then adds the member's offset, as through an inline function.
static inline SNDPLATSTATE* platstate()
{
    return &SndDrvPs2;
}

extern "C" {
void SNDI_mutexalloc(void);
void SNDI_mutexfree(void);
void SNDI_mutexlock(void);
void SNDI_mutexunlock(void);
}

#endif /* SND_PLATFORM_H */
