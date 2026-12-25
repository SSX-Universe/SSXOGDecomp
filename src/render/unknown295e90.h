// This game's graphics objects (unnamed). SSX Tricky reaches its graphics manager through the application
// (D_00337C58->Unknown724) and calls virtuals of cGraphicsMan; here the manager is an object of its own with plain
// member functions, most of which pass the call on to a second object, the draw state.
// The one declaration of the two classes for util/menu, object/railmannode, the animated-object nodes
// (object/animobject), the 2D renderer and render/font. Each of those files holds its own out-of-line copies
// of the inline functions it uses; they are declared here under their own addresses.
#ifndef RENDER_UNKNOWN295E90_H
#define RENDER_UNKNOWN295E90_H

#include "math/vector.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h" // tBxVertex, tLightMats

struct tARGB;
class tParticleEmitter;
struct tSnowBoxData;
struct tInstanceRecord; // object/counternode.h
struct tUVScrollModel;  // object/railmannode.h: a world model
struct tWorldMaterial;  // object/railmannode.h
struct tSnowBoxData;    // visualfx/snowfall
struct tRect;           // main/game.h

// The draw state's matrices are copied with eight ld/sd pairs, as a plain structure is, where t4Matrix's own
// assignment copies its rows with lq/sq. Descriptive name; the animation frames' tFrameMatrix
// (object/animobject.h) is the same kind of type.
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

// Descriptive names, these three: the arrays the two graphics objects' constructors walk. Only what is constructed
// is known of the queues' entries.
struct tDepthQueueEntry {
    t4Vector Unknown00[4];
    t4Vector Unknown40[4];
    t4Vector Unknown80[4];
    char UnknownC0[0x40];
};
struct tPointQueue {
    int Count;
    char Unknown04[0x5C];
    t4Vector Points[50];
};
struct tStackMatrix : tDrawMatrix {
    tStackMatrix() {}
};

// A display mode of the draw state's list (0x94 bytes); it starts with its name.
struct tUnknown2913B0Mode {
    /* 0x00 */ char Name[0x80];
    /* 0x80 */ int Width;
    /* 0x84 */ int Height;
    /* 0x88 */ int Unknown88;
    /* 0x8C */ int Unknown8C;
    /* 0x90 */ int Unknown90;
};

// Draws a box of snow (not split yet; a member of cUnknown2913B0).

// The pieces the vertex transforms below take (descriptive names).
struct tFloat3 {
    float X, Y, Z;
};
struct tVertexColour {
    float R, G, B, A;
};
struct tVertexUV {
    float U, V;
};

// The two lighting matrices as the draw state keeps them: 8-byte aligned, unlike tLightMats.
struct tDrawLightMats {
    tDrawMatrix Matrix[2];
};

// The GS's DIMX register, the dither matrix (Tricky's names).
struct tGsDimx {
    unsigned long DM00 : 3;
    unsigned long DM00Reserved : 1;
    unsigned long DM01 : 3;
    unsigned long DM01Reserved : 1;
    unsigned long DM02 : 3;
    unsigned long DM02Reserved : 1;
    unsigned long DM03 : 3;
    unsigned long DM03Reserved : 1;
    unsigned long DM10 : 3;
    unsigned long DM10Reserved : 1;
    unsigned long DM11 : 3;
    unsigned long DM11Reserved : 1;
    unsigned long DM12 : 3;
    unsigned long DM12Reserved : 1;
    unsigned long DM13 : 3;
    unsigned long DM13Reserved : 1;
    unsigned long DM20 : 3;
    unsigned long DM20Reserved : 1;
    unsigned long DM21 : 3;
    unsigned long DM21Reserved : 1;
    unsigned long DM22 : 3;
    unsigned long DM22Reserved : 1;
    unsigned long DM23 : 3;
    unsigned long DM23Reserved : 1;
    unsigned long DM30 : 3;
    unsigned long DM30Reserved : 1;
    unsigned long DM31 : 3;
    unsigned long DM31Reserved : 1;
    unsigned long DM32 : 3;
    unsigned long DM32Reserved : 1;
    unsigned long DM33 : 3;
    unsigned long DM33Reserved : 1;
};

