#ifndef SND_PATCH_H
#define SND_PATCH_H

#include "snd_internal.h"

// One timbre of a patch, as SNDI_parsetimbre unpacks its tags. 0xA0 bytes in this game.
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
    /* 0x0C */ char Unknown0C[0xB];
    /* 0x17 */ signed char numuserdata;
    /* 0x18 */ char Unknown18[0x1C];
    /* 0x34 */ void* puserdata[4];
    /* 0x44 */ int userdatasize[4];
    /* 0x54 */ char Unknown54[0x4C];
};

#endif /* SND_PATCH_H */
