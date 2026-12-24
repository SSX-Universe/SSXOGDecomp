// This game's graphics objects (unnamed). SSX Tricky reaches its graphics manager through the application
// (D_00337C58->Unknown724) and calls virtuals of cGraphicsMan; here the manager is an object of its own with plain
// member functions, most of which pass the call on to a second object, the draw state.
// The one declaration of the two classes for util/menu, object/railmannode, the animated-object nodes
// (_Unknown/tu_0019CC48), the 2D renderer and render/font. Each of those files holds its own out-of-line copies
// of the inline functions it uses; they are declared here under their own addresses.
#ifndef RENDER_UNKNOWN295E90_H
#define RENDER_UNKNOWN295E90_H

#include "math/vector.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h" // tBxVertex, tLightMats

struct tInstanceRecord; // object/counternode.h
struct tUVScrollModel;  // object/railmannode.h: a world model
struct tWorldMaterial;  // object/railmannode.h
struct tSnowBoxData;    // visualfx/snowfall
struct tRect;           // main/game.h

// The draw state's matrices are copied with eight ld/sd pairs, as a plain structure is, where t4Matrix's own
// assignment copies its rows with lq/sq. Descriptive name; the animation frames' tFrameMatrix
// (_Unknown/tu_0019CC48.h) is the same kind of type.
struct __attribute__((aligned(8))) tDrawMatrix {
    // For the VU0 operators.
    const t4Matrix& matrix() const { return *reinterpret_cast<const t4Matrix*>(this); }
    void set(const t4Matrix& m) { *this = *reinterpret_cast<const tDrawMatrix*>(&m); }

    // Descriptive name: makes it the identity, column by column as t4Matrix's sixteen-element constructor does.
    void identity()
    {
        M[0][0] = 1.0f;
        M[1][0] = 0.0f;
        M[2][0] = 0.0f;
        M[3][0] = 0.0f;
        M[0][1] = 0.0f;
        M[1][1] = 1.0f;
        M[2][1] = 0.0f;
        M[3][1] = 0.0f;
        M[0][2] = 0.0f;
        M[1][2] = 0.0f;
        M[2][2] = 1.0f;
        M[3][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][3] = 0.0f;
        M[2][3] = 0.0f;
        M[3][3] = 1.0f;
    }

    float M[4][4];
};

struct SHAPE;

// A display mode of the draw state's list (0x94 bytes); it starts with its name.
struct tUnknown2913B0Mode {
    /* 0x00 */ char Name[0x94];
};

// Draws a box of snow (not split yet; a member of cUnknown2913B0).
extern "C" void func_001E0598(class cUnknown2913B0* graphics, const tSnowBoxData& box);

class cUnknown2913B0 {
public:
    void func_001C2850(); // starts a frame
    void func_001C2EE8(); // shuts the drawing down
    // What render/unknown295e90's texture functions call; the names of the arguments are SSX 3's where known.
    int func_001C4E58(void* pixels, int width, int height, int mipmaps, int bits, const char* name, void* palette,
                      int one, int type);
    int func_001C4E88(int width, int height, int one);
    short func_001C4EA8(int textureId); // the texture's width
    short func_001C4EC8(int textureId); // and height
    // What ai/boarderrender's copies of the inline forwarders call.
    void func_001C4D88(int index);
    void func_001C4DD8(int index);
    void func_001C4F28(unsigned long* start, unsigned long* end, int linked); // queues a DMA packet
    void func_001C51E8(int value, int one);
    void func_001C5310();
    void func_001C6BF8();
    void func_001CA890();
    void func_001C5048(int textureId, int context);
    void func_001C5148(int value, int one);
    void func_001C5238(int value, int value2, float f, int one); // where the float sits in the list is a guess
    void func_001C52E8(int layer);
    void func_001C8688(int numVertices, const tBxVertex* vertices, int unknown); // Tricky's RenderLineStrip
    void func_001C6E60(); // the arguments are not known
    // 1 when the box is out of view of the matrix (render/ps2bezierman).
    int func_001C5B68(const t4Vector& min, const t4Vector& max, const tDrawMatrix& matrix);
    // What main/loadmodules calls; the arguments are what it passes.
    int func_001C3A08(); // nonzero once the drawing is taken over by the caller
    int func_001C3A58(); // and once it is given back
    void func_001C4CA0();
    void func_001C4EE8(int value);
    void func_001C4EF0();
    void func_001C4F10();
    void func_001C5198(int value, int one);
    void func_001C5358(float x, float y, float w, float h, float zNear, float zFar, float fov);
    void func_001C5918();
    void func_001C5860(float x, float y, float w, float h);
    void func_001C59C0(float x, float y, float w, float h, float zNear, float zFar, float left, float top, float right,
                       float bottom);
    // Descriptive name (an inline of the original, inferred): the view's matrix; the product is made again when
    // it is next needed.
    void setView(const tDrawMatrix& m)
    {
        Unknown12E0 = m;
        Unknown13C0 = 0;
    }

