#ifndef SND_PATCH_H
#define SND_PATCH_H

#include "snd_internal.h"
#include "snd.h"
#include "snd_stream.h"

// One timbre of a patch, as SNDI_parsetimbre unpacks its tags.
struct SNDIPATCHHEADER {
    /* 0x00 */ short masterranddetune;
    /* 0x02 */ unsigned char platformver;
    /* 0x03 */ signed char numchan;
    /* 0x04 */ short detune;
    /* 0x06 */ short randdetune;
    /* 0x08 */ signed char velmin;
    /* 0x09 */ signed char velmax;
    /* 0x0A */ signed char keymin;
    /* 0x0B */ signed char keymax;
    /* 0x0C */ signed char priority;
    /* 0x0D */ signed char basekey;
    /* 0x0E */ signed char releaseenvelope;
    /* 0x0F */ signed char numenvelopes;
    /* 0x10 */ signed char bendrange;
    /* 0x11 */ signed char pan;
    /* 0x12 */ signed char randpan;
    /* 0x13 */ unsigned char samplerep;
    /* 0x14 */ signed char vol;
    /* 0x15 */ signed char randvol;
    /* 0x16 */ signed char fxlevel0;
    /* 0x17 */ signed char numuserdata;
    /* 0x18 */ unsigned char rendermode;
    /* 0x19 */ signed char initialenvvol;
    /* 0x1A */ unsigned char lfovollength;
    /* 0x1B */ signed char lfovolrand;
    /* 0x1C */ unsigned char lfopitchlength;
    /* 0x1D */ unsigned char lfopitchrand;
    /* 0x1E */ signed char panmult;
    /* 0x1F */ char Unknown1F;
    /* 0x20 */ void* pvoltable;
    /* 0x24 */ void* pbendtable;
    /* 0x28 */ ENVELOPE* penvelope;
    /* 0x2C */ void* plfovol;
    /* 0x30 */ void* plfopitch;
    /* 0x34 */ void* puserdata[4];
    /* 0x44 */ int userdatasize[4];
    /* 0x54 */ short lfopitchdepth;
    /* 0x56 */ unsigned short samplerate;
    /* 0x58 */ unsigned int totalframes;
    /* 0x5C */ int sustainstart;
    /* 0x60 */ int sustainend;
    /* 0x64 */ int* paudioramaddr;
    /* 0x68 */ int sampleoffset[2];
    /* 0x70 */ void* ptsdata[2];
    /* 0x78 */ int Unknown78[2];
    /* 0x80 */ unsigned short tsdatasize[2];
    /* 0x84 */ int Unknown84;
    /* 0x88 */ int azimuth[2]; // each channel's, added to the sound's own (platform tags 0x9C and 0x9D)
    /* 0x90 */ void* ptimbre;
    /* 0x94 */ char Unknown94[0xC];
};

// The tag being read.
struct SNDTAGINFO {
    /* 0x00 */ unsigned char* ptag;
    /* 0x04 */ int tagtype;
    /* 0x08 */ int tagval;
    /* 0x0C */ void* tagptr;
    /* 0x10 */ int tagsize;
    /* 0x14 */ int Unknown14[3];
};

// The start of a tagged patch in a bank; its timbres' tags follow.
struct TAGGEDPATCH {
    /* 0x0 */ short id;
    /* 0x2 */ unsigned char platform;
    /* 0x3 */ unsigned char Unknown03;
};

extern "C" {
int SNDI_getb(const void* src, int size); // a signed number of up to 4 bytes, the high one first
int SNDI_gettag(SNDTAGINFO* info);
int SND_attrsetdef(SNDSAMPLEATTR* attr);
int randrange(int range);
unsigned int iSNDrandom(void);
int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch);
void SNDPLATFORM_getvoicerange(int rendermode, int* first, int* end);
int SNDPLATFORM_playtimbre(SNDIPATCHHEADER* patch, int rendermode, void* bank, int voice, int timemult, int pad2,
                           int lowpass, int highpass);
void SNDI_calcfxlevel(int bus, int voice);
}

#endif /* SND_PATCH_H */
