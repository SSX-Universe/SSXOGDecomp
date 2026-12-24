#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "main/game.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "render/unknown295e90.h"

// A box of snow, sent to VU1 as it is (SSX 3 has another layout under this name). Size 0x90.
struct tSnowBoxData {
    /* 0x00 */ int Count;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ t4Vector Seed;
    /* 0x20 */ t4Vector Origin;
    /* 0x30 */ t4Vector AxisX;
    /* 0x40 */ t4Vector AxisY;
    /* 0x50 */ t4Vector AxisZ;
    /* 0x60 */ t4Vector Color;
    /* 0x70 */ t4Vector Unknown70;
    /* 0x80 */ t4Vector Unknown80;
};

class cSnowFallMan : public cBxObjNode {
public:
    cSnowFallMan(int bucket);
    virtual void update();
    virtual void func_001C2510();
    void func_001C1CF0();
    void func_001C1EE8(float alpha);
    void func_001C1EF0(float density);
    void func_001C1F48(float size);
    void func_001C1FD8(float first, float second);
    void func_001C2020(const t4Vector& velocity);
    void func_001C2030();
    void func_001C2120(const t4Vector& corner, tSnowBoxData* cell);
    void func_001C2188(const t4Vector& centre, int x, int y, int z, int depth, int inside);

    /* 0x010 */ tSnowBoxData Cells[2][2][2];
    /* 0x490 */ t4Vector Offset;
    /* 0x4A0 */ t4Vector Velocity;
    /* 0x4B0 */ float Alpha;
    /* 0x4B4 */ float Density;
    /* 0x4B8 */ float CellSize;
    /* 0x4BC */ float Unknown4BC;
    /* 0x4C0 */ float Unknown4C0;
};
#endif

