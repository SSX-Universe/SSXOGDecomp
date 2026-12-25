// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// ai/boarderrender compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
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

// The light manager's interface (SSX 3 name). The vtable pointer is its only member. The number of virtual functions
// and which of them are pure come from retail's vtable (0x00391E20). Their names, arguments and return types are SSX 3's
// (its src/render/lightman.h): here every body is empty, so nothing in retail proves them.
class cLightMan {
public:
    static cLightMan* construct(); // makes the platform's light manager (SSX 3's name)
    cLightMan();
    virtual ~cLightMan();
    virtual cLightInst* GetLightObj(int index) = 0;                                           // slot 1
    virtual void Init(int numLights) = 0;                                                     // slot 2
    virtual void Purge() = 0;                                                                 // slot 3
    virtual void CreateLights(tLightRecord* lights, int count, int first) = 0;                // slot 4
    virtual void ResetDynamicLights() = 0;                                                    // slot 5
    virtual int GetDynamicLight() = 0;                                                        // slot 6
    virtual void SetAmbient(const tARGB& colour) = 0;                                         // slot 7
    virtual void CreateAmbient(int index, const tARGB& colour, float intensity) {}            // slot 8
    virtual void CreateDirectional(int index, const tARGB& colour, const t3Vector& direction, // slot 9
                                   float intensity) = 0;
    virtual void CreatePoint(int index, const tARGB& colour, const t3Vector& position,        // slot 10
                             float radius, int flags) = 0;
    virtual void CreateSpot(int index, const tARGB& colour, const t3Vector& position,         // slot 11
                            const t3Vector& direction, float innerAngle, float outerAngle, int flags, float radius) = 0;
    virtual void LoadLight(int light, int channel) {}                                         // slot 12
    virtual void SetChannel(int light, int channel) {}                                        // slot 13
    virtual void ClearChannel(int channel) {}                                                 // slot 14

    static cLightMan* getTheLightMan();

    static cLightMan* TheLightMan; // set by the constructor
};

// Fills the matrices from an ambient colour and three lights, each a direction and a colour. The colours are scaled by 128.
void func_001CE140(tLightMats* mats, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2, const t4Vector* colour2);
void func_001CE278(tLightMats* mats); // no lights, full ambient

#endif /* RENDER_LIGHTMAN_H */
