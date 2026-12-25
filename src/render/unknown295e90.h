// This game's graphics objects (unnamed). SSX Tricky reaches its graphics manager through the application
// (D_00337C58->Unknown724) and calls virtuals of cGraphicsMan; here the manager is an object of its own with plain
// member functions, most of which pass the call on to a second object, the draw state.
// The one declaration of the class for util/menu, object/railmannode, the animated-object nodes
// (object/animobject), the 2D renderer and render/font. Each of those files holds its own out-of-line copies
// of the inline functions it uses; they are declared here under their own addresses.
#ifndef RENDER_UNKNOWN295E90_H
#define RENDER_UNKNOWN295E90_H

#include "math/vector.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h" // cPS2GraphicsMan

struct tARGB;
class tParticleEmitter;
struct tInstanceRecord; // object/counternode.h
struct tUVScrollModel;  // object/railmannode.h: a world model
struct tWorldMaterial;  // object/railmannode.h
struct tSnowBoxData;    // visualfx/snowfall
struct tRect;           // main/game.h

struct SHAPE;

struct tStackMatrix : tDrawMatrix {
    tStackMatrix() {}
};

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
    void BoarderRenderSetTexture(int textureId, int context); // Tricky's cPS2GraphicsMan::SetTexture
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
    void ModulePurgeTextures();
    void ModuleUploadTextures();
    void ModuleInitTextures(int value);
    void ModuleDrawFrame();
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
    // fe/fe3dmodule's and tu_0017EA00's copies of the view setters.
    void ScreenSetViewportWindow(float x, float y, float w, float h);
    void ObjectSetViewportWindow(float x, float y, float w, float h);
    void CustScreenSetViewportPerspective(float fov, float zNear, float zFar);
    void ModuleSetViewportPerspective(float fov, float zNear, float zFar);
    void ModuleSetViewportWindow(float x, float y, float w, float h);
    void SetViewportPerspective(float fov, float zNear, float zFar);
    void PlayerScreenSetViewportWindow(float x, float y, float w, float h);
    // _Unknown/tu_001720C0's copies of the view setters.
    void ModeScreenSetViewportPerspective(float fov, float zNear, float zFar);
    void ModeScreenSetViewportWindow(float x, float y, float w, float h);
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
        tView& view = ViewportStack[mViewportStackIdx];
        view.IsOrthographic = 1;
        view.Left = left;
        view.Top = top;
        view.Right = right;
        view.Bottom = bottom;
        view.ZNear = zNear;
        view.ZFar = zFar;
        D_002913B0.SetViewportOrthographic(view.X, view.Y, view.W, view.H, zNear, zFar, left, top, right, bottom);
    }
    int getDrawLayer() { return D_002913B0.State.DrawLayer; } // descriptive name; Tricky's func_001E9448

    // The viewport and matrix stacks, under the names of SSX Tricky's cPS2GraphicsMan members.
    struct tView { // descriptive name; size 0x30
        /* 0x00 */ int IsOrthographic;
        /* 0x04 */ float X; // the rectangle (descriptive names)
        /* 0x08 */ float Y;
        /* 0x0C */ float W;
        /* 0x10 */ float H;
        /* 0x14 */ float ZNear;
        /* 0x18 */ float ZFar;
        /* 0x1C */ float Fov; // the field of view
        /* 0x20 */ float Left;
        /* 0x24 */ float Top;
        /* 0x28 */ float Right;
        /* 0x2C */ float Bottom;
    };
    /* 0x000 */ tView ViewportStack[4];
    /* 0x0C0 */ int mViewportStackIdx; // the one in use
    /* 0x0C4 */ char Unknown0C4[0xC];
    /* 0x0D0 */ tStackMatrix ViewStack[12]; // the matrix stack
    /* 0x3D0 */ int mViewStackIdx; // its depth
    /* 0x3D4 */ tDrawMatrix* CurrentView; // the matrix being built
};
extern cUnknown295E90 D_00295E90;

#endif /* RENDER_UNKNOWN295E90_H */