class cUnknown2913B0 {
public:
    // Project vertices into the array at 0x1450; positions of four or three floats, with or without colours
    // (white without) and texture coordinates.
    void TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours);
    void TransformVertices(int count, const t4Vector* positions, const tVertexColour* colours, const tVertexUV* uvs);
    void TransformVertices(int count, const t4Vector* positions);
    void TransformVertices(int count, const tFloat3* positions);
    void TransformVertices(int count, const tFloat3* positions, int unused, const tVertexUV* uvs);
    void TransformVertices(int count, const t4Vector* positions, int unused, const tVertexUV* uvs);
    void Init(); // sets everything up (Tricky's Init)
    void SetDitherMatrix(const long* fields); // Tricky's SetDitherMatrix
    void EnumerateDisplayModes(); // makes the list of display modes
    void FillRect(const int* rect, const float* colour); // fills a rectangle of the frame buffer
    void ReadFlareDepth(); // reads the z buffer back under the lens flare queues
    int ApplyDisplayMode(int width, int height, int frameFormat, int zFormat, int one, int interlaced, int zero);
    int IsZFormatCompatible(int frameFormat, int zFormat);
    void OnGSInterrupt(); // the vertical blank
    void OnDMAInterrupt(); // the end of a transfer
    int RunDmaKickThread(); // the kick thread
    void FlipDisplayBuffers(int a, int b);
    int CopyFrameBuffer(int a, int b, int c, int d, int e, int f);
    void CopyImage(int a, int b, int c, int d, int width, int e, int f, int g); // copies within GS memory
    int UploadImage(int a, int b, int c, int d, int e);
    void UploadImageRows(int a, int b, int c, int d, int width, int e, int f, int g);
    void QueueImageUpload(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay); // queued
    void SetDefaultDrawState(); // the default draw state
    void func_001C5350();
    int ClipBoxToView(const t4Vector& min, const t4Vector& max);
    int ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max);
    // Tricky's ClipBoundBox. 1 when the box is out of view of the matrix (render/ps2bezierman).
    int ClipBoundBox(const t4Vector& min, const t4Vector& max, const tDrawMatrix& matrix);
    t4Vector ProjectToScreen(const t4Vector& v);
    t4Vector ProjectToClip(const t4Vector& v);
    void InitFlareQueues(); // makes the buffer of the queues below
    void SetFlareView(int view);
    void func_001CB5F0(); // frees it
    void ClearFlareQueues();
    void DrawTransformedStrip(int count, const int* indices); // draws the vertices named
    void ClipPolygonByPlane(int a, int b, int c);           // one triangle, clipped
    bool ClipLineSegment(tBxVertex* vertices, t4Vector* points, int* codes); // Tricky's ClipLineSegment
    void DrawClippedStrip(int count, const int* indices, int clip);
    void QueueFlare(int value, float depth);
    void SetUpFlares(); // draws what QueueFlare queued
    void Purge(); // shuts the drawing down
    // What render/unknown295e90's texture functions call; the names of the arguments are SSX 3's where known.
    int AddTexture(void* pixels, int width, int height, int mipmaps, int bits, const char* name, void* palette,
                      int one, int type);
    int AddLockedFrameTexture(int width, int height, int one);
    int GetTextureWidth(int textureId); // the texture's width
    int GetTextureHeight(int textureId); // and height
    // What ai/boarderrender's copies of the inline forwarders call.
    void LockFrameToTexture(int index);
    void ShadowClearLockTexture(int textureId, const tARGB& colour); // clears a frame texture to a colour
    // The same function as ai/boarderrender's forwarder still declares it (its arguments pass straight through).
    void RestoreFrameLock(); // queues a DMA packet
    void SetDepthMask(int value, int one);
    void SetAlphaSort(int value, int value2);
    void func_001C6BF8(int count, const tBxVertex* vertices); // draws the transformed vertices
    void RenderParticleEmitter(const tParticleEmitter& emitter); // Tricky's RenderParticleEmitter
    void RenderSnowBoxFlakes(const tSnowBoxData& data);       // Tricky's RenderSnowBoxFlakes
    void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                       const tARGB& colour);
    void SetTexture(int textureId, int context);
    void SetBlendMode(int value, int one);
    void SetPixelTest(int value, int value2, float f, int one); // where the float sits in the list is a guess
    void SetDrawLayer(int layer);
    void RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown); // Tricky's RenderLineStrip
    void DrawMenuStrip(int count, const tBxVertex* vertices); // projects, clips and draws a strip
    // 1 when the box is out of view of the matrix (render/ps2bezierman).
    // What main/loadmodules calls; the arguments are what it passes.
    int IsFrameReady(); // nonzero once the drawing is taken over by the caller
    int isRenderThreadIdle(); // and once it is given back
    void DrawFrame();
    void InitTextures(int value);
    void UploadTextures();
    void PurgeTextures();
    void SetTextureClamp(int value, int one);
    void SetViewportPerspective(float x, float y, float w, float h, float zNear, float zFar, float fov);
    void ApplyView();
    void SetViewportWindow(float x, float y, float w, float h);
    void SetViewportOrthographic(float x, float y, float w, float h, float zNear, float zFar, float left, float top, float right,
                       float bottom);
    // Descriptive name (an inline of the original, inferred): the view's matrix; the product is made again when
    // it is next needed.
    void setView(const tDrawMatrix& m)
    {
        Unknown12E0 = m;
        Unknown13C0 = 0;
    }

    bool HasQueuedFlares(); // render/bxps2tex draws one more texture while it is true
    void SetVu1Program(int value, int value2); // (5, 0) before a world model is drawn and (0, 0) after
    // Tricky's cPS2GraphicsMan::ComputeNetMatrix, in line in cFont::text.
    void computeNetMatrix()
    {
        if (!Unknown13C0) {
            Unknown13C0 = 1;
            t4Matrix net = Unknown12E0.matrix() * ScreenMatrix.matrix();
            ScreenNetMatrix = *reinterpret_cast<tDrawMatrix*>(&net);
        }
    }

    /* 0x0000 */ class cPS2TexMan* TexMan; // the textures (render/bxps2tex)
    /* 0x0004 */ int Unknown04; // whether a texture is set
    /* 0x0008 */ class cPS2DrawStateMan* Unknown08; // the draw states (render/bxps2tex)
    // The draw state asked for, from here to 0x4C: what setState is given.
    /* 0x000C */ int Unknown0C;
    /* 0x0010 */ int Unknown10;
    /* 0x0014 */ int Unknown14; // the draw layer
    /* 0x0018 */ int Unknown18;
    /* 0x001C */ int Unknown1C;
    // Two contexts' settings, each: a clamp, an alpha, another, then a test with two values and a float.
    /* 0x0020 */ int Unknown20;
    /* 0x0024 */ int Unknown24;
    /* 0x0028 */ int Unknown28;
    /* 0x002C */ int Unknown2C;
    /* 0x0030 */ int Unknown30;
    /* 0x0034 */ float Unknown34;
    /* 0x0038 */ int Unknown38;
    /* 0x003C */ int Unknown3C;
    /* 0x0040 */ int Unknown40;
    /* 0x0044 */ int Unknown44;
    /* 0x0048 */ int Unknown48;
    /* 0x004C */ float Unknown4C;
    /* 0x0050 */ int Unknown50; // the two contexts' textures
    /* 0x0054 */ int Unknown54;
    /* 0x0058 */ char Unknown58[8];
    /* 0x0060 */ tDrawMatrix Unknown60;
    /* 0x00A0 */ tDrawMatrix UnknownA0;
    /* 0x00E0 */ tDrawMatrix UnknownE0;
    /* 0x0120 */ t4Vector GuardBandScale; // Tricky's names, this one and the next
    /* 0x0130 */ t4Vector GuardBandOffset;
    /* 0x0140 */ tDrawMatrix Unknown140;
    /* 0x0180 */ tDrawMatrix Unknown180; // the matrix points are projected with
    /* 0x01C0 */ t4Vector ScreenScale; // Tricky's names for these two
    /* 0x01D0 */ t4Vector ScreenOffset;
    /* 0x01E0 */ tWindowRect Window;
    /* 0x01E8 */ float FOV; // Tricky's names, from here to 0x20C
    /* 0x01EC */ float FarZ;
    /* 0x01F0 */ float SortZRange;
    /* 0x01F4 */ char Unknown1F4[0xC];
    /* 0x0200 */ t4Vector SortZScale;
    /* 0x0210 */ int NumDisplayModes; // descriptive names for these three (the debug menu's resolution list)
    /* 0x0214 */ int DisplayMode;
    /* 0x0218 */ tUnknown2913B0Mode* DisplayModes;
    /* 0x021C */ int DitherEnable; // set with a 16-bit frame buffer (Tricky's names, here and below)
    /* 0x0220 */ tGsDimx DitherMatrix;
    /* 0x0228 */ int Unknown228; // set to 1 by the set-up
    /* 0x022C */ unsigned int Unknown22C[4]; // a colour, 128 for 1.0; the last is the alpha
    /* 0x023C */ float Brightness; // descriptive name (the debug menu's "Screen Brightness")
    /* 0x0240 */ int Unknown240; // the screen's width and height
    /* 0x0244 */ int Unknown244;
    /* 0x0248 */ int Unknown248;
    /* 0x024C */ int Unknown24C; // a pixel format
    /* 0x0250 */ short Interlace; // these three go to sceGsResetGraph
    /* 0x0252 */ short FieldMode;
    /* 0x0254 */ short OutputMode; // 2 is NTSC
    /* 0x0258 */ int Unknown258; // the frame buffer's width in 64-pixel units
    /* 0x025C */ int DisplayMagV;
    /* 0x0260 */ int DisplayMagH;
    /* 0x0264 */ int FrameBufferPages;
    /* 0x0268 */ int ZBufferPages;
    /* 0x026C */ int Unknown26C;
    /* 0x0270 */ int FrameBufferBase;
    /* 0x0274 */ int DisplayBufferBase;
    /* 0x0278 */ int Unknown278;
    /* 0x027C */ int Unknown27C;
    /* 0x0280 */ volatile int Unknown280; // the kick thread's state (Tricky's KickState)
    /* 0x0284 */ volatile int Unknown284[2]; // the two DMA buffers' states
    /* 0x028C */ volatile int Unknown28C; // the buffer being sent
    /* 0x0290 */ volatile int Unknown290; // the buffer queued next
    /* 0x0294 */ unsigned long* volatile Unknown294; // its packet chain
    /* 0x0298 */ int Unknown298; // set to 1 when a race ends
    /* 0x029C */ int Unknown29C; // vertical blanks since the last flip
    /* 0x02A0 */ int Unknown2A0; // interrupt handler ids
    /* 0x02A4 */ int Unknown2A4;
    /* 0x02A8 */ int Unknown2A8; // semaphores
    /* 0x02AC */ int Unknown2AC;
    /* 0x02B0 */ int Unknown2B0; // the kick thread
    /* 0x02B4 */ char Unknown2B4[0xC];
    /* 0x02C0 */ char ThreadStack[0x1000]; // the kick thread's
    /* 0x12C0 */ int ZBufferPage; // the page the z buffer starts at
    /* 0x12C4 */ int Unknown12C4[4];
    /* 0x12D4 */ int Unknown12D4;
    /* 0x12D8 */ char Unknown12D8[8];
    /* 0x12E0 */ tDrawMatrix Unknown12E0; // the view's matrix
    /* 0x1320 */ tDrawMatrix ScreenMatrix; // Tricky's names for this one and the next
    /* 0x1360 */ float Unknown1360[8]; // the screen's least and most, four floats each
    /* 0x1380 */ tDrawMatrix ScreenNetMatrix; // the product of the two
    /* 0x13C0 */ int Unknown13C0; // set once the product is made
    /* 0x13C4 */ int Unknown13C4; // 1 for 16/9 (the debug menu's "Aspect Ratio")
    /* 0x13C8 */ char Unknown13C8[8];
    /* 0x13D0 */ tDrawLightMats LightMats; // the lighting matrices, copied from a tLightMats
    /* 0x1450 */ char* Unknown1450;
    /* 0x1454 */ int Unknown1454; // how many vertices the array at 0x1450 has
    /* 0x1458 */ unsigned long* VifPtr; // where the next packet goes (Tricky's name)
    /* 0x145C */ unsigned long* Unknown145C; // where the frame's packets start
    /* 0x1460 */ char* Unknown1460; // the block the two DMA buffers are cut from
    /* 0x1464 */ char* Unknown1464; // the first of the two DMA buffers
    /* 0x1468 */ int Unknown1468; // the buffer being filled
    /* 0x146C */ int Unknown146C;
    /* 0x1470 */ float Unknown1470; // 1 plus the screen brightness
    /* 0x1474 */ int Unknown1474; // the view being drawn
    /* 0x1478 */ struct tViewRect { int X, Y, W, H; } Unknown1478[2][2]; // per buffer and view
    /* 0x14B8 */ int Unknown14B8[2][2];
    /* 0x14C8 */ char Unknown14C8[8];
    /* 0x14D0 */ tDepthQueueEntry Unknown14D0[2][2][10]; // per buffer and view
    /* 0x3CD0 */ tPointQueue Unknown3CD0[2][2];
    /* 0x4AD0 */ char* Unknown4AD0;
};
extern cUnknown2913B0 D_002913B0;

