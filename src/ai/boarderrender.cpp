// ---- from SSX Tricky's src/_Unknown/tu_0012C0E8.cpp ----
#include "main/gametable.h"
#include "common.h"
#include "bxassert.h"
#ifdef SKIP_ASM
#include "render/graphicsman.h"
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
static inline float maxFloat(const float& a, const float& b) { return a < b ? b : a; }
// Descriptive name: the smaller of the two.
static inline float minFloat(const float& a, const float& b) { return b < a ? b : a; }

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
    colour.Values[1] += amount * (average - colour.Values[1]);
    colour.Values[2] += amount * (average - colour.Values[2]);
    colour.Values[3] += amount * (average - colour.Values[3]);
}

// Descriptive name: keeps every channel of the colour inside the range.
// Descriptive name: the surface's record, with its assertion in line.
static inline const tSurfData* surfaceAt(const cSurfPropCache* table, int surface)
{
    ASSERT((unsigned)surface < eST_Num);
    return &table->SurfData[surface];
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
#include "main/game.h"
#include "world/coursedata.h"
#include "render/bxshadow.h"
#include "animation/boardermodel.h"
#include "object/animobject.h"
#include "render/boardtrail.h"


// Descriptive helper: a vector against the matrix's rows, one component each (in line).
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
    axis.quad() = matrix.Rows[2].quad();
    return axis;
}

// Descriptive name; in line.
static inline int getDriverOf(const cBoarder* boarder) { return boarder->Driver; }

// The object at 0x3E4 of cBoarderRender (unnamed; its allocation is called "PlayerIndicator").
class cPlayerIndicator {
public:
    cPlayerIndicator();
    void init();
    void update(cBoarder* boarder);
    void render();

    /* 0x000 */ t4Vector BottomPoint; // the four corners
    /* 0x010 */ t4Vector LowerPoint;
    /* 0x020 */ t4Vector MiddlePoint;
    /* 0x030 */ t4Vector TopPoint;
    /* 0x040 */ t4Vector Unknown040[8]; // set to 0, 0, 0, 1 by the constructor; nothing reads them
    /* 0x0C0 */ tBxVertex Vertices[8];
    /* 0x240 */ float Height;
    /* 0x244 */ float HeadOffset;
    /* 0x248 */ float FadeHeight;
    /* 0x24C */ float ScreenOffset;
    /* 0x250 */ float TextureHeight;
    /* 0x254 */ tBoarderValue Pulse;
};

// Descriptive name: a colour part of the way between two others.
static inline t4Vector blend(const t4Vector& a, const t4Vector& b, float amount)
{
    return a + amount * (b - a);
}

#include "ui/overlaycolours.h"
#include "visualfx/effectsloader.h"
static tRGB VisualAngerColour = tRGB(0.8f, 0.8f, 0.9f); // descriptive name

#endif

#ifdef SKIP_ASM
// Descriptive helper: where a bone is, copied component by component (matrix.h's getOffset copies the quadword).
static inline t4Vector boneOffset(const t4Matrix& matrix)
{
    return t4Vector(matrix.Rows[3].Vector.X, matrix.Rows[3].Vector.Y, matrix.Rows[3].Vector.Z, matrix.Rows[3].Vector.W);
}
#endif

INCLUDE_ASM("ai/boarderrender", __11cSnowStrips);
#ifdef SKIP_ASM
cSnowStrips::cSnowStrips()
{
    reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__11cSnowStrips);
