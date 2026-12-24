// ---- from SSX Tricky's src/_Unknown/tu_0012C0E8.cpp ----
#include "main/gametable.h"
#include "common.h"
#include "bxassert.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
#endif
#ifdef SKIP_ASM
#include "ai/boardspray.h"
#include "bx/bxutil.h"
#include "math/matrix.h"
#include "math/eamath.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "main/game.h"
#include "render/ps2graphicsman.h"

// Descriptive name: the larger of the two.
static inline float maxFloat(float a, float b) { return a < b ? b : a; }
// Descriptive name: the smaller of the two.
static inline float minFloat(float a, float b) { return b < a ? b : a; }

// Descriptive name: the age a strip goes at.
static const float kStripLife = 0.9949894f;
// Descriptive name: the speed the strips stop growing at.
static const float kStripMaxSpeed = 608.3426f;

// Descriptive name: the velocity of thrown snow, from the rider's along the snow and the snow's normal.
static inline t4Vector throwVelocity(const t4Vector& flat, const t4Vector& normal)
{
    static const float kMaxSpeed = 833.33333f;
    float speed = ~flat * 0.7f;
    if (speed > kMaxSpeed) {
        return (kMaxSpeed / speed) * flat + (kMaxSpeed * 0.07f) * normal;
    }
    return flat + (speed * 0.07f) * normal;
}

// Descriptive name: moves the colour part of the way to the grey of the same brightness.
static inline void greyOut(tBoarderRenderVector& colour, float amount)
{
    float average = (colour.Values[1] + colour.Values[2] + colour.Values[3]) * (1.0f / 3.0f);
    colour.Values[1] += (average - colour.Values[1]) * amount;
    colour.Values[2] += (average - colour.Values[2]) * amount;
    colour.Values[3] += (average - colour.Values[3]) * amount;
}

// Descriptive name: keeps every channel of the colour inside the range.
// Descriptive name: the surface's record, with its assertion in line.
static inline const tAIUnknown24* surfaceAt(const cAIUnknown24* table, int surface)
{
    ASSERT((unsigned)surface < 0x12);
    return &table->Unknown000[surface];
}

static inline void clampColour(tBoarderRenderVector& colour, float lo, float hi)
{
    colour.Values[1] = bracket(lo, colour.Values[1], hi);
    colour.Values[2] = bracket(lo, colour.Values[2], hi);
    colour.Values[3] = bracket(lo, colour.Values[3], hi);
    colour.Values[0] = bracket(lo, colour.Values[0], hi);
}
#endif

// ---- from SSX Tricky's src/ai/boarderrender.cpp ----
// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#endif
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/boardspray.h"
#include "camera/camera.h"
#include "math/eamath.h"

#include "bx/appman.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/lightman.h"
#include "render/ps2graphicsman.h"
#include "render/particleman.h"
#include "_Unknown/tu_00203E98.h"
#include "main/game.h"
#include "object/objunknown346488.h"
#include "_Unknown/tu_001C7E90.h"

// Fills the light matrices from seven vectors (render/lightman).
void func_001BD888(tLightMats* mats, const t4Vector* a, const t4Vector* b, const t4Vector* c, const t4Vector* d,
                   const t4Vector* e, const t4Vector* f, const t4Vector* g);

// Descriptive helper: a vector against the matrix's rows, one component each (in line in func_00133C20).
inline t4Vector operator*(const t4Vector& v, const t4Matrix& m)
{
    t4Vector result;
    result.Vector.X = v.Vector.X * m.Rows[0].Vector.X + v.Vector.Y * m.Rows[0].Vector.Y +
                      v.Vector.Z * m.Rows[0].Vector.Z + v.Vector.W * m.Rows[0].Vector.W;
    result.Vector.Y = v.Vector.X * m.Rows[1].Vector.X + v.Vector.Y * m.Rows[1].Vector.Y +
                      v.Vector.Z * m.Rows[1].Vector.Z + v.Vector.W * m.Rows[1].Vector.W;
    result.Vector.Z = v.Vector.X * m.Rows[2].Vector.X + v.Vector.Y * m.Rows[2].Vector.Y +
                      v.Vector.Z * m.Rows[2].Vector.Z + v.Vector.W * m.Rows[2].Vector.W;
    result.Vector.W = v.Vector.X * m.Rows[3].Vector.X + v.Vector.Y * m.Rows[3].Vector.Y +
                      v.Vector.Z * m.Rows[3].Vector.Z + v.Vector.W * m.Rows[3].Vector.W;
    return result;
}

// The matrix's third row (a member of t4Matrix in SSX 3).
static inline t4Vector getZAxis(const t4Matrix& matrix)
{
    t4Vector axis;
    axis.Quad = matrix.Rows[2].Quad;
    return axis;
}

// Descriptive name: func_00122E48 in line.
static inline int getUnknown41C(const cBoarder* boarder) { return boarder->Unknown41C; }

// The object at 0x3E4 of cBoarderRender (unnamed; its allocation is called "PlayerIndicator").
class cAIUnknown3E4 {
public:
    cAIUnknown3E4();
    void func_0011C378();
    void func_0011C400(cBoarder* boarder);
    void func_0011C6F0();

    /* 0x000 */ t4Vector Unknown000; // the four corners
    /* 0x010 */ t4Vector Unknown010;
    /* 0x020 */ t4Vector Unknown020;
    /* 0x030 */ t4Vector Unknown030;
    /* 0x040 */ t4Vector Unknown040[8];
    /* 0x0C0 */ tBxVertex Unknown0C0[8];
    /* 0x240 */ float Unknown240;
    /* 0x244 */ float Unknown244;
    /* 0x248 */ float Unknown248;
    /* 0x24C */ float Unknown24C;
    /* 0x250 */ float Unknown250;
    /* 0x254 */ tBoarderValue Unknown254;
};

struct tAIUnknown3E8Entry {
    tAIUnknown3E8Entry() {}

    /* 0x00 */ float Unknown00; // from the count below: up to 1 at 60, up to 2 at 81, over 2 above
    /* 0x04 */ char Unknown04[0xC];
    /* 0x10 */ t4Vector Position; // above the rider's head
    /* 0x20 */ t2Vector Size;
    /* 0x28 */ t2Vector Unknown28; // the texture coordinates of the corners
    /* 0x30 */ t2Vector Unknown30;
    /* 0x38 */ tARGB Colour;
    /* 0x48 */ int IsShown;
    /* 0x4C */ int Unknown4C; // the attack last made on the player
    /* 0x50 */ int Unknown50; // whether the pulse for an attack runs
    /* 0x54 */ float Unknown54;
    /* 0x58 */ signed char Unknown58; // the count of the last frame
    /* 0x5C */ int Unknown5C; // whether the pulse for a higher count runs
    /* 0x60 */ float Unknown60;
    /* 0x64 */ int Unknown64; // whether the value below goes up
    /* 0x68 */ float Unknown68; // goes between 0 and 1
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ char Unknown74[0xC];
};

// Descriptive name: a colour part of the way between two others.
static inline t4Vector blend(const t4Vector& a, const t4Vector& b, float amount)
{
    return a + amount * (b - a);
}

// The object at 0x3E8 of cBoarderRender (unnamed; its allocation is called "VisualAnger").
class cAIUnknown3E8 {
public:
    cAIUnknown3E8();
    void func_001343D0(cBoarder* boarder);
    void func_00134830();

    // Descriptive name: the colour of an attack's row.
    void getAttackColour(int attack, t4Vector& colour) const
    {
        switch (attack) {
        case 2:
            colour = Unknown030;
            break;
        case 1:
            colour = Unknown010;
            break;
        case 0:
        default:
            colour = Unknown000;
            break;
        }
    }
    /* 0x000 */ t4Vector Unknown000; // four colours, alpha first
    /* 0x010 */ t4Vector Unknown010;
    /* 0x020 */ t4Vector Unknown020;
    /* 0x030 */ t4Vector Unknown030;
    /* 0x040 */ int Unknown040;
    /* 0x044 */ char Unknown044[0xC];
    /* 0x050 */ tAIUnknown3E8Entry Unknown050[2];
};

#include "ui/overlaycolours.h"
static tRGB VisualAngerColour = tRGB(0.8f, 0.8f, 0.9f); // descriptive name

#endif

#ifdef SKIP_ASM
// Descriptive helper: where a bone is, copied component by component (matrix.h's getOffset copies the quadword).
static inline t4Vector boneOffset(const t4Matrix& matrix)
{
    return t4Vector(matrix.Rows[3].Vector.X, matrix.Rows[3].Vector.Y, matrix.Rows[3].Vector.Z, matrix.Rows[3].Vector.W);
}
#endif

INCLUDE_ASM("ai/boarderrender", __21cAIUnknown3E0PartA320);
#ifdef SKIP_ASM
cAIUnknown3E0PartA320::cAIUnknown3E0PartA320()
{
    func_001154D8();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001154D8__21cAIUnknown3E0PartA320);
#ifdef SKIP_ASM
void cAIUnknown3E0PartA320::func_001154D8()
{
    Unknown0018 = 0;
    Unknown001C = 0;
    Unknown0010 = 0;
    Unknown0014 = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001154F0__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3fff);
