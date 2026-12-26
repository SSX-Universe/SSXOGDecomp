#ifndef SND_MIX_H
#define SND_MIX_H

#include "snd_internal.h"
#include "string.h"

// SNDMIXVOICE::status
#define MIXVOICE_FREE 0
#define MIXVOICE_READY 1 // MIX_playinit has set it up
#define MIXVOICE_PLAYING 2

// EA-XA packs 28 samples of a channel in a block of 15 bytes.
#define XA_BLOCKFRAMES 28

// The sound library's software mixer (snd/mix): 32-bit mix buffers, gains in floating point.

// A filter in a voice's chain; the unpacker, the resampler and the effects all start with one. Lower priorities come
// first.
struct SFILTERNODE {
    /* 0x0 */ SFILTERNODE* pfnnext;
    /* 0x4 */ int (*filterfn)(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
    /* 0x8 */ void (*restorefn)(SFILTERNODE* node);
    /* 0xC */ short priority;
    /* 0xE */ short requester;
};

// A software voice (0x54 bytes).
struct SNDMIXVOICE {
    /* 0x00 */ volatile unsigned char status; // 0 unused, 1 set up, 2 playing
    /* 0x01 */ signed char gainchanged;
    /* 0x02 */ char Unknown02[2];
    /* 0x04 */ float fxlevel;
    /* 0x08 */ float fxgain; // worked out from level and fxlevel
    /* 0x0C */ float level;
    /* 0x10 */ float targetlevel;
    /* 0x14 */ float drybusgainprev[4];
    /* 0x24 */ float drybusgain[4];
    /* 0x34 */ SFILTERNODE* filterhead;
    /* 0x38 */ int (*unpackgetframe)(void* state);
    /* 0x3C */ const void* pups; // the unpacker, an SFILTERNODE: the type of the sample pointer (retail reads it again)
    /* 0x40 */ SFILTERNODE* Unknown40;
    /* 0x44 */ SFILTERNODE* prss; // resampler
    /* 0x48 */ SFILTERNODE* pclip;
    /* 0x4C */ SFILTERNODE* plps;
    /* 0x50 */ SFILTERNODE* phps;
};

struct MIXCONFIG {
    /* 0x0 */ int outputrate;
    /* 0x4 */ unsigned char numvoices;
    /* 0x5 */ unsigned char numoutputs;
    /* 0x6 */ char Unknown6[2];
    /* 0x8 */ void (*stopped)(int voice);
};

// What a sample unpacker is set up with.
struct UNPACKINITPARAMS {
    /* 0x00 */ const void* psample;
    /* 0x04 */ int numchan;
    /* 0x08 */ int totalframes;
    /* 0x0C */ int sustainstart;
    /* 0x10 */ int sustainend;
    /* 0x14 */ int bits16;
    /* 0x18 */ int voice;
    /* 0x1C */ int cpu;
    /* 0x20 */ int (*unpackgetframe)(void* state); // filled in by the unpacker
};

typedef void (*SNDMIXFN)(int frames, const short* src, int* dest, float gain);

struct SNDMIXSTATE {
    /* 0x000 */ MIXCONFIG mc;
    /* 0x00C */ unsigned short outputframeincr; // bytes of output a slice of 256 frames takes
    /* 0x00E */ char Unknown00E[2];
    /* 0x010 */ void (*fxclear)(void);
    /* 0x014 */ void (*sendfn)(SNDMIXVOICE* voice, int frames, short* src, int offset);
    /* 0x018 */ void (*fxadd)(int frames);
    /* 0x01C */ void (*unpackinit[24])(SFILTERNODE* node, UNPACKINITPARAMS* params);
    /* 0x07C */ int unpacksize[24];
    /* 0x0DC */ short* punalignedtempbuf[2];
    /* 0x0E4 */ short* ptempbuf[2];
    /* 0x0EC */ void* punalignedmixbuf[4];
    /* 0x0FC */ int* pmixbuf[4]; // samples with 7 bits below the point
    /* 0x10C */ char Unknown10C[0x60];
    /* 0x16C */ SNDMIXVOICE* smv;
    /* 0x170 */ SNDMIXFN mix;
};

extern SNDMIXSTATE sndmix;

// The software effect's send buffer: 256 frames of floats, then how many slices it has gone without input.
struct SNDFXSEND {
    /* 0x000 */ int bus[3][256];
    /* 0xC00 */ int idle;
} __attribute__((aligned(64)));

extern SNDFXSEND sndfx;

// A delay line of the software effect (0x24 bytes).
struct SNDFXDELAY {
    /* 0x00 */ int inpos; // frames left before each position wraps
    /* 0x04 */ int outpos;
    /* 0x08 */ int size;
    /* 0x0C */ int* buffer;
    /* 0x10 */ int feedback; // 7 bits below the point, as are the rest
    /* 0x14 */ int feedforward;
    /* 0x18 */ int last;
    /* 0x1C */ int gain;
    /* 0x20 */ int lastgain;
};

extern int sndfxnumdelays[3]; // the delay lines of each of the effect's stages
extern SNDFXDELAY sndfxdelaylines[11];

extern "C" {
void SNDI_memclear(void* dest, int size);
int SNDMIXI_volramp(SNDMIXVOICE* psmv, int frames);
void MIX_reset(void);
void MIX_playinit(int voice, int samplerep, int playtype, const void* psample, void* ptsdata, int numchan,
                  int totalframes, int sustainstart, int sustainend, int requester);
void MIX_play(int voice);
void MIX_stop(int voice);
void MIX_create(MIXCONFIG* pmc);
void MIX_destroy(void);
void MIX_audio(short** poutput, int frames);
void MIX_setfxlevel(int voice, float level);
void MIX_setpitch(int voice, int pitch);
void MIX_settimemult(int voice, int timemult);
void MIX_setclip(int voice, int level);
void MIX_sethighpass(int voice, int cutoff);
void MIX_setlowpass(int voice, float cutoff);
void MIX_initreverb(int rate, const void* params);
void MIX_restorereverb(void); // frees the delay lines
void MIXI_clearfx(void);
void MIXI_fxsend(SNDMIXVOICE* psmv, int frames, short* src, int offset);
void MIXI_rundelay(int frames);
void MIXI_combfilter(SNDFXDELAY* delay, int frames, const int* src, int* dest);
void MIXI_addbuffer(int frames, const int* src, int* dest);
void MIX_audioslice(int frames, short** output);
void MIX_setvol(int voice, float level, const float* gains);
void MIXI_calcwetgain(SNDMIXVOICE* psmv);
void SFILTER_add(SFILTERNODE** head, SFILTERNODE* node);
void SFILTER_remove(SFILTERNODE** head, SFILTERNODE* node);
void MIXI_initunpack16(void);
void MIXI_initunpackxa(void);
void MIXI_initunpackmt(void);
void MIXI_convertfloatto16(int count, const float* src, short* dest);
void MIXI_convertmixto16(int frames, const int* src, short* dest);
void SFILTER_createLPFRC(SFILTERNODE* node);
void SFILTER_modifyLPFRC(SFILTERNODE* node, float cutoff);
void SFILTER_highpassinit(SFILTERNODE* node);
void SFILTER_highpasscutoff(SFILTERNODE* node, int cutoff, int samplerate);
void SFILTER_clipinit(SFILTERNODE* node);
void SFILTER_clipsetlevel(SFILTERNODE* node, int level);
void SFILTER_rsfinit(SFILTERNODE* node, int cpu, int highquality);
void SFILTER_rsfsetpitch(SFILTERNODE* node, int pitch);
void MIXI_mixscaled(int frames, const short* src, int* dest, float gain);
}

#endif /* SND_MIX_H */