    bool func_001CB4E8(); // render/bxps2tex draws one more texture while it is true
    void func_001CB238(int value, int value2); // (5, 0) before a world model is drawn and (0, 0) after
    // Tricky's cPS2GraphicsMan::ComputeNetMatrix, in line in cFont::text.
    void computeNetMatrix()
    {
        if (!Unknown13C0) {
            Unknown13C0 = 1;
            ScreenNetMatrix.set(Unknown12E0.matrix() * ScreenMatrix.matrix());
        }
    }

    /* 0x0000 */ class cPS2TexMan* TexMan; // the textures (render/bxps2tex)
    /* 0x0004 */ char Unknown04[4];
    /* 0x0008 */ class cPS2DrawStateMan* Unknown08; // the draw states (render/bxps2tex)
    /* 0x000C */ char Unknown0C[0x8];
    /* 0x0014 */ int Unknown14; // the draw layer
    /* 0x0018 */ char Unknown18[0x1F8];
    /* 0x0210 */ int NumDisplayModes; // descriptive names for these three (the debug menu's resolution list)
    /* 0x0214 */ int DisplayMode;
    /* 0x0218 */ tUnknown2913B0Mode* DisplayModes;
    /* 0x021C */ char Unknown21C[0x10];
    /* 0x022C */ unsigned int Unknown22C[3]; // a colour, 128 for 1.0
    /* 0x0238 */ int Unknown238;
    /* 0x023C */ float Brightness; // descriptive name (the debug menu's "Screen Brightness")
    /* 0x0240 */ int Unknown240; // the screen's width and height
    /* 0x0244 */ int Unknown244;
    /* 0x0248 */ char Unknown248[0x50];
    /* 0x0298 */ int Unknown298; // set to 1 when a race ends
    /* 0x029C */ char Unknown29C[0x1038];
    /* 0x12D4 */ int Unknown12D4;
    /* 0x12D8 */ char Unknown12D8[8];
    /* 0x12E0 */ tDrawMatrix Unknown12E0; // the view's matrix
    /* 0x1320 */ tDrawMatrix ScreenMatrix; // Tricky's names for this one and the next
    /* 0x1360 */ char Unknown1360[0x20];
    /* 0x1380 */ tDrawMatrix ScreenNetMatrix; // the product of the two
    /* 0x13C0 */ int Unknown13C0; // set once the product is made
    /* 0x13C4 */ int Unknown13C4; // 1 for 16/9 (the debug menu's "Aspect Ratio")
    /* 0x13C8 */ char Unknown13C8[0x90];
    /* 0x1458 */ unsigned long* VifPtr; // where the next packet goes (Tricky's name)
};
extern cUnknown2913B0 D_002913B0;