INCLUDE_ASM("visualfx/snowfall", __12cSnowFallMani);
#ifdef SKIP_ASM
cSnowFallMan::cSnowFallMan(int bucket) : cBxObjNode(bucket)
{
    Offset = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Velocity = t4Vector(0.0f, 0.0f, -300.0f, 0.0f);
    Density = 0.5f;
    Alpha = 0.1875f;
    CellSize = 350.0f;
    Unknown4BC = 2.0f;
    Unknown4C0 = 3.0f;
    func_001C1CF0();
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C1CF0__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C1CF0()
{
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Count = count;
        cell->Unknown04 = Unknown4BC + Unknown4BC - Unknown4C0;
        cell->Unknown08 = Unknown4C0 - Unknown4BC;
        cell->Seed.Vector.X = frand(1.0f, 2.0f);
        cell->Seed.Vector.Z = frand(1.0f, 2.0f);
        cell->Seed.Vector.W = frand(1.0f, 2.0f);
        cell->Seed.Vector.Y = frand(1.0f, 2.0f);
        cell->AxisX = t4Vector(CellSize, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, CellSize, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, CellSize, 0.0f);
        cell->Color = t4Vector(128.0f, 128.0f, 128.0f, Alpha * 128.0f);
        cell->Unknown70 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        cell->Unknown80 = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C1EE8__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C1EE8(float alpha)
{
    Alpha = alpha;
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C1EF0__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C1EF0(float density)
{
    Density = density;
    int count = static_cast<int>(Density * (CellSize * CellSize * CellSize / 1000000.0f));
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Count = count;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C1F48__12cSnowFallManf);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C1F48(float size)
{
    CellSize = size;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->AxisX = t4Vector(CellSize, 0.0f, 0.0f, 0.0f);
        cell->AxisY = t4Vector(0.0f, CellSize, 0.0f, 0.0f);
        cell->AxisZ = t4Vector(0.0f, 0.0f, CellSize, 0.0f);
    }
    func_001C2030();
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C1FD8__12cSnowFallManff);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C1FD8(float first, float second)
{
    Unknown4BC = first;
    Unknown4C0 = second;
    tSnowBoxData* cell = &Cells[0][0][0];
    for (int i = 0; i < 8; i++, cell++) {
        cell->Unknown04 = Unknown4BC + Unknown4BC - Unknown4C0;
        cell->Unknown08 = Unknown4C0 - Unknown4BC;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2020__12cSnowFallManRC8t4Vector);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C2020(const t4Vector& velocity)
{
    Velocity = velocity;
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2030__12cSnowFallMan);
#ifdef SKIP_ASM
void cSnowFallMan::func_001C2030()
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
    func_001C2030();
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2120__12cSnowFallManRC8t4VectorP12tSnowBoxData);
#ifdef SKIP_ASM
// Draws one box at a corner.
void cSnowFallMan::func_001C2120(const t4Vector& corner, tSnowBoxData* cell)
{
    if (cell->Count) {
        t4Vector origin = corner - t4Vector(CellSize, CellSize, CellSize, 0.0f);
        cell->Origin = origin;
        D_00295E90.func_001C2838(*cell);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2188__12cSnowFallManRC8t4Vectoriiiii);
#ifdef SKIP_ASM
// Descriptive name: the remainder, moved into [0, range).
inline int wrapIndex(int value, int range)
{
    int index = value % range;
    return index >= 0 ? index : index + range;
}

// Splits the cube of 16 boxes around the view into eighths, skips those out of sight and draws the boxes that are left,
// faded out towards seven boxes away.
void cSnowFallMan::func_001C2188(const t4Vector& centre, int x, int y, int z, int depth, int inside)
{
    if (depth == 4) {
        float half = CellSize * 0.5f;
        t4Vector corner = centre - t4Vector(half, half, half, 0.0f);
        float limit = CellSize * 7.0f;
        tSnowBoxData* cell = &Cells[wrapIndex(x, 2)][wrapIndex(y, 2)][wrapIndex(z, 2)];
        cGame* game = D_002852F8.getGame();
        tGameView* view = &game->Views[game->CurrentView];
        float distance = ~(corner - view->View.Position);
        if (distance < limit) {
            float alpha = Alpha;
            if (distance > limit - CellSize) {
                alpha *= (limit - distance) / CellSize;
            }
            cell->Color = t4Vector(128.0f, 128.0f, 128.0f, alpha * 128.0f);
            func_001C2120(corner, cell);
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
                int clip = D_00295E90.func_001BE110(min, max);
                seen = 1;
                if (clip == 1) {
                    continue;
                }
                if (clip) {
                    seen = 0;
                }
            }
            func_001C2188(part, i & 1 ? x + low : x + high, i & 2 ? y + low : y + high, i & 4 ? z + low : z + high,
                          depth + 1, seen);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2510__12cSnowFallMan);
#ifdef SKIP_ASM
// Draws the snow around the current view.
void cSnowFallMan::func_001C2510()
{
    if (!D_002852F8.getGame()->Unknown74) {
        return;
    }
    tGameView* view = &D_002852F8.getGame()->Views[D_002852F8.getGame()->CurrentView];
    float density = *reinterpret_cast<float*>(reinterpret_cast<char*>(view->Unknown14) + 0x18);
    if (density != Density) {
        func_001C1EF0(density);
    }
    cAIUnknownView* eye = &D_002852F8.getGame()->Views[D_002852F8.getGame()->CurrentView].View;
    t4Vector position = eye->Position - Offset;
    int x = static_cast<int>(EA::Math::fFloor(position.Vector.X / CellSize + 0.5f));
    int y = static_cast<int>(EA::Math::fFloor(position.Vector.Y / CellSize + 0.5f));
    int z = static_cast<int>(EA::Math::fFloor(position.Vector.Z / CellSize + 0.5f));
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED48(5);
    D_00295E90.func_0011ECD8(static_cast<int*>(D_002852F8.getGame()->Unknown7C_)[19], 1);
    t4Vector centre = Offset + CellSize * t4Vector(x, y, z, 0.0f);
    func_001C2188(centre, x, y, z, 0, 0);
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
}
#endif

INCLUDE_ASM("visualfx/snowfall", _GLOBAL_$I$__12cSnowFallMani);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C27E8__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C27E8(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2808__14cUnknown295E90iif);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C2808(int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2818__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C2818(int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2828__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C2828(int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("visualfx/snowfall", func_001C2838__14cUnknown295E90RC12tSnowBoxData);
#ifdef SKIP_ASM
void cUnknown295E90::func_001C2838(const tSnowBoxData& box)
{
    func_001E0598(&D_002913B0, box);
}
#endif

INCLUDE_ASM("visualfx/snowfall", _$_12cSnowFallMan);
