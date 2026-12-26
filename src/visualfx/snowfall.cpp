#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "main/game.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "render/graphicsman.h"
#include "visualfx/effectsloader.h"

// A box of snow, sent to VU1 as it is (SSX 3 has another layout under this name). Size 0x90.
struct tSnowBoxData {
    /* 0x00 */ int Count;
    /* 0x04 */ float RangeBase; // a flake's size is this and RangeScale times a random number from 1 to 2
    /* 0x08 */ float RangeScale;
    /* 0x10 */ t4Vector Seed;
    /* 0x20 */ t4Vector Origin;
    /* 0x30 */ t4Vector AxisX;
    /* 0x40 */ t4Vector AxisY;
    /* 0x50 */ t4Vector AxisZ;
    /* 0x60 */ t4Vector Color;
    /* 0x70 */ t4Vector Uv0; // the corners of the texture (render/vu/snow.vu)
    /* 0x80 */ t4Vector Uv1;
};

class cSnowFallMan : public cBxObjNode {
public:
    cSnowFallMan(int bucket);
    virtual void update();
    virtual void render();
    void initCells();
    void setAlpha(float alpha);
    void setDensity(float density);
    void setCellSize(float size);
    void setRange(float smallest, float largest);
    void setVelocity(const t4Vector& velocity);
    void wrapOffset();
    void drawBox(const t4Vector& corner, tSnowBoxData* cell);
    void drawBoxes(const t4Vector& centre, int x, int y, int z, int depth, int inside);

    /* 0x010 */ tSnowBoxData Cells[2][2][2];
    /* 0x490 */ t4Vector Offset;
    /* 0x4A0 */ t4Vector Velocity;
    /* 0x4B0 */ float Alpha;
    /* 0x4B4 */ float Density;
    /* 0x4B8 */ float CellSize;
    /* 0x4BC */ float MinFlakeSize; // descriptive name
    /* 0x4C0 */ float MaxFlakeSize; // descriptive name
};
#endif

INCLUDE_ASM("visualfx/snowfall", __12cSnowFallMani);
#ifdef SKIP_ASM
// Snow that falls at three metres a second, in eight boxes that are repeated around the view.
cSnowFallMan::cSnowFallMan(int bucket) : cBxObjNode(bucket)
{
    Offset = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Velocity = t4Vector(0.0f, 0.0f, -300.0f, 0.0f);
    Density = 0.5f;
    Alpha = 0.1875f;
    CellSize = 350.0f;
    MinFlakeSize = 2.0f;
    MaxFlakeSize = 3.0f;
    initCells();
}
#endif