class cUnknown295E90 {
public:
    // ai/boarderrender's copies of inline forwarders (the other files call these).
    void func_0011ECA8(unsigned long* start, unsigned long* end, int linked);
    void func_0011ECB8(int index);
    void func_0011ECC8(int index);
    void func_0011ED08();
    void func_0011ED38(int value);
    void func_0011ED58();
    void func_0011ED78();
    void func_0011ED88(const class tParticleEmitter& emitter);
    void func_0011ECD8(int textureId, int context); // Tricky's cPS2GraphicsMan::SetTexture
    void func_0011ED18(int layer); // Tricky's func_001E9458
    void func_0011ED28(int value, int value2, float f); // Tricky's func_001E9478
    void func_0011ED48(int value); // Tricky's func_001E9418
    void func_0011ED68(int numVertices, const tBxVertex* vertices, int unknown); // Tricky's DrawMenuStrip
    // The 2D renderer's copies of two inline functions: Tricky's RenderLineStrip, and one nothing there calls.
    void func_001A0390(int numVertices, const tBxVertex* vertices, int unknown);
    void func_001A03A0();
    // Tricky's AddTexture; returns the texture's id.
    int func_001BE688(void* pixels, int width, int height, int unknown, int bits, const char* name, void* palette,
                      int one, int type);
    // Adds a shape whose colours are in a second shape.
    int func_001BE618(SHAPE* shape, SHAPE* clut, const char* name, int type);
    void func_001BE3C0(SHAPE* shape, int textureId); // gives a texture new pixels
    // render/unknown295e90's copies of SetTexture, func_0011ED48 and the line strip.
    void func_001BF290(int textureId, int context);
    void func_001BF2B0(int value);
    void func_001BF2C0(int numVertices, const tBxVertex* vertices, int unknown);
    // Tricky's AddLockedFrameTexture; returns the texture's id.
    int func_001BE6B8(int width, int height, int one);
    int func_001BE110(const t4Vector& min, const t4Vector& max); // 1 when the box is out of view; Tricky's func_001E1B10
    // Draws a world model.
    void func_001BE6D8(tUVScrollModel* model, tWorldMaterial* materials, const tInstanceRecord* inst,
                       const t4Matrix* matrix, int arg, const t2Vector* offsets);
    // Draws a world model with a rotation and an offset for each mesh.
    void func_001BED58(tUVScrollModel* model, tWorldMaterial* materials, const t4Vector* position, tLightMats* lights,
                       t4Matrix** rotations, t4Vector* offsets);
    // util/menu's copies of the four inline functions at the top; nothing calls them.
    void func_00193060(int textureId, int context);
    void func_00193080(int layer);
    void func_00193090(int value, int value2, float f);
    void func_001930A0(int value);
    // _Unknown/tu_00186EC8's copies of three functions that pass the call on to the draw state.
    void func_00189FF8();
    void func_0018A008();
    void func_0018A018(int value);
    // _Unknown/tu_0019CC48's copy of the inline func_0011ED28.
    void func_0019F5D0(int value, int value2, float f);
    // render/ps2bezierman's copy of the inline func_0011ED28.
    void func_001D7BD8(int value, int value2, float f);
    // render/font's copies of the inline functions that pass on SetTexture and func_0011ED48.
    void func_001A2550(int textureId, int context);
    void func_001A2570(int value);
    // The functions main/loadmodules calls, each of which passes the call on to the draw state, and that file's
    // copies of them (0x217810 on).
    void func_00168730();
    void func_00168740();
    void func_00168750(int value);
    void func_001689A8();
    void func_0011ECF8(int value);
    int func_001BE538(SHAPE* shape, const char* name, int unknown); // adds a shape as a texture; returns its id
    void func_00217810();
    void func_00217820();
    void func_00217830(int value);
    void func_00217840(int textureId, int context);
    void func_00217860(int value);
    void func_00217870(int layer);
    void func_002178D0();
    void func_001319B0(float x, float y, float w, float h); // sets the view's rectangle
    void func_00217880(float x, float y, float w, float h); // main/loadmodules's copy of it
    // _Unknown/tu_00218710's copies of SetTexture, func_0011ED48 and the line strip.
    void func_00218F80(int textureId, int context);
    void func_00218FA0(int value);
    void func_00218FB0(int numVertices, const tBxVertex* vertices, int unknown);
    // visualfx/snowfall's copies of SetTexture, func_0011ED28, two more forwarders and the snow box draw.
    void func_001C27E8(int textureId, int context);
    void func_001C2808(int value, int value2, float f);
    void func_001C2818(int value);
    void func_001C2828(int value);
    void func_001C2838(const tSnowBoxData& box);
    // _Unknown/tu_001BF300's copies of the forwarders and of the view setters.
    void func_001C0840(int value);
    void func_001C0850(int layer);
    void func_001C0860(int value, int value2, float f);
    void func_001C0870(int value);
    void func_001C0880(int value);
    void func_001C08A0(float fov, float zNear, float zFar);
    void func_001C08F8(float x, float y, float w, float h);
    void func_001C0948();
    void func_001C0890();
    void func_001C0958(const tRect& rect);
    tDrawMatrix* func_001C0980();
    // Descriptive name (an inline of the original, inferred): a flat view of a rectangle.
    void setOrtho(float left, float top, float right, float bottom, float zNear, float zFar)
    {
        tView& view = Views[View];
        view.Unknown00 = 1;
        view.Unknown20 = left;
        view.Unknown24 = top;
        view.Unknown28 = right;
        view.Unknown2C = bottom;
        view.Unknown14 = zNear;
        view.Unknown18 = zFar;
        D_002913B0.func_001C59C0(view.X, view.Y, view.W, view.H, zNear, zFar, left, top, right, bottom);
    }
    int getDrawLayer() { return D_002913B0.Unknown14; } // descriptive name; Tricky's func_001E9448

    // What main/loadmodules reads; nothing else of the layout is known.
    struct tView { // descriptive name; size 0x30
        /* 0x00 */ int Unknown00;
        /* 0x04 */ float X; // the rectangle (descriptive names)
        /* 0x08 */ float Y;
        /* 0x0C */ float W;
        /* 0x10 */ float H;
        /* 0x14 */ float Unknown14;
        /* 0x18 */ float Unknown18;
        /* 0x1C */ float Unknown1C; // the field of view
        /* 0x20 */ float Unknown20;
        /* 0x24 */ float Unknown24;
        /* 0x28 */ float Unknown28;
        /* 0x2C */ float Unknown2C;
    };
    /* 0x000 */ tView Views[4];
    /* 0x0C0 */ int View; // the one in use
    /* 0x0C4 */ char Unknown0C4[0xC];
    /* 0x0D0 */ tDrawMatrix Unknown0D0[12]; // the matrix stack
    /* 0x3D0 */ int Unknown3D0; // its depth
    /* 0x3D4 */ tDrawMatrix* Unknown3D4; // the matrix being built
};
extern cUnknown295E90 D_00295E90;

#endif /* RENDER_UNKNOWN295E90_H */
