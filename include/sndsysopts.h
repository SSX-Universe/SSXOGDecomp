#ifndef SNDSYSOPTS_H
#define SNDSYSOPTS_H

// The sound library's set-up values: SNDSYS_getopts fills them with the defaults, SNDSYS_setopts applies them. Type and
// member names from EA's PSP debug info (SNDSYSOPTS), as SSX Tricky's decomp has them. This game's library is older:
// 0x50 bytes in all (Tricky's is 0xF8), and only the members used here are placed.

// The settings.
struct SNDSYSSET {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ unsigned short maxbanks;
    /* 0x06 */ unsigned short outputrate;
    /* 0x08 */ unsigned char outputchannels;
    /* 0x09 */ unsigned char Unknown09;
    /* 0x0A */ char Unknown0A[2];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ char Unknown14[3];
    /* 0x17 */ unsigned char numrendermodes;
    /* 0x18 */ unsigned char rendermode[4]; // a byte per mode: players (0x1C) and speaker bits (0xE0)
    /* 0x1C */ char Unknown1C[0x14];
};

// The output capabilities.
struct SNDSYSCAP {
    /* 0x00 */ unsigned short Unknown00;
    /* 0x02 */ unsigned short outputrate; // sound/soundsys sets the setting of this name to it
    /* 0x04 */ char Unknown04[0x14];
};

// The callbacks.
struct SNDSYSVEC {
    /* 0x00 */ int (*Unknown00)(void);
    /* 0x04 */ int Unknown04;
};

struct SNDSYSOPTS {
    /* 0x00 */ struct SNDSYSCAP cap;
    /* 0x18 */ struct SNDSYSSET set;
    /* 0x48 */ struct SNDSYSVEC vec;
};

#endif /* SNDSYSOPTS_H */
