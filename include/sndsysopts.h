#ifndef SNDSYSOPTS_H
#define SNDSYSOPTS_H

// The sound library's set-up values: SNDSYS_getopts fills them with the defaults, SNDSYS_setopts applies them. Type and
// member names from EA's PSP debug info (SNDSYSOPTS), as SSX Tricky's decomp has them. This game's library is older:
// 0x50 bytes in all (Tricky's is 0xF8), and only the members used here are placed.

// How a sound is played: who plays it, and for which speakers. The settings have the modes to try, in order. The names
// are descriptive.
#define RENDERMODE_MAINCPU 0x4 // the software mixer
#define RENDERMODE_SPU 0x8
#define RENDERMODE_PAN 0x20
#define RENDERMODE_SURROUND 0x40  // two speakers, with the channels behind the listener out of phase
#define RENDERMODE_PLAYERS 0x1C   // every bit that says who plays it
#define RENDERMODE_SPEAKERS 0xE0  // and every one for the speakers

// The settings.
struct SNDSYSSET {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ unsigned short maxbanks;
    /* 0x06 */ unsigned short outputrate;
    /* 0x08 */ unsigned char outputchannels;
    /* 0x09 */ unsigned char voicesmaincpu; // mixed in software
    /* 0x0A */ unsigned char voicesspu;
    /* 0x0B */ char Unknown0B[4];
    /* 0x0F */ unsigned char Unknown0F; // 0 in the default settings
    /* 0x10 */ const char* iopmodulepath;
    /* 0x14 */ unsigned char loadiopmodules;
    /* 0x15 */ unsigned char Unknown15; // 0 in the default settings
    /* 0x16 */ unsigned char resamplequality;
    /* 0x17 */ unsigned char numrendermodes;
    /* 0x18 */ unsigned char rendermode[4]; // a byte per mode: players (0x1C) and speaker bits (0xE0)
    /* 0x1C */ char Unknown1C[0x14];
};

// The output capabilities.
struct SNDSYSCAP {
    /* 0x00 */ unsigned short outputratemin;
    /* 0x02 */ unsigned short outputratemax; // sound/soundsys runs at it
    /* 0x04 */ unsigned char outputchannelsmin;
    /* 0x05 */ unsigned char outputchannelsmax;
    /* 0x06 */ unsigned char voicesmaincpumax;
    /* 0x07 */ unsigned char voicesspumax;
    /* 0x08 */ char Unknown08;
    /* 0x09 */ unsigned char Unknown09; // 0 in the default settings
    /* 0x0A */ unsigned char numrendermodes;
    /* 0x0B */ unsigned char rendermode[4];
    /* 0x0F */ char Unknown0F[9];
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
