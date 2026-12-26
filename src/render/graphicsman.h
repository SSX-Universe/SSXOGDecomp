// This game's graphics manager: descriptive names; its functions are those of SSX Tricky's cGraphicsMan. SSX Tricky
// reaches its graphics manager through the application
// (gpApplication->Unknown724) and calls virtuals of cGraphicsMan; here the manager is an object of its own with plain
// member functions, most of which pass the call on to a second object, the draw state.
// The one declaration of the class for util/menu, object/railmannode, the animated-object nodes
// (object/animobject), the 2D renderer and render/font. Each of those files holds its own out-of-line copies
// of the inline functions it uses; they are declared here under their own addresses.
#ifndef RENDER_GRAPHICSMAN_H
#define RENDER_GRAPHICSMAN_H

#include "math/vector.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h" // cPS2GraphicsMan

struct tARGB;
class tParticleEmitter;
struct tInstanceRecord; // object/counternode.h
struct tMdrModelFile;   // render/mdrmodel.h: a model
struct tWorldMaterial;  // world/coursedata.h
struct tSnowBoxData;    // visualfx/snowfall
struct tRect;           // main/game.h

struct SHAPE;

struct tStackMatrix : tDrawMatrix {
    tStackMatrix() {}
};

class cGraphicsMan {
public:
    // bx/appman's copies of inline forwarders and of the view rectangle's setter.
    void PurgeTextures();
    void UploadTextures();
    void InitTextures(int value);
    void appManSetTexture(int textureId, int context);
    void appManSetDrawLayer(int layer);
    void appManSetPixelTest(int value, int value2, float f);
    void appManSetBlendMode(int value);
    void appManSetViewportWindow(float x, float y, float w, float h);
    void replaySetViewportPerspective(float fov, float zNear, float zFar); // ui/replayoverlay's copies, these two
    void replaySetViewportWindow(float x, float y, float w, float h);
    void DrawFrame();
    // ai/boarderrender's copies of inline forwarders (the other files call these).
    void RestoreFrameLock();
    void ShadowClearLockTexture(int textureId, const tARGB& colour);
    void LockFrameToTexture(int index);
    void SetAlphaSort(int value, int value2);
    void SetDepthMask(int value);
    void boarderrenderRenderStrip(int numVertices, const tBxVertex* vertices, int unknown);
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
    void render2dDrawMenuStrip(int count, const tBxVertex* vertices);
    // Tricky's AddTexture; returns the texture's id.
    int AddTexture(void* pixels, int width, int height, int unknown, int bits, const char* name, void* palette,
                      int one, int type);
    // Adds a shape whose colours are in a second shape.
    int AddTexture(SHAPE* shape, SHAPE* clut, const char* name, int type);
    void SetNewTextureData(SHAPE* shape, int textureId); // gives a texture new pixels
    // render/graphicsman's copies of SetTexture, SetBlendMode and the line strip.
    void graphicsSetTexture(int textureId, int context);
    void graphicsSetBlendMode(int value);
    void graphicsRenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown);
    // Tricky's AddLockedFrameTexture; returns the texture's id.
    int AddLockedFrameTexture(int width, int height, int one);
    // 1 when the box is out of view; Tricky's func_001E1B10
    int ClipBoxToView(const t4Vector& min, const t4Vector& max);
    // Draws a circle around the point, facing the view.
    void DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail);
    // Draws a world model.
    void RenderModel(tMdrModelFile* model, tWorldMaterial* materials, const tInstanceRecord* inst,
                       const t4Matrix* matrix, int arg, const t2Vector* offsets);
    // Draws a world model with a rotation and an offset for each mesh.
    void RenderModel(tMdrModelFile* model, tWorldMaterial* materials, const t4Vector* position, tLightMats* lights,
                       t4Matrix** rotations, t4Vector* offsets);
    // util/menu's copies of the four inline functions at the top; nothing calls them.
    void menuSetTexture(int textureId, int context);
    void menuSetDrawLayer(int layer);
    void menuSetPixelTest(int value, int value2, float f);
    void menuSetBlendMode(int value);
    // main/game's copies of three functions that pass the call on to the draw state.
    void gamePurgeTextures();
    void gameUploadTextures();
    void gameInitTextures(int value);
    // object/animobject's copy of the inline SetPixelTest.
    void animObjectSetPixelTest(int value, int value2, float f);
    // render/ps2bezierman's copy of the inline SetPixelTest.
    void bezierManSetPixelTest(int value, int value2, float f);
    // render/font's copies of the inline functions that pass on SetTexture and SetBlendMode.
    void fontSetTexture(int textureId, int context);
    void fontSetBlendMode(int value);
    // The functions main/loadmodules calls, each of which passes the call on to the draw state, and that file's
    // copies of them (0x217810 on).
    void ModulePurgeTextures();
    void ModuleUploadTextures();
    void ModuleInitTextures(int value);
    void ModuleDrawFrame();
    void SetTextureClamp(int value);
    int AddTexture(SHAPE* shape, const char* name, int unknown); // adds a shape as a texture; returns its id
    void loadModulesPurgeTextures();
    void loadModulesUploadTextures();
    void loadModulesInitTextures(int value);
    void loadModulesSetTexture(int textureId, int context);
    void loadModulesSetTextureClamp(int value);
    void loadModulesSetDrawLayer(int layer);
    void loadModulesDrawFrame();
    void SetViewportWindow(float x, float y, float w, float h); // sets the view's rectangle
    void lessonManSetViewportPerspective(float fov, float zNear, float zFar) asm("lessonManSetViewportPerspective");
    void PopViewport(); // goes back to the view before
    void loadModulesSetViewportWindow(float x, float y, float w, float h); // main/loadmodules's copy of it
    // object/spline3d's copies of SetTexture, SetBlendMode and the line strip.
    void spline3dSetTexture(int textureId, int context);
    void spline3dSetBlendMode(int value);
    void spline3dRenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown);
    void SetTexture(int textureId, int context); // render/ps2graphicsman's copy of SetTexture
    // fe/fe3dmodule's and fe/fe3dflipbookscreen's copies of the view setters.
    void ScreenSetViewportWindow(float x, float y, float w, float h);
    void ObjectSetViewportWindow(float x, float y, float w, float h);
    void CustScreenSetViewportPerspective(float fov, float zNear, float zFar);
    void ModuleSetViewportPerspective(float fov, float zNear, float zFar);
    void ModuleSetViewportWindow(float x, float y, float w, float h);
    void SetViewportPerspective(float fov, float zNear, float zFar);
    void PlayerScreenSetViewportWindow(float x, float y, float w, float h);
    // fe/fe3doptionscreen's copies of the view setters.
    void ModeScreenSetViewportPerspective(float fov, float zNear, float zFar);
    void ModeScreenSetViewportWindow(float x, float y, float w, float h);
    // visualfx/snowfall's copies of SetTexture, SetPixelTest, two more forwarders and the snow box draw.
    void snowfallSetTexture(int textureId, int context);
    void snowfallSetPixelTest(int value, int value2, float f);
    void snowfallSetDepthMask(int value);
    void snowfallSetBlendMode(int value);
    void RenderSnowBoxFlakes(const tSnowBoxData& box);
    // object/objnodes's copies of the forwarders and of the view setters.
    void objNodesSetTextureClamp(int value);
    void objNodesSetDrawLayer(int layer);
    void objNodesSetPixelTest(int value, int value2, float f);
    void objNodesSetDepthMask(int value);
    void objNodesSetBlendMode(int value);
    void setPerspective(float fov, float zNear, float zFar);
    void objNodesSetViewportWindow(float x, float y, float w, float h);
    void objNodesDrawFrame();
    void ApplyView();
    void SetViewportWindow(const tRect& rect);
    void lessonManApplyView() asm("lessonManApplyView");
    tDrawMatrix* getMatrixStack();
    // Descriptive name (an inline of the original, inferred): a flat view of a rectangle.
    void setOrtho(float left, float top, float width, float height, float zNear, float zFar)
    {
        tView& view = ViewportStack[mViewportStackIdx];
        view.IsOrthographic = 1;
        view.Left = left;
        view.Top = top;
        view.OrthoWidth = width;
        view.OrthoHeight = height;
        view.ZNear = zNear;
        view.ZFar = zFar;
        gPS2GraphicsMan.SetViewportOrthographic(view.X, view.Y, view.W, view.H, zNear, zFar, left, top, width, height);
    }
    int getDrawLayer() { return gPS2GraphicsMan.State.DrawLayer; } // descriptive name; Tricky's func_001E9448
    int getAlphaSort() { return gPS2GraphicsMan.State.AlphaSort; } // descriptive name
    float getWidth() { return gPS2GraphicsMan.FrameWidth; } // descriptive name
    float getHeight() { return gPS2GraphicsMan.FrameHeight; } // descriptive name
    // Descriptive names (inlines of the original, inferred from the asserted depths): the view and matrix stacks.
    void pushView()
    {
        ASSERT(mViewportStackIdx < 3);
        ViewportStack[mViewportStackIdx + 1] = ViewportStack[mViewportStackIdx];
        mViewportStackIdx++;
    }
    void pushMatrix()
    {
        ASSERT(mViewStackIdx < 12);
        CurrentView[1] = *CurrentView;
        CurrentView++;
        mViewStackIdx++;
    }
    void popMatrix()
    {
        ASSERT(mViewStackIdx > 0);
        mViewStackIdx--;
        CurrentView--;
        gPS2GraphicsMan.setView(*CurrentView);
    }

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
        /* 0x28 */ float OrthoWidth; // of what the flat view shows, from Left and Top on; descriptive names
        /* 0x2C */ float OrthoHeight;
    };
    /* 0x000 */ tView ViewportStack[4];
    /* 0x0C0 */ int mViewportStackIdx; // the one in use
    /* 0x0C4 */ char Pad0C4[0xC]; // the matrices are on a 16-byte boundary
    /* 0x0D0 */ tStackMatrix ViewStack[12]; // the matrix stack
    /* 0x3D0 */ int mViewStackIdx; // its depth
    /* 0x3D4 */ tDrawMatrix* CurrentView; // the matrix being built
    /* 0x3D8 */ int Unknown3D8[2]; // zeros nothing reads, up to the next object
};
extern cGraphicsMan gGraphicsMan; // descriptive name

#endif /* RENDER_GRAPHICSMAN_H */
