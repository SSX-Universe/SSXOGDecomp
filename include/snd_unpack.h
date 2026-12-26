#ifndef SND_UNPACK_H
#define SND_UNPACK_H

#include "snd_mix.h"
#include "snd_stream.h"

// The software mixer's sample unpackers (the head of a voice's filter chain).

// 16-bit PCM in memory, played once.
struct UNPACKFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ const short* psample;
    /* 0x14 */ unsigned int curframe;
    /* 0x18 */ unsigned int totalframes;
    /* 0x1C */ int bits16;
};

// The same, looped.
struct UNPACKLFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ const short* psample;
    /* 0x14 */ unsigned int curframe;
    /* 0x18 */ unsigned int loopstart;
    /* 0x1C */ unsigned int loopend;
    /* 0x20 */ int bits16;
};

// The same, from a packet player.
struct UNPACKPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ const short* psample;
    /* 0x14 */ int totalframes; // of the packet
    /* 0x18 */ int curframe;
    /* 0x1C */ int channel; // the packet player
    /* 0x20 */ int played;  // frames to give back to it
    /* 0x24 */ unsigned char bits16;
    /* 0x25 */ unsigned char platchan;
};

// The speech decoder's input position, at the start of its state.
struct MUTDECODER {
    /* 0x000 */ const unsigned char* src;
    /* 0x004 */ unsigned int bits;
    /* 0x008 */ int bitcount;
    /* 0x00C */ char Unknown00C[0x674];
};

// MicroTalk speech: decoded 432 samples at a time into floats, which a second filter turns into 16 bits.
struct UNPACKMUTSTATE {
    /* 0x000 */ SFILTERNODE sfn;
    /* 0x010 */ MUTDECODER decoder;
    /* 0x690 */ float samples[432];
    /* 0xD50 */ SFILTERNODE convert;
    /* 0xD60 */ int totalframes;
    /* 0xD64 */ int bufframes; // decoded and not yet used
    /* 0xD68 */ int curframe;
};

struct UNPACKMUTPSTATE {
    /* 0x000 */ SFILTERNODE sfn;
    /* 0x010 */ MUTDECODER decoder;
    /* 0x690 */ float samples[432];
    /* 0xD50 */ SFILTERNODE convert;
    /* 0xD60 */ const unsigned char* psamples; // the packet
    /* 0xD64 */ int totalframes;               // of the packet
    /* 0xD68 */ int channel;                   // the packet player
    /* 0xD6C */ int played;
    /* 0xD70 */ unsigned short curframe;
    /* 0xD72 */ unsigned short bufframes;
    /* 0xD74 */ unsigned char platchan;
};

// What the XA block decoder works on.
struct XADECODE {
    /* 0x0 */ int frames; // to decode; 0 or less afterwards, by how far it went past
    /* 0x4 */ short history[2]; // the last sample, then the one before
    /* 0x8 */ const unsigned char* src;
    /* 0xC */ short* dest;
};

typedef void (*XADECODEFN)(XADECODE* xa);

// EA-XA ADPCM in memory, played once: blocks of 15 bytes and 28 samples.
struct UNPACKXASTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ XADECODE xa;
    /* 0x20 */ const unsigned char* psample;
    /* 0x24 */ int totalframes;
    /* 0x28 */ int curframe;
    /* 0x2C */ int buffered; // decoded past what was asked for
    /* 0x30 */ short buffer[28];
    /* 0x68 */ XADECODEFN decode;
};

// The same, looped.
struct UNPACKXALSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ XADECODE xa;
    /* 0x20 */ const unsigned char* psample;
    /* 0x24 */ int totalframes;
    /* 0x28 */ int curframe;
    /* 0x2C */ int loopstart;
    /* 0x30 */ int loopend;
    /* 0x34 */ int buffered;
    /* 0x38 */ XADECODEFN decode;
    /* 0x3C */ short loophistory[2];
    /* 0x40 */ char Unknown40[4];
    /* 0x44 */ short buffer[56];
};

// The same, from a packet player.
struct UNPACKXAPSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ XADECODE xa;
    /* 0x20 */ const unsigned char* psample;
    /* 0x24 */ int totalframes; // of the packet
    /* 0x28 */ int curframe;
    /* 0x2C */ int channel;
    /* 0x30 */ int played;
    /* 0x34 */ XADECODEFN decode;
    /* 0x38 */ signed char buffered;
    /* 0x39 */ unsigned char platchan;
    /* 0x3A */ char Unknown3A[2];
    /* 0x3C */ short buffer[28];
};

extern "C" {
void SNDI_memcpy(void* dest, const void* src, int size);
void* SNDPKTPLAYI_get(int chan, int platchan, int* numframes);
void SNDPKTPLAYI_freeframes(int chan, int platchan, int frames);
void MUT_initdecoder(const void* data, MUTDECODER* decoder);
void MUT_decodeframe(MUTDECODER* decoder, int flags);
void SFILTER_ft16init(SFILTERNODE* node);
int SFILTER_takeframes(int count, short* buffer, int max, short** dest);
void SNDI_decodexa(XADECODE* xa);
}

struct SFILTERNODE;
struct UNPACKINITPARAMS;
extern "C" void SFILTER_unpackfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
extern "C" void SFILTER_unpacklfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
extern "C" void SFILTER_unpackpfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
extern "C" void SFILTER_unpackmtfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
extern "C" void SFILTER_unpackmtpfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
extern "C" void SFILTER_unpackxafinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
extern "C" void SFILTER_unpackxalfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);
extern "C" void SFILTER_unpackxapfinit(SFILTERNODE* node, UNPACKINITPARAMS* params);

#endif /* SND_UNPACK_H */
