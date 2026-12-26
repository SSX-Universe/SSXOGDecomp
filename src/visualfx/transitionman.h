// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef VISUALFX_TRANSITIONMAN_H
#define VISUALFX_TRANSITIONMAN_H

#include "math/vector.h"
#include "render/graphicstypes.h"

// One number of the TV picture's format during a transition (descriptive name).
struct tTransitionValue {
    /* 0x0 */ float Target;
    /* 0x4 */ float Delta; // from the start to it
};

// The screen's transitions, which the application keeps at 0x72C: its allocation is tagged "Transition Man" (SSX 3 has a
// cTransitionMan, built differently). The members' names are descriptive. Size 0x7C.
class cTransitionMan {
public:
    cTransitionMan();

    /* 0x00 */ int Active;
    /* 0x04 */ int Type;  // 0 squeezes the picture, 1 restores it, 2 is a fade, 4 none
    /* 0x08 */ int Phase; // 0 in, 1 hold, 2 out, 3 done
    /* 0x0C */ float InTime;
    /* 0x10 */ float HoldTime;
    /* 0x14 */ float OutTime;
    /* 0x18 */ float Time;
    /* 0x1C */ tTVDisplayFormat OldFormat; // the player's
    /* 0x30 */ tTVDisplayFormat Format;    // the one that is set
    /* 0x44 */ tTransitionValue YOffset;
    /* 0x4C */ tTransitionValue YScale;
    /* 0x54 */ tTransitionValue XAspect;
    /* 0x5C */ tTransitionValue YAspect;
    /* 0x64 */ int Squeezed; // the picture isn't the player's
    /* 0x68 */ tRGB Colour;
    /* 0x74 */ float Alpha;
    /* 0x78 */ int BlendMode; // the fade's, a blend mode of the graphics manager
};


#endif /* VISUALFX_TRANSITIONMAN_H */