class cUnknown295E90 {
public:
    // bx/appman's copies of inline forwarders and of the view rectangle's setter.
    void PurgeTextures();
    void UploadTextures();
    void InitTextures(int value);
    void func_00185D88(int textureId, int context);
    void func_00185DA8(int layer);
    void func_00185DB8(int value, int value2, float f);
    void func_00185DC8(int value);
    void func_00185DD8(float x, float y, float w, float h);
    void DrawFrame();
    // ai/boarderrender's copies of inline forwarders (the other files call these).
    void RestoreFrameLock();
    void ShadowClearLockTexture(int textureId, const tARGB& colour);
    void LockFrameToTexture(int index);
    void SetAlphaSort(int value, int value2);
    void SetDepthMask(int value);
    void func_0011ED58(int numVertices, const tBxVertex* vertices, int unknown);
    void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                       const tARGB& colour);
    void RenderParticleEmitter(const class tParticleEmitter& emitter);
    void func_0011ECD8(int textureId, int context); // Tricky's cPS2GraphicsMan::SetTexture
    void SetDrawLayer(int layer); // Tricky's func_001E9458
    void SetPixelTest(int value, int value2, float f); // Tricky's func_001E9478
    void SetBlendMode(int value); // Tricky's func_001E9418
    void DrawMenuStrip(int numVertices, const tBxVertex* vertices, int unknown); // Tricky's DrawMenuStrip
    // The 2D renderer's copies of two inline functions: Tricky's RenderLineStrip, and one nothing there calls.
    void RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown);
    void func_001A03A0(int count, const tBxVertex* vertices);
    // Tricky's AddTexture; returns the texture's id.
    int AddTexture(void* pixels, int width, int height, int unknown, int bits, const char* name, void* palette,
                      int one, int type);
    // Adds a shape whose colours are in a second shape.
    int AddTexture(SHAPE* shape, SHAPE* clut, const char* name, int type);
    void SetNewTextureData(SHAPE* shape, int textureId); // gives a texture new pixels
    // render/unknown295e90's copies of SetTexture, SetBlendMode and the line strip.
    void func_001BF290(int textureId, int context);
    void func_001BF2B0(int value);
    void func_001BF2C0(int numVertices, const tBxVertex* vertices, int unknown);
    // Tricky's AddLockedFrameTexture; returns the texture's id.
    int AddLockedFrameTexture(int width, int height, int one);
    int ClipBoxToView(const t4Vector& min, const t4Vector& max); // 1 when the box is out of view; Tricky's func_001E1B10
    // Draws a circle around the point, facing the view.
    void DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail);
    // Draws a world model.
    void RenderModel(tUVScrollModel* model, tWorldMaterial* materials, const tInstanceRecord* inst,
                       const t4Matrix* matrix, int arg, const t2Vector* offsets);
    // Draws a world model with a rotation and an offset for each mesh.
    void RenderModel(tUVScrollModel* model, tWorldMaterial* materials, const t4Vector* position, tLightMats* lights,
                       t4Matrix** rotations, t4Vector* offsets);
    // util/menu's copies of the four inline functions at the top; nothing calls them.
    void func_00193060(int textureId, int context);
    void func_00193080(int layer);
    void func_00193090(int value, int value2, float f);
    void func_001930A0(int value);
    // main/game's copies of three functions that pass the call on to the draw state.
    void func_00189FF8();
    void func_0018A008();
    void func_0018A018(int value);
    // object/animobject's copy of the inline SetPixelTest.
    void func_0019F5D0(int value, int value2, float f);
    // render/ps2bezierman's copy of the inline SetPixelTest.
    void func_001D7BD8(int value, int value2, float f);
    // render/font's copies of the inline functions that pass on SetTexture and SetBlendMode.
    void func_001A2550(int textureId, int context);
    void func_001A2570(int value);
    // The functions main/loadmodules calls, each of which passes the call on to the draw state, and that file's
    // copies of them (0x217810 on).
    void func_00168730();
    void func_00168740();
    void func_00168750(int value);
    void func_001689A8();
    void SetTextureClamp(int value);
    int AddTexture(SHAPE* shape, const char* name, int unknown); // adds a shape as a texture; returns its id
    void func_00217810();
    void func_00217820();
    void func_00217830(int value);
    void func_00217840(int textureId, int context);
    void func_00217860(int value);
    void func_00217870(int layer);
    void func_002178D0();
    void SetViewportWindow(float x, float y, float w, float h); // sets the view's rectangle
    void func_00131958(float fov, float zNear, float zFar) asm("func_00131958");
    void PopViewport(); // goes back to the view before
    void func_00217880(float x, float y, float w, float h); // main/loadmodules's copy of it
    // object/spline3d's copies of SetTexture, SetBlendMode and the line strip.
    void func_00218F80(int textureId, int context);
    void func_00218FA0(int value);
    void func_00218FB0(int numVertices, const tBxVertex* vertices, int unknown);
    void SetTexture(int textureId, int context); // render/ps2graphicsman's copy of SetTexture
    // _Unknown/tu_00165A10's and tu_0017EA00's copies of the view setters.
    void func_001708B0(float x, float y, float w, float h);
    void func_0016A508(float x, float y, float w, float h);
    void func_0017E808(float fov, float zNear, float zFar);
    void func_00168900(float fov, float zNear, float zFar);
    void func_00168958(float x, float y, float w, float h);
    void SetViewportPerspective(float fov, float zNear, float zFar);
    void func_00180DA0(float x, float y, float w, float h);
    // _Unknown/tu_001720C0's copies of the view setters.
    void func_00176FA0(float fov, float zNear, float zFar);
    void func_00176FF8(float x, float y, float w, float h);
    // visualfx/snowfall's copies of SetTexture, SetPixelTest, two more forwarders and the snow box draw.
    void func_001C27E8(int textureId, int context);
    void func_001C2808(int value, int value2, float f);
    void func_001C2818(int value);
    void func_001C2828(int value);
    void RenderSnowBoxFlakes(const tSnowBoxData& box);
    // object/objnodes's copies of the forwarders and of the view setters.
    void func_001C0840(int value);
    void func_001C0850(int layer);
    void func_001C0860(int value, int value2, float f);
    void func_001C0870(int value);
    void func_001C0880(int value);
    void setPerspective(float fov, float zNear, float zFar);
    void func_001C08F8(float x, float y, float w, float h);
    void func_001C0948();
    void ApplyView();
    void SetViewportWindow(const tRect& rect);
    void func_00131838() asm("func_00131838");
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
        D_002913B0.SetViewportOrthographic(view.X, view.Y, view.W, view.H, zNear, zFar, left, top, right, bottom);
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
    /* 0x0D0 */ tStackMatrix Unknown0D0[12]; // the matrix stack
    /* 0x3D0 */ int Unknown3D0; // its depth
    /* 0x3D4 */ tDrawMatrix* Unknown3D4; // the matrix being built
};
extern cUnknown295E90 D_00295E90;

#endif /* RENDER_UNKNOWN295E90_H */
