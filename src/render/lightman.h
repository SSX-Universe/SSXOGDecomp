// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#include "common.h"
#include "math/vector.h"

struct tARGB;
struct tLightMats; // render/ps2graphicsman.h
class cLightInst;

// A light of the course data (SSX 3's name). This game's record is 0x58 bytes: Tricky's without the word at 0x0C.
struct tLightRecord {
    /* 0x00 */ int m_eLightType; // 1 and 2 are the kinds a flare's fade applies to
    /* 0x04 */ unsigned int m_iFlags; // flags; one with any of 0x70 set has a halo, and they pick its size
    /* 0x08 */ float ColourScale; // a factor of the colour; descriptive name
    /* 0x0C */ t3Vector Colour;
    /* 0x18 */ t3Vector m_fvDirection;
    /* 0x24 */ t3Vector m_fvWorldPos;
    /* 0x30 */ char Unknown30[0x24];
    /* 0x54 */ short FlareSize; // 1 to 3 give the flare's size (descriptive name)
    /* 0x56 */ short FlareDepthOffset; // how far toward the camera its depth is tested, in hundreds (descriptive name)
};

struct t4Matrix;
void clearLightMats(tLightMats* mats); // render/lightman
void turnLightMats(tLightMats* mats, const t4Matrix* transform); // turns the directions into the model's space

#endif /* RENDER_LIGHTMAN_H */