INCLUDE_ASM("visualfx/snowfall", initCells__12cSnowFallMan);
#ifdef SKIP_ASM
// Sets up the eight boxes, each with random seeds.
void cSnowFallMan::initCells()
{
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Count = count;
        cell->RangeBase = MinFlakeSize + MinFlakeSize - MaxFlakeSize;
        cell->RangeScale = MaxFlakeSize - MinFlakeSize;
        cell->Seed.Vector.X = frand(1.0f, 2.0f);
        cell->Seed.Vector.Z = frand(1.0f, 2.0f);
        cell->Seed.Vector.W = frand(1.0f, 2.0f);
        cell->Seed.Vector.Y = frand(1.0f, 2.0f);
        cell->AxisX = t4Vector(CellSize, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, CellSize, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, CellSize, 0.0f);
        cell->Color = t4Vector(128.0f, 128.0f, 128.0f, Alpha * 128.0f);
        cell->Uv0 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        cell->Uv1 = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", setAlpha__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::setAlpha(float alpha)
{
    Alpha = alpha;
}
#endif

INCLUDE_ASM("visualfx/snowfall", setDensity__12cSnowFallManf);
#ifdef SKIP_ASM
// How many flakes there are to a cubic metre.
void cSnowFallMan::setDensity(float density)
{
    Density = density;
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Count = count;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", setCellSize__12cSnowFallManf);
#ifdef SKIP_ASM
// The side of a box, in centimetres.
void cSnowFallMan::setCellSize(float size)
{
    CellSize = size;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->AxisX = t4Vector(CellSize, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, CellSize, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, CellSize, 0.0f);
    }
    wrapOffset();
}
#endif

INCLUDE_ASM("visualfx/snowfall", setRange__12cSnowFallManff);
#ifdef SKIP_ASM
// The sizes of the smallest and the largest flake.
void cSnowFallMan::setRange(float smallest, float largest)
{
    MinFlakeSize = smallest;
    MaxFlakeSize = largest;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->RangeBase = MinFlakeSize + MinFlakeSize - MaxFlakeSize;
        cell->RangeScale = MaxFlakeSize - MinFlakeSize;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", setVelocity__12cSnowFallManRC8t4Vector);
#ifdef SKIP_ASM
void cSnowFallMan::setVelocity(const t4Vector& velocity)
{
    Velocity = velocity;
}
#endif

INCLUDE_ASM("visualfx/snowfall", wrapOffset__12cSnowFallMan);
#ifdef SKIP_ASM
// Keeps the offset within the two boxes that lie side by side in each direction.
void cSnowFallMan::wrapOffset()
{
    float span = CellSize + CellSize;
    float inverse = 1.0f / span;
    t4Vector shift(static_cast<int>(Offset.Vector.X * inverse) * span,
                   static_cast<int>(Offset.Vector.Y * inverse) * span,
                   static_cast<int>(Offset.Vector.Z * inverse) * span, 0.0f);
    Offset -= shift;
}
#endif

INCLUDE_ASM("visualfx/snowfall", update__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::update()
{
    t4Vector step = Velocity * (1.0f / 60.0f);
    Offset += step;
    wrapOffset();
}
#endif

INCLUDE_ASM("visualfx/snowfall", drawBox__12cSnowFallManRC8t4VectorP12tSnowBoxData);
#ifdef SKIP_ASM
// Draws one box at a corner.
void cSnowFallMan::drawBox(const t4Vector& corner, tSnowBoxData* cell)
{
    if (cell->Count) {
        t4Vector origin = corner - t4Vector(CellSize, CellSize, CellSize, 0.0f);
        cell->Origin = origin;
        gGraphicsMan.RenderSnowBoxFlakes(*cell);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", drawBoxes__12cSnowFallManRC8t4Vectoriiiii);
#ifdef SKIP_ASM
// Descriptive name: the remainder, moved into [0, range).
inline int wrapIndex(int value, int range)
{
    int index = value % range;
    return index >= 0 ? index : index + range;
}

// Splits the cube of 16 boxes around the view into eighths, skips those out of sight and draws the boxes that are left,
// faded out towards seven boxes away.
void cSnowFallMan::drawBoxes(const t4Vector& centre, int x, int y, int z, int depth, int inside)
{
    if (depth == 4) {
        float half = CellSize * 0.5f;
        t4Vector corner = centre - t4Vector(half, half, half, 0.0f);
        float limit = CellSize * 7.0f;
        tSnowBoxData* cell = &Cells[wrapIndex(x, 2)][wrapIndex(y, 2)][wrapIndex(z, 2)];
        cGame* game = gApplication.getGame();
        tGameView* view = &game->Views[game->CurrentView];
        float distance = ~(corner - view->View.Position);
        if (distance < limit) {
            float alpha = Alpha;
            if (distance > limit - CellSize) {
                alpha *= (limit - distance) / CellSize;
            }
            cell->Color = t4Vector(128.0f, 128.0f, 128.0f, alpha * 128.0f);
            drawBox(corner, cell);
        }
    } else {
        int count = 1 << (3 - depth);
        int high = count >> 1;
        int low = -((count + 1) >> 1);
        float half = CellSize * 0.5f * count;
        t4Vector extent(half, half, half, 0.0f);
        for (int i = 0; i < 8; i++) {
            t4Vector part = centre;
            part.Vector.X += i & 1 ? -half : half;
            part.Vector.Y += i & 2 ? -half : half;
            part.Vector.Z += i & 4 ? -half : half;
            int seen = inside;
            if (!seen) {
                t4Vector min = part - extent;
                t4Vector max = part + extent;
                int clip = gGraphicsMan.ClipBoxToView(min, max);
                seen = 1;
                if (clip == 1) {
                    continue;
                }
                if (clip) {
                    seen = 0;
                }
            }
            drawBoxes(part, i & 1 ? x + low : x + high, i & 2 ? y + low : y + high, i & 4 ? z + low : z + high,
                          depth + 1, seen);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", render__12cSnowFallMan);
#ifdef SKIP_ASM
// Draws the snow around the current view.
void cSnowFallMan::render()
{
    if (!gApplication.getGame()->IsSnowing) {
        return;
    }
    tGameView* view = &gApplication.getGame()->Views[gApplication.getGame()->CurrentView];
    float density = view->Boarder->SnowDensity;
    if (density != Density) {
        setDensity(density);
    }
    cRenderView* eye = &gApplication.getGame()->Views[gApplication.getGame()->CurrentView].View;
    t4Vector position = eye->Position - Offset;
    int x = static_cast<int>(EA::Math::fFloor(position.Vector.X / CellSize + 0.5f));
    int y = static_cast<int>(EA::Math::fFloor(position.Vector.Y / CellSize + 0.5f));
    int z = static_cast<int>(EA::Math::fFloor(position.Vector.Z / CellSize + 0.5f));
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetBlendMode(GM_BLEND_ADD);
    gGraphicsMan.BoarderRenderSetTexture(gApplication.getGame()->EffectsLoader->Textures[19], 1);
    t4Vector centre = Offset + CellSize * t4Vector(x, y, z, 0.0f);
    drawBoxes(centre, x, y, z, 0, 0);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
}
#endif

INCLUDE_ASM("visualfx/snowfall", _GLOBAL_$I$__12cSnowFallMani);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("visualfx/snowfall", snowfallSetTexture__12cGraphicsManii);
#ifdef SKIP_ASM
void cGraphicsMan::snowfallSetTexture(int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", snowfallSetPixelTest__12cGraphicsManiif);
#ifdef SKIP_ASM
void cGraphicsMan::snowfallSetPixelTest(int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("visualfx/snowfall", snowfallSetDepthMask__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::snowfallSetDepthMask(int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("visualfx/snowfall", snowfallSetBlendMode__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::snowfallSetBlendMode(int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("visualfx/snowfall", RenderSnowBoxFlakes__12cGraphicsManRC12tSnowBoxData);
#ifdef SKIP_ASM
void cGraphicsMan::RenderSnowBoxFlakes(const tSnowBoxData& box)
{
    gPS2GraphicsMan.RenderSnowBoxFlakes(box);
}
#endif

INCLUDE_ASM("visualfx/snowfall", _$_12cSnowFallMan);