#ifdef SKIP_ASM
// Shapes a strip as an arch of a jittered radius, leaning along the velocity.
void cAIUnknown3E0PartA320::func_001154F0(tBoardSprayStrip& strip, float size, const t4Vector& velocity, const t4Vector& side, const t4Vector& up, float jitter, float alpha, float along)
{
    float scale = 1.0f; // the random share of the radius
    for (int i = 0; i < strip.Unknown3B4 - 1; i++) {
        scale += frand(-0.3f, 0.3f);
        if (scale < 0.8f) {
            scale = 1.6f - scale;
        }
        if (scale > 1.2f) {
            scale = 2.4f - scale;
        }
        float angle = (i * 2) * EA::Math::kPi / (strip.Unknown3B4 - 1.0f);
        float wave = fabsf(minradian(angle) / EA::Math::kPi) * 2.0f - 1.0f;
        float sine, cosine;
        func_00218128(angle, &sine, &cosine);
        t4Vector offset = cosine * side + sine * up;
        float radius = (1.0f - jitter * wave) * scale * size;
        strip.Unknown000[i] = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        strip.Unknown190[i] = radius * (offset + along * velocity);
        strip.Unknown340[i] = alpha * scale;
    }
    strip.Unknown000[strip.Unknown3B4 - 1] = strip.Unknown000[0];
    strip.Unknown190[strip.Unknown3B4 - 1] = strip.Unknown190[0];
    strip.Unknown340[strip.Unknown3B4 - 1] = strip.Unknown340[0];
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001157F0__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3T3fff);
#ifdef SKIP_ASM
// Shapes a strip as a fan, tapering to its two ends.
void cAIUnknown3E0PartA320::func_001157F0(tBoardSprayStrip& strip, float size, const t4Vector& lean, const t4Vector& side,
                                          const t4Vector& up, const t4Vector& across, float width,
                                          float alpha, float along)
{
    float scale = 1.0f; // the random share of the radius
    float spread = frand(EA::Math::kPi / 6.0f, EA::Math::kPi * 55.0f / 180.0f); // half the fan's angle
    for (int i = 0; i < strip.Unknown3B4; i++) {
        scale += frand(-0.3f, 0.3f);
        if (scale < 0.8f) {
            scale = 1.6f - scale;
        }
        if (scale > 1.2f) {
            scale = 2.4f - scale;
        }
        float place = i / (strip.Unknown3B4 - 1.0f) * 2.0f - 1.0f; // from -1 to 1
        float square = place * place;
        float sine, cosine;
        func_00218128(place * spread, &sine, &cosine);
        float taper = 1.0f - square * square;
        t4Vector offset = cosine * side + sine * up;
        float radius = scale * size * taper;
        strip.Unknown000[i] = across * width * place;
        strip.Unknown190[i] = radius * (offset + along * lean);
        strip.Unknown340[i] = alpha * scale * taper;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00115AE0__21cAIUnknown3E0PartA320P8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
// 99.3%: registers.
// Lays a strip where the rider is, when he has moved far enough.
void cAIUnknown3E0PartA320::func_00115AE0(cBoarder* boarder, const t4Vector& position, const t4Vector& a,
                                          const t4Vector& b)
{
    const tAIUnknown24* surface = surfaceAt(D_002852F8.getGame()->Unknown24, boarder->Unknown290);
    if (boarder->Unknown2E0 == tUnknown2E0_2 || surface->Unknown54 < 0.02f || b.Vector.Z < 0.3f) {
        return;
    }
    float distance = ~(position - Unknown0000);
    if (Unknown0018 != 0 && (distance == 0.0f || Unknown0010 > 0.3f)) {
        return;
    }
    Unknown0000 = position;
    Unknown0010 += 100.0f / distance;
    if (Unknown0018 < 5) {
        Unknown0018++;
    }
    Unknown001C = (Unknown001C + 4) % 5;
    tBoardSprayStrip& strip = Unknown0020[Unknown001C];
    t4Vector flat = a - b * (a * b);
    t4Vector side = !(flat % b);
    t4Vector up = b % side;
    strip.Unknown3BC = kStripLife;
    strip.Unknown3B4 = 25;
    strip.Unknown3B8 = 0.0f;
    strip.Unknown3A4 = boarder->Unknown5AE0->Unknown470;
    strip.Unknown320 = position + 5.0f * b;
    strip.Unknown330 = throwVelocity(boarder->Unknown150 - b * (boarder->Unknown150 * b), b);
    float size = frand(250.0f, 400.0f);
    func_001154F0(strip, size, b, up, side, frand(0.0f, 0.3f), surface->Unknown54 * 0.8f, 0.4f);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00115FC8__21cAIUnknown3E0PartA320P8cBoarderf);
#ifdef SKIP_ASM
// 97.1%: registers.
// Throws up a strip from a landing.
void cAIUnknown3E0PartA320::func_00115FC8(cBoarder* boarder, float amount)
{
    const tAIUnknown24* surface = surfaceAt(D_002852F8.getGame()->Unknown24, boarder->Unknown290);
    if (boarder->Unknown2E0 == tUnknown2E0_2 || surface->Unknown54 < 0.02f) {
        return;
    }
    float speed = amount * -0.28114587f;
    if (speed <= 154.46002f) {
        return;
    }
    if (speed > 490.53189f) {
        speed = 490.53189f;
    }
    if (Unknown0018 < 5) {
        Unknown0018++;
    }
    Unknown001C = (Unknown001C + 4) % 5;
    tBoardSprayStrip& strip = Unknown0020[Unknown001C];
    t4Vector flat = boarder->Unknown150 - boarder->Unknown2A0 * (boarder->Unknown150 * boarder->Unknown2A0);
    t4Vector side = !(flat % boarder->Unknown2A0);
    t4Vector up = boarder->Unknown2A0 % side;
    strip.Unknown3BC = (speed * (0.8f / 490.53189f) + 0.2f) * kStripLife;
    strip.Unknown3B4 = 25;
    strip.Unknown3B8 = 0.0f;
    strip.Unknown3A4 = boarder->Unknown5AE0->Unknown470;
    strip.Unknown320 = boarder->Unknown2D0 + 3.0f * boarder->Unknown2A0;
    strip.Unknown330 = throwVelocity(flat, boarder->Unknown2A0);
    func_001154F0(strip, speed, boarder->Unknown2A0, up, side, bracket(0.2f, ~flat / boarder->Unknown160, 0.8f), surface->Unknown54 * 0.8f, 0.4f);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00116378__21cAIUnknown3E0PartA320P8cBoarder);
#ifdef SKIP_ASM
// 96.1%: registers and spill slots.
// Throws up a new strip when the rider digs an edge in, and moves the old ones.
void cAIUnknown3E0PartA320::func_00116378(cBoarder* boarder)
{
    Unknown0010 *= 0.6666666f;
    float lean = EA::Math::fAbs(boarder->Unknown1FC.X); // named: the match needs it
    if (boarder->Unknown2E0 != tUnknown2E0_2 && lean > 0.7f && boarder->Unknown424 == MS_Ground) {
        const tAIUnknown24* surface = surfaceAt(D_002852F8.getGame()->Unknown24, boarder->Unknown290);
        if (Unknown0014 <= 0.0f || surface->Unknown54 < 0.02f) {
            float speed = boarder->Unknown160 * 0.5396713f;
            if (speed > 71.93751f) {
                if (speed > kStripMaxSpeed) {
                    speed = kStripMaxSpeed;
                }
                if (Unknown0018 < 5) {
                    Unknown0018++;
                }
                Unknown001C = (Unknown001C + 4) % 5;
                tBoardSprayStrip& strip = Unknown0020[Unknown001C];
                const t4Vector& normal = boarder->Unknown2A0;
                t4Vector flat = boarder->Unknown150 - normal * (boarder->Unknown150 * normal);
                const t4Matrix& board = boarder->Unknown4A60;
                t4Vector across(board.Rows[0].Vector.X, board.Rows[0].Vector.Y, board.Rows[0].Vector.Z,
                                board.Rows[0].Vector.W);
                across = !(across - (across * normal) * normal);
                t4Vector forward = !flat;
                t4Vector side = forward % normal;
                if (across * side < 0.0f) {
                    side = -side;
                }
                strip.Unknown3B8 = 0.0f;
                strip.Unknown3B4 = 12;
                strip.Unknown3BC = (speed * (0.8f / kStripMaxSpeed) + 0.2f) * kStripLife;
                strip.Unknown3A4 = boarder->Unknown5AE0->Unknown470;
                strip.Unknown320 = boarder->Unknown2D0;
                strip.Unknown330 = flat;
                func_001157F0(strip, speed, normal, forward, side, across, 80.0f, surface->Unknown54 * 0.4f, 0.4f);
                Unknown0014 += (1.0f - speed * (0.6f / kStripMaxSpeed)) * 0.25f + frand(0.0f, 0.08f);
            }
        } else {
            Unknown0014 -= 1.0f / 60.0f;
        }
    } else {
        Unknown0014 = 0.0f;
    }
    for (int i = 0; i < Unknown0018; i++) {
        tBoardSprayStrip& strip = Unknown0020[(Unknown001C + i) % 5];
        strip.Unknown3B8 += 1.0f / 60.0f;
        if (strip.Unknown3B8 > kStripLife) {
            Unknown0018 = i;
            break;
        }
        strip.Unknown330 *= 0.98197895f;
        strip.Unknown320 += (1.0f / 60.0f) * strip.Unknown330;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001168A0__21cAIUnknown3E0PartA320PC16tBoardSprayStripif);
#ifdef SKIP_ASM
// Descriptive name: e to the power of -x, as the reciprocal of the fourth power of a polynomial for e to the x/4.
static inline float expNeg(float x)
{
    float quarter =
        x * (x * (x * (x * (x * (x * 6.906e-07f + 5.4302e-06f) + 0.000171562f) + 0.0025913713f) + 0.031257585f) +
             0.24999869f) + 1.0f;
    quarter *= quarter;
    quarter *= quarter;
    return 1.0f / quarter;
}

t4Vector cAIUnknown3E0PartA320::func_001168A0(const tBoardSprayStrip* strip, int index, float time)
{
    float age = strip->Unknown3B8;
    t4Vector gravity(0.0f, 0.0f, -55.555553f, 0.0f);
    t4Vector drift = strip->Unknown190[index] * time;
    t4Vector fall = gravity * time * (time * 0.2f + 0.8f);
    return strip->Unknown320 + strip->Unknown000[index] + drift * (1.0f - expNeg(age * 1.25f)) + fall * age;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00116A28__21cAIUnknown3E0PartA320);
#ifdef SKIP_ASM
// 92.9%: registers and spill slots; behaviour_diff is clean.
// Draws every strip that is still alive and in view, as four bands reaching back along its flight.
void cAIUnknown3E0PartA320::func_00116A28()
{
    if (Unknown0018 != 0) {
        D_00295E90.func_0011ECD8(reinterpret_cast<int*>(D_002852F8.getGame()->Unknown7C_)[3], 1);
        D_00295E90.func_0011ECF8(0);
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ED38(1);
        D_00295E90.func_0011ED28(0, 0, 0.08f);
        D_00295E90.func_0011ED08(2, 0);
        for (int i = 0; i < Unknown0018; i++) {
            tBoardSprayStrip& strip = Unknown0020[(Unknown001C + i) % 5];
            if (strip.Unknown3B8 > strip.Unknown3BC) {
                continue;
            }
            t4Vector min = strip.Unknown320 - t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f);
            t4Vector max = strip.Unknown320 + t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f);
            if (D_00295E90.func_001BE110(min, max) == 1) {
                continue;
            }
            tBoarderRenderVector colour = strip.Unknown3A4;
            greyOut(colour, 0.75041556f);
            int red = static_cast<int>(bracket(0.0f, colour.Values[1] + 0.5286169f, 1.9941003f) * 128.0f);
            int green = static_cast<int>(bracket(0.0f, colour.Values[2] + 0.5286169f, 1.9941003f) * 128.0f);
            int blue = static_cast<int>(bracket(0.0f, colour.Values[3] + 0.5286169f, 1.9941003f) * 128.0f);
            float lastV = 0.0f; // the texture row of the band's near edge
            t4Vector previous[25]; // where each point of the far edge of the last band was
            for (int k = 0; k < strip.Unknown3B4; k++) {
                previous[k] = func_001168A0(&strip, k, 0.0f);
            }
            for (int band = 1; band < 5; band++) {
                float time = band * 0.25f; // how far back the band's far edge is
                float v = 1.0f - time;
                int count = 0;
                tBxVertex vertices[50];
                for (int k = 0; k < strip.Unknown3B4; k++) {
                    int alpha = static_cast<int>((strip.Unknown3BC - strip.Unknown3B8) *
                                                 (strip.Unknown340[k] * 128.0f / kStripLife));
                    float along = k * 0.25f; // the point's place across the texture
                    t4Vector point = func_001168A0(&strip, k, time);
                    vertices[count].U = along * 3.0f;
                    vertices[count].V = lastV;
                    vertices[count].Unknown08 = 1.0f;
                    vertices[count].R = red;
                    vertices[count].G = green;
                    vertices[count].B = blue;
                    vertices[count].A = band == 1 ? 0 : alpha;
                    vertices[count].Position = previous[k];
                    count++;
                    vertices[count].U = along * 3.0f;
                    vertices[count].V = v;
                    vertices[count].Unknown08 = 1.0f;
                    vertices[count].R = red;
                    vertices[count].G = green;
                    vertices[count].B = blue;
                    vertices[count].A = alpha;
                    vertices[count].Position = point;
                    count++;
                    previous[k] = point;
                }
                lastV = v;
                D_00295E90.func_0011ED58(count, vertices, 0);
            }
        }
        D_00295E90.func_0011ED38(0);
        D_00295E90.func_0011ED28(0, 2, 0.08f);
        D_00295E90.func_0011ED08(0, 0);
        D_00295E90.func_0011ED48(3);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", __21cAIUnknown3E0Part99B0);
#ifdef SKIP_ASM
cAIUnknown3E0Part99B0::cAIUnknown3E0Part99B0()
{
    func_001170D0();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001170D0__21cAIUnknown3E0Part99B0);
#ifdef SKIP_ASM
void cAIUnknown3E0Part99B0::func_001170D0()
{
    Unknown0970.func_001154D8();
    Unknown0960 = 0;
    Unknown0964 = 0;
    Unknown096C = 0;
    Unknown0968 = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00117108__21cAIUnknown3E0Part99B0P8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
// 99.9%: not yet analysed
void cAIUnknown3E0Part99B0::func_00117108(cBoarder* boarder, const t4Vector& position, const t4Vector& a,
                                         const t4Vector& b)
{
    Unknown0970.func_00115AE0(boarder, position, a, b);
    if (boarder->Unknown2E0 != tUnknown2E0_2) {
        if (Unknown0968 < 0.7f) {
            func_001173E0(boarder->Unknown5AE0->Unknown470, position, b, a, 0.1f);
        }
        Unknown096C = minFloat(Unknown096C + 0.5f, 2.0f);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001171D8__21cAIUnknown3E0Part99B0P8cBoarderf);
#ifdef SKIP_ASM
// 100.0%: not yet analysed
// Descriptive name: the value kept inside the range.
static inline int clampInt(int x, int lo, int hi)
{
    return x < lo ? lo : (x > hi ? hi : x);
}

// Throws up spray around the board, more of it the faster the rider goes.
void cAIUnknown3E0Part99B0::func_001171D8(cBoarder* boarder, float speed)
{
    Unknown0970.func_00115FC8(boarder, speed);
    if (boarder->Unknown2E0 == tUnknown2E0_2) {
        return;
    }
    const tBoarderRenderVector& light = boarder->Unknown5AE0->Unknown470;
    int count = static_cast<int>(speed * -0.00090000004f);
    count = clampInt(count, 2, 8);
    float spread = (0.2f - speed * 0.00051428576f) * 1.5f;
    for (int i = 0; i < count; i++) {
        t4Vector position = boarder->Unknown140;
        position += frand(-40.0f, 40.0f) * boarder->Unknown320;
        position += frand(-40.0f, 40.0f) * boarder->Unknown330;
        func_001173E0(light, position, boarder->Unknown2A0, boarder->Unknown150, 0.1f);
    }
    Unknown096C = minFloat(Unknown096C + spread, 1.5f);
    Unknown0968 = 1.0f;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001173E0__21cAIUnknown3E0Part99B0RC20tBoarderRenderVectorRC8t4VectorT2T2f);
#ifdef SKIP_ASM
// Adds one particle of the light's colour, half greyed, moving along b over the surface with the normal a.
// Partial, 97.7% (doc/problematic_functions.md).
void cAIUnknown3E0Part99B0::func_001173E0(const tBoarderRenderVector& colour, const t4Vector& position,
                                         const t4Vector& a, const t4Vector& b, float amount)
{
    if (Unknown0960 == 30) {
        Unknown0964 = (Unknown0964 + 1) % 30;
        Unknown0960 = 29;
    }
    tBoardSprayParticle99B0& particle = Unknown0000[(Unknown0964 + Unknown0960) % 30];
    Unknown0960++;
    int flipX = BXrand() & 1;
    int flipY = BXrand() & 1;
    particle.Unknown40 = 0.0f;
    particle.Unknown00 = position + (b - (b * a) * a) * frand(0.1f, 0.2f);
    particle.Unknown10 = a;
    particle.Unknown30[0] = t2Vector(flipX, flipY);
    particle.Unknown30[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
    particle.Unknown44 = BXrand() & 3;
    particle.Unknown48 = amount;
    particle.Unknown20 = colour;
    greyOut(particle.Unknown20, 0.5f);
    particle.Unknown20.Values[0] = 0.0f;
    clampColour(particle.Unknown20, 0.0f, 1.0f);
    Unknown0968 += 1.0f;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00117788__21cAIUnknown3E0Part99B0P8cBoarder);
#ifdef SKIP_ASM
// Ages the snow thrown up, and throws more up while he carves fast.
void cAIUnknown3E0Part99B0::func_00117788(cBoarder* boarder)
{
    Unknown0970.func_00116378(boarder);
    if (boarder->Unknown2E0 != tUnknown2E0_2 && fabsf(boarder->Unknown1FC.X) > 0.7f &&
        boarder->Unknown424 == MS_Ground && boarder->Unknown160 > 277.77777f) {
        Unknown096C = minFloat(Unknown096C + 0.05f, 1.0f);
    }
    if (Unknown096C > 0.0f) {
        float amount = Unknown096C * 0.1f; // how much is thrown up
        if (Unknown0968 < amount + 0.5f) {
            func_001173E0(boarder->Unknown5AE0->Unknown470, boarder->Unknown2D0, boarder->Unknown2A0,
                          boarder->Unknown150, amount * 0.5f);
        }
        Unknown096C -= 1.0f / 60.0f;
    }
    Unknown0968 *= 0.6666666f;
    for (int i = Unknown0960 - 1; i >= 0; i--) {
        int index = Unknown0964 + i;
        tBoardSprayParticle99B0& particle = Unknown0000[index % 30];
        particle.Unknown40 += 1.0f / 60.0f;
        if (particle.Unknown40 > 2.0f) {
            Unknown0960 -= i + 1;
            Unknown0964 = (index + 1) % 30;
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00117950__21cAIUnknown3E0Part99B0);
#ifdef SKIP_ASM
// 94.3%: retail keeps a second copy of the address of D_00295E90 for the loop.
// Draws the snow thrown up: fading in over its first fifth of a second, growing and fading out after.
void cAIUnknown3E0Part99B0::func_00117950()
{
    Unknown0970.func_00116A28();
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED48(5);
    D_00295E90.func_0011ED08(2, 0);
    for (int i = 0; i < Unknown0960; i++) {
        tBoardSprayParticle99B0& particle = Unknown0000[(Unknown0964 + i) % 30];
        ASSERT((unsigned)particle.Unknown44 < 4);
        int texture = particle.Unknown44 + 24;
        D_00295E90.func_0011ECD8(reinterpret_cast<int*>(D_002852F8.getGame()->Unknown7C_)[texture], 1);
        float size;
        if (particle.Unknown40 < 0.2f) {
            particle.Unknown20.Values[0] = particle.Unknown40 * particle.Unknown48 / 0.2f;
            size = particle.Unknown40 * 120.0f / 0.2f;
        } else {
            float left = (2.0f - particle.Unknown40) * (1.0f / 1.8f); // the share of its life left after fading in
            size = (particle.Unknown40 - 0.2f) * 130.0f / 1.8f + 120.0f;
            particle.Unknown20.Values[0] = left * (left * 0.4f + 0.6f) * particle.Unknown48;
        }
        // where the particle is drawn
        t4Vector position = particle.Unknown00 + (size * 0.9f) * particle.Unknown10;
        D_00295E90.func_0011ED78(position, t2Vector(size, size), particle.Unknown30[0], particle.Unknown30[1],
                                 reinterpret_cast<const tARGB&>(particle.Unknown20));
    }
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED08(0, 0);
    D_00295E90.func_0011ED48(3);
}
#endif

INCLUDE_ASM("ai/boarderrender", __18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
cAIUnknown3E0Part0::cAIUnknown3E0Part0()
{
    func_00117C30();
}
#endif

INCLUDE_ASM("ai/boarderrender", _$_18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
cAIUnknown3E0Part0::~cAIUnknown3E0Part0()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00117C30__18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
void cAIUnknown3E0Part0::func_00117C30()
{
    Unknown1C10 = 0;
    Unknown1C14 = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00117C40__18cAIUnknown3E0Part0P8cBoarder);
#ifdef SKIP_ASM
// 96.7%: the rider's members after 0x210 are at SSX Tricky's offsets and the row of his matrix is read another way
// Ages the particles and adds one where the board has moved far enough.
void cAIUnknown3E0Part0::func_00117C40(cBoarder* boarder)
{
    for (int i = Unknown1C10 - 1; i >= 0; i--) {
        int index = Unknown1C14 + i;
        tBoardSprayParticle0& particle = Unknown0010[index % 64];
        particle.Unknown00 += 1.0f / 60.0f;
        if (particle.Unknown00 > 2.0f) {
            Unknown1C10 -= i + 1;
            Unknown1C14 = (index + 1) % 64;
            break;
        }
    }
    if (boarder->Unknown2E0 == tUnknown2E0_2 || boarder->Unknown424 != MS_Ground) {
        return;
    }
    int surface = boarder->Unknown290;
    t4Vector position = getRow(boarder->Unknown4A60, 3);
    bool isPowder = surface == 3 || surface == 4;
    if (!isPowder && !(EA::Math::fAbs(boarder->Unknown214.X) > 0.2f)) {
        return;
    }
    if (~(position - Unknown0000) > 70.0f) {
        if (Unknown1C10 == 64) {
            Unknown1C14 = (Unknown1C14 + 1) % 64;
            Unknown1C10 = 63;
        }
        tBoardSprayParticle0& particle = Unknown0010[(Unknown1C14 + Unknown1C10) % 64];
        Unknown1C10++;
        float amount = EA::Math::fAbs(boarder->Unknown214.X);
        if (isPowder) {
            amount = 1.0f;
        }
        int flipX = BXrand() & 1;
        int flipY = BXrand() & 1;
        particle.Unknown00 = 0.0f;
        particle.Unknown20 = position;
        particle.Unknown30 = boarder->Unknown1A0;
        particle.Unknown04[0] = t2Vector(flipX, flipY);
        particle.Unknown04[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
        particle.Unknown40 = BXrand() & 3;
        particle.Unknown44 = amount * 0.2f;
        particle.Unknown48 = boarder->Unknown5AE0->Unknown470;
        greyOut(particle.Unknown48, 0.5f);
        particle.Unknown48.Values[0] = 0.0f;
        clampColour(particle.Unknown48, 0.0f, 1.0f);
        particle.Unknown58 = isPowder ? 0.0f : 0.2f;
        particle.Unknown5C = 2.0f;
        particle.Unknown60 = 80.0f;
        particle.Unknown64 = 400.0f;
        Unknown0000 = position;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001180F0__18cAIUnknown3E0Part0);
#ifdef SKIP_ASM
// 93.5%: registers and the loop's addresses; behaviour_diff is clean.
// Draws the first ring's particles.
void cAIUnknown3E0Part0::func_001180F0()
{
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED48(5);
    D_00295E90.func_0011ED08(2, 0);
    for (int i = 0; i < Unknown1C10; i++) {
        tBoardSprayParticle0& particle = Unknown0010[(Unknown1C14 + i) % 64];
        if (particle.Unknown00 > particle.Unknown5C) {
            continue;
        }
        ASSERT((unsigned)particle.Unknown40 < 4);
        int texture = particle.Unknown40 + 24;
        D_00295E90.func_0011ECD8(reinterpret_cast<int*>(D_002852F8.getGame()->Unknown7C_)[texture], 1);
        float size = maxFloat(particle.Unknown64 / particle.Unknown5C * particle.Unknown00, particle.Unknown60);
        if (particle.Unknown00 < particle.Unknown58) {
            particle.Unknown48.Values[0] = particle.Unknown44 * particle.Unknown00 / particle.Unknown58;
        } else {
            particle.Unknown48.Values[0] = (particle.Unknown5C - particle.Unknown00) * particle.Unknown44 /
                                           (particle.Unknown5C - particle.Unknown58);
        }
        // where the particle is drawn
        t4Vector position = particle.Unknown20 + (size * 0.5f) * particle.Unknown30;
        D_00295E90.func_0011ED78(position, t2Vector(size, size), particle.Unknown04[0], particle.Unknown04[1],
                                 reinterpret_cast<const tARGB&>(particle.Unknown48));
    }
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED08(0, 0);
    D_00295E90.func_0011ED48(3);
}
#endif

INCLUDE_ASM("ai/boarderrender", __21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
cAIUnknown3E0PartB600::cAIUnknown3E0PartB600()
{
    func_001183B0();
}
#endif

INCLUDE_ASM("ai/boarderrender", _$_21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
cAIUnknown3E0PartB600::~cAIUnknown3E0PartB600()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001183B0__21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
void cAIUnknown3E0PartB600::func_001183B0()
{
    Unknown0D50 = 0;
    Unknown0D54 = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001183C0__21cAIUnknown3E0PartB600P8cBoarder);
#ifdef SKIP_ASM
// 95.1%: registers; retail reads the speed (Unknown160) once more than ours.
// Ages the particles and, on powder, adds some along the board, more the faster the rider goes.
void cAIUnknown3E0PartB600::func_001183C0(cBoarder* boarder)
{
    for (int i = Unknown0D50 - 1; i >= 0; i--) {
        int index = Unknown0D54 + i;
        tBoardSprayParticleB600& particle = Unknown0050[index % 64];
        particle.Unknown00 += 1.0f / 60.0f;
        if (particle.Unknown00 > 1.0f) {
            Unknown0D50 -= i + 1;
            Unknown0D54 = (index + 1) % 64;
            break;
        }
    }
    Unknown0040 = boarder->Unknown5AE0->Unknown470;
    greyOut(Unknown0040, 0.5f);
    Unknown0040.Values[0] = 0.0f;
    clampColour(Unknown0040, 0.0f, 0.7f);
    if (boarder->Unknown424 == MS_Ground) {
        Unknown0000 = boarder->Unknown2D0;
    } else {
        Unknown0000 = boarder->Unknown140;
    }
    Unknown0010 = !(boarder->Unknown150 - (boarder->Unknown150 * boarder->Unknown2A0) * boarder->Unknown2A0);
    Unknown0020 = Unknown0010 % boarder->Unknown2A0;
    Unknown0030 = boarder->Unknown2A0;
    if (boarder->Unknown2E0 == tUnknown2E0_2 || boarder->Unknown424 != MS_Ground ||
        (boarder->Unknown290 != 3 && boarder->Unknown290 != 4)) {
        return;
    }
    float speed = boarder->Unknown160;
    int count = static_cast<int>(speed / 1270.69507f + 0.5f);
    if (count <= 0) {
        count = 1;
    }
    for (int i = 0; i < count; i++) {
        if (Unknown0D50 == 64) {
            Unknown0D54 = (Unknown0D54 + 1) % 64;
            Unknown0D50 = 63;
        }
        tBoardSprayParticleB600& particle = Unknown0050[(Unknown0D54 + Unknown0D50++) % 64];
        int flipX = BXrand() & 1;
        int flipY = BXrand() & 1;
        particle.Unknown00 = 0.0f;
        particle.Unknown14 = frand(-44.168846f, 44.168846f);
        particle.Unknown18 = frand(-44.168846f, 44.168846f);
        particle.Unknown04[0] = t2Vector(flipX, flipY);
        particle.Unknown04[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
        particle.Unknown1C = BXrand() & 3;
        particle.Unknown20 = 0.1699688f;
        particle.Unknown24 = 0.0f;
        particle.Unknown28 = frand(0.8f, 1.2f) * 0.44652596f * (speed / 972.222168f > 1.0f ? 1.0f : speed / 972.222168f);
        particle.Unknown2C = frand(0.8f, 1.2f) * 18.493296f;
        particle.Unknown30 = frand(0.8f, 1.2f) * 113.950874f;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001189A8__21cAIUnknown3E0PartB600);
#ifdef SKIP_ASM
// 95.3%: registers and the loop's addresses; behaviour_diff is clean.
// Draws the sixth ring's particles.
void cAIUnknown3E0PartB600::func_001189A8()
{
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED48(5);
    D_00295E90.func_0011ED08(2, 0);
    for (int i = 0; i < Unknown0D50; i++) {
        tBoardSprayParticleB600& particle = Unknown0050[(Unknown0D54 + i) % 64];
        if (particle.Unknown00 > particle.Unknown28) {
            continue;
        }
        ASSERT((unsigned)particle.Unknown1C < 4);
        int texture = particle.Unknown1C + 24;
        D_00295E90.func_0011ECD8(reinterpret_cast<int*>(D_002852F8.getGame()->Unknown7C_)[texture], 1);
        float size = maxFloat(particle.Unknown30 / particle.Unknown28 * particle.Unknown00, particle.Unknown2C);
        if (particle.Unknown00 < particle.Unknown24) {
            Unknown0040.Values[0] = particle.Unknown20 * particle.Unknown00 / particle.Unknown24;
        } else {
            Unknown0040.Values[0] = (particle.Unknown28 - particle.Unknown00) * particle.Unknown20 /
                                    (particle.Unknown28 - particle.Unknown24);
        }
        // where the particle is drawn
        t4Vector position = Unknown0000 + (particle.Unknown14 - particle.Unknown00 * 200.0f) * Unknown0010 +
                            particle.Unknown18 * Unknown0020 + (size * 0.5f) * Unknown0030;
        D_00295E90.func_0011ED78(position, t2Vector(size, size), particle.Unknown04[0], particle.Unknown04[1],
                                 reinterpret_cast<const tARGB&>(Unknown0040));
    }
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED08(0, 0);
    D_00295E90.func_0011ED48(3);
}
#endif

INCLUDE_ASM("ai/boarderrender", __21cAIUnknown3E0Part1C20);
#ifdef SKIP_ASM
cAIUnknown3E0Part1C20::cAIUnknown3E0Part1C20()
{
    func_00118CF0();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00118CF0__21cAIUnknown3E0Part1C20);
#ifdef SKIP_ASM
void cAIUnknown3E0Part1C20::func_00118CF0()
{
    Unknown0030 = 0;
    Unknown0050 = 0;
    Unknown0054 = 0;
    Unknown0000 = 0;
    Unknown0004 = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00118D08__21cAIUnknown3E0Part1C20P8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the vector, pointing the other way when flip is set.
static inline t4Vector flipped(const t4Vector& v, int flip)
{
    if (flip) {
        return -v;
    }
    return v;
}

// 88%: registers, spill slots and the order the flipped axis is made in.
// Moves the trail's particles and adds to it while the rider carves through the snow.
void cAIUnknown3E0Part1C20::func_00118D08(cBoarder* boarder)
{
    for (int i = 0; i < Unknown0050; i++) {
        tBoardSprayParticle1C20& particle = Unknown0060[(Unknown0054 + i) % 75];
        particle.Unknown94 += 1.0f / 60.0f;
        if (particle.Unknown94 > 0.9f) {
            Unknown0050 = i;
            break;
        }
        for (int j = 0; j < 4; j++) {
            float share = j * 0.25f;
            t4Vector acceleration =
                -3.5f * particle.Unknown40[j] + t4Vector(0.0f, 0.0f, share * -2800.0f * share, 0.0f);
            particle.Unknown00[j] += particle.Unknown40[j] * (1.0f / 60.0f);
            particle.Unknown40[j] += acceleration * (1.0f / 60.0f);
        }
    }
    float lean = boarder->Unknown214.X * (1.0f - fabsf(boarder->Unknown1FC.X));
    if (boarder->Unknown1B4) {
        lean = -lean;
    }
    const t4Matrix& board = boarder->Unknown4A60;
    t4Vector axis(board.Rows[0].Vector.X, board.Rows[0].Vector.Y, board.Rows[0].Vector.Z, board.Rows[0].Vector.W);
    t4Vector position = boarder->Unknown2D0;
    const tAIUnknown24* surface = surfaceAt(D_002852F8.getGame()->Unknown24, boarder->Unknown290);
    t4Vector edge = !((axis % boarder->Unknown2A0) + (lean > 0.0f ? surface->Unknown58 : -surface->Unknown58) * boarder->Unknown2A0);
    float speed = boarder->Unknown160;
    float push = surface->Unknown5C * speed * lean;
    float amount = maxFloat(surface->Unknown54 * (fabsf(lean) - 0.2f), 0.0f);
    if (Unknown0000) {
        if (Unknown0034 != 0.0f && (push < 0.0f) != (Unknown0034 < 0.0f)) {
            Unknown0000 = 0;
            func_00119468(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150,
                          Unknown0034 * (Unknown0030 + 1.0f), 0.0f);
        } else {
            Unknown0034 = push * (1.0f / 30.0f) + Unknown0034 * (29.0f / 30.0f);
            Unknown0040 = !(edge * (1.0f / 6.0f) + (5.0f / 6.0f) * Unknown0040);
            if (boarder->Unknown424 != MS_Ground || boarder->Unknown2E0 == tUnknown2E0_2) {
                amount = 0.0f;
            }
            Unknown0038 = amount * (1.0f / 3.0f) + Unknown0038 * 0.6666666f;
            if (Unknown0038 > 0.02f) {
                if (~(position - Unknown0010) > 25.0f) {
                    func_001196F0(boarder->Unknown5AE0->Unknown470, 0);
                    Unknown0010 = position;
                }
                func_00119468(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, Unknown0038);
            } else {
                Unknown0000 = 0;
                func_00119468(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, 0.0f);
            }
        }
    } else if (boarder->Unknown424 == MS_Ground && fabsf(lean) > 0.3f && boarder->Unknown2E0 != tUnknown2E0_2) {
        Unknown0040 = edge;
        Unknown0034 = 0.0f;
        Unknown0038 = amount;
        Unknown0004 = 0;
        func_001196F0(boarder->Unknown5AE0->Unknown470, 1);
        func_00119468(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, 0.0f);
        Unknown0010 = position;
        func_001196F0(boarder->Unknown5AE0->Unknown470, 0);
        func_00119468(position, flipped(axis, boarder->Unknown1B4), Unknown0040, boarder->Unknown150, Unknown0034, Unknown0038);
        Unknown0000 = 1;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00119468__21cAIUnknown3E0Part1C20RC8t4VectorT1T1T1ff);
#ifdef SKIP_ASM
void cAIUnknown3E0Part1C20::func_00119468(const t4Vector& position, const t4Vector& across, const t4Vector& direction,
                                          const t4Vector& velocity, float width, float alpha)
{
    tBoardSprayParticle1C20& particle = Unknown0060[Unknown0054];
    float size = width * (Unknown0030 + 1.0f);
    particle.Unknown80.Values[0] = alpha * (Unknown0030 * 1.2f + 1.0f);
    particle.Unknown94 = 0.0f;
    clampColour(particle.Unknown80, 0.0f, 1.0f);
    float scale = 100.0f / ~velocity;
    for (int i = 0; i < 4; i++) {
        particle.Unknown40[i] = i * 0.25f * size * direction;
        particle.Unknown00[i] = position - 50.0f * across + particle.Unknown40[i] * scale;
    }
    Unknown0020 = position + 50.0f * across;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001196F0__21cAIUnknown3E0Part1C20RC20tBoarderRenderVectori);
#ifdef SKIP_ASM
// 98.9%: one store is scheduled after a register restore
// Adds a particle of about this colour at the start of the trail.
void cAIUnknown3E0Part1C20::func_001196F0(const tBoarderRenderVector& colour, int arg)
{
    Unknown0030 += frand(-0.13333334f, 0.13333334f);
    if (Unknown0030 > 0.3f) {
        Unknown0030 = 0.6f - Unknown0030;
    }
    if (Unknown0030 < -0.3f) {
        Unknown0030 = -0.6f - Unknown0030;
    }
    if (Unknown0050 < 75) {
        Unknown0050++;
    }
    Unknown0054 = (Unknown0054 + 74) % 75;
    tBoardSprayParticle1C20& particle = Unknown0060[Unknown0054];
    particle.Unknown80 = colour;
    greyOut(particle.Unknown80, 0.8f);
    float scroll = Unknown0004 * 0.25f;
    Unknown0004++;
    particle.Unknown90 = scroll - (static_cast<int>(scroll * (1.0f / 64.0f)) * 64.0f + 32.0f);
    particle.Unknown9C = arg;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_001198D8__21cAIUnknown3E0Part1C20);
#ifdef SKIP_ASM
// 98.8%: registers.
// Draws the trail: a fan from the board to the newest particle, then three bands along the older ones.
void cAIUnknown3E0Part1C20::func_001198D8()
{
    if (Unknown0050 != 0) {
        D_00295E90.func_0011ECD8(reinterpret_cast<int*>(D_002852F8.getGame()->Unknown7C_)[3], 1);
        D_00295E90.func_0011ECF8(0);
        D_00295E90.func_0011ED48(5);
        D_00295E90.func_0011ED38(1);
        D_00295E90.func_0011ED28(0, 0, 0.08f);
        D_00295E90.func_0011ED08(2, 0);
        const tBoardSprayParticle1C20& newest = Unknown0060[Unknown0054];
        float fade = (0.9f - newest.Unknown94) * (1.0f / 0.9f); // the share of its life the newest has left
        // the newest particle's colour as the GS takes it
        int red = static_cast<int>(newest.Unknown80.Values[1] * 128.0f);
        int green = static_cast<int>(newest.Unknown80.Values[2] * 128.0f);
        int blue = static_cast<int>(newest.Unknown80.Values[3] * 128.0f);
        int alpha = static_cast<int>(newest.Unknown80.Values[0] * fade * 128.0f);
        int count = 0;
        tBxVertex fan[8];
        for (int i = 0; i < 4; i++) {
            fan[count].U = newest.Unknown90 + 1.0f;
            fan[count].V = 0.5f;
            fan[count].Unknown08 = 1.0f;
            fan[count].R = red;
            fan[count].G = green;
            fan[count].B = blue;
            fan[count].A = 0;
            fan[count].Position = Unknown0020;
            count++;
            fan[count].U = newest.Unknown90;
            fan[count].V = 0.98f - i * 0.32f;
            fan[count].Unknown08 = 1.0f;
            fan[count].R = red;
            fan[count].G = green;
            fan[count].B = blue;
            fan[count].A = alpha;
            fan[count].Position = newest.Unknown00[i];
            count++;
        }
        D_00295E90.func_0011ED58(count, fan, 0);
        tBxVertex vertices[150];
        for (int band = 1; band < 4; band++) {
            int count = 0;
            for (int i = 0; i < Unknown0050 - 1; i++) {
                const tBoardSprayParticle1C20* particle = &Unknown0060[(Unknown0054 + i) % 75];
                float left = (0.9f - particle->Unknown94) * (1.0f / 0.9f); // the share of its life left
                // its colour as the GS takes it
                int red = static_cast<int>(particle->Unknown80.Values[1] * 128.0f);
                int green = static_cast<int>(particle->Unknown80.Values[2] * 128.0f);
                int blue = static_cast<int>(particle->Unknown80.Values[3] * 128.0f);
                int alpha = static_cast<int>(particle->Unknown80.Values[0] * left * 128.0f);
                vertices[count].U = particle->Unknown90;
                vertices[count].V = 0.98f - (band - 1) * 0.32f;
                vertices[count].Unknown08 = 1.0f;
                vertices[count].R = red;
                vertices[count].G = green;
                vertices[count].B = blue;
                vertices[count].A = alpha;
                vertices[count].Position = particle->Unknown00[band - 1];
                count++;
                vertices[count].U = particle->Unknown90;
                vertices[count].V = 0.98f - band * 0.32f;
                vertices[count].Unknown08 = 1.0f;
                vertices[count].R = red;
                vertices[count].G = green;
                vertices[count].B = blue;
                vertices[count].A = alpha;
                vertices[count].Position = particle->Unknown00[band];
                count++;
                if (particle->Unknown9C) {
                    if (count >= 3) {
                        D_00295E90.func_0011ED58(count, vertices, 0);
                    }
                    count = 0;
                }
            }
            if (count >= 3) {
                D_00295E90.func_0011ED58(count, vertices, 0);
            }
        }
        D_00295E90.func_0011ED38(0);
        D_00295E90.func_0011ED28(0, 2, 0.08f);
        D_00295E90.func_0011ED08(0, 0);
        D_00295E90.func_0011ED48(3);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", __21cAIUnknown3E0Part4B60);
#ifdef SKIP_ASM
cAIUnknown3E0Part4B60::cAIUnknown3E0Part4B60()
{
    func_00119DE8();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00119DE8__21cAIUnknown3E0Part4B60);
#ifdef SKIP_ASM
void cAIUnknown3E0Part4B60::func_00119DE8()
{
    Unknown0000 = 0;
    Unknown0004 = 0;
    Unknown0008 = 0;
    Unknown0020 = 0;
    Unknown0024 = tBoarderRenderVector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

#ifdef SKIP_ASM
static inline t4Vector rowOf(const t4Matrix& matrix, int row) // descriptive name: component by component
{
    const float(*m)[4] = reinterpret_cast<const float(*)[4]>(&matrix);
    return t4Vector(m[row][0], m[row][1], m[row][2], m[row][3]);
}

// The fields of a surface record (main/game.h's tAIUnknown24) that the spray reads, at this game's offsets;
// descriptive names.
struct tSpraySurfaceView {
    /* 0x00 */ char Unknown00[0x30];
    /* 0x30 */ float Rate;
    /* 0x34 */ float Size;
    /* 0x38 */ float MinLife;
    /* 0x3C */ float MaxLife;
    /* 0x40 */ int Texture;
    /* 0x44 */ float Grey;
    /* 0x48 */ float Lighten;
    /* 0x4C */ float Opacity;
    /* 0x50 */ int Blend;
};

static inline const tSpraySurfaceView* surfaceRecord(int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < 0x12);
    return reinterpret_cast<const tSpraySurfaceView*>(&D_002852F8.getGame()->Unknown24->Unknown000[surface]);
}

// The particle textures' ids (the game's object at 0x7C; descriptive names).
struct tParticleTextures {
    int Textures[0x22];
};
static inline int particleTexture(int index)
{
    tParticleTextures* textures = static_cast<tParticleTextures*>(D_002852F8.getGame()->Unknown7C_);
    ASSERT(static_cast<unsigned int>(index) < 0x22);
    return textures->Textures[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", func_00119E38__21cAIUnknown3E0Part4B60P8cBoarder);
#ifdef SKIP_ASM
// 90.2%: the matrix's rows are read off the rider and not through a pointer to it, the float registers differ,
// and one branch keeps a copy of the velocity that retail shares
// Steps the emitters, then throws a new one behind the board: powder on snow, a trail in the air, chips on a rail, and
// sparks on the hard surfaces.
void cAIUnknown3E0Part4B60::func_00119E38(cBoarder* boarder)
{
    for (int i = 0; i < Unknown0000; i++) {
        Unknown0040[(Unknown0004 + i) % 40].Unknown000.step(1.0f / 60.0f);
    }

    int blend = 5;
    float upSpeed = 400.0f;   // the spread of the velocities along the board's up,
    int texture = 0;
    float forwardSpeed = 50.0f; // along its heading
    float sideSpeed = 400.0f;   // and across it
    float minSize = 2.0f;
    float maxSize = 4.0f;
    float minLife = 0.4f;
    float maxLife = 0.6f;
    float opacity = 0.25f;
    float grey = 0.7f;  // how far the colour goes to grey
    float lighten = 0.2f; // and how much is added to it
    const t4Matrix* matrix = &boarder->Unknown4A60; // the board's frame
    t4Vector forward = rowOf(*matrix, 1);
    t4Vector up = rowOf(*matrix, 2);
    t4Vector side = rowOf(*matrix, 0);
    t4Vector throwing(0.0f, 0.0f, 0.0f, 0.0f); // the emitter's velocity
    float rate = 0.0f; // particles a second

    if (boarder->Unknown424 == MS_Ground && boarder->Unknown2E0 != tUnknown2E0_2) {
        throwing = boarder->Unknown150;
        rate = boarder->Unknown160 * 0.006f;
        float lean = boarder->Unknown214.X; // which way and how far the board is leaning
        if (boarder->Unknown1B4) {
            lean = -lean;
        }
        Unknown0008 = 0;
        throwing += up * (lean * 1.1f * boarder->Unknown160);
        rate += lean * lean * 149.0f * rate;
        float across = throwing * up; // how much of it goes along the board's up
        if (fabsf(across) < 450.0f) {
            upSpeed = 300.0f;
        } else {
            upSpeed = fabsf(across) - 150.0f;
            if (across < 0.0f) {
                throwing -= ((across + 450.0f) * 0.5f) * up;
            } else {
                throwing += ((450.0f - across) * 0.5f) * up;
            }
        }
        sideSpeed = throwing * side;
        forwardSpeed = 0.0f;
        throwing -= (sideSpeed * 0.5f) * side;
        const tSpraySurfaceView* surface = surfaceRecord(boarder->Unknown290);
        blend = surface->Blend;
        minSize = surface->Size * 0.8f;
        maxSize = surface->Size * 1.2f;
        rate *= surface->Rate;
        texture = surface->Texture;
        minLife = surface->MinLife;
        maxLife = surface->MaxLife;
        opacity = surface->Opacity;
        grey = surface->Grey;
        lighten = surface->Lighten;
    } else if (boarder->Unknown424 == MS_Air) {
        if (Unknown0008 == 0) {
            Unknown000C = 70.0f;
        } else if (Unknown000C > 10.0f) {
            Unknown000C *= 0.94666666f;
        }
        Unknown0008 = 1;
        float share = boarder->Unknown160 / 277.77777f;
        rate = Unknown000C * (share > 1.0f ? 1.0f : share);
        throwing = boarder->Unknown150;
        texture = 13;
    } else if (boarder->Unknown424 == MS_Railslide) {
        Unknown0008 = 0;
        rate = 30.0f;
        if (boarder->Unknown290 == 13) {
            rate = 0.0f;
        }
        texture = 13;
        throwing = boarder->Unknown150;
    } else {
        Unknown0008 = 0;
    }

    int count = static_cast<int>(rate * (1.0f / 60.0f) + frand(0.0f, 1.0f));
    if (count != 0) {
        if (Unknown0000 == 40) {
            Unknown0004 = (Unknown0004 + 1) % 40;
            Unknown0000--;
        }
        int index = (Unknown0004 + Unknown0000++) % 40;
        t4Vector position;
        if (boarder->Unknown424 != MS_Ground) {
            position = rowOf(*matrix, 3);
        } else {
            position = boarder->Unknown2D0;
        }
        tBoarderRenderVector colour = boarder->Unknown5AE0->Unknown470;
        greyOut(colour, grey);
        colour.Values[1] += lighten;
        colour.Values[2] += lighten;
        colour.Values[3] += lighten;
        clampColour(colour, 0.0f, 1.0f);
        t4Vector start(colour.Values[1] * 128.0f, colour.Values[2] * 128.0f, colour.Values[3] * 128.0f,
                       opacity * 128.0f);
        t4Vector end(colour.Values[1] * 128.0f, colour.Values[2] * 128.0f, colour.Values[3] * 128.0f, 0.0f);
        Unknown0040[index].Unknown000.init(count, 1, 0.025f, 0.005f, t4Vector(0.0f, 0.0f, -100.0f, 0.0f), 5.0f);
        Unknown0040[index].Unknown000.randomize();
        Unknown0040[index].Unknown000.setSize(minSize, maxSize);
        Unknown0040[index].Unknown000.setLife(minLife, maxLife);
        Unknown0040[index].Unknown000.setPlane(position, up * 15.0f, side * 90.0f);
        Unknown0040[index].Unknown000.setVelocity(throwing, upSpeed * up, forwardSpeed * forward, sideSpeed * side);
        Unknown0040[index].Unknown000.stopMotion();
        Unknown0040[index].Unknown000.setColour(start, end, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f), maxLife);
        Unknown0040[index].Unknown000.setTime(0.0f);
        Unknown0040[index].Unknown140 = particleTexture(texture);
        Unknown0040[index].Unknown144 = blend;
    }

    if (boarder->Unknown13C) {
        if (boarder->Unknown5AE0->Unknown00C.X <= 0.0f) {
            boarder->Unknown5AE0->Unknown00C.RateSlide(1.0f, 0.0f);
        } else if (boarder->Unknown5AE0->Unknown00C.X >= 1.0f) {
            boarder->Unknown5AE0->Unknown00C.RateSlide(0.0f, 0.0f);
        }
        boarder->Unknown5AE0->Unknown00C.update();
        float glow = boarder->Unknown5AE0->Unknown00C.X; // how brightly the sparks glow
        Unknown0024 = tBoarderRenderVector(0.0f, glow, glow, glow);
    } else {
        boarder->Unknown5AE0->Unknown00C.clear();
    }

    int onRail = boarder->Unknown424 == MS_Railslide; // whether the sparks come off a rail
    if ((boarder->Unknown424 == MS_Ground || onRail) && boarder->Unknown290 == 13) {
        t4Vector position = boarder->Unknown2D0 + 0.02f * boarder->Unknown150;
        if (onRail) {
            position += 0.02f * boarder->Unknown150;
        }
        if (Unknown0020 == 0) {
            Unknown0010 = position;
        }
        Unknown0020 = 1;
        float sparkRate = 50.0f;
        float sparkLife = 0.25f;
        float widening = 2.0f; // how much the sparks' boarder->Unknown160 counts
        if (frand(0.0f, 1.0f) < 1.0f / 60.0f) {
            Unknown0024 = tBoarderRenderVector(0.0f, 0.8f, 0.6f, 0.2f);
            sparkRate = 1050.0f;
            sparkLife = 0.65f;
            widening = 3.0f;
        }
        int count = static_cast<int>(sparkRate * (1.0f / 60.0f) + frand(0.0f, 1.0f));
        if (count != 0) {
            if (Unknown0000 == 40) {
                Unknown0000--;
                Unknown0004 = (Unknown0004 + 1) % 40;
            }
            int index = (Unknown0004 + Unknown0000++) % 40;
            float spread = widening * (boarder->Unknown160 < 1666.6666f ? boarder->Unknown160 : 1666.6666f);
            float upSpread = minFloat(spread * 0.35f, 1111.1111f);
                Unknown0040[index].Unknown000.init(count, 7, 0.025f, 0.007f, t4Vector(0.0f, 0.0f, -2000.0f, 0.0f), 12.0f);
            Unknown0040[index].Unknown000.randomize();
            Unknown0040[index].Unknown000.setSize(0.75f, 1.25f);
            Unknown0040[index].Unknown000.setLife(0.1f, sparkLife);
            if (boarder->Unknown424 == MS_Railslide) {
                Unknown0040[index].Unknown000.setLine(position, Unknown0010);
            } else {
                Unknown0040[index].Unknown000.setPlane(position, up * 15.0f, side * 90.0f);
            }
            Unknown0040[index].Unknown000.setVelocity((spread * 0.05f) * boarder->Unknown1A0 + (spread * -0.1f) * boarder->Unknown180,
                                upSpread * boarder->Unknown190, (spread * 0.2f) * boarder->Unknown180,
                                (spread * 0.2f) * boarder->Unknown1A0);
            Unknown0040[index].Unknown000.stopMotion();
            Unknown0040[index].Unknown000.setColour(t4Vector(200.0f, 90.0f, 0.0f, 80.0f), t4Vector(200.0f, 90.0f, 90.0f, 0.0f),
                              t4Vector(0.0f, 50.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 50.0f, 0.0f), sparkLife);
            Unknown0040[index].Unknown000.setTime(0.03f);
            Unknown0040[index].Unknown144 = 5;
            Unknown0040[index].Unknown140 = particleTexture(0);
        }
        Unknown0010 = position;
    } else {
        Unknown0020 = 0;
    }

    Unknown0024 += tBoarderRenderVector(0.0f, -0.083333336f, -0.083333336f, -0.083333336f);
    clampColour(Unknown0024, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011AEB0__21cAIUnknown3E0Part4B60);
#ifdef SKIP_ASM
// Draws the emitters of the ring.
void cAIUnknown3E0Part4B60::func_0011AEB0()
{
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED08(2, 0);
    for (int i = 0; i < Unknown0000; i++) {
        tBoardSprayParticle4B60& particle = Unknown0040[(Unknown0004 + i) % 40];
        if (*reinterpret_cast<const int*>(&particle.Unknown000)) {
            D_00295E90.func_0011ECD8(particle.Unknown140, 1);
            D_00295E90.func_0011ED48(particle.Unknown144);
            D_00295E90.func_0011ED88(particle.Unknown000);
        }
    }
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED08(0, 0);
    D_00295E90.func_0011ED48(3);
}
#endif

INCLUDE_ASM("ai/boarderrender", __21cAIUnknown3E0Part8020);
#ifdef SKIP_ASM
cAIUnknown3E0Part8020::cAIUnknown3E0Part8020()
{
    func_0011B050();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011B050__21cAIUnknown3E0Part8020);
#ifdef SKIP_ASM
// 87.6%: not yet analysed
void cAIUnknown3E0Part8020::func_0011B050()
{
    Unknown194C = 0.0f;
    Unknown1944 = 0;
    Unknown1940 = 0;
    Unknown1948 = 0.0f;
    for (int i = 0; i < 100; i++) {
        Records[i].Unknown28 = Records[i].Unknown20 = Records[i].Unknown24 = Records[i].LeftAlpha =
            Records[i].RightAlpha = Unknown194C;
    }
    Unknown1960 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown1950 = false;
    Unknown1970 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown1980 = 0.0f;
    Current.Unknown20 = Current.Unknown24 = Current.LeftAlpha = Current.RightAlpha = Current.Unknown28 = 0.0f;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011B0F0__21cAIUnknown3E0Part8020P15cBoarderHandlerRC8t4Vector);
#ifdef SKIP_ASM
// 83.9%: not yet analysed
// How much light the rider gets from a direction: the ambient colour, and each light that shines from that side.
float cAIUnknown3E0Part8020::func_0011B0F0(cBoarderHandler* handler, const t4Vector& direction)
{
    float total = handler->Unknown400.Values[1] + handler->Unknown400.Values[2] + handler->Unknown400.Values[3];
    for (int i = 0; i < 3; i++) {
        float facing = direction * reinterpret_cast<const t4Vector&>(handler->Unknown440[i]); // the light's direction
        if (facing > 0.0f) {
            total += facing * (handler->Unknown410[i].Values[1] + handler->Unknown410[i].Values[2] +
                               handler->Unknown410[i].Values[3]);
        }
    }
    return total;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011B180__21cAIUnknown3E0Part8020P8cBoarder);
#ifdef SKIP_ASM
// 98.6%: the two clears before the fade are stored in the other order, and some float registers differ
// Descriptive names, from func_0011B180. The match needs along, clamp and cAIUnknown3E0Part8020::fadeEnd in line: retail
// takes the addresses and constants again at each of them, and written in place GCC keeps them in registers.
// The part of a vector along a unit vector.
static inline t4Vector along(const t4Vector& v, const t4Vector& n) { return v * n * n; }

// Half of the trail's width, to one side.
static inline t4Vector half(float width, const t4Vector& side) { return width * 0.5f * side; }

static inline float clamp(float x, float low, float high)
{
    if (x < low) {
        x = low;
    } else if (high < x) {
        x = high;
    }
    return x;
}

// A place 10 units over the ground under the rider.
static inline t4Vector above(cBoarder* boarder) { return boarder->Unknown2D0 + 10.0f * boarder->Unknown2A0; }

// Makes the trail of the board: a new record when the rider has moved or turned far enough.
void cAIUnknown3E0Part8020::func_0011B180(cBoarder* boarder)
{
    float textureScale = 0.0f;
    bool isMade;
    switch (boarder->Unknown290) {
    case 1:
    case 2:
    case 8:
    case 15:
    case 16:
        textureScale = 0.02855919f;
        isMade = true;
        break;
    case 5:
        textureScale = 0.19974777f;
        isMade = true;
        break;
    case 3:
    case 4:
        textureScale = 0.016661247f;
        isMade = true;
        break;
    case 0:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 17:
    default:
        isMade = false;
        break;
    }
    if (boarder->Unknown424 != 2 && boarder->Unknown424 != 5 && boarder->Unknown424 != 6) {
        isMade = false;
    }
    if (boarder->Unknown2E0 == 2 || boarder->Unknown2E0 == 3) {
        isMade = false;
    }
    if (!isMade) {
        if (Unknown1948 != 0.0f) {
            float fade = 0.0f;
            int index = Unknown1940 - 1;
            for (int i = 0; i < Unknown1944; i++) {
                if (index < 0) {
                    index += 100;
                }
                ASSERT(static_cast<unsigned int>(index) < 100);
                Records[index].Unknown28 *= fade;
                Records[index].LeftAlpha = Records[index].Unknown20 * Records[index].Unknown28;
                Records[index].RightAlpha = Records[index].Unknown24 * Records[index].Unknown28;
                fade += 0.3f;
                if (fade >= 1.0f) {
                    break;
                }
                index--;
            }
        }
        Unknown1948 = 0.0f;
        Unknown1950 = false;
        ASSERT(static_cast<unsigned int>(Unknown1940) < 100);
        Records[Unknown1940].Unknown28 = Records[Unknown1940].Unknown20 = Records[Unknown1940].Unknown24 =
            Records[Unknown1940].LeftAlpha = Records[Unknown1940].RightAlpha = Unknown1948;
        return;
    }

    t4Vector rightFront; // the names of the four corners are guesses
    t4Vector leftFront;
    t4Vector leftBack;
    t4Vector rightBack;
    if (boarder->Unknown424 == 2) {
        rightFront = boarder->Unknown5760.Rows[0];
        leftFront = boarder->Unknown5760.Rows[1];
        leftBack = boarder->Unknown5760.Rows[2];
        rightBack = boarder->Unknown5760.Rows[3];
    } else {
        const t4Matrix* bones = boarder->Unknown4AE0;
        rightFront = boneOffset(bones[9]);
        leftFront = boneOffset(bones[5]);
        leftBack = boarder->Unknown5760.Rows[0];
        rightBack = boarder->Unknown5760.Rows[3];
    }

    t4Vector side = !(boarder->Unknown150 % boarder->Unknown2A0);
    t4Vector across = rightFront - rightBack;
    t4Vector other = leftFront - leftBack;
    float acrossWidth = across * side;
    float otherWidth = other * side;
    bool isRight = func_0011B0F0(boarder->Unknown5AE0, side) < func_0011B0F0(boarder->Unknown5AE0, -side);
    float ramp = Unknown1948;
    if (ramp == 0.0f) {
        Unknown194C = isRight ? 1.0f : -1.0f;
    } else {
        Unknown194C = clamp(Unknown194C + (isRight ? 1.0f / 30.0f : -1.0f / 30.0f), -1.0f, 1.0f);
    }
    float left = Unknown194C * (2.0f / 3.0f);
    float right = -Unknown194C * (2.0f / 3.0f);
    float tilt = boarder->Unknown214.X;
    if (tilt > 0.0f) {
        left *= tilt * 0.5f + 1.0f;
    } else {
        right *= 1.0f - tilt * 0.5f;
    }

    t4Vector move;
    move = boarder->Unknown2D0 - Unknown1960;
    float distance = ~move;
    if (distance != 0.0f) {
        move /= distance;
    }
    float width = EA::Math::fAbs(acrossWidth);
    float otherAbs = EA::Math::fAbs(otherWidth);
    if (width < otherAbs) {
        width = otherAbs;
    }
    if (boarder->Unknown1FC.X == 0.0f) {
        width *= 1.0f - EA::Math::fAbs(tilt) * 0.85f;
    }
    float speed = boarder->Unknown160;
    if (distance > 110.141884f || ramp == 0.0f ||
        (speed > 138.88889f && (EA::Math::fAbs(width - Unknown1980) > 10.0799465f || move * Unknown1970 < 0.99604887f))) {
        t4Vector offset = half(width, side);
        t4Vector centre = above(boarder);
        Unknown1960 = boarder->Unknown2D0;
        Unknown1970 = move;
        Unknown1980 = width;
        ASSERT(static_cast<unsigned int>(Unknown1940) < 100);
        Records[Unknown1940].Left = centre + offset;
        Records[Unknown1940].Right = centre - offset;
        Records[Unknown1940].Width = width * textureScale;
        Records[Unknown1940].Unknown34 = static_cast<tAIUnknownSurface>(boarder->Unknown290);
        Records[Unknown1940].IsEnd = Unknown1948 == 0.0f;
        Unknown1940 = (Unknown1940 + 1) % 100;
        Unknown1948 += 0.3f;
        if (Unknown1948 > 1.0f) {
            Unknown1948 = 1.0f;
        }
        float fade = Unknown1948;
        Records[Unknown1940].RightAlpha = right * fade;
        Records[Unknown1940].LeftAlpha = left * fade;
        Records[Unknown1940].Unknown28 = fade;
        Records[Unknown1940].Unknown24 = right;
        Records[Unknown1940].Unknown20 = left;
        if (Unknown1944 < 100) {
            Unknown1944++;
        }
        fadeEnd(Unknown1944 - 90);
    }

    across = rightFront - leftFront;
    other = rightFront - leftBack;
    acrossWidth = side * across;
    otherWidth = side * other;
    if (EA::Math::fAbs(otherWidth) > EA::Math::fAbs(acrossWidth)) {
        across = other;
    }
    float length = ~across;
    t4Vector edge = across / length;
    edge = !(edge - along(edge, boarder->Unknown2A0));
    if (edge * side < 0.0f) {
        edge = -edge;
    }
    t4Vector offset = half(length, edge);
    t4Vector centre = above(boarder);
    Current.Width = length * textureScale;
    Current.Left = centre + offset;
    Current.Right = centre - offset;
    Current.LeftAlpha = left * Unknown1948;
    Current.RightAlpha = right * Unknown1948;
    if (Unknown1944 >= 2) {
        int index = Unknown1940 - 1;
        if (index < 0) {
            index += 100;
        }
        tAIUnknownTrail& last = Records[index];
        t4Vector step = Current.Left - last.Left;
        if (step * boarder->Unknown150 < 0.0f) {
            Current.Left = last.Left;
        }
        step = Current.Right - last.Right;
        if (step * boarder->Unknown150 < 0.0f) {
            Current.Right = last.Right;
        }
    }
    Unknown1950 = true;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011BD30__21cAIUnknown3E0Part8020);
#ifdef SKIP_ASM
// Draws the trail, both sides, once it has two records.
void cAIUnknown3E0Part8020::func_0011BD30()
{
    if (Unknown1944 < 2) {
        return;
    }
    int layer = D_00295E90.getDrawLayer();
    D_00295E90.func_0011ED18(2);
        D_00295E90.func_0011ECD8(*reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->Unknown7C_) + 0x5C), 1);
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED08(2, 0);
    D_00295E90.func_0011ECF8(1);
    D_00295E90.func_0011ED48(4);
    func_0011BE88(0);
    D_00295E90.func_0011ED48(8);
    func_0011BE88(1);
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED08(0, 0);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ECF8(0);
    D_00295E90.func_0011ED18(layer);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011BE88__21cAIUnknown3E0Part8020i);
#ifdef SKIP_ASM
// Draws one side of the trail as strips; the texture's narrow end is at the fainter edge.
void cAIUnknown3E0Part8020::func_0011BE88(int side)
{
    const float* view = reinterpret_cast<const float*>(D_00295E90.Unknown3D4);
    t4Vector offset = 10.0f * t4Vector(view[2], view[6], view[10], 0.0f);
    int brightness = side ? 0x80 : -0x40;
    int count = 0;
    int odd = 0;
    tBxVertex vertices[202];
    int wide = -1; // which edge has the wide end, 0 right and 1 left
    tBxVertex* last[2];
    last[0] = 0;
    last[1] = 0;
    if (Unknown1950) {
        int left = static_cast<int>(Current.LeftAlpha * brightness);
        int right = static_cast<int>(Current.RightAlpha * brightness);
        if (left < 0) {
            left = 0;
        }
        if (right < 0) {
            right = 0;
        }
        float leftU;
        float rightU;
        if (right < left) {
            leftU = 0.0f;
            rightU = Current.Width;
            wide = 0;
        } else {
            leftU = Current.Width;
            rightU = 0.0f;
            wide = 1;
        }
        vertices[count].Position = Current.Left - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = left;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = leftU;
        vertices[count].V = 0.0f;
        last[0] = &vertices[count];
        count++;
        vertices[count].Position = Current.Right - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = right;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = rightU;
        vertices[count].V = 0.0f;
        last[1] = &vertices[count];
        count++;
        odd = !odd;
    }
    int index = Unknown1940 - 1;
    for (int i = 0; i < Unknown1944 - 1; i++) {
        if (index < 0) {
            index += 100;
        }
        int left = static_cast<int>(Records[index].LeftAlpha * brightness);
        int right = static_cast<int>(Records[index].RightAlpha * brightness);
        if (left < 0) {
            left = 0;
        }
        if (right < 0) {
            right = 0;
        }
        float leftU;
        float rightU;
        if (right < left) {
            leftU = 0.0f;
            rightU = Records[index].Width;
            if (wide != 0) {
                if (wide != -1) {
                    right = 0;
                    left = 0;
                    last[0]->A = 0;
                    last[1]->A = 0;
                }
                wide = 0;
            }
        } else {
            leftU = Records[index].Width;
            rightU = 0.0f;
            if (wide != 1) {
                if (wide != -1) {
                    right = 0;
                    left = 0;
                    last[0]->A = 0;
                    last[1]->A = 0;
                }
                wide = 1;
            }
        }
        ASSERT(count + 2 < 203);
        vertices[count].Position = Records[index].Left - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = left;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = leftU;
        vertices[count].V = odd ? 1.0f : 0.0f;
        last[0] = &vertices[count];
        count++;
        vertices[count].Position = Records[index].Right - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = right;
        vertices[count].B = 0x80;
        vertices[count].Unknown08 = 1.0f;
        vertices[count].U = rightU;
        vertices[count].V = odd ? 1.0f : 0.0f;
        last[1] = &vertices[count];
        count++;
        odd = !odd;
        if (Records[index].IsEnd) {
            if (count >= 3) {
                D_00295E90.func_0011ED58(count, vertices, 0);
            }
            count = 0;
        }
        index--;
    }
    if (count >= 3) {
        D_00295E90.func_0011ED58(count, vertices, 0);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", __13cAIUnknown3E4);
#ifdef SKIP_ASM
cAIUnknown3E4::cAIUnknown3E4()
{
    func_0011C378();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011C378__13cAIUnknown3E4);
#ifdef SKIP_ASM
void cAIUnknown3E4::func_0011C378()
{
    for (int i = 0; i < 8; i++) {
        Unknown040[i] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Unknown0C0[i].Unknown08 = 1.0f;
    }
    Unknown240 = 20000.0f;
    Unknown244 = -130.90843f;
    Unknown248 = 132.54291f;
    Unknown24C = 50.5f;
    Unknown250 = 300.13037f;
    Unknown254.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011C400__13cAIUnknown3E4P8cBoarder);
#ifdef SKIP_ASM
// 83.7%: rider members are at SSX Tricky's offsets
// Puts the indicator above the rider's head and pulses its two middle rows.
void cAIUnknown3E4::func_0011C400(cBoarder* boarder)
{
    t4Matrix* bones = boarder->Unknown4AE0;
    Unknown010 = boneOffset(bones[4]) + t4Vector(0.0f, 0.0f, -Unknown244, 0.0f);
    Unknown000 = Unknown010 + t4Vector(0.0f, 0.0f, -Unknown248, 0.0f);
    Unknown020 = Unknown010 + t4Vector(0.0f, 0.0f, Unknown240 * 0.5f, 0.0f);
    Unknown030 = Unknown010 + t4Vector(0.0f, 0.0f, Unknown240, 0.0f);

    // The four rows of the texture. Written in place, the top one costs the match (89.9%).
    float top = 0.0f;
    float bottom = (Unknown240 + Unknown248) / Unknown250;
    float lower = bottom - Unknown248 / Unknown250;
    float upper = lower - Unknown240 * 0.5f / Unknown250;
    Unknown0C0[0].U = 0.0f;
    Unknown0C0[0].V = bottom;
    Unknown0C0[1].U = 1.0f;
    Unknown0C0[1].V = bottom;
    Unknown0C0[2].U = 0.0f;
    Unknown0C0[2].V = lower;
    Unknown0C0[3].U = 1.0f;
    Unknown0C0[3].V = lower;
    Unknown0C0[4].U = 0.0f;
    Unknown0C0[4].V = upper;
    Unknown0C0[5].U = 1.0f;
    Unknown0C0[5].V = upper;
    Unknown0C0[6].U = 0.0f;
    Unknown0C0[6].V = top;
    Unknown0C0[7].U = 1.0f;
    Unknown0C0[7].V = top;
    if (!reinterpret_cast<const tRacePlayer*>(boarder->Unknown464)->Rider) {
        for (int i = 0; i < 8; i++) {
            Unknown0C0[i].R = 0x80;
            Unknown0C0[i].G = 0;
            Unknown0C0[i].B = 0;
        }
    } else {
        for (int i = 0; i < 8; i++) {
            Unknown0C0[i].R = 0x80;
            Unknown0C0[i].G = 0x6E;
            Unknown0C0[i].B = 0;
        }
    }

    if (Unknown254.X <= 20.0f) {
        Unknown254.RateSlide(40.0f, 45.192516f);
    } else if (Unknown254.X >= 40.0f) {
        Unknown254.RateSlide(20.0f, 45.192516f);
    }
    Unknown254.update();
    for (int i = 2; i < 6; i++) {
        Unknown0C0[i].A = static_cast<int>(Unknown254.X);
    }
    Unknown0C0[0].A = 0;
    Unknown0C0[1].A = 0;
    Unknown0C0[6].A = 0;
    Unknown0C0[7].A = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011C6F0__13cAIUnknown3E4);
#ifdef SKIP_ASM
// 91.0%: registers and the order inside the two matrix products; behaviour_diff is clean.
// Draws the indicator: a strip through the four points, as wide on the screen at any distance within a range.
void cAIUnknown3E4::func_0011C6F0()
{
    D_00295E90.func_0011ECD8(reinterpret_cast<int*>(D_002852F8.getGame()->Unknown7C_)[33], 1);
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED08(2, 0);
    D_00295E90.func_0011ED48(3);
    t4Matrix view = D_00295E90.Unknown3D4->matrix();
    t4Vector seen = Unknown020 * view;
    float size;
    if (seen.Vector.Z <= 0.0f) {
        size = 76.48759f;
    } else if (seen.Vector.Z >= 31128.541f) {
        size = 139.85631f;
    } else {
        size = seen.Vector.Z / 31128.541f * 63.36872f + 76.48759f;
    }
    t4Vector right(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector side = right * view * size;
    side.Vector.W = 0.0f;
    t4Vector above(0.0f, 0.0f, 1.0f, 0.0f);
    t4Vector up = above * view * Unknown24C;
    up.Vector.W = 0.0f;
    Unknown0C0[0].Position = Unknown000 - side + up;
    Unknown0C0[1].Position = Unknown000 + side + up;
    Unknown0C0[2].Position = Unknown010 - side + up;
    Unknown0C0[3].Position = Unknown010 + side + up;
    Unknown0C0[4].Position = Unknown020 - side + up;
    Unknown0C0[5].Position = Unknown020 + side + up;
    Unknown0C0[6].Position = Unknown030 - side + up;
    Unknown0C0[7].Position = Unknown030 + side + up;
    D_00295E90.func_0011ED68(8, Unknown0C0, 0);
    D_00295E90.func_0011ED48(3);
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
    D_00295E90.func_0011ED08(0, 0);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011CD10__13cAIUnknown3E0P8cBoarder);
#ifdef SKIP_ASM
void cAIUnknown3E0::func_0011CD10(cBoarder* boarder)
{
    Unknown0000.func_00117C40(boarder);
    Unknown1C20.func_00118D08(boarder);
    Unknown4B60.func_00119E38(boarder);
    Unknown99B0.func_00117788(boarder);
    UnknownB600.func_001183C0(boarder);
    cGame* game = D_002852F8.getGame();
    if (game->Unknown298 < 2 || game->Unknown1C->Unknown88 < 3) {
        Unknown8020.func_0011B180(boarder);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011CDC0__13cAIUnknown3E0);
#ifdef SKIP_ASM
void cAIUnknown3E0::func_0011CDC0()
{
    Unknown0000.func_001180F0();
    Unknown1C20.func_001198D8();
    Unknown4B60.func_0011AEB0();
    Unknown99B0.func_00117950();
    UnknownB600.func_001189A8();
    cGame* game = D_002852F8.getGame();
    if (game->Unknown298 < 2 || game->Unknown1C->Unknown88 < 3) {
        Unknown8020.func_0011BD30();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011CE48__13cAIUnknown3E0);
#ifdef SKIP_ASM
void cAIUnknown3E0::func_0011CE48()
{
    Unknown0000.func_00117C30();
    Unknown1C20.func_00118CF0();
    Unknown4B60.func_00119DE8();
    Unknown8020.func_0011B050();
    Unknown99B0.func_001170D0();
    UnknownB600.func_001183B0();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011CEA0__13cAIUnknown3E0P8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
void cAIUnknown3E0::func_0011CEA0(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Unknown99B0.func_00117108(boarder, position, a, b);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011CEB0__13cAIUnknown3E0P8cBoarderf);
#ifdef SKIP_ASM
void cAIUnknown3E0::func_0011CEB0(cBoarder* boarder, float speed)
{
    Unknown99B0.func_001171D8(boarder, speed);
}
#endif

INCLUDE_ASM("ai/boarderrender", __14cBoarderRenderi);
#ifdef SKIP_ASM
// 96.8%: retail keeps `this` and the in-charge flag in the other saved registers and reaches Unknown1C8 from the
// second record, ours from `this`.
cBoarderRender::cBoarderRender()
{
    Unknown200.setColour(0.0f, VisualAngerColour);
    Unknown3E0 = new ("BoardSpray", 0) cAIUnknown3E0;
    Unknown008 = new ("BoaderShadow", 0) cPlayerShadow;
    Unknown3E4 = new ("PlayerIndicator", 0) cAIUnknown3E4;
    Unknown00C.clear();
    Unknown3EC = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", _$_14cBoarderRender);
#ifdef SKIP_ASM
cBoarderRender::~cBoarderRender()
{
    delete Unknown3E0;
    delete Unknown008;
    delete Unknown3E4;
    Unknown3EC = 0;
    Unknown3F0[0] = -1;
    Unknown3F0[1] = -1;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__14cBoarderRender);
#ifdef SKIP_ASM
void func_0018AC08(const char* format, ...);

// Descriptive name: the vector scaled to unit length, or itself when it has none.
static inline t3vect normalized(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}
static inline t3Vector scaled3(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}

// 78.1%: retail copies each bone row through temporaries of its own and keeps the row's address unfolded;
// behaviour_diff shows only that (the same rows of the same bones).
// Updates the rider's lighting and effects, and runs the two particle systems at his feet.
void cBoarderRender::update()
{
    func_0011DA60();
    Unknown004 = 0;
    if (Unknown13C) {
        if (!Unknown3EC) {
            tParticleSettings settings;
            settings.LastPosition = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
            settings.Velocity = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
            settings.Count = 0.4455377f;
            settings.CountR = 0.0f;
            settings.CountRest = 0.0f;
            settings.Life = 60;
            settings.LifeR = 0;
            settings.StartColour = t4Vector(1.0f, 1.3134012f, 1.2891573f, 1.0417476f);
            settings.StartColourR = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            settings.EndColour = t4Vector(0.0f, 0.0f, 0.0f, 1.2399222f);
            Unknown3EC = 1;
            settings.EndColourR = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            settings.StartSize = 22.386444f;
            settings.StartSizeR = 0.0f;
            settings.EndSize = 2.5005205f;
            settings.EndSizeR = 0.0f;
            settings.Damp = 0.9903558f;
            settings.Force = t4Vector(0.0f, 0.0f, -52.315754f, 60.0f) / 60.0f;
            settings.TextureId = reinterpret_cast<int*>(D_002852F8.getGame()->Unknown7C_)[20];

            t3Vector toe0;
            t3Vector foot0;
            foot0 = asVector3(rowOf(Unknown4AE0[12], 3));
            toe0 = asVector3(rowOf(Unknown4AE0[11], 3));
            t3Vector direction0;
            direction0 = normalized(foot0 - toe0);
            settings.Position = t4Vector(foot0 + scaled3(direction0, 3.0679526f), 1.0f);
            Unknown3F0[0] = D_002852F8.getGame()->ParticleMan->func_001E0A00(&settings);

            t3Vector toe1;
            t3Vector foot1;
            foot1 = asVector3(rowOf(Unknown4AE0[8], 3));
            toe1 = asVector3(rowOf(Unknown4AE0[7], 3));
            t3Vector direction1;
            direction1 = normalized(foot1 - toe1);
            settings.Position = t4Vector(foot1 + scaled3(direction1, 3.0679526f), 1.0f);
            Unknown3F0[1] = D_002852F8.getGame()->ParticleMan->func_001E0A00(&settings);
        }
    } else if (Unknown3EC) {
        Unknown3EC = 0;
        func_0018AC08("deleting 0 = %d\n", Unknown3F0[0]);
        D_002852F8.getGame()->ParticleMan->func_001E0AE8(Unknown3F0[0]);
        Unknown3F0[0] = -1;
        func_0018AC08("deleting 1 = %d\n", Unknown3F0[1]);
        D_002852F8.getGame()->ParticleMan->func_001E0AE8(Unknown3F0[1]);
        Unknown3F0[1] = -1;
    }
    if (!D_002852F8.getGame()->func_00187CE8()) {
        Unknown3E0->func_0011CD10(this);
        func_0011DC08();
        if (Unknown3EC) {
            for (int i = 0; i < 2; i++) {
                D_002852F8.getGame()->ParticleMan->func_001E0AA8(Unknown3F0[i])->Brightness = Unknown00C.X;
            }
            t4Vector back0;
            t4Vector front0;
            front0 = rowOf(Unknown4AE0[12], 3);
            back0 = rowOf(Unknown4AE0[11], 3);
            t4Vector heading0;
            heading0 = !(front0 - back0);
            D_002852F8.getGame()->ParticleMan->func_001E0BB8(
                Unknown3F0[0], front0 + 3.0679526f * heading0, Unknown150 * (1.0f / 60.0f));

            t4Vector back1;
            t4Vector front1;
            front1 = rowOf(Unknown4AE0[8], 3);
            back1 = rowOf(Unknown4AE0[7], 3);
            t4Vector heading1;
            heading1 = !(front1 - back1);
            D_002852F8.getGame()->ParticleMan->func_001E0BB8(
                Unknown3F0[1], front1 + 3.0679526f * heading1, Unknown150 * (1.0f / 60.0f));
        }
    }
    if (getUnknown41C(this) == 1) {
        Unknown3E4->func_0011C400(this);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011DA60__14cBoarderRender);
#ifdef SKIP_ASM
void func_0021D410(cObjUnknown346488* table, const t4vect* position, tBoarderRenderVector* ambient,
    tBoarderRenderVector* colours, tBoarderRenderVector* directions);

// Takes the light at the rider from the world: an ambient colour and three lights, and their sum in Unknown470.
void cBoarderRender::func_0011DA60()
{
    {
        const t4Matrix& matrix = Unknown4AA0;
        t4Vector position(matrix.Rows[3].Vector.X, matrix.Rows[3].Vector.Y, matrix.Rows[3].Vector.Z,
                          matrix.Rows[3].Vector.W);
        func_0021D410(&D_00299CC8, reinterpret_cast<const t4vect*>(&position), &Unknown400, Unknown410, Unknown440);
    }
    Unknown400 += Unknown3E0->Unknown4B60.Unknown0024;
    Unknown470 = Unknown400;
    tBoarderRenderVector lights = Unknown410[0];
    lights += Unknown410[1];
    lights += Unknown410[2];
    Unknown470 += lights;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011DC08__14cBoarderRender);
#ifdef SKIP_ASM
// 86.4%: retail keeps the record's address (this + 0x20) in a register for the colour, the matrix and the count.
// Records the trails: the board's every third tick while he is fast or boosting, the other one in two controls.
void cBoarderRender::func_0011DC08()
{
    if (D_002852F8.getGame()->Unknown1C->Tick % 3 == 0) {
        if (Unknown130 > 0.0f || Unknown134 > 0.0f) {
            tBoarderRenderRecord& record = Unknown020;
            if (Unknown134 > 0.0f) {
                record.setColour(0.0f, OverlayRed);
            } else if (Unknown130 > 0.66599226f) {
                record.setColour(0.0f, OverlayRed);
            } else if (Unknown130 > 0.333629936f) {
                record.setColour(0.0f, OverlayOrange);
            } else {
                record.setColour(0.0f, OverlayYellow);
            }
            func_0011E8A8(record.next());
            record.add();
        } else {
            Unknown020.remove();
        }
    }
    if (Unknown428 == 16 || Unknown428 == 19) {
        func_0011EB00(Unknown200.next());
        Unknown200.add();
    } else {
        Unknown200.remove();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011DE20__14cBoarderRender);
#ifdef SKIP_ASM
void func_00218128(float angle, float* sine, float* cosine);

// 96.9%: the registers of the last two clamps.
// Picks the rider's two levels of detail from how large he is on the screen.
void cBoarderRender::func_0011DE20()
{
    t4Vector position = D_00295E90.Unknown3D4->matrix() * Unknown140;
    float distance = position.Vector.Z;
    float sine;
    float cosine;
    func_00218128(D_00295E90.Views[D_00295E90.View].Unknown1C, &sine, &cosine);
    distance *= sine / cosine;
    float size = distance * 0.05f / D_002852F8.getGame()->Unknown6C_;
    if (size < 26.020023f) {
        Unknown3F8 = 0;
        Unknown3FC = 0;
    } else if (size < 45.182713f) {
        Unknown3F8 = 1;
        Unknown3FC = 1;
    } else {
        ASSERT(size < 45.796734f || size < 45.655888f);
        Unknown3F8 = 2;
        Unknown3FC = 1;
    }
    int last = Unknown79C.Unknown6610 - 2;
    if (Unknown3F8 > last) {
        Unknown3F8 = last;
    }
    if (Unknown3FC > last) {
        Unknown3FC = last;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011DF68__15cBoarderHandler);
#ifdef SKIP_ASM
extern "C" {
// Draws a trail's ribbon with its newest matrix (_Unknown/tu_001E65C0).
void func_001E6620(tBoarderRenderRecord* record, tBoarderRenderMatrix* newest);
// Draws the rider's model into the shadow's texture (_Unknown/tu_001EC068).
void func_001EEB08(tUnknown1EE3E8* model, cPlayerShadow* shadow, const tARGB* colour, const tARGB* colour2);
}

// 87.6%: registers; retail takes the rows of the matrices at 0x75F0 and 0x7630 through kept addresses and copies the
// lighting matrices with offsets from the draw state (same values to the same places).
// Draws the rider and what goes with him: the trails, the indicator above him and his shadow.
void cBoarderHandler::func_0011DF68()
{
    if (!Unknown79C.Unknown6580 || D_002852F8.getGame()->Unknown1C->CurrentAIState == 6 || Unknown448 == 0.0f) {
        return;
    }
    cReplay* replay = D_002852F8.getGame()->Unknown40;
    bool early = replay && replay->State && replay->State < 10;
    bool paused = D_002852F8.getGame()->func_00187CE8();
    bool countdown = D_002852F8.getGame()->Unknown1C->CurrentAIState == 1;
    if (!paused && !early && !countdown && !cBoarderState::Unknown38 && D_002852F8.getGame()->Unknown298 == 1) {
        cGame* game = D_002852F8.getGame();
        tGameView* view = game->func_00181D28();
        if (view->View.Unknown58 < Unknown268.X) {
            view->View.Unknown58 = Unknown268.X;
        }
    }
    tBoarderRenderRecord& board = Unknown020;
    if (board.isDrawable()) {
        tBoarderRenderMatrix newest;
        func_0011E8A8(&newest);
        func_001E6620(&board, &newest);
    }
    tBoarderRenderRecord& other = Unknown200;
    if (other.isDrawable() && !*reinterpret_cast<const int*>(&Unknown464->Unknown60)) {
        tBoarderRenderMatrix newest;
        func_0011EB00(&newest);
        func_001E6620(&other, &newest);
    }
    Unknown3E0->func_0011CDC0();
    if (D_002852F8.getGame()->Unknown298 >= 2 && D_002852F8.getGame()->Unknown1C->Unknown7C >= 2 &&
        getUnknown41C(this) == 1) {
        cGame* game = D_002852F8.getGame();
        if (game->func_00181D28()->Unknown10->func_0015BD28() != static_cast<cBoarder*>(this)) {
            Unknown3E4->func_0011C6F0();
        }
    }

    t4Matrix& stance = Unknown4AA0;
    t4Vector position = rowOf(stance, 3);
    float radius = 50.0f;
    if (Unknown418 >= 0) {
        radius = 100.0f;
    }
    t4Vector min;
    t4Vector max;
    min.Vector.X = position.Vector.X - radius;
    min.Vector.Y = position.Vector.Y - radius;
    min.Vector.Z = position.Vector.Z + -50.0f;
    max.Vector.X = position.Vector.X + radius;
    max.Vector.Y = position.Vector.Y + radius;
    max.Vector.Z = position.Vector.Z + 250.0f;
    if (D_00295E90.func_001BE110(min, max) == 1) {
        return;
    }

    func_0011DE20();
    if (*reinterpret_cast<const int*>(&Unknown464->Unknown60)) {
        *reinterpret_cast<tDrawMatrix*>(&Unknown4AE0[19]) = *reinterpret_cast<const tDrawMatrix*>(&Unknown4AE0[1]);
        t4Matrix& body = Unknown4AE0[19];
        t4Vector moved = rowOf(body, 3) - rowOf(body, 1) * 15.0f + rowOf(body, 0) * 30.0f;
        body.Rows[3].Vector.X = moved.Vector.X;
        body.Rows[3].Vector.Y = moved.Vector.Y;
        body.Rows[3].Vector.Z = moved.Vector.Z;
        body.Rows[3].Vector.W = moved.Vector.W;
    } else {
        *reinterpret_cast<tDrawMatrix*>(&Unknown4AE0[19]) = *reinterpret_cast<const tDrawMatrix*>(&Unknown4A60);
    }
    Unknown79C.func_001EF0B0(2);
    tLightMats lights;
    func_001BD888(&lights, reinterpret_cast<const t4Vector*>(&Unknown400),
                  reinterpret_cast<const t4Vector*>(&Unknown440[0]), reinterpret_cast<const t4Vector*>(&Unknown410[0]),
                  reinterpret_cast<const t4Vector*>(&Unknown440[1]), reinterpret_cast<const t4Vector*>(&Unknown410[1]),
                  reinterpret_cast<const t4Vector*>(&Unknown440[2]), reinterpret_cast<const t4Vector*>(&Unknown410[2]));
    if (Unknown448 < 0.95f) {
        D_00295E90.func_0011ED48(1);
        D_00295E90.func_0011ED08(0, 0);
        Unknown79C.func_001EEAB0(Unknown3F8);
        Unknown79C.func_001EEE30();
        D_00295E90.func_0011ED28(1, 0, 0.08f);
        lights.Matrix1.Rows[3].Vector.W = Unknown448 * 128.0f;
        D_002913B0.LightMats.Matrix[0] = *reinterpret_cast<const tDrawMatrix*>(&lights.Matrix0);
        D_002913B0.LightMats.Matrix[1] = *reinterpret_cast<const tDrawMatrix*>(&lights.Matrix1);
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ED08(2, 0);
        Unknown79C.func_001EEAB0(Unknown3F8);
        Unknown79C.func_001EEE30();
        D_00295E90.func_0011ED08(0, 0);
        D_00295E90.func_0011ED28(0, 2, 0.08f);
    } else {
        D_002913B0.LightMats.Matrix[0] = *reinterpret_cast<const tDrawMatrix*>(&lights.Matrix0);
        D_002913B0.LightMats.Matrix[1] = *reinterpret_cast<const tDrawMatrix*>(&lights.Matrix1);
        D_00295E90.func_0011ED48(3);
        Unknown79C.func_001EEAB0(Unknown3F8);
        Unknown79C.func_001EEE30();
    }

    if (D_002852F8.getGame()) {
        if (!Unknown004) {
            Unknown004 = 1;
            t4Matrix& left = Unknown4AE0[15];
            t4Matrix& right = Unknown4AE0[18];
            t4Vector centre = (rowOf(left, 3) + rowOf(right, 3)) * 0.5f;
            t3Vector middle;
            middle = centre;
            t3Vector light;
            light.Vector.Z = -1.0f;
            light.Vector.X = 0.0f;
            light.Vector.Y = 0.0f;
            Unknown008->CalculateShadowProjection(middle, reinterpret_cast<const t3Vector&>(Unknown1A0), light,
                                                  Unknown4AE0, Unknown5760.Rows);
            int previous = D_00295E90.getDrawLayer();
            D_00295E90.func_0011ED18(1);
            D_00295E90.func_0011ECC8(Unknown008->mLockTexture);
            D_00295E90.func_0011ED28(2, 0, 0.08f);
            D_00295E90.func_0011ED38(1);
            D_00295E90.func_0011ED48(0);
            D_00295E90.func_0011ECB8(Unknown008->mLockTexture, tARGB(0.0f, 0.0f, 0.0f, 0.0f));
            float height = 0.0f;
            if (getUnknown424() == 2) {
                height = Unknown1BC >= 0.0f ? 0.0f : Unknown1BC < -5.0f ? -5.0f : Unknown1BC;
            }
            float shade = 0.3f - height / -5.0f * 0.3f;
            tARGB colour(1.0f, shade, shade, shade);
            tARGB colour2(1.0f, 0.3f, 0.3f, 0.3f);
            func_001EEB08(&Unknown79C, Unknown008, &colour, &colour2);
            D_00295E90.func_0011ECA8();
            D_00295E90.func_0011ED28(0, 2, 0.08f);
            D_00295E90.func_0011ED38(0);
            D_00295E90.func_0011ED18(previous);
        }
        Unknown008->AddShadow();
    }
    D_00295E90.func_0011ED48(3);
    D_002913B0.func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011E8A8__14cBoarderRenderP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
// 56.3%: not yet analysed
// Two points 15 units past bones 8 and 12, on the line from the bone before, and bones 6 and 10.
void cBoarderRender::func_0011E8A8(tBoarderRenderMatrix* out)
{
    t4Matrix* bones = Unknown4AE0;
    {
        t4Vector end = bones[8].getOffset();
        t4Vector start = bones[7].getOffset();
        t4Vector direction = !(end - start);
        out->Row0 = t4Vector(asVector3(end + 15.000990f * direction), 1.0f);
        out->Row1 = bones[6].getOffset();
    }
    {
        t4Vector end = bones[12].getOffset();
        t4Vector start = bones[11].getOffset();
        t4Vector direction = !(end - start);
        out->Row2 = t4Vector(asVector3(end + 15.000990f * direction), 1.0f);
        out->Row3 = bones[10].getOffset();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EB00__14cBoarderRenderP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
void cBoarderRender::func_0011EB00(tBoarderRenderMatrix* out)
{
    out->Row0.t4vect::operator=(Unknown5760.Rows[0]);
    out->Row1.t4vect::operator=(Unknown5760.Rows[1]);
    out->Row2.t4vect::operator=(Unknown5760.Rows[2]);
    out->Row3.t4vect::operator=(Unknown5760.Rows[3]);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EB58__15cBoarderHandlerRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011EB58(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Unknown3E0->func_0011CEA0(this, position, a, b);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EB78__15cBoarderHandlerf);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011EB78(float speed)
{
    Unknown3E0->func_0011CEB0(this, speed);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EB88__FP15cBoarderHandler);
#ifdef SKIP_ASM
void func_0011EB88(cBoarderHandler* object)
{
    object->Unknown3E0->func_0011CE48();
    object->Unknown020.clear();
    object->Unknown200.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", _GLOBAL_$I$__21cAIUnknown3E0PartA320);


INCLUDE_ASM("ai/boarderrender", _$_13cAIUnknown3E0);


INCLUDE_ASM("ai/boarderrender", func_0011ECA8__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ECA8()
{
    D_002913B0.func_001C4F28();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ECB8__14cUnknown295E90iRC5tARGB);
#ifdef SKIP_ASM
// 98.8%: the assertion's compare is one instruction apart.
void cUnknown295E90::func_0011ECB8(int textureId, const tARGB& colour)
{
    ASSERT(textureId < 2000);
    D_002913B0.func_001C4DD8(textureId, colour);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ECC8__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ECC8(int index)
{
    ASSERT(index < 2000);
    D_002913B0.func_001C4D88(index);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ECD8__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ECD8(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ECF8__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ECF8(int value)
{
    D_002913B0.func_001C5198(value, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED08__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED08(int value, int value2)
{
    D_002913B0.func_001C5310(value, value2);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED18__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED18(int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED28__14cUnknown295E90iif);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED28(int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED38__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED38(int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED48__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED48(int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED58__14cUnknown295E90iPC9tBxVertexi);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED58(int numVertices, const tBxVertex* vertices, int unknown)
{
    D_002913B0.func_001C6BF8(numVertices, vertices);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED68__14cUnknown295E90iPC9tBxVertexi);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED68(int numVertices, const tBxVertex* vertices, int unknown)
{
    D_002913B0.func_001C6E60(numVertices, vertices);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED78__14cUnknown295E90RC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED78(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                     const t2Vector& uv1, const tARGB& colour)
{
    D_002913B0.func_001CA890(position, size, uv0, uv1, colour);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED88__14cUnknown295E90RC16tParticleEmitter);
#ifdef SKIP_ASM
void cUnknown295E90::func_0011ED88(const tParticleEmitter& emitter)
{
    D_002913B0.func_001E0468(emitter);
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011ED98__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_0011ED98(int index)
{
    return &Unknown440[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDA8__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_0011EDA8(int index)
{
    return &Unknown410[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDB8__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_0011EDB8()
{
    return &Unknown400;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDC0__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::func_0011EDC0()
{
    return &Unknown470;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDC8__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011EDC8()
{
    Unknown020.clear();
    Unknown200.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDE8__Fv);
#ifdef SKIP_ASM
int func_0011EDE8()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDF0__Fv);
#ifdef SKIP_ASM
int func_0011EDF0()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDF8__Fv);
#ifdef SKIP_ASM
void func_0011EDF8()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EE00__Fv);
#ifdef SKIP_ASM
void func_0011EE00()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EE08__Fv);
#ifdef SKIP_ASM
void func_0011EE08()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EE10__Fv);
#ifdef SKIP_ASM
void func_0011EE10()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EE18__13tBoarderValuef);
#ifdef SKIP_ASM
void tBoarderValue::func_0011EE18(float value)
{
    Y = 0.0f;
    Z = value;
    X = value;
}
#endif


INCLUDE_ASM("ai/boarderrender", func_0011EE28);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector func_0011EE28(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif


INCLUDE_ASM("ai/boarderrender", __dv__C6t3vectf);
#ifdef SKIP_ASM
// Written with GNU's named return value: retail fills the caller's object directly.
t3vect t3vect::operator/(float scale) const return result;
{
    float x = Vector.X / scale;
    float y = Vector.Y / scale;
    float z = Vector.Z / scale;
    result.Vector.X = x;
    result.Vector.Y = y;
    result.Vector.Z = z;
}
#endif


INCLUDE_ASM("ai/boarderrender", __ml__C6t3vectRC6t3vect);
#ifdef SKIP_ASM
float t3vect::operator*(const t3vect& v) const
{
    return Vector.X * v.Vector.X + Vector.Y * v.Vector.Y + Vector.Z * v.Vector.Z;
}
#endif


INCLUDE_ASM("ai/boarderrender", func_0011EEB8__FPv);
#ifdef SKIP_ASM
// The unit's copy of operator delete.
void func_0011EEB8(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
