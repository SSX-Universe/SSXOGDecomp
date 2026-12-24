// This game's graphics objects (unnamed). SSX Tricky reaches its graphics manager through the application
// (D_00337C58->Unknown724) and calls virtuals of cGraphicsMan; here the manager is an object of its own with plain
// member functions, most of which pass the call on to a second object, the draw state.
// util/menu.cpp and object/railmannode.cpp each declare these two classes with the functions they call; this header
// is for the units split after them (the 2D renderer, render/font) and is meant to replace those declarations.
#ifndef RENDER_UNKNOWN295E90_H
#define RENDER_UNKNOWN295E90_H

#include "math/vector.h"
#include "render/ps2graphicsman.h" // tBxVertex

class cUnknown2913B0 {
public:
    void func_001C5048(int textureId, int context);
    void func_001C5148(int value, int one);
    void func_001C5238(int value, int value2, float f, int one); // where the float sits in the list is a guess
    void func_001C52E8(int layer);
    void func_001C8688(int numVertices, const tBxVertex* vertices, int unknown); // Tricky's RenderLineStrip
    void func_001C6E60(); // the arguments are not known

    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int Unknown14; // the draw layer
};
extern cUnknown2913B0 D_002913B0;

class cUnknown295E90 {
public:
    void func_0011ECD8(int textureId, int context); // Tricky's cPS2GraphicsMan::SetTexture
    void func_0011ED18(int layer); // Tricky's func_001E9458
    void func_0011ED28(int value, int value2, float f); // Tricky's func_001E9478
    void func_0011ED48(int value); // Tricky's func_001E9418
    void func_0011ED68(int numVertices, const tBxVertex* vertices, int unknown); // Tricky's DrawMenuStrip
    // The 2D renderer's copies of two inline functions: Tricky's RenderLineStrip, and one nothing there calls.
    void func_001A0390(int numVertices, const tBxVertex* vertices, int unknown);
    void func_001A03A0();
    int getDrawLayer() { return D_002913B0.Unknown14; } // descriptive name; Tricky's func_001E9448

    // Nothing of the layout is known. The object is not in small data, so it is larger than 8 bytes.
    /* 0x00 */ char Unknown00[0x10];
};
extern cUnknown295E90 D_00295E90;

#endif /* RENDER_UNKNOWN295E90_H */