#ifdef SKIP_ASM
// Drops the strips.
void cSnowStrips::reset()
{
    NumStrips = 0;
    NewestStrip = 0;
    RecentTrail = 0;
    NextStripTime = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", shapeArch__11cSnowStripsR10tSnowStripfRC8t4VectorT3T3fff);
#ifdef SKIP_ASM
// Shapes a strip as a ring of a jittered radius, leaning along the normal.
void cSnowStrips::shapeArch(tSnowStrip& strip, float size, const t4Vector& velocity, const t4Vector& side,
                            const t4Vector& up, float jitter, float alpha, float along)
{
    float scale = 1.0f; // the random share of the radius
    for (int i = 0; i < strip.NumPoints - 1; i++) {
        scale += frand(-0.3f, 0.3f);
        if (scale < 0.8f) {
            scale = 1.6f - scale;
        }
        if (scale > 1.2f) {
            scale = 2.4f - scale;
        }
        float angle = (i * 2) * EA::Math::kPi / (strip.NumPoints - 1.0f);
        float wave = fabsf(minradian(angle) / EA::Math::kPi) * 2.0f - 1.0f;
        float sine, cosine;
        fSinCos(angle, &sine, &cosine);
        t4Vector offset = cosine * side + sine * up;
        float radius = (1.0f - jitter * wave) * scale * size;
        strip.Offsets[i] = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        strip.Velocities[i] = radius * (offset + along * velocity);
        strip.Alphas[i] = alpha * scale;
    }
    strip.Offsets[strip.NumPoints - 1] = strip.Offsets[0];
    strip.Velocities[strip.NumPoints - 1] = strip.Velocities[0];
    strip.Alphas[strip.NumPoints - 1] = strip.Alphas[0];
}
#endif

INCLUDE_ASM("ai/boarderrender", shapeFan__11cSnowStripsR10tSnowStripfRC8t4VectorT3T3T3fff);
#ifdef SKIP_ASM
// Shapes a strip as a fan, tapering to its two ends.
void cSnowStrips::shapeFan(tSnowStrip& strip, float size, const t4Vector& lean, const t4Vector& side,
                                          const t4Vector& up, const t4Vector& across, float width,
                                          float alpha, float along)
{
    float scale = 1.0f; // the random share of the radius
    float spread = frand(EA::Math::kPi / 6.0f, EA::Math::kPi * 55.0f / 180.0f); // half the fan's angle
    for (int i = 0; i < strip.NumPoints; i++) {
        scale += frand(-0.3f, 0.3f);
        if (scale < 0.8f) {
            scale = 1.6f - scale;
        }
        if (scale > 1.2f) {
            scale = 2.4f - scale;
        }
        float place = i / (strip.NumPoints - 1.0f) * 2.0f - 1.0f; // from -1 to 1
        float square = place * place;
        float sine, cosine;
        fSinCos(place * spread, &sine, &cosine);
        float taper = 1.0f - square * square;
        t4Vector offset = cosine * side + sine * up;
        float radius = scale * size * taper;
        strip.Offsets[i] = across * width * place;
        strip.Velocities[i] = radius * (offset + along * lean);
        strip.Alphas[i] = alpha * scale * taper;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", addTrail__11cSnowStripsP8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
// Lays a strip where the rider is, when he has moved far enough.
void cSnowStrips::addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a,
                                          const t4Vector& b)
{
    const tSurfData* surface = surfaceAt(gApplication.getGame()->SnowCache, boarder->SurfaceType);
    if (boarder->HitType == kHITTYPE_ANIMATED || surface->StripOpacity < 0.02f || b.Vector.Z < 0.3f) {
        return;
    }
    float distance = ~(position - LastPosition);
    if (NumStrips != 0 && (distance == 0.0f || RecentTrail > 0.3f)) {
        return;
    }
    LastPosition = position;
    RecentTrail += 100.0f / distance;
    if (NumStrips < kMaxStrips) {
        NumStrips++;
    }
    NewestStrip = (NewestStrip + 4) % kMaxStrips;
    tSnowStrip& strip = Strips[NewestStrip];
    t4Vector flat = a - b * (a * b);
    t4Vector side = !(flat % b);
    t4Vector up = b % side;
    strip.Age = 0.0f;
    strip.Life = kStripLife;
    strip.NumPoints = 25;
    strip.Colour = boarder->Handler->TotalLight;
    strip.Position = position + 5.0f * b;
    strip.Velocity = throwVelocity(boarder->Velocity - b * (boarder->Velocity * b), b);
    float size = frand(250.0f, 400.0f);
    shapeArch(strip, size, b, up, side, frand(0.0f, 0.3f), surface->StripOpacity * 0.8f, 0.4f);
}
#endif

INCLUDE_ASM("ai/boarderrender", addLanding__11cSnowStripsP8cBoarderf);
#ifdef SKIP_ASM
// Throws up a strip from a landing.
void cSnowStrips::addLanding(cBoarder* boarder, float amount)
{
    const tSurfData* surface = surfaceAt(gApplication.getGame()->SnowCache, boarder->SurfaceType);
    if (boarder->HitType == kHITTYPE_ANIMATED || surface->StripOpacity < 0.02f) {
        return;
    }
    float speed = amount * -0.28114587f;
    if (speed <= 154.46002f) {
        return;
    }
    if (speed > 490.53189f) {
        speed = 490.53189f;
    }
    if (NumStrips < 5) {
        NumStrips++;
    }
    NewestStrip = (NewestStrip + 4) % 5;
    const t4Vector& normal = boarder->GroundNormal;
    tSnowStrip& strip = Strips[NewestStrip];
    t4Vector flat = boarder->Velocity - normal * (boarder->Velocity * normal);
    t4Vector side = !(flat % normal);
    t4Vector up = normal % side;
    strip.Age = 0.0f;
    strip.Life = (speed * (0.8f / 490.53189f) + 0.2f) * kStripLife;
    strip.NumPoints = 25;
    strip.Colour = boarder->Handler->TotalLight;
    strip.Position = boarder->SurfacePos + 3.0f * normal;
    strip.Velocity = throwVelocity(flat, normal);
    shapeArch(strip, speed, normal, up, side, bracket(0.2f, ~flat / boarder->Speed, 0.8f),
              surface->StripOpacity * 0.8f, 0.4f);
}
#endif

INCLUDE_ASM("ai/boarderrender", update__11cSnowStripsP8cBoarder);
#ifdef SKIP_ASM
// Throws up a new strip when the rider digs an edge in, and moves the old ones.
void cSnowStrips::update(cBoarder* boarder)
{
    RecentTrail *= 0.6666666f;
    float lean = EA::Math::fAbs(boarder->Brake.X); // named: the match needs it
    if (boarder->HitType != kHITTYPE_ANIMATED && lean > 0.7f && boarder->MotionState == MS_Ground) {
        const tSurfData* surface = surfaceAt(gApplication.getGame()->SnowCache, boarder->SurfaceType);
        if (NextStripTime <= 0.0f || surface->StripOpacity < 0.02f) {
            float speed = boarder->Speed * 0.5396713f;
            if (speed > 71.93751f) {
                if (speed > kStripMaxSpeed) {
                    speed = kStripMaxSpeed;
                }
                if (NumStrips < kMaxStrips) {
                    NumStrips++;
                }
                NewestStrip = (NewestStrip + 4) % kMaxStrips;
                tSnowStrip& strip = Strips[NewestStrip];
                const t4Vector& normal = boarder->GroundNormal;
                t4Vector flat = boarder->Velocity - normal * (boarder->Velocity * normal);
                t4Vector across = copyRow(boarder->BoardMatrix, 0);
                across = !(across - (across * normal) * normal);
                t4Vector forward = !flat;
                t4Vector side = forward % normal;
                if (across * side < 0.0f) {
                    side = -side;
                }
                strip.Age = 0.0f;
                strip.NumPoints = 12;
                strip.Life = (speed * (0.8f / kStripMaxSpeed) + 0.2f) * kStripLife;
                strip.Colour = boarder->Handler->TotalLight;
                strip.Position = boarder->SurfacePos;
                strip.Velocity = flat;
                shapeFan(strip, speed, normal, forward, side, across, 80.0f, surface->StripOpacity * 0.4f, 0.4f);
                NextStripTime += (1.0f - speed * (0.6f / kStripMaxSpeed)) * 0.25f + frand(0.0f, 0.08f);
            }
        } else {
            NextStripTime -= 1.0f / 60.0f;
        }
    } else {
        NextStripTime = 0.0f;
    }
    for (int i = 0; i < NumStrips; i++) {
        tSnowStrip& strip = Strips[(NewestStrip + i) % kMaxStrips];
        strip.Age += 1.0f / 60.0f;
        if (strip.Age > kStripLife) {
            NumStrips = i;
            break;
        }
        strip.Velocity *= 0.98197895f;
        strip.Position += (1.0f / 60.0f) * strip.Velocity;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", getPoint__11cSnowStripsPC10tSnowStripif);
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

t4Vector cSnowStrips::getPoint(const tSnowStrip* strip, int index, float time)
{
    float age = strip->Age;
    t4Vector gravity(0.0f, 0.0f, -55.555553f, 0.0f);
    t4Vector drift = strip->Velocities[index] * time;
    t4Vector fall = gravity * time * (time * 0.2f + 0.8f);
    return strip->Position + strip->Offsets[index] + drift * (1.0f - expNeg(age * 1.25f)) + fall * age;
}
#endif

INCLUDE_ASM("ai/boarderrender", render__11cSnowStrips);
#ifdef SKIP_ASM
// Draws every strip that is still alive and in view, as four bands from where it left the snow out to its edge.
void cSnowStrips::render()
{
    if (NumStrips != 0) {
        gGraphicsMan.BoarderRenderSetTexture(gApplication.getGame()->EffectsLoader->Textures[3], 1);
        gGraphicsMan.SetTextureClamp(GM_CLAMP_REPEAT);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.SetDepthMask(1);
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
        gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
        for (int i = 0; i < NumStrips; i++) {
            tSnowStrip& strip = Strips[(NewestStrip + i) % 5];
            if (strip.Age > strip.Life) {
                continue;
            }
            t4Vector min = strip.Position - t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f);
            t4Vector max = strip.Position + t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f);
            if (gGraphicsMan.ClipBoxToView(min, max) == 1) {
                continue;
            }
            tBoarderRenderVector colour = strip.Colour;
            greyOut(colour, 0.75041556f);
            int red = static_cast<int>(bracket(0.0f, colour.Values[1] + 0.5286169f, 1.9941003f) * 128.0f);
            int green = static_cast<int>(bracket(0.0f, colour.Values[2] + 0.5286169f, 1.9941003f) * 128.0f);
            int blue = static_cast<int>(bracket(0.0f, colour.Values[3] + 0.5286169f, 1.9941003f) * 128.0f);
            float lastV = 0.0f; // the texture row of the band's near edge
            t4Vector previous[25]; // where each point of the far edge of the last band was
            for (int k = 0; k < strip.NumPoints; k++) {
                previous[k] = getPoint(&strip, k, 0.0f);
            }
            for (int band = 1; band < 5; band++) {
                float time = band * 0.25f; // how far out the band's far edge is
                float v = 1.0f - time;
                int count = 0;
                tBxVertex vertices[50];
                for (int k = 0; k < strip.NumPoints; k++) {
                    int alpha = static_cast<int>((strip.Life - strip.Age) *
                                                 (strip.Alphas[k] * 128.0f / kStripLife));
                    float along = k * 0.25f; // the point's place across the texture
                    t4Vector point = getPoint(&strip, k, time);
                    int nearAlpha = band == 1 ? 0 : alpha;
                    vertices[count].U = along * 3.0f;
                    vertices[count].V = lastV;
                    vertices[count].Q = 1.0f;
                    vertices[count].R = red;
                    vertices[count].G = green;
                    vertices[count].B = blue;
                    vertices[count].A = nearAlpha;
                    vertices[count].Position = previous[k];
                    count++;
                    vertices[count].U = along * 3.0f;
                    vertices[count].V = v;
                    vertices[count].Q = 1.0f;
                    vertices[count].R = red;
                    vertices[count].G = green;
                    vertices[count].B = blue;
                    vertices[count].A = alpha;
                    vertices[count].Position = point;
                    count++;
                    previous[k] = point;
                }
                lastV = v;
                gGraphicsMan.boarderrenderRenderStrip(count, vertices, 0);
            }
        }
        gGraphicsMan.SetDepthMask(0);
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
        gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", __11cSnowBursts);
#ifdef SKIP_ASM
cSnowBursts::cSnowBursts()
{
    reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__11cSnowBursts);
#ifdef SKIP_ASM
// Drops the bursts and their strips.
void cSnowBursts::reset()
{
    Strips.reset();
    NumBursts = 0;
    OldestBurst = 0;
    Strength = 0;
    RecentBursts = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", addTrail__11cSnowBurstsP8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
// Adds to the strips of snow the board throws up, and a burst of it unless he hit something animated.
void cSnowBursts::addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a,
                                         const t4Vector& b)
{
    Strips.addTrail(boarder, position, a, b);
    if (boarder->HitType != kHITTYPE_ANIMATED) {
        if (RecentBursts < 0.7f) {
            addParticle(boarder->Handler->TotalLight, position, b, a, 0.1f);
        }
        Strength = minFloat(Strength + 0.5f, 2.0f);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", addLanding__11cSnowBurstsP8cBoarderf);
#ifdef SKIP_ASM
// Descriptive name: the value kept inside the range.
static inline int clampInt(int x, int lo, int hi)
{
    return x < lo ? lo : (x > hi ? hi : x);
}

// Throws up snow around the board at a landing. speed is the one into the ground, below zero: more snow the lower.
void cSnowBursts::addLanding(cBoarder* boarder, float speed)
{
    Strips.addLanding(boarder, speed);
    if (boarder->HitType == kHITTYPE_ANIMATED) {
        return;
    }
    const tBoarderRenderVector& light = boarder->Handler->TotalLight;
    int count = static_cast<int>(speed * -0.00090000004f);
    count = clampInt(count, 2, 8);
    float spread = (0.2f - speed * 0.00051428576f) * 1.5f;
    for (int i = 0; i < count; i++) {
        t4Vector position = boarder->Position;
        position += frand(-40.0f, 40.0f) * boarder->SlipDir;
        position += frand(-40.0f, 40.0f) * boarder->DigDir;
        addParticle(light, position, boarder->GroundNormal, boarder->Velocity, 0.1f);
    }
    Strength = minFloat(Strength + spread, 1.5f);
    RecentBursts = 1.0f;
}
#endif

INCLUDE_ASM("ai/boarderrender", addParticle__11cSnowBurstsRC20tBoarderRenderVectorRC8t4VectorT2T2f);
#ifdef SKIP_ASM
// Adds one particle of the light's colour, half greyed, a little ahead along the velocity b, on the surface with the
// normal a.
void cSnowBursts::addParticle(const tBoarderRenderVector& colour, const t4Vector& position,
                                         const t4Vector& a, const t4Vector& b, float amount)
{
    if (NumBursts == kMaxBursts) {
        OldestBurst = (OldestBurst + 1) % kMaxBursts;
        NumBursts = 29;
    }
    tSnowBurst& particle = Bursts[(OldestBurst + NumBursts) % kMaxBursts];
    NumBursts++;
    int flipX = BXrand() & 1;
    int flipY = BXrand() & 1;
    particle.Age = 0.0f;
    particle.Position = position + (b - (b * a) * a) * frand(0.1f, 0.2f);
    particle.Direction = a;
    particle.TexCorners[0] = t2Vector(flipX, flipY);
    particle.TexCorners[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
    particle.Texture = BXrand() & 3;
    particle.MaxAlpha = amount;
    particle.Colour = colour;
    greyOut(particle.Colour, 0.5f);
    particle.Colour.Values[0] = 0.0f;
    clampColour(particle.Colour, 0.0f, 1.0f);
    RecentBursts += 1.0f;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__11cSnowBurstsP8cBoarder);
#ifdef SKIP_ASM
// Ages the snow thrown up, and throws more up while he carves fast.
void cSnowBursts::update(cBoarder* boarder)
{
    Strips.update(boarder);
    if (boarder->HitType != kHITTYPE_ANIMATED && fabsf(boarder->Brake.X) > 0.7f &&
        boarder->MotionState == MS_Ground && boarder->Speed > 277.77777f) {
        Strength = minFloat(Strength + 0.05f, 1.0f);
    }
    if (Strength > 0.0f) {
        float amount = Strength * 0.1f; // how much is thrown up
        if (RecentBursts < amount + 0.5f) {
            addParticle(boarder->Handler->TotalLight, boarder->SurfacePos, boarder->GroundNormal,
                          boarder->Velocity, amount * 0.5f);
        }
        Strength -= 1.0f / 60.0f;
    }
    RecentBursts *= 0.6666666f;
    for (int i = NumBursts - 1; i >= 0; i--) {
        int index = OldestBurst + i;
        tSnowBurst& particle = Bursts[index % 30];
        particle.Age += 1.0f / 60.0f;
        if (particle.Age > 2.0f) {
            NumBursts -= i + 1;
            OldestBurst = (index + 1) % 30;
            break;
        }
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the texture of one of the four kinds of snow puff.
static inline int getPuffTexture(cEffectsLoader* loader, int kind)
{
    ASSERT(kind >= 0 && kind < 4);
    return loader->Textures[kind + 24];
}
#endif

INCLUDE_ASM("ai/boarderrender", render__11cSnowBursts);
#ifdef SKIP_ASM
// Draws the snow thrown up: fading in over its first fifth of a second, growing and fading out after.
void cSnowBursts::render()
{
    Strips.render();
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetBlendMode(GM_BLEND_ADD);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
    for (int i = 0; i < NumBursts; i++) {
        tSnowBurst& particle = Bursts[(OldestBurst + i) % 30];
        gGraphicsMan.BoarderRenderSetTexture(getPuffTexture(gApplication.getGame()->EffectsLoader,
                                                            particle.Texture), 1);
        float size;
        if (particle.Age < 0.2f) {
            particle.Colour.Values[0] = particle.Age * particle.MaxAlpha / 0.2f;
            size = particle.Age * 120.0f / 0.2f;
        } else {
            float left = (2.0f - particle.Age) * (1.0f / 1.8f); // the share of its life left after fading in
            size = (particle.Age - 0.2f) * 130.0f / 1.8f + 120.0f;
            particle.Colour.Values[0] = left * (left * 0.4f + 0.6f) * particle.MaxAlpha;
        }
        // where the particle is drawn
        t4Vector position = particle.Position + (size * 0.9f) * particle.Direction;
        gGraphicsMan.DrawSprite(position, t2Vector(size, size), particle.TexCorners[0], particle.TexCorners[1],
                                 reinterpret_cast<const tARGB&>(particle.Colour));
    }
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
}
#endif

INCLUDE_ASM("ai/boarderrender", __10cSnowPuffs);
#ifdef SKIP_ASM
cSnowPuffs::cSnowPuffs()
{
    reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", _$_10cSnowPuffs);
#ifdef SKIP_ASM
cSnowPuffs::~cSnowPuffs()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__10cSnowPuffs);
#ifdef SKIP_ASM
void cSnowPuffs::reset()
{
    NumPuffs = 0;
    OldestPuff = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__10cSnowPuffsP8cBoarder);
#ifdef SKIP_ASM
// Ages the particles and adds one where the board has moved far enough.
void cSnowPuffs::update(cBoarder* boarder)
{
    for (int i = NumPuffs - 1; i >= 0; i--) {
        int index = OldestPuff + i;
        tSnowPuff& particle = Puffs[index % kMaxPuffs];
        particle.Age += 1.0f / 60.0f;
        if (particle.Age > 2.0f) {
            NumPuffs -= i + 1;
            OldestPuff = (index + 1) % kMaxPuffs;
            break;
        }
    }
    if (boarder->HitType == kHITTYPE_ANIMATED || boarder->MotionState != MS_Ground) {
        return;
    }
    int surface = boarder->SurfaceType;
    const t4Matrix& board = boarder->BoardMatrix;
    t4Vector position(board.Rows[3].Vector.X, board.Rows[3].Vector.Y, board.Rows[3].Vector.Z, board.Rows[3].Vector.W);
    bool isPowder = surface == eST_Snow_Powder || surface == eST_Snow_DeepPowder;
    if (!isPowder && !(EA::Math::fAbs(boarder->Lean.X) > 0.2f)) {
        return;
    }
    if (~(position - LastPosition) > 70.0f) {
        if (NumPuffs == kMaxPuffs) {
            OldestPuff = (OldestPuff + 1) % kMaxPuffs;
            NumPuffs = 63;
        }
        tSnowPuff& particle = Puffs[(OldestPuff + NumPuffs) % kMaxPuffs];
        NumPuffs++;
        float amount = EA::Math::fAbs(boarder->Lean.X);
        if (isPowder) {
            amount = 1.0f;
        }
        int flipX = BXrand() & 1;
        int flipY = BXrand() & 1;
        particle.Age = 0.0f;
        particle.Position = position;
        particle.Direction = boarder->Up;
        particle.TexCorners[0] = t2Vector(flipX, flipY);
        particle.TexCorners[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
        particle.Texture = BXrand() & 3;
        particle.MaxAlpha = amount * 0.2f;
        particle.Colour = boarder->Handler->TotalLight;
        greyOut(particle.Colour, 0.5f);
        particle.Colour.Values[0] = 0.0f;
        clampColour(particle.Colour, 0.0f, 1.0f);
        particle.FadeInTime = isPowder ? 0.0f : 0.2f;
        particle.Life = 2.0f;
        particle.MinSize = 80.0f;
        particle.EndSize = 400.0f;
        LastPosition = position;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", render__10cSnowPuffs);
#ifdef SKIP_ASM
// Draws the puffs, rising off the snow as they grow.
void cSnowPuffs::render()
{
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetBlendMode(GM_BLEND_ADD);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
    for (int i = 0; i < NumPuffs; i++) {
        tSnowPuff& particle = Puffs[(OldestPuff + i) % 64];
        if (particle.Age > particle.Life) {
            continue;
        }
        gGraphicsMan.BoarderRenderSetTexture(getPuffTexture(gApplication.getGame()->EffectsLoader,
                                                            particle.Texture), 1);
        float size = maxFloat(particle.EndSize / particle.Life * particle.Age, particle.MinSize);
        if (particle.Age < particle.FadeInTime) {
            particle.Colour.Values[0] = particle.MaxAlpha * particle.Age / particle.FadeInTime;
        } else {
            particle.Colour.Values[0] = (particle.Life - particle.Age) * particle.MaxAlpha /
                                           (particle.Life - particle.FadeInTime);
        }
        // where the particle is drawn
        t4Vector position = particle.Position + (size * 0.5f) * particle.Direction;
        gGraphicsMan.DrawSprite(position, t2Vector(size, size), particle.TexCorners[0], particle.TexCorners[1],
                                 reinterpret_cast<const tARGB&>(particle.Colour));
    }
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
}
#endif

INCLUDE_ASM("ai/boarderrender", __12cPowderPuffs);
#ifdef SKIP_ASM
cPowderPuffs::cPowderPuffs()
{
    reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", _$_12cPowderPuffs);
#ifdef SKIP_ASM
cPowderPuffs::~cPowderPuffs()
{
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__12cPowderPuffs);
#ifdef SKIP_ASM
void cPowderPuffs::reset()
{
    NumPuffs = 0;
    OldestPuff = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__12cPowderPuffsP8cBoarder);
#ifdef SKIP_ASM
// Ages the particles and, on powder, adds some along the board, more the faster the rider goes.
void cPowderPuffs::update(cBoarder* boarder)
{
    for (int i = NumPuffs - 1; i >= 0; i--) {
        int index = OldestPuff + i;
        tPowderPuff& particle = Puffs[index % kMaxPuffs];
        particle.Age += 1.0f / 60.0f;
        if (particle.Age > 1.0f) {
            NumPuffs -= i + 1;
            OldestPuff = (index + 1) % kMaxPuffs;
            break;
        }
    }
    Colour = boarder->Handler->TotalLight;
    greyOut(Colour, 0.5f);
    Colour.Values[0] = 0.0f;
    clampColour(Colour, 0.0f, 0.7f);
    if (boarder->MotionState == MS_Ground) {
        Centre = boarder->SurfacePos;
    } else {
        Centre = boarder->Position;
    }
    Forward = !(boarder->Velocity - (boarder->Velocity * boarder->GroundNormal) * boarder->GroundNormal);
    Side = Forward % boarder->GroundNormal;
    Up = boarder->GroundNormal;
    if (boarder->HitType == kHITTYPE_ANIMATED || boarder->MotionState != MS_Ground ||
        (boarder->SurfaceType != eST_Snow_Powder && boarder->SurfaceType != eST_Snow_DeepPowder)) {
        return;
    }
    int count = static_cast<int>(boarder->Speed / 1270.69507f + 0.5f);
    if (count <= 0) {
        count = 1;
    }
    for (int i = 0; i < count; i++) {
        if (NumPuffs == kMaxPuffs) {
            OldestPuff = (OldestPuff + 1) % kMaxPuffs;
            NumPuffs = 63;
        }
        tPowderPuff* puff = &Puffs[(OldestPuff + NumPuffs) % kMaxPuffs];
        NumPuffs = NumPuffs + 1;
        tPowderPuff& particle = *puff;
        int flipX = BXrand() & 1;
        int flipY = BXrand() & 1;
        particle.Age = 0.0f;
        particle.Along = frand(-44.168846f, 44.168846f);
        particle.Across = frand(-44.168846f, 44.168846f);
        particle.TexCorners[0] = t2Vector(flipX, flipY);
        particle.TexCorners[1] = t2Vector(flipX == 0 ? 1.0f : 0.0f, flipY == 0 ? 1.0f : 0.0f);
        particle.Texture = BXrand() & 3;
        particle.MaxAlpha = 0.1699688f;
        particle.FadeInTime = 0.0f;
        particle.Life = frand(0.8f, 1.2f) * 0.44652596f * (boarder->Speed / 972.222168f > 1.0f ? 1.0f :
                                                                boarder->Speed / 972.222168f);
        particle.MinSize = frand(0.8f, 1.2f) * 18.493296f;
        particle.EndSize = frand(0.8f, 1.2f) * 113.950874f;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", render__12cPowderPuffs);
#ifdef SKIP_ASM
// Draws the puffs around the rider, left behind as they age.
void cPowderPuffs::render()
{
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetBlendMode(GM_BLEND_ADD);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
    for (int i = 0; i < NumPuffs; i++) {
        tPowderPuff& particle = Puffs[(OldestPuff + i) % 64];
        if (particle.Age > particle.Life) {
            continue;
        }
        gGraphicsMan.BoarderRenderSetTexture(getPuffTexture(gApplication.getGame()->EffectsLoader,
                                                            particle.Texture), 1);
        float size = maxFloat(particle.EndSize / particle.Life * particle.Age, particle.MinSize);
        if (particle.Age < particle.FadeInTime) {
            Colour.Values[0] = particle.MaxAlpha * particle.Age / particle.FadeInTime;
        } else {
            Colour.Values[0] = (particle.Life - particle.Age) * particle.MaxAlpha /
                                    (particle.Life - particle.FadeInTime);
        }
        // where the particle is drawn
        t4Vector position = Centre + (particle.Along - particle.Age * 200.0f) * Forward +
                            particle.Across * Side + (size * 0.5f) * Up;
        gGraphicsMan.DrawSprite(position, t2Vector(size, size), particle.TexCorners[0], particle.TexCorners[1],
                                 reinterpret_cast<const tARGB&>(Colour));
    }
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
}
#endif

INCLUDE_ASM("ai/boarderrender", __11cCarveSpray);
#ifdef SKIP_ASM
cCarveSpray::cCarveSpray()
{
    reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__11cCarveSpray);
#ifdef SKIP_ASM
// Drops the spray.
void cCarveSpray::reset()
{
    Jitter = 0;
    NumPoints = 0;
    NewestPoint = 0;
    IsActive = 0;
    NumAdded = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__11cCarveSprayP8cBoarder);
#ifdef SKIP_ASM
// Descriptive names: the rider's handler as a new wave reads it. Retail loads it after the wave's members are stored,
// so GCC couldn't tell the two apart; a union member gives that.
union tHandlerWord {
    cBoarderHandler* Handler;
    int Word;
};
// Descriptive name: the vector, pointing the other way when flip is set.
static inline t4Vector flipped(const t4Vector& v, int flip)
{
    if (flip) {
        return -v;
    }
    return v;
}

// Moves the trail's particles and adds to it while the rider carves through the snow.
void cCarveSpray::update(cBoarder* boarder)
{
    for (int i = 0; i < NumPoints; i++) {
        tCarvePoint& particle = Points[(NewestPoint + i) % kMaxPoints];
        particle.Age += 1.0f / 60.0f;
        if (particle.Age > 0.9f) {
            NumPoints = i;
            break;
        }
        for (int j = 0; j < 4; j++) {
            float share = j * 0.25f;
            t4Vector acceleration =
                -3.5f * particle.Velocities[j] + t4Vector(0.0f, 0.0f, share * -2800.0f * share, 0.0f);
            particle.Positions[j] += particle.Velocities[j] * (1.0f / 60.0f);
            particle.Velocities[j] += acceleration * (1.0f / 60.0f);
        }
    }
    float lean = boarder->Lean.X;
    lean *= 1.0f - EA::Math::fAbs(boarder->Brake.X);
    if (boarder->IsRidingFakie) {
        lean = -lean;
    }
    const tSurfData* surface = surfaceAt(gApplication.getGame()->SnowCache, boarder->SurfaceType);
    const t4Vector& axis = copyRow(boarder->BoardMatrix, 0);
    t4Vector edge = !((axis % boarder->GroundNormal) +
                      (lean > 0.0f ? surface->StripTilt : -surface->StripTilt) * boarder->GroundNormal);
    float speed = boarder->Speed;
    t4Vector position = boarder->SurfacePos;
    float push = surface->StripPush * speed * lean;
    float amount = surface->StripOpacity * (EA::Math::fAbs(lean) - 0.2f) < 0.0f ? 0.0f :
                   surface->StripOpacity * (EA::Math::fAbs(lean) - 0.2f);
    if (IsActive) {
        if (Width != 0.0f && (push < 0.0f) != (Width < 0.0f)) {
            IsActive = 0;
            placeNewest(position, flipped(axis, boarder->IsRidingFakie), Direction, boarder->Velocity,
                          Width * (Jitter + 1.0f), 0.0f);
        } else {
            Width = push * (1.0f / 30.0f) + Width * (29.0f / 30.0f);
            Direction = !(edge * (1.0f / 6.0f) + (5.0f / 6.0f) * Direction);
            if (boarder->MotionState != MS_Ground || boarder->HitType == kHITTYPE_ANIMATED) {
                amount = 0.0f;
            }
            Alpha = amount * (1.0f / 3.0f) + Alpha * 0.6666666f;
            if (Alpha > 0.02f) {
                if (~(position - LastPosition) > 25.0f) {
                    addParticle(boarder->Handler->TotalLight, 0);
                    LastPosition = position;
                }
                placeNewest(position, flipped(axis, boarder->IsRidingFakie), Direction, boarder->Velocity, Width,
                            Alpha);
            } else {
                IsActive = 0;
                placeNewest(position, flipped(axis, boarder->IsRidingFakie), Direction, boarder->Velocity, Width, 0.0f);
            }
        }
    } else if (boarder->MotionState == MS_Ground && EA::Math::fAbs(lean) > 0.3f && boarder->HitType != kHITTYPE_ANIMATED) {
        Width = 0.0f;
        NumAdded = 0;
        Direction = edge;
        Alpha = amount;
        addParticle(reinterpret_cast<tHandlerWord*>(&boarder->Handler)->Handler->TotalLight, 1);
        placeNewest(position, flipped(axis, boarder->IsRidingFakie), Direction, boarder->Velocity, Width, 0.0f);
        LastPosition = position;
        addParticle(boarder->Handler->TotalLight, 0);
        placeNewest(position, flipped(axis, boarder->IsRidingFakie), Direction, boarder->Velocity, Width, Alpha);
        IsActive = 1;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", placeNewest__11cCarveSprayRC8t4VectorT1T1T1ff);
#ifdef SKIP_ASM
// Puts the newest point of the spray at the edge of the board, its four rows thrown out at different speeds.
void cCarveSpray::placeNewest(const t4Vector& position, const t4Vector& across, const t4Vector& direction,
                                          const t4Vector& velocity, float width, float alpha)
{
    tCarvePoint& particle = Points[NewestPoint];
    float size = width * (Jitter + 1.0f);
    particle.Colour.Values[0] = alpha * (Jitter * 1.2f + 1.0f);
    particle.Age = 0.0f;
    clampColour(particle.Colour, 0.0f, 1.0f);
    float scale = 100.0f / ~velocity;
    for (int i = 0; i < 4; i++) {
        particle.Velocities[i] = i * 0.25f * size * direction;
        particle.Positions[i] = position - 50.0f * across + particle.Velocities[i] * scale;
    }
    FrontPosition = position + 50.0f * across;
}
#endif

INCLUDE_ASM("ai/boarderrender", addParticle__11cCarveSprayRC20tBoarderRenderVectori);
#ifdef SKIP_ASM
// Adds a particle of about this colour at the start of the trail.
void cCarveSpray::addParticle(const tBoarderRenderVector& colour, int isEnd)
{
    Jitter += frand(-0.13333334f, 0.13333334f);
    if (Jitter > 0.3f) {
        Jitter = 0.6f - Jitter;
    }
    if (Jitter < -0.3f) {
        Jitter = -0.6f - Jitter;
    }
    if (NumPoints < kMaxPoints) {
        NumPoints++;
    }
    NewestPoint = (NewestPoint + 74) % kMaxPoints;
    tCarvePoint& particle = Points[NewestPoint];
    particle.Colour = colour;
    greyOut(particle.Colour, 0.8f);
    float scroll = NumAdded * 0.25f;
    NumAdded++;
    particle.TexU = scroll - (static_cast<int>(scroll * (1.0f / 64.0f)) * 64.0f + 32.0f);
    particle.IsEnd = static_cast<tBool>(isEnd);
}
#endif

INCLUDE_ASM("ai/boarderrender", render__11cCarveSpray);
#ifdef SKIP_ASM
// Draws the trail: a fan from the board to the newest particle, then three bands along the older ones.
void cCarveSpray::render()
{
    if (NumPoints != 0) {
        gGraphicsMan.BoarderRenderSetTexture(gApplication.getGame()->EffectsLoader->Textures[3], 1);
        gGraphicsMan.SetTextureClamp(GM_CLAMP_REPEAT);
        gGraphicsMan.SetBlendMode(GM_BLEND_ADD);
        gGraphicsMan.SetDepthMask(1);
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
        gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
        const tCarvePoint& newest = Points[NewestPoint];
        float fade = (0.9f - newest.Age) * (1.0f / 0.9f); // the share of its life the newest has left
        // the newest particle's colour as the GS takes it
        int red = static_cast<int>(newest.Colour.Values[1] * 128.0f);
        int green = static_cast<int>(newest.Colour.Values[2] * 128.0f);
        int blue = static_cast<int>(newest.Colour.Values[3] * 128.0f);
        int alpha = static_cast<int>(newest.Colour.Values[0] * fade * 128.0f);
        int count = 0;
        tBxVertex fan[8];
        for (int i = 0; i < 4; i++) {
            fan[count].U = newest.TexU + 1.0f;
            fan[count].V = 0.5f;
            fan[count].Q = 1.0f;
            fan[count].R = red;
            fan[count].G = green;
            fan[count].B = blue;
            fan[count].A = 0;
            fan[count].Position = FrontPosition;
            count++;
            fan[count].U = newest.TexU;
            fan[count].V = 0.98f - i * 0.32f;
            fan[count].Q = 1.0f;
            fan[count].R = red;
            fan[count].G = green;
            fan[count].B = blue;
            fan[count].A = alpha;
            fan[count].Position = newest.Positions[i];
            count++;
        }
        gGraphicsMan.boarderrenderRenderStrip(count, fan, 0);
        tBxVertex vertices[150];
        for (int band = 1; band < 4; band++) {
            int count = 0;
            for (int i = 0; i < NumPoints - 1; i++) {
                const tCarvePoint* particle = &Points[(NewestPoint + i) % 75];
                float left = (0.9f - particle->Age) * (1.0f / 0.9f); // the share of its life left
                // its colour as the GS takes it
                int red = static_cast<int>(particle->Colour.Values[1] * 128.0f);
                int green = static_cast<int>(particle->Colour.Values[2] * 128.0f);
                int blue = static_cast<int>(particle->Colour.Values[3] * 128.0f);
                int alpha = static_cast<int>(particle->Colour.Values[0] * left * 128.0f);
                vertices[count].U = particle->TexU;
                vertices[count].V = 0.98f - (band - 1) * 0.32f;
                vertices[count].Q = 1.0f;
                vertices[count].R = red;
                vertices[count].G = green;
                vertices[count].B = blue;
                vertices[count].A = alpha;
                vertices[count].Position = particle->Positions[band - 1];
                count++;
                vertices[count].U = particle->TexU;
                vertices[count].V = 0.98f - band * 0.32f;
                vertices[count].Q = 1.0f;
                vertices[count].R = red;
                vertices[count].G = green;
                vertices[count].B = blue;
                vertices[count].A = alpha;
                vertices[count].Position = particle->Positions[band];
                count++;
                if (particle->IsEnd) {
                    if (count >= 3) {
                        gGraphicsMan.boarderrenderRenderStrip(count, vertices, 0);
                    }
                    count = 0;
                }
            }
            if (count >= 3) {
                gGraphicsMan.boarderrenderRenderStrip(count, vertices, 0);
            }
        }
        gGraphicsMan.SetDepthMask(0);
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
        gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", __14cBoardEmitters);
#ifdef SKIP_ASM
cBoardEmitters::cBoardEmitters()
{
    reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__14cBoardEmitters);
#ifdef SKIP_ASM
// No emitters, and no glow.
void cBoardEmitters::reset()
{
    NumEmitters = 0;
    OldestEmitter = 0;
    IsInAir = 0;
    IsSparking = 0;
    GlowLight = tBoarderRenderVector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

#ifdef SKIP_ASM
static inline t4Vector rowOf(const t4Matrix& matrix, int row) // descriptive name: component by component
{
    const float(*m)[4] = reinterpret_cast<const float(*)[4]>(&matrix);
    return t4Vector(m[row][0], m[row][1], m[row][2], m[row][3]);
}

static inline const tSurfData* surfaceRecord(const cSurfPropCache* table, int surface)
{
    ASSERT(static_cast<unsigned int>(surface) < eST_Num);
    return &table->SurfData[surface];
}

static inline int particleTexture(int index)
{
    cEffectsLoader* textures = gApplication.getGame()->EffectsLoader;
    ASSERT(static_cast<unsigned int>(index) < 34);
    return textures->Textures[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", update__14cBoardEmittersP8cBoarder);
#ifdef SKIP_ASM
// Descriptive names, all of the below. A matrix whose rows are read, held by reference.
struct tMatrixRows {
    tMatrixRows(const t4Matrix& matrix) : Matrix(matrix) {}

    const t4Matrix& Matrix;
};

static inline void copyRow(t4Vector& v, const t4Matrix& matrix, int row)
{
    const float(*m)[4] = reinterpret_cast<const float(*)[4]>(&matrix);
    v.Vector.X = m[row][0];
    v.Vector.Y = m[row][1];
    v.Vector.Z = m[row][2];
    v.Vector.W = m[row][3];
}

// Takes the next emitter of the ring, the oldest one when all are in use, and returns its index.
static inline int nextEmitter(int& numEmitters, int& oldestEmitter)
{
    if (numEmitters == kMaxEmitters) {
        oldestEmitter = (oldestEmitter + 1) % kMaxEmitters;
        numEmitters--;
    }
    int index = (oldestEmitter + numEmitters) % kMaxEmitters;
    numEmitters++;
    return index;
}

// Steps the emitters, then throws a new one behind the board: what the surface throws on the ground, and
// flakes in the air and on a rail. Metal gives sparks.
void cBoardEmitters::update(cBoarder* boarder)
{
    for (int i = 0; i < NumEmitters; i++) {
        Emitters[(OldestEmitter + i) % kMaxEmitters].Emitter.step(1.0f / 60.0f);
    }

    tMatrixRows frame(boarder->BoardMatrix); // the board's
    t4Vector forward = rowOf(frame.Matrix, 1);
    t4Vector up = rowOf(frame.Matrix, 2);
    t4Vector side = rowOf(frame.Matrix, 0);
    t4Vector throwing(0.0f, 0.0f, 0.0f, 0.0f); // the emitter's velocity
    float rate = 0.0f; // particles a second
    eGMBlendMode blend = GM_BLEND_ADD;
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

    if (boarder->MotionState == MS_Ground && boarder->HitType != kHITTYPE_ANIMATED) {
        throwing = boarder->Velocity;
        rate = boarder->Speed * 0.006f;
        float lean = boarder->Lean.X; // which way and how far the board is leaning
        if (boarder->IsRidingFakie) {
            lean = -lean;
        }
        IsInAir = 0;
        throwing += up * (lean * 1.1f * boarder->Speed);
        float leaningRate = lean * lean * 149.0f * rate + rate; // more, the further the rider leans
        rate = leaningRate;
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
        float along = throwing * side; // and how much goes across it
        throwing -= (along * 0.5f) * side;
        sideSpeed = along;
        forwardSpeed = 0.0f;
        const tSurfData* surface = surfaceRecord(gApplication.getGame()->SnowCache, boarder->SurfaceType);
        rate *= surface->SprayRate;
        minSize = surface->SpraySize * 0.8f;
        maxSize = surface->SpraySize * 1.2f;
        minLife = surface->SprayMinLife;
        maxLife = surface->SprayMaxLife;
        texture = surface->SprayTexture;
        opacity = surface->SprayOpacity;
        grey = surface->SprayGrey;
        lighten = surface->SprayLighten;
        blend = static_cast<eGMBlendMode>(surface->SprayBlend);
    } else if (boarder->MotionState == MS_Air) {
        if (IsInAir == 0) {
            AirRate = 70.0f;
        } else if (AirRate > 10.0f) {
            AirRate *= 0.94666666f;
        }
        IsInAir = 1;
        float share = boarder->Speed / 277.77777f;
        rate = AirRate * (share > 1.0f ? 1.0f : share);
        texture = 13;
        throwing = boarder->Velocity;
    } else if (boarder->MotionState == MS_Railslide) {
        rate = 30.0f;
        if (boarder->SurfaceType == eST_Metal_Surface) {
            rate = 0.0f;
        }
        IsInAir = 0;
        texture = 13;
        throwing = boarder->Velocity;
    } else {
        IsInAir = 0;
    }

    int count = static_cast<int>(rate * (1.0f / 60.0f) + frand(0.0f, 1.0f));
    if (count != 0) {
        int index = nextEmitter(NumEmitters, OldestEmitter);
        t4Vector position;
        if (boarder->MotionState != MS_Ground) {
            copyRow(position, tMatrixRows(boarder->BoardMatrix).Matrix, 3);
        } else {
            position = boarder->SurfacePos;
        }
        tBoarderRenderVector colour = boarder->Handler->TotalLight;
        greyOut(colour, grey);
        colour.Values[1] += lighten;
        colour.Values[2] += lighten;
        colour.Values[3] += lighten;
        clampColour(colour, 0.0f, 1.0f);
        t4Vector start(colour.Values[1] * 128.0f, colour.Values[2] * 128.0f, colour.Values[3] * 128.0f,
                       opacity * 128.0f);
        t4Vector end(colour.Values[1] * 128.0f, colour.Values[2] * 128.0f, colour.Values[3] * 128.0f, 0.0f);
        Emitters[index].Emitter.init(count, 1, 0.025f, 0.005f, t4Vector(0.0f, 0.0f, -100.0f, 0.0f), 5.0f);
        Emitters[index].Emitter.randomize();
        Emitters[index].Emitter.setSize(minSize, maxSize);
        Emitters[index].Emitter.setLife(minLife, maxLife);
        Emitters[index].Emitter.setPlane(position, up * 15.0f, side * 90.0f);
        Emitters[index].Emitter.setVelocity(throwing, upSpeed * up, forwardSpeed * forward, sideSpeed * side);
        Emitters[index].Emitter.stopMotion();
        Emitters[index].Emitter.setColour(start, end, t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                                             t4Vector(0.0f, 0.0f, 0.0f, 0.0f), maxLife);
        Emitters[index].Emitter.setTime(0.0f);
        Emitters[index].Texture = particleTexture(texture);
        Emitters[index].Blend = blend;
    }

    if (boarder->HasTrickBoost) {
        if (boarder->Handler->HandGlow.X <= 0.0f) {
            boarder->Handler->HandGlow.RateSlide(1.0f, 0.0f);
        } else if (boarder->Handler->HandGlow.X >= 1.0f) {
            boarder->Handler->HandGlow.RateSlide(0.0f, 0.0f);
        }
        boarder->Handler->HandGlow.update();
        float glow = boarder->Handler->HandGlow.X; // how brightly the hands glow
        GlowLight = tBoarderRenderVector(0.0f, glow, glow, glow);
    } else {
        boarder->Handler->HandGlow.clear();
    }

    int onRail = boarder->MotionState == MS_Railslide; // whether the sparks come off a rail
    if ((boarder->MotionState == MS_Ground || onRail) && boarder->SurfaceType == eST_Metal_Surface) {
        t4Vector position = boarder->SurfacePos + 0.02f * boarder->Velocity;
        if (onRail) {
            position += 0.02f * boarder->Velocity;
        }
        if (IsSparking == 0) {
            LastSparkPosition = position;
        }
        IsSparking = 1;
        float sparkRate = 50.0f;
        float sparkLife = 0.25f;
        float widening = 2.0f; // how much his speed spreads the sparks
        if (frand(0.0f, 1.0f) < 1.0f / 60.0f) {
            GlowLight = tBoarderRenderVector(0.0f, 0.8f, 0.6f, 0.2f);
            sparkRate = 1050.0f;
            sparkLife = 0.65f;
            widening = 3.0f;
        }
        int count = static_cast<int>(sparkRate * (1.0f / 60.0f) + frand(0.0f, 1.0f));
        if (count != 0) {
            int index = nextEmitter(NumEmitters, OldestEmitter);
            float spread = widening * (boarder->Speed < 1666.6666f ? boarder->Speed : 1666.6666f);
            float upSpread = spread * 0.35f < 1111.1111f ? spread * 0.35f : 1111.1111f;
            Emitters[index].Emitter.init(count, 7, 0.025f, 0.007f, t4Vector(0.0f, 0.0f, -2000.0f, 0.0f), 12.0f);
            Emitters[index].Emitter.randomize();
            Emitters[index].Emitter.setSize(0.75f, 1.25f);
            Emitters[index].Emitter.setLife(0.1f, sparkLife);
            if (boarder->MotionState == MS_Railslide) {
                Emitters[index].Emitter.setLine(position, LastSparkPosition);
            } else {
                Emitters[index].Emitter.setPlane(position, up * 15.0f, side * 90.0f);
            }
            Emitters[index].Emitter.setVelocity((spread * 0.05f) * boarder->Up + (spread * -0.1f) * boarder->Forward,
                                upSpread * boarder->Side, (spread * 0.2f) * boarder->Forward,
                                (spread * 0.2f) * boarder->Up);
            Emitters[index].Emitter.stopMotion();
            Emitters[index].Emitter.setColour(t4Vector(200.0f, 90.0f, 0.0f, 80.0f),
                                                 t4Vector(200.0f, 90.0f, 90.0f, 0.0f),
                              t4Vector(0.0f, 50.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 50.0f, 0.0f), sparkLife);
            Emitters[index].Emitter.setTime(0.03f);
            Emitters[index].Texture = particleTexture(0);
            Emitters[index].Blend = GM_BLEND_ADD;
        }
        LastSparkPosition = position;
    } else {
        IsSparking = 0;
    }

    GlowLight += tBoarderRenderVector(0.0f, -0.083333336f, -0.083333336f, -0.083333336f);
    clampColour(GlowLight, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("ai/boarderrender", render__14cBoardEmitters);
#ifdef SKIP_ASM
// Draws the emitters of the ring.
void cBoardEmitters::render()
{
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
    for (int i = 0; i < NumEmitters; i++) {
        tBoardEmitter& particle = Emitters[(OldestEmitter + i) % 40];
        if (*reinterpret_cast<const int*>(&particle.Emitter)) {
            gGraphicsMan.BoarderRenderSetTexture(particle.Texture, 1);
            gGraphicsMan.SetBlendMode(particle.Blend);
            gGraphicsMan.RenderParticleEmitter(particle.Emitter);
        }
    }
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
}
#endif

INCLUDE_ASM("ai/boarderrender", __15cBoardTrailRing);
#ifdef SKIP_ASM
cBoardTrailRing::cBoardTrailRing()
{
    reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__15cBoardTrailRing);
#ifdef SKIP_ASM
// Drops the trail.
void cBoardTrailRing::reset()
{
    LightSide = 0.0f;
    NumRecords = 0;
    NextRecord = 0;
    TrailFade = 0.0f;
    for (int i = 0; i < kMaxRecords; i++) {
        Records[i].Fade = Records[i].RightLight = Records[i].LeftLight = Records[i].RightAlpha =
            Records[i].LeftAlpha = 0.0f;
    }
    HasCurrent = false;
    LastPosition = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    LastDirection = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    LastWidth = 0.0f;
    Current.Fade = Current.RightLight = Current.LeftLight = Current.RightAlpha = Current.LeftAlpha = 0.0f;
}
#endif

INCLUDE_ASM("ai/boarderrender", getLight__15cBoardTrailRingP15cBoarderHandlerRC8t4Vector);
#ifdef SKIP_ASM
// How much light the rider gets from a direction: the ambient colour, and each light that shines from that side.
float cBoardTrailRing::getLight(cBoarderHandler* handler, const t4Vector& direction)
{
    __typeof__(handler->Ambient.Values)& ambient = handler->Ambient.Values;
    float total = ambient[1] + ambient[2] + ambient[3];
    for (int i = 0; i < 3; i++) {
        __typeof__(handler->LightColours[0])& colour = handler->LightColours[i];
        // the light's direction is 0x34 after its colour; reached from the colour to match
        float facing = direction * reinterpret_cast<const t4Vector*>(reinterpret_cast<const char*>(&colour) + 0x34)[0];
        if (facing > 0.0f) {
            total += facing * (colour.Values[1] + colour.Values[2] +
                               colour.Values[3]);
        }
    }
    return total;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__15cBoardTrailRingP8cBoarder);
#ifdef SKIP_ASM
// Descriptive names, from update. The match needs along, clamp and cBoardTrailRing::fadeEnd in line: retail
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
static inline t4Vector above(cBoarder* boarder) { return boarder->SurfacePos + 10.0f * boarder->GroundNormal; }

// Makes the trail of the board: a new record when the rider has moved or turned far enough.
void cBoardTrailRing::update(cBoarder* boarder)
{
    float textureScale = 0.0f;
    bool isMade;
    switch (boarder->SurfaceType) {
    case eST_Snow_Packed:
    case eST_Snow_Loose:
    case 8:
    case 15:
    case 16:
        textureScale = 0.02855919f;
        isMade = true;
        break;
    case eST_Ice_Surface:
        textureScale = 0.19974777f;
        isMade = true;
        break;
    case eST_Snow_Powder:
    case eST_Snow_DeepPowder:
        textureScale = 0.016661247f;
        isMade = true;
        break;
    case eST_Reset:
    case 6:
    case 7:
    case eST_Rock_Surface:
    case eST_Rock_WipeOut:
    case 11:
    case eST_Wood_Surface:
    case eST_Metal_Surface:
    case eST_Glass_Surface:
    case eST_NoCollision:
    default:
        isMade = false;
        break;
    }
    if (boarder->MotionState != MS_Ground && boarder->MotionState != MS_Wipeout &&
        boarder->MotionState != MS_WipeoutRecover) {
        isMade = false;
    }
    if (boarder->HitType == kHITTYPE_ANIMATED || boarder->HitType == kHITTYPE_NONE) {
        isMade = false;
    }
    if (!isMade) {
        if (TrailFade != 0.0f) {
            float fade = 0.0f;
            int index = NextRecord - 1;
            for (int i = 0; i < NumRecords; i++) {
                if (index < 0) {
                    index += kMaxRecords;
                }
                ASSERT(static_cast<unsigned int>(index) < 100);
                Records[index].Fade *= fade;
                Records[index].RightAlpha = Records[index].RightLight * Records[index].Fade;
                Records[index].LeftAlpha = Records[index].LeftLight * Records[index].Fade;
                fade += 0.3f;
                if (fade >= 1.0f) {
                    break;
                }
                index--;
            }
        }
        ASSERT(static_cast<unsigned int>(NextRecord) < 100);
        TrailFade = 0.0f;
        HasCurrent = false;
        Records[NextRecord].Fade = Records[NextRecord].RightLight = Records[NextRecord].LeftLight =
            Records[NextRecord].RightAlpha = Records[NextRecord].LeftAlpha = TrailFade;
        return;
    }

    t4Vector rightFront; // the names of the four corners are guesses
    t4Vector leftFront;
    t4Vector leftBack;
    t4Vector rightBack;
    if (boarder->MotionState == MS_Ground) {
        rightFront = boarder->BoardCorners.Rows[0];
        leftFront = boarder->BoardCorners.Rows[1];
        leftBack = boarder->BoardCorners.Rows[2];
        rightBack = boarder->BoardCorners.Rows[3];
    } else {
        const t4Matrix* bones = boarder->DefaultBones;
        rightFront = boneOffset(bones[9]);
        leftFront = boneOffset(bones[5]);
        leftBack = boarder->BoardCorners.Rows[0];
        rightBack = boarder->BoardCorners.Rows[3];
    }

    t4Vector side = !(boarder->Velocity % boarder->GroundNormal);
    t4Vector across = rightFront - rightBack;
    t4Vector other = leftFront - leftBack;
    float acrossWidth = across * side;
    float otherWidth = other * side;
    bool isLeft = getLight(boarder->Handler, side) < getLight(boarder->Handler, -side);
    if (TrailFade == 0.0f) {
        LightSide = isLeft ? 1.0f : -1.0f;
    } else {
        LightSide = clamp(LightSide + (isLeft ? 1.0f / 30.0f : -1.0f / 30.0f), -1.0f, 1.0f);
    }
    float ramp = TrailFade;
    float right = LightSide * (2.0f / 3.0f);
    float left = -LightSide * (2.0f / 3.0f);
    if (boarder->Lean.X > 0.0f) {
        right *= boarder->Lean.X * 0.5f + 1.0f;
    } else {
        left *= 1.0f - boarder->Lean.X * 0.5f;
    }

    float tilt = boarder->Lean.X;
    t4Vector move;
    move = boarder->SurfacePos - LastPosition;
    float distance = ~move;
    if (distance != 0.0f) {
        move /= distance;
    }
    float width = EA::Math::fAbs(acrossWidth);
    float otherAbs = EA::Math::fAbs(otherWidth);
    if (width < otherAbs) {
        width = otherAbs;
    }
    if (boarder->Brake.X == 0.0f) {
        width *= 1.0f - EA::Math::fAbs(tilt) * 0.85f;
    }
    float speed = boarder->Speed;
    if (distance > 110.141884f || ramp == 0.0f ||
        (boarder->Speed > 138.88889f && (EA::Math::fAbs(width - LastWidth) > 10.0799465f ||
                                         move * LastDirection < 0.99604887f))) {
        t4Vector offset = half(width, side);
        t4Vector centre = above(boarder);
        LastPosition = boarder->SurfacePos;
        LastDirection = move;
        LastWidth = width;
        ASSERT(static_cast<unsigned int>(NextRecord) < 100);
        Records[NextRecord].Right = centre + offset;
        Records[NextRecord].Left = centre - offset;
        Records[NextRecord].Width = width * textureScale;
        Records[NextRecord].SurfaceType = static_cast<tTrailSurface>(boarder->SurfaceType);
        Records[NextRecord].IsEnd = TrailFade == 0.0f;
        NextRecord = (NextRecord + 1) % kMaxRecords;
        TrailFade += 0.3f;
        if (TrailFade > 1.0f) {
            TrailFade = 1.0f;
        }
        float fade = TrailFade;
        Records[NextRecord].LeftAlpha = left * fade;
        Records[NextRecord].RightAlpha = right * fade;
        Records[NextRecord].Fade = fade;
        Records[NextRecord].LeftLight = left;
        Records[NextRecord].RightLight = right;
        if (NumRecords < kMaxRecords) {
            NumRecords++;
        }
        fadeEnd(NumRecords - 90);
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
    edge = !(edge - along(edge, boarder->GroundNormal));
    if (edge * side < 0.0f) {
        edge = -edge;
    }
    t4Vector offset = half(length, edge);
    t4Vector centre = above(boarder);
    Current.Right = centre + offset;
    Current.Left = centre - offset;
    Current.Width = length * textureScale;
    Current.RightAlpha = right * TrailFade;
    Current.LeftAlpha = left * TrailFade;
    if (NumRecords >= 2) {
        int index = NextRecord - 1;
        if (index < 0) {
            index += kMaxRecords;
        }
        tBoardTrailRecord& last = Records[index];
        t4Vector step = Current.Right - last.Right;
        if (step * boarder->Velocity < 0.0f) {
            Current.Right = last.Right;
        }
        step = Current.Left - last.Left;
        if (step * boarder->Velocity < 0.0f) {
            Current.Left = last.Left;
        }
    }
    HasCurrent = true;
}
#endif

INCLUDE_ASM("ai/boarderrender", render__15cBoardTrailRing);
#ifdef SKIP_ASM
// Draws the trail, both sides, once it has two records.
void cBoardTrailRing::render()
{
    if (NumRecords < 2) {
        return;
    }
    int layer = gGraphicsMan.getDrawLayer();
    gGraphicsMan.SetDrawLayer(2);
        gGraphicsMan.BoarderRenderSetTexture(gApplication.getGame()->EffectsLoader->Textures[23], 1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_EDGE);
    gGraphicsMan.SetBlendMode(4);
    renderSide(0);
    gGraphicsMan.SetBlendMode(8);
    renderSide(1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetTextureClamp(GM_CLAMP_REPEAT);
    gGraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ai/boarderrender", renderSide__15cBoardTrailRingi);
#ifdef SKIP_ASM
// Draws one side of the trail as strips; the texture's narrow end is at the fainter edge.
void cBoardTrailRing::renderSide(int side)
{
    const float* view = reinterpret_cast<const float*>(gGraphicsMan.CurrentView);
    t4Vector offset = 10.0f * t4Vector(view[2], view[6], view[10], 0.0f);
    int bleftness = side ? 0x80 : -0x40;
    int count = 0;
    int odd = 0;
    tBxVertex vertices[202];
    int wide = -1; // which edge has the wide end, 0 left and 1 right
    tBxVertex* last[2];
    last[0] = 0;
    last[1] = 0;
    if (HasCurrent) {
        int right = static_cast<int>(Current.RightAlpha * bleftness);
        int left = static_cast<int>(Current.LeftAlpha * bleftness);
        if (right < 0) {
            right = 0;
        }
        if (left < 0) {
            left = 0;
        }
        float rightU;
        float leftU;
        if (left < right) {
            rightU = 0.0f;
            leftU = Current.Width;
            wide = 0;
        } else {
            rightU = Current.Width;
            leftU = 0.0f;
            wide = 1;
        }
        vertices[count].Position = Current.Right - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = right;
        vertices[count].B = 0x80;
        vertices[count].Q = 1.0f;
        vertices[count].U = rightU;
        vertices[count].V = 0.0f;
        last[0] = &vertices[count];
        count++;
        vertices[count].Position = Current.Left - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = left;
        vertices[count].B = 0x80;
        vertices[count].Q = 1.0f;
        vertices[count].U = leftU;
        vertices[count].V = 0.0f;
        last[1] = &vertices[count];
        count++;
        odd = !odd;
    }
    int index = NextRecord - 1;
    for (int i = 0; i < NumRecords - 1; i++) {
        if (index < 0) {
            index += kMaxRecords;
        }
        int right = static_cast<int>(Records[index].RightAlpha * bleftness);
        int left = static_cast<int>(Records[index].LeftAlpha * bleftness);
        if (right < 0) {
            right = 0;
        }
        if (left < 0) {
            left = 0;
        }
        float rightU;
        float leftU;
        if (left < right) {
            rightU = 0.0f;
            leftU = Records[index].Width;
            if (wide != 0) {
                if (wide != -1) {
                    left = 0;
                    right = 0;
                    last[0]->A = 0;
                    last[1]->A = 0;
                }
                wide = 0;
            }
        } else {
            rightU = Records[index].Width;
            leftU = 0.0f;
            if (wide != 1) {
                if (wide != -1) {
                    left = 0;
                    right = 0;
                    last[0]->A = 0;
                    last[1]->A = 0;
                }
                wide = 1;
            }
        }
        ASSERT(count + 2 < 203);
        vertices[count].Position = Records[index].Right - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = right;
        vertices[count].B = 0x80;
        vertices[count].Q = 1.0f;
        vertices[count].U = rightU;
        vertices[count].V = odd ? 1.0f : 0.0f;
        last[0] = &vertices[count];
        count++;
        vertices[count].Position = Records[index].Left - offset;
        vertices[count].R = 0x80;
        vertices[count].G = 0x80;
        vertices[count].A = left;
        vertices[count].B = 0x80;
        vertices[count].Q = 1.0f;
        vertices[count].U = leftU;
        vertices[count].V = odd ? 1.0f : 0.0f;
        last[1] = &vertices[count];
        count++;
        odd = !odd;
        if (Records[index].IsEnd) {
            if (count >= 3) {
                gGraphicsMan.boarderrenderRenderStrip(count, vertices, 0);
            }
            count = 0;
        }
        index--;
    }
    if (count >= 3) {
        gGraphicsMan.boarderrenderRenderStrip(count, vertices, 0);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", __16cPlayerIndicator);
#ifdef SKIP_ASM
cPlayerIndicator::cPlayerIndicator()
{
    init();
}
#endif

INCLUDE_ASM("ai/boarderrender", init__16cPlayerIndicator);
#ifdef SKIP_ASM
// The sizes of the mark above a player.
void cPlayerIndicator::init()
{
    for (int i = 0; i < 8; i++) {
        Unknown040[i] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Vertices[i].Q = 1.0f;
    }
    Height = 20000.0f;
    HeadOffset = -130.90843f;
    FadeHeight = 132.54291f;
    ScreenOffset = 50.5f;
    TextureHeight = 300.13037f;
    Pulse.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", update__16cPlayerIndicatorP8cBoarder);
#ifdef SKIP_ASM
// Puts the indicator above the rider's head and pulses its two middle rows.
void cPlayerIndicator::update(cBoarder* boarder)
{
    t4Matrix* bones = boarder->DefaultBones;
    LowerPoint = boneOffset(bones[4]) + t4Vector(0.0f, 0.0f, -HeadOffset, 0.0f);
    BottomPoint = LowerPoint + t4Vector(0.0f, 0.0f, -FadeHeight, 0.0f);
    MiddlePoint = LowerPoint + t4Vector(0.0f, 0.0f, Height * 0.5f, 0.0f);
    TopPoint = LowerPoint + t4Vector(0.0f, 0.0f, Height, 0.0f);

    // The four rows of the texture. Written in place, the top one costs the match (89.9%).
    float top = 0.0f;
    float bottom = (Height + FadeHeight) / TextureHeight;
    float lower = bottom - FadeHeight / TextureHeight;
    float upper = lower - Height * 0.5f / TextureHeight;
    Vertices[0].U = 0.0f;
    Vertices[0].V = bottom;
    Vertices[1].U = 1.0f;
    Vertices[1].V = bottom;
    Vertices[2].U = 0.0f;
    Vertices[2].V = lower;
    Vertices[3].U = 1.0f;
    Vertices[3].V = lower;
    Vertices[4].U = 0.0f;
    Vertices[4].V = upper;
    Vertices[5].U = 1.0f;
    Vertices[5].V = upper;
    Vertices[6].U = 0.0f;
    Vertices[6].V = top;
    Vertices[7].U = 1.0f;
    Vertices[7].V = top;
    if (!boarder->Entry->Rider) {
        for (int i = 0; i < 8; i++) {
            Vertices[i].R = 0x80;
            Vertices[i].G = 0;
            Vertices[i].B = 0;
        }
    } else {
        for (int i = 0; i < 8; i++) {
            Vertices[i].R = 0x80;
            Vertices[i].G = 0x6E;
            Vertices[i].B = 0;
        }
    }

    if (Pulse.X <= 20.0f) {
        Pulse.RateSlide(40.0f, 45.192516f);
    } else if (Pulse.X >= 40.0f) {
        Pulse.RateSlide(20.0f, 45.192516f);
    }
    Pulse.update();
    for (int i = 2; i < 6; i++) {
        Vertices[i].A = static_cast<int>(Pulse.X);
    }
    Vertices[0].A = 0;
    Vertices[1].A = 0;
    Vertices[6].A = 0;
    Vertices[7].A = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", render__16cPlayerIndicator);
#ifdef SKIP_ASM
// Draws the indicator: a strip through the four points, wider the farther he is, up to a limit.
void cPlayerIndicator::render()
{
    gGraphicsMan.BoarderRenderSetTexture(gApplication.getGame()->EffectsLoader->Textures[33], 1);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_NONE, 0.08f);
    gGraphicsMan.SetDepthMask(1);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    t4Matrix view = gGraphicsMan.CurrentView->matrix();
    t4Vector seen = MiddlePoint * view;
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
    t4Vector up = above * view * ScreenOffset;
    up.Vector.W = 0.0f;
    Vertices[0].Position = BottomPoint - side + up;
    Vertices[1].Position = BottomPoint + side + up;
    Vertices[2].Position = LowerPoint - side + up;
    Vertices[3].Position = LowerPoint + side + up;
    Vertices[4].Position = MiddlePoint - side + up;
    Vertices[5].Position = MiddlePoint + side + up;
    Vertices[6].Position = TopPoint - side + up;
    Vertices[7].Position = TopPoint + side + up;
    gGraphicsMan.DrawMenuStrip(8, Vertices, 0);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gGraphicsMan.SetDepthMask(0);
    gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
}
#endif

INCLUDE_ASM("ai/boarderrender", update__11cBoardSprayP8cBoarder);
#ifdef SKIP_ASM
// All that the board throws up. The board's trail is left out with two views and more than two riders.
void cBoardSpray::update(cBoarder* boarder)
{
    Puffs.update(boarder);
    Carve.update(boarder);
    Emitters.update(boarder);
    Bursts.update(boarder);
    Powder.update(boarder);
    cGame* game = gApplication.getGame(); // never read; retail loads it here
    if (game->NumViews < 2 || game->AI->NumberOfRidersAllocated < 3) {
        Trail.update(boarder);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", render__11cBoardSpray);
#ifdef SKIP_ASM
// Draws all that the board leaves; the trail only with one view, or with two riders at most.
void cBoardSpray::render()
{
    Puffs.render();
    Carve.render();
    Emitters.render();
    Bursts.render();
    Powder.render();
    cGame* game = gApplication.getGame(); // never read; retail loads it here
    if (game->NumViews < 2 || game->AI->NumberOfRidersAllocated < 3) {
        Trail.render();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", reset__11cBoardSpray);
#ifdef SKIP_ASM
// Drops all that the board has left.
void cBoardSpray::reset()
{
    Puffs.reset();
    Carve.reset();
    Emitters.reset();
    Trail.reset();
    Bursts.reset();
    Powder.reset();
}
#endif

INCLUDE_ASM("ai/boarderrender", addTrail__11cBoardSprayP8cBoarderRC8t4VectorT2T2);
#ifdef SKIP_ASM
void cBoardSpray::addTrail(cBoarder* boarder, const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Bursts.addTrail(boarder, position, a, b);
}
#endif

INCLUDE_ASM("ai/boarderrender", addLanding__11cBoardSprayP8cBoarderf);
#ifdef SKIP_ASM
void cBoardSpray::addLanding(cBoarder* boarder, float speed)
{
    Bursts.addLanding(boarder, speed);
}
#endif

INCLUDE_ASM("ai/boarderrender", __14cBoarderRenderi);
#ifdef SKIP_ASM
// Makes what is drawn with a rider: the snow from the board, his shadow and the mark over him.
cBoarderRender::cBoarderRender()
{
    BoardStreamer.setColour(0.0f, VisualAngerColour);
    Spray = new ("BoardSpray", 0) cBoardSpray;
    Shadow = new ("BoaderShadow", 0) cPlayerShadow;
    Indicator = new ("PlayerIndicator", 0) cPlayerIndicator;
    HandGlow.clear();
    HasHandParticles = 0;
}
#endif

INCLUDE_ASM("ai/boarderrender", _$_14cBoarderRender);
#ifdef SKIP_ASM
// Frees the spray, the shadow and the player's mark.
cBoarderRender::~cBoarderRender()
{
    delete Spray;
    delete Shadow;
    delete Indicator;
    HasHandParticles = 0;
    HandParticles[0] = -1;
    HandParticles[1] = -1;
}
#endif

INCLUDE_ASM("ai/boarderrender", update__14cBoarderRender);
#ifdef SKIP_ASM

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

// Updates the rider's lighting and effects, and runs the two particle systems at his hands while he has a trick
// boost.
void cBoarderRender::update()
{
    updateLights();
    HasShadow = 0;
    if (HasTrickBoost) {
        if (!HasHandParticles) {
            tParticleSettings settings;
            HasHandParticles = 1;
            settings.LastPosition = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
            settings.Velocity = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
            settings.Damp = 0.9903558f;
            settings.Count = 0.4455377f;
            settings.CountR = 0.0f;
            settings.CountRest = 0.0f;
            settings.StartColour = t4Vector(1.0f, 1.3134012f, 1.2891573f, 1.0417476f);
            settings.StartColourR = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            settings.EndColour = t4Vector(0.0f, 0.0f, 0.0f, 1.2399222f);
            settings.EndColourR = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            settings.Force = t4Vector(0.0f, 0.0f, -52.315754f, 60.0f) / 60.0f;
            settings.Life = 60;
            settings.LifeR = 0;
            settings.StartSize = 22.386444f;
            settings.StartSizeR = 0.0f;
            settings.EndSize = 2.5005205f;
            settings.EndSizeR = 0.0f;
            settings.TextureId = gApplication.getGame()->EffectsLoader->Textures[20];

            t3Vector wrist0;
            t3Vector hand0;
            t3Vector direction0;
            hand0 = getMatrixPosition(DefaultBones[12]);
            wrist0 = getMatrixPosition(DefaultBones[11]);
            direction0 = normalized(hand0 - wrist0);
            settings.Position = t4Vector(hand0 + scaled3(direction0, 3.0679526f), 1.0f);
            HandParticles[0] = gApplication.getGame()->ParticleMan->addSlot(&settings);
            ASSERT(HandParticles[0] >= 0);

            t3Vector wrist1;
            t3Vector hand1;
            t3Vector direction1;
            hand1 = getMatrixPosition(DefaultBones[8]);
            wrist1 = getMatrixPosition(DefaultBones[7]);
            direction1 = normalized(hand1 - wrist1);
            settings.Position = t4Vector(hand1 + scaled3(direction1, 3.0679526f), 1.0f);
            HandParticles[1] = gApplication.getGame()->ParticleMan->addSlot(&settings);
        }
    } else if (HasHandParticles) {
        HasHandParticles = 0;
        debug_printf("deleting 0 = %d\n", HandParticles[0]);
        gApplication.getGame()->ParticleMan->removeSlot(HandParticles[0]);
        HandParticles[0] = -1;
        debug_printf("deleting 1 = %d\n", HandParticles[1]);
        gApplication.getGame()->ParticleMan->removeSlot(HandParticles[1]);
        HandParticles[1] = -1;
    }
    if (!gApplication.getGame()->isPaused()) {
        Spray->update(this);
        updateStreamers();
        if (HasHandParticles) {
            for (int i = 0; i < 2; i++) {
                tParticleSettings* settings = gApplication.getGame()->ParticleMan->getSettings(HandParticles[i]);
                ASSERT(settings);
                settings->Brightness = HandGlow.X;
            }
            t4Vector back0;
            t4Vector front0;
            t4Vector heading0;
            front0 = getMatrixPosition(DefaultBones[12]);
            back0 = getMatrixPosition(DefaultBones[11]);
            heading0 = !(front0 - back0);
            {
                t4Vector position = front0 + 3.0679526f * heading0;
                t4Vector unused; // retail leaves room for a vector here
                t4Vector velocity = Velocity * (1.0f / 60.0f);
                gApplication.getGame()->ParticleMan->updateSlot(HandParticles[0], position, velocity);
            }

            t4Vector back1;
            t4Vector front1;
            t4Vector heading1;
            front1 = getMatrixPosition(DefaultBones[8]);
            back1 = getMatrixPosition(DefaultBones[7]);
            heading1 = !(front1 - back1);
            {
                t4Vector position = front1 + 3.0679526f * heading1;
                t4Vector unused; // retail leaves room for a vector here
                t4Vector velocity = Velocity * (1.0f / 60.0f);
                gApplication.getGame()->ParticleMan->updateSlot(HandParticles[1], position, velocity);
            }
        }
    }
    if (getDriverOf(this) == kDriver_Player) {
        Indicator->update(this);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", updateLights__14cBoarderRender);
#ifdef SKIP_ASM

// Takes the light at the rider from the world: an ambient colour and three lights, and their sum in TotalLight.
void cBoarderRender::updateLights()
{
    {
        const t4Matrix& matrix = RiderMatrix;
        t4Vector position(matrix.Rows[3].Vector.X, matrix.Rows[3].Vector.Y, matrix.Rows[3].Vector.Z,
                          matrix.Rows[3].Vector.W);
        getCourseLight(&gCourseData, reinterpret_cast<const t4vect*>(&position), &Ambient, LightColours,
                       LightDirections);
    }
    Ambient += Spray->Emitters.GlowLight;
    TotalLight = Ambient;
    tBoarderRenderVector lights = LightColours[0];
    lights += LightColours[1];
    lights += LightColours[2];
    TotalLight += lights;
}
#endif

INCLUDE_ASM("ai/boarderrender", updateStreamers__14cBoarderRender);
#ifdef SKIP_ASM
// Records the trails: the hands' every third tick while he boosts, in the boost's colour, and the board's while he is
// in the air.
void cBoarderRender::updateStreamers()
{
    if (gApplication.getGame()->AI->Tick % 3 == 0) {
        if (BoostWarp > 0.0f || SpeedBoostSec > 0.0f) {
            if (SpeedBoostSec > 0.0f) {
                HandStreamer.setColour(0.0f, OverlayRed);
            } else if (BoostWarp > 0.66599226f) {
                HandStreamer.setColour(0.0f, OverlayRed);
            } else if (BoostWarp > 0.333629936f) {
                HandStreamer.setColour(0.0f, OverlayOrange);
            } else {
                HandStreamer.setColour(0.0f, OverlayYellow);
            }
            getHandPoints(HandStreamer.next());
            HandStreamer.add();
        } else {
            HandStreamer.remove();
        }
    }
    cGame* game = gApplication.getGame(); // never read; retail loads it here
    if (ControlState == CS_Spin || ControlState == CS_Air) {
        getBoardPoints(BoardStreamer.next());
        BoardStreamer.add();
    } else {
        BoardStreamer.remove();
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", updateLOD__14cBoarderRender);
#ifdef SKIP_ASM

// Picks the rider's two levels of detail from how large he is on the screen.
void cBoarderRender::updateLOD()
{
    t4Vector position = gGraphicsMan.CurrentView->matrix() * Position;
    float distance = position.Vector.Z;
    float sine;
    float cosine;
    fSinCos(gGraphicsMan.ViewportStack[gGraphicsMan.mViewportStackIdx].Fov, &sine, &cosine);
    distance *= sine / cosine;
    float size = distance * 0.05f / gApplication.getGame()->RiderLODScale;
    if (size < 26.020023f) {
        ModelLOD = 0;
        SecondLOD = 0;
    } else if (size < 45.182713f) {
        ModelLOD = 1;
        SecondLOD = 1;
    } else {
        ASSERT(size < 45.796734f || size < 45.655888f);
        ModelLOD = 2;
        SecondLOD = 1;
    }
    int last = Model.NumModels - 2;
    ASSERT(last >= 0);
    if (ModelLOD > last) {
        ModelLOD = last;
    }
    if (SecondLOD > last) {
        SecondLOD = last;
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", renderEffects__15cBoarderHandler);
#ifdef SKIP_ASM
// Descriptive names: two small inlines of the original, inferred.
static inline void useLights(cPS2GraphicsMan* graphics, const tLightMats* mats)
{
    graphics->LightMats.Matrix[0] = *reinterpret_cast<const tDrawMatrix*>(&mats->Matrix0);
    graphics->LightMats.Matrix[1] = *reinterpret_cast<const tDrawMatrix*>(&mats->Matrix1);
}
static inline bool isRunning(const cReplay* replay) { return replay->State && replay->State < 10; }


// Draws the rider and what goes with him: the trails, the indicator above him and his shadow.
void cBoarderHandler::renderEffects()
{
    if (!Model.InUse || gApplication.getGame()->AI->CurrentAIState == AIS_LoadLesson || Opacity == 0.0f) {
        return;
    }
    cReplay* replay = gApplication.getGame()->Replay;
    bool early = replay && isRunning(replay);
    bool paused = gApplication.getGame()->isPaused();
    bool countdown = gApplication.getGame()->AI->CurrentAIState == AIS_PreRace;
    if (!paused && !early && !countdown && !cBoarderState::ViewIndex && gApplication.getGame()->NumViews == 1) {
        cGame* game = gApplication.getGame();
        // &game->Views[game->CurrentView], added up in retail's order.
        tGameView* view = reinterpret_cast<tGameView*>(game->CurrentView * sizeof(tGameView) +
                                                       reinterpret_cast<unsigned int>(game) + 0x90);
        if (view->View.LastPicture < BoostPulse.X) {
            ASSERT(view);
            view->View.LastPicture = BoostPulse.X;
        }
    }
    tBoarderRenderRecord& hands = HandStreamer;
    if (hands.isDrawable()) {
        tBoarderRenderMatrix newest;
        getHandPoints(&newest);
        drawRiderTrail(&hands, &newest);
    }
    tBoarderRenderRecord& board = BoardStreamer;
    if (board.isDrawable() && !*reinterpret_cast<const int*>(&Entry->WalksWithoutBoard)) {
        tBoarderRenderMatrix newest;
        getBoardPoints(&newest);
        drawRiderTrail(&board, &newest);
    }
    Spray->render();
    if (gApplication.getGame()->NumViews >= 2 && gApplication.getGame()->AI->NumberOfPlayersAllocated >= 2 &&
        getDriverOf(this) == 1) {
        cGame* game = gApplication.getGame(); // never read; retail loads it here
        if (game->getCurrentView()->Camera->getRider() != static_cast<cBoarder*>(this)) {
            Indicator->render();
        }
    }

    t4Vector position = getMatrixPosition(RiderMatrix);
    float radius = 50.0f;
    if (FinishTime >= 0) {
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
    if (gGraphicsMan.ClipBoxToView(min, max) == 1) {
        return;
    }

    updateLOD();
    if (*reinterpret_cast<const int*>(&Entry->WalksWithoutBoard)) {
        *reinterpret_cast<tDrawMatrix*>(&DefaultBones[19]) = *reinterpret_cast<const tDrawMatrix*>(&DefaultBones[1]);
        t4Matrix& body = DefaultBones[19];
        t4Vector moved = getMatrixPosition(body) - copyYAxis(body) * 15.0f + copyXAxis(body) * 30.0f;
        body.Rows[3].Vector.X = moved.Vector.X;
        body.Rows[3].Vector.Y = moved.Vector.Y;
        body.Rows[3].Vector.Z = moved.Vector.Z;
        body.Rows[3].Vector.W = moved.Vector.W;
    } else {
        *reinterpret_cast<tDrawMatrix*>(&DefaultBones[19]) = *reinterpret_cast<const tDrawMatrix*>(&BoardMatrix);
    }
    Model.poseMeshes(2);
    tLightMats lights;
    setLightMats(&lights, reinterpret_cast<const t4Vector&>(Ambient),
                  reinterpret_cast<const t4Vector&>(LightDirections[0]),
reinterpret_cast<const t4Vector&>(LightColours[0]),
                  reinterpret_cast<const t4Vector&>(LightDirections[1]),
reinterpret_cast<const t4Vector&>(LightColours[1]),
                  reinterpret_cast<const t4Vector&>(LightDirections[2]),
reinterpret_cast<const t4Vector&>(LightColours[2]));
    if (Opacity < 0.95f) {
        gGraphicsMan.SetBlendMode(1);
        gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
        Model.drawLevel(ModelLOD);
        Model.drawBlended();
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_NONE, 0.08f);
        lights.Matrix1.Rows[3].Vector.W = Opacity * 128.0f;
        useLights(&gPS2GraphicsMan, &lights);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.SetAlphaSort(GM_ALPHASORT_KEY, 0);
        Model.drawLevel(ModelLOD);
        Model.drawBlended();
        gGraphicsMan.SetAlphaSort(GM_ALPHASORT_FIRST, 0);
        gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    } else {
        useLights(&gPS2GraphicsMan, &lights);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        Model.drawLevel(ModelLOD);
        Model.drawBlended();
    }

    if (gApplication.Game) {
        if (!HasShadow) {
            HasShadow = 1;
            t3Vector middle;
            t3Vector light;
            {
                t4Vector centre = (getMatrixPosition(DefaultBones[15]) + getMatrixPosition(DefaultBones[18])) * 0.5f;
                middle.Vector.X = centre.Vector.X;
                middle.Vector.Y = centre.Vector.Y;
                middle.Vector.Z = centre.Vector.Z;
            }
            light.Vector.X = 0.0f;
            light.Vector.Y = 0.0f;
            light.Vector.Z = -1.0f;
            Shadow->CalculateShadowProjection(middle, reinterpret_cast<const t3Vector&>(Up), light,
                                                  DefaultBones, BoardCorners.Rows);
            int previous = gGraphicsMan.getDrawLayer();
            gGraphicsMan.SetDrawLayer(1);
            gGraphicsMan.LockFrameToTexture(Shadow->mLockTexture);
            gGraphicsMan.SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
            gGraphicsMan.SetDepthMask(1);
            gGraphicsMan.SetBlendMode(GM_BLEND_OPAQUE);
            gGraphicsMan.ShadowClearLockTexture(Shadow->mLockTexture, tARGB(0.0f, 0.0f, 0.0f, 0.0f));
            float height = 0.0f;
            if (getMotion() == MS_Ground) {
                height = SnowOffset >= 0.0f ? 0.0f : SnowOffset < -5.0f ? -5.0f : SnowOffset;
            }
            float shade = 0.3f - height / -5.0f * 0.3f;
            tARGB colour(1.0f, shade, shade, shade);
            tARGB colour2(1.0f, 0.3f, 0.3f, 0.3f);
            drawColouredRider(&Model, Shadow, &colour, &colour2);
            gGraphicsMan.RestoreFrameLock();
            gGraphicsMan.SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
            gGraphicsMan.SetDepthMask(0);
            gGraphicsMan.SetDrawLayer(previous);
        }
        Shadow->AddShadow();
    }
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gPS2GraphicsMan.SetVu1Program(0, 0);
}
#endif

#ifdef SKIP_ASM
// The matrix's last row, component by component (descriptive name).
static inline t4Vector offsetOf(const t4Matrix& matrix)
{
    const float(*m)[4] = reinterpret_cast<const float(*)[4]>(&matrix);
    return t4Vector(m[3][0], m[3][1], m[3][2], m[3][3]);
}
#endif

INCLUDE_ASM("ai/boarderrender", getHandPoints__14cBoarderRenderP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
// For each arm, a point 15 units past the hand (bones 8 and 12) on the line from the bone before, and bone 6 or 10.
void cBoarderRender::getHandPoints(tBoarderRenderMatrix* out)
{
    {
        t4Vector end = offsetOf(DefaultBones[8]);
        t4Vector start = offsetOf(DefaultBones[7]);
        t4Vector direction = !(end - start);
        out->Row0 = t4Vector(asVector3(end + 15.000990f * direction), 1.0f);
        out->Row1 = offsetOf(DefaultBones[6]);
    }
    {
        t4Vector end = offsetOf(DefaultBones[12]);
        t4Vector start = offsetOf(DefaultBones[11]);
        t4Vector direction = !(end - start);
        out->Row2 = t4Vector(asVector3(end + 15.000990f * direction), 1.0f);
        out->Row3 = offsetOf(DefaultBones[10]);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", getBoardPoints__14cBoarderRenderP20tBoarderRenderMatrix);
#ifdef SKIP_ASM
// The board's four corners.
void cBoarderRender::getBoardPoints(tBoarderRenderMatrix* out)
{
    out->Row0.t4vect::operator=(BoardCorners.Rows[0]);
    out->Row1.t4vect::operator=(BoardCorners.Rows[1]);
    out->Row2.t4vect::operator=(BoardCorners.Rows[2]);
    out->Row3.t4vect::operator=(BoardCorners.Rows[3]);
}
#endif

INCLUDE_ASM("ai/boarderrender", addTrail__15cBoarderHandlerRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cBoarderHandler::addTrail(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Spray->addTrail(this, position, a, b);
}
#endif

INCLUDE_ASM("ai/boarderrender", addLanding__15cBoarderHandlerf);
#ifdef SKIP_ASM
void cBoarderHandler::addLanding(float speed)
{
    Spray->addLanding(this, speed);
}
#endif

INCLUDE_ASM("ai/boarderrender", resetHandlerEffects__FP15cBoarderHandler);
#ifdef SKIP_ASM
// Clears a rider's spray and streamers.
void resetHandlerEffects(cBoarderHandler* object)
{
    object->Spray->reset();
    object->HandStreamer.clear();
    object->BoardStreamer.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", _GLOBAL_$I$__11cSnowStrips);

INCLUDE_ASM("ai/boarderrender", _$_11cBoardSpray);

INCLUDE_ASM("ai/boarderrender", RestoreFrameLock__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::RestoreFrameLock()
{
    gPS2GraphicsMan.RestoreFrameLock();
}
#endif

INCLUDE_ASM("ai/boarderrender", ShadowClearLockTexture__12cGraphicsManiRC5tARGB);
#ifdef SKIP_ASM
void cGraphicsMan::ShadowClearLockTexture(int textureId, const tARGB& colour)
{
    ASSERT(textureId < 2000);
    gPS2GraphicsMan.ShadowClearLockTexture(textureId, colour);
}
#endif

INCLUDE_ASM("ai/boarderrender", LockFrameToTexture__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::LockFrameToTexture(int index)
{
    ASSERT(index < 2000);
    gPS2GraphicsMan.LockFrameToTexture(index);
}
#endif

INCLUDE_ASM("ai/boarderrender", BoarderRenderSetTexture__12cGraphicsManii);
#ifdef SKIP_ASM
// Sets a texture; any negative number is -1, none.
void cGraphicsMan::BoarderRenderSetTexture(int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("ai/boarderrender", SetTextureClamp__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetTextureClamp(int value)
{
    gPS2GraphicsMan.SetTextureClamp(value, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", SetAlphaSort__12cGraphicsManii);
#ifdef SKIP_ASM
void cGraphicsMan::SetAlphaSort(int value, int value2)
{
    gPS2GraphicsMan.SetAlphaSort(value, value2);
}
#endif

INCLUDE_ASM("ai/boarderrender", SetDrawLayer__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetDrawLayer(int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ai/boarderrender", SetPixelTest__12cGraphicsManiif);
#ifdef SKIP_ASM
void cGraphicsMan::SetPixelTest(int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", SetDepthMask__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetDepthMask(int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", SetBlendMode__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetBlendMode(int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("ai/boarderrender", boarderrenderRenderStrip__12cGraphicsManiPC9tBxVertexi);
#ifdef SKIP_ASM
void cGraphicsMan::boarderrenderRenderStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    gPS2GraphicsMan.RenderPointStrip(numVertices, vertices);
}
#endif

INCLUDE_ASM("ai/boarderrender", DrawMenuStrip__12cGraphicsManiPC9tBxVertexi);
#ifdef SKIP_ASM
void cGraphicsMan::DrawMenuStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    gPS2GraphicsMan.DrawMenuStrip(numVertices, vertices);
}
#endif

INCLUDE_ASM("ai/boarderrender", DrawSprite__12cGraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
void cGraphicsMan::DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                     const t2Vector& uv1, const tARGB& colour)
{
    gPS2GraphicsMan.DrawSprite(position, size, uv0, uv1, colour);
}
#endif

INCLUDE_ASM("ai/boarderrender", RenderParticleEmitter__12cGraphicsManRC16tParticleEmitter);
#ifdef SKIP_ASM
void cGraphicsMan::RenderParticleEmitter(const tParticleEmitter& emitter)
{
    gPS2GraphicsMan.RenderParticleEmitter(emitter);
}
#endif

INCLUDE_ASM("ai/boarderrender", getLightDirection__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getLightDirection(int index)
{
    return &LightDirections[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", getLightColour__15cBoarderHandleri);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getLightColour(int index)
{
    return &LightColours[index];
}
#endif

INCLUDE_ASM("ai/boarderrender", getAmbient__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getAmbient()
{
    return &Ambient;
}
#endif

INCLUDE_ASM("ai/boarderrender", getTotalLight__15cBoarderHandler);
#ifdef SKIP_ASM
tBoarderRenderVector* cBoarderHandler::getTotalLight()
{
    return &TotalLight;
}
#endif

INCLUDE_ASM("ai/boarderrender", clearStreamers__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::clearStreamers()
{
    HandStreamer.clear();
    BoardStreamer.clear();
}
#endif

INCLUDE_ASM("ai/boarderrender", func_0011EDE8__Fv);
#ifdef SKIP_ASM
// This function and the five after it are the file's copies of cBoarderCache's empty virtual functions; nothing
// refers to them.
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
// Another copy of tBoarderValue's setValue.
void tBoarderValue::func_0011EE18(float value)
{
    Y = 0.0f;
    Z = value;
    X = value;
}
#endif

INCLUDE_ASM("ai/boarderrender", scaleVector);
#ifdef SKIP_ASM
// A header inline's copy, out of line.
extern "C" t4Vector scaleVector(const t4Vector& a, float scale)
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

INCLUDE_ASM("ai/boarderrender", boarderRenderFreeBlock__FPv);
#ifdef SKIP_ASM
// The unit's copy of operator delete.
void boarderRenderFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
