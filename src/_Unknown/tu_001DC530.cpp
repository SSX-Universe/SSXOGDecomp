// Descriptive file name (the real one isn't known; SSX Tricky's decomp has the same code as _Unknown/tu_001D50B0).
#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "bx/bxobjnode.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "bx/bxutil.h"
#include "render/particle.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "bx/appman.h"
#include "render/bxps2tex.h"

// tParticleData and tNodeEffect are object/railmannode.h's (as in Tricky), copied here: that header can't be
// included in this file yet, because it declares D_00295E90 as Tricky's array of that address, and in this game
// 0x00295E90 is the graphics manager. Its tNodeEffect also still has Tricky's address in the name of the render
// function (func_001D8BC8; func_001E0298 here). Remove these two once the header is corrected.

// A particle effect's parameters (SSX 3's tParticleData, which adds three members at the end; PSP names). Size 0xCC.
struct tParticleData {
    /* 0x00 */ int NumParticles;
    /* 0x04 */ int NumBlur;
    /* 0x08 */ float Duration; // negative plays forever
    /* 0x0C */ float Damp;
    /* 0x10 */ float Size;
    /* 0x14 */ float Life;
    /* 0x18 */ float SizeR;
    /* 0x1C */ float LifeR;
    /* 0x20 */ float BlurStep;
    /* 0x24 */ float OffX;
    /* 0x28 */ float OffY;
    /* 0x2C */ float OffZ;
    /* 0x30 */ float R0X;
    /* 0x34 */ float R0Y;
    /* 0x38 */ float R0Z;
    /* 0x3C */ float R1X;
    /* 0x40 */ float R1Y;
    /* 0x44 */ float R1Z;
    /* 0x48 */ float VelX;
    /* 0x4C */ float VelY;
    /* 0x50 */ float VelZ;
    /* 0x54 */ float R0VX;
    /* 0x58 */ float R0VY;
    /* 0x5C */ float R0VZ;
    /* 0x60 */ float R1VX;
    /* 0x64 */ float R1VY;
    /* 0x68 */ float R1VZ;
    /* 0x6C */ float R2VX;
    /* 0x70 */ float R2VY;
    /* 0x74 */ float R2VZ;
    /* 0x78 */ float ForceX;
    /* 0x7C */ float ForceY;
    /* 0x80 */ float ForceZ;
    /* 0x84 */ float StartColA;
    /* 0x88 */ float StartColR;
    /* 0x8C */ float StartColG;
    /* 0x90 */ float StartColB;
    /* 0x94 */ float EndColA;
    /* 0x98 */ float EndColR;
    /* 0x9C */ float EndColG;
    /* 0xA0 */ float EndColB;
    /* 0xA4 */ float R0A;
    /* 0xA8 */ float R0R;
    /* 0xAC */ float R0G;
    /* 0xB0 */ float R0B;
    /* 0xB4 */ float R1A;
    /* 0xB8 */ float R1R;
    /* 0xBC */ float R1G;
    /* 0xC0 */ float R1B;
    /* 0xC4 */ int TextureId;
    /* 0xC8 */ int BlendMode;
};

// A particle effect as the emitter nodes hold it (descriptive name, Tricky's). Size 0x170.
class tNodeEffect {
public:
    tNodeEffect();
    ~tNodeEffect();
    void func_001DFB38(const t4Matrix& transform, const tParticleData* data); // sets the effect up
    void func_001E01A8(float value);
    void func_001E0200();
    void func_001E0298();
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x000 */ float Unknown00;
    /* 0x004 */ int TextureId; // this and BlendMode are SSX 3's names (cStaticEmitter)
    /* 0x008 */ int BlendMode;
    /* 0x00C */ char Unknown0C[4];
    /* 0x010 */ tParticleEmitter Emitter;
    /* 0x150 */ tBoundBox BoundBox;
};

// This game's graphics manager (unnamed; see util/menu.cpp): a global object, where Tricky goes through the
// application to a cPS2GraphicsMan. Only what this file calls is declared.
class cUnknown295E90 {
public:
    void func_0011ECD8(int textureId, int context); // Tricky's cPS2GraphicsMan::SetTexture
    void func_0011ED28(int value, int value2, float f); // Tricky's func_001E9478
    void func_0011ED38(int value); // Tricky's func_001E94E8
    void func_0011ED48(int value); // Tricky's func_001E9418: the blend mode
    void func_0011ED88(const tParticleEmitter& emitter); // Tricky's cPS2GraphicsMan::RenderParticleEmitter
    int func_001BE110(const t4Vector& min, const t4Vector& max); // Tricky's func_001E1B10: clips a box

    /* 0x00 */ char Unknown00[0x10];
};
extern cUnknown295E90 D_00295E90;

// The particle textures (bx/appman.h's cUnknown1CAEF8 in Tricky, which has 38): this game has 34 and checks the
// index. (The real name isn't known.)
struct tParticleTextures {
    int get(int index) const
    {
        ASSERT(static_cast<unsigned int>(index) < 34);
        return Textures[index];
    }

    /* 0x00 */ int Textures[34];
};

// The running game as far as this file uses it: this game keeps the particle textures there, at 0x7C (Tricky's
// application has them at 0x30). main/game.h's cGame still has Tricky's members around that offset, so this
// stands in for it. (The real name isn't known.)
struct tGameParticleTextures {
    int getParticleTexture(int index) const { return Textures->get(index); } // descriptive name

    /* 0x00 */ char Unknown00[0x7C];
    /* 0x7C */ tParticleTextures* Textures;
};
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", init__16tParticleEmitteriiffRC8t4Vectorf);
#ifdef SKIP_ASM
void tParticleEmitter::init(int numParticles, int numBlur, float endTime, float blurStep, const t4Vector& force,
                            float damp)
{
    NumParticles = numParticles;
    TimeStep = endTime * damp / static_cast<float>(numParticles);
    Force = force / damp / damp;
    Damp = damp;
    NumBlur = numBlur;
    BlurAlpha = 1.0f / static_cast<float>(numBlur);
    BlurStep = blurStep * damp;
    UpperUV = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    LowerUV = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", randomize__16tParticleEmitter);
#ifdef SKIP_ASM
// Picks new random seeds, each in [1, 2).
void tParticleEmitter::randomize()
{
    SeedX0 = frand(1.0f) + 1.0f;
    SeedX1 = frand(1.0f) + 1.0f;
    SeedV0 = frand(1.0f) + 1.0f;
    SeedV1 = frand(1.0f) + 1.0f;
    SeedV2 = frand(1.0f) + 1.0f;
    SeedC0 = frand(1.0f) + 1.0f;
    SeedC1 = frand(1.0f) + 1.0f;
    SeedSize = frand(1.0f) + 1.0f;
    SeedLife = frand(1.0f) + 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setSize__16tParticleEmitterff);
#ifdef SKIP_ASM
void tParticleEmitter::setSize(float minSize, float maxSize)
{
    SizeR = maxSize - minSize;
    Size0 = minSize - SizeR;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setLife__16tParticleEmitterff);
#ifdef SKIP_ASM
void tParticleEmitter::setLife(float minLife, float maxLife)
{
    LifeR = (maxLife - minLife) * Damp;
    Life0 = minLife * Damp - LifeR;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setEternal__16tParticleEmitter);
#ifdef SKIP_ASM
void tParticleEmitter::setEternal()
{
    LifeR = 0.0f;
    Life0 = 1.0e20f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setPoint__16tParticleEmitterRC8t4Vector);
#ifdef SKIP_ASM
void tParticleEmitter::setPoint(const t4Vector& point)
{
    Position = point;
    Xr0 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Xr1 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setLine__16tParticleEmitterRC8t4VectorT1);
#ifdef SKIP_ASM
void tParticleEmitter::setLine(const t4Vector& start, const t4Vector& end)
{
    Position = 2.0f * start - end;
    Xr0 = end - start;
    Xr1 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setPlane__16tParticleEmitterRC8t4VectorT1T1);
#ifdef SKIP_ASM
// Particles start on the plane around center spanned by the two axes.
void tParticleEmitter::setPlane(const t4Vector& center, const t4Vector& axis0, const t4Vector& axis1)
{
    Position = center - 3.0f * (axis0 + axis1);
    Xr0 = 2.0f * axis0;
    Xr1 = 2.0f * axis1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setMotion__16tParticleEmitterRC8t4Vectorf);
#ifdef SKIP_ASM
void tParticleEmitter::setMotion(const t4Vector& motion, float duration)
{
    Xi = TimeStep * motion / (duration * Damp);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", stopMotion__16tParticleEmitter);
#ifdef SKIP_ASM
void tParticleEmitter::stopMotion()
{
    Xi = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setVelocity__16tParticleEmitterRC8t4Vectorf);
#ifdef SKIP_ASM
// A random cone around velocity: spread is the half-width as a fraction of the speed.
void tParticleEmitter::setVelocity(const t4Vector& velocity, float spread)
{
    V0 = velocity / Damp;
    float speed = ~V0; // named for the match (83.8% without it)
    t4Vector side = !(velocity.x() != 0.0f ? velocity % t4Vector(0.0f, 1.0f, 0.0f, 0.0f)
                                           : velocity % t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
    Vr0 = side * spread * speed;
    Vr1 = V0 % side * spread;
    Vr2 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    V0 -= 1.5f * (Vr0 + Vr1 + Vr2);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setVelocity__16tParticleEmitterRC8t4VectorT1T1T1);
#ifdef SKIP_ASM
void tParticleEmitter::setVelocity(const t4Vector& velocity, const t4Vector& range0, const t4Vector& range1,
                                   const t4Vector& range2)
{
    V0 = velocity / Damp;
    Vr0 = range0 / Damp;
    Vr1 = range1 / Damp;
    Vr2 = range2 / Damp;
    V0 = velocity / Damp - 1.5f * (Vr0 + Vr1 + Vr2);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setColour__16tParticleEmitterRC8t4VectorT1T1T1f);
#ifdef SKIP_ASM
void tParticleEmitter::setColour(const t4Vector& start, const t4Vector& end, const t4Vector& range0,
                                 const t4Vector& range1, float duration)
{
    C0 = start - 1.5f * (range0 + range1);
    Ct = (end - start) / (duration * Damp);
    Cr0 = range0;
    Cr1 = range1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", setTime__16tParticleEmitterf);
#ifdef SKIP_ASM
void tParticleEmitter::setTime(float time)
{
    EndTime = time * Damp;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", step__16tParticleEmitterf);
#ifdef SKIP_ASM
void tParticleEmitter::step(float time)
{
    EndTime += time * Damp;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", nextRand__16tParticleEmitterRf);
#ifdef SKIP_ASM
float tParticleEmitter::nextRand(float& seed)
{
    seed = EA::Math::fVURandom(seed);
    return seed;
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", stepContinous__16tParticleEmitterf);
#ifdef SKIP_ASM
// Steps time, then replaces each particle that ran out: moves the emitter on and seeds it again.
void tParticleEmitter::stepContinous(float time)
{
    step(time);
    while (static_cast<float>(NumParticles) * TimeStep < EndTime) {
        EndTime -= TimeStep;
        Position += Xi;
        nextRand(SeedX0);
        nextRand(SeedX1);
        nextRand(SeedV0);
        nextRand(SeedV1);
        nextRand(SeedV2);
        nextRand(SeedC0);
        nextRand(SeedC1);
        nextRand(SeedSize);
        nextRand(SeedLife);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", calcBoundBox__16tParticleEmitterR9tBoundBox);
#ifdef SKIP_ASM
// A box round every particle the emitter can make over its life: the spawn box (the random seeds are in [1, 2)),
// moved along each corner's path to the end of the longest life (the drag time capped at 2.7) and to each axis's
// turning point, where the drag curve stops the motion, when that comes first.
// 99.9%: retail reads NumParticles into v0 for the first of the three products with Xi and copies it to a2 for
// the other two; this reads it straight into a2. Everything else is the same.
void tParticleEmitter::calcBoundBox(tBoundBox& box)
{
    float lifeA = Life0 + LifeR;
    float lifeB = Life0 + LifeR * 2.0f;
    float life = lifeA > lifeB ? lifeA : lifeB;

    box.MinPoint = box.MaxPoint = Position + Xr0 + Xr1;
    box.add(Position + 2.0f * Xr0 + Xr1);
    box.add(Position + Xr0 + 2.0f * Xr1);
    box.add(Position + 2.0f * Xr0 + 2.0f * Xr1);
    int numParticles = NumParticles;
    box.add(Position + 2.0f * Xr0 + Xr1 + static_cast<float>(numParticles) * Xi);
    box.add(Position + Xr0 + 2.0f * Xr1 + static_cast<float>(numParticles) * Xi);
    box.add(Position + 2.0f * Xr0 + 2.0f * Xr1 + static_cast<float>(numParticles) * Xi);
    tBoundBox start = box;

    tBoundBox velocity;
    velocity.MinPoint = velocity.MaxPoint = V0 + Vr0 + Vr1 + Vr2;
    velocity.add(V0 + 2.0f * Vr0 + Vr1 + Vr2);
    velocity.add(V0 + Vr0 + 2.0f * Vr1 + Vr2);
    velocity.add(V0 + Vr0 + Vr1 + 2.0f * Vr2);
    velocity.add(V0 + 2.0f * Vr0 + 2.0f * Vr1 + Vr2);
    velocity.add(V0 + 2.0f * Vr0 + Vr1 + 2.0f * Vr2);
    velocity.add(V0 + Vr0 + 2.0f * Vr1 + 2.0f * Vr2);
    velocity.add(V0 + 2.0f * Vr0 + 2.0f * Vr1 + 2.0f * Vr2);

    float time = life < 2.7f ? life : 2.7f;
    t4Vector offsetMax = Force - velocity.MaxPoint;
    t4Vector offsetMin = Force - velocity.MinPoint;
    // Where each corner is at the end of the longest life, then at each axis's turning point; the drag curve
    // is t * (0.113 * t - 0.73).
    {
        float drag = time * (time * 0.113f + -0.73f);
        box.add(start.MinPoint + life * Force + offsetMax * drag);
        box.add(start.MinPoint + life * Force + offsetMin * drag);
        box.add(start.MaxPoint + life * Force + offsetMax * drag);
        box.add(start.MaxPoint + life * Force + offsetMin * drag);
    }

    float turnX0 = (Force.x() / (velocity.MinPoint.x() - Force.x()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnX1 = (Force.x() / (velocity.MaxPoint.x() - Force.x()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnY0 = (Force.y() / (velocity.MinPoint.y() - Force.y()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnY1 = (Force.y() / (velocity.MaxPoint.y() - Force.y()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnZ0 = (Force.z() / (velocity.MinPoint.z() - Force.z()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnZ1 = (Force.z() / (velocity.MaxPoint.z() - Force.z()) - -0.73f) * (1.0f / (2.0f * 0.113f));
    if (turnX0 > 0.0f) {
        turnX0 = turnX0 < 2.7f ? turnX0 : 2.7f;
        {
            float drag = turnX0 * (turnX0 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnX0 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnX0 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnX0 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnX0 * Force + offsetMin * drag);
        }
    }
    if (turnX1 > 0.0f) {
        turnX1 = turnX1 < 2.7f ? turnX1 : 2.7f;
        {
            float drag = turnX1 * (turnX1 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnX1 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnX1 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnX1 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnX1 * Force + offsetMin * drag);
        }
    }
    if (turnY0 > 0.0f) {
        turnY0 = turnY0 < 2.7f ? turnY0 : 2.7f;
        {
            float drag = turnY0 * (turnY0 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnY0 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnY0 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnY0 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnY0 * Force + offsetMin * drag);
        }
    }
    if (turnY1 > 0.0f) {
        turnY1 = turnY1 < 2.7f ? turnY1 : 2.7f;
        {
            float drag = turnY1 * (turnY1 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnY1 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnY1 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnY1 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnY1 * Force + offsetMin * drag);
        }
    }
    if (turnZ0 > 0.0f) {
        turnZ0 = turnZ0 < 2.7f ? turnZ0 : 2.7f;
        {
            float drag = turnZ0 * (turnZ0 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnZ0 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnZ0 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnZ0 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnZ0 * Force + offsetMin * drag);
        }
    }
    if (turnZ1 > 0.0f) {
        turnZ1 = turnZ1 < 2.7f ? turnZ1 : 2.7f;
        {
            float drag = turnZ1 * (turnZ1 * 0.113f + -0.73f);
            box.add(start.MinPoint + turnZ1 * Force + offsetMax * drag);
            box.add(start.MinPoint + turnZ1 * Force + offsetMin * drag);
            box.add(start.MaxPoint + turnZ1 * Force + offsetMax * drag);
            box.add(start.MaxPoint + turnZ1 * Force + offsetMin * drag);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", __11tNodeEffect);
#ifdef SKIP_ASM
tNodeEffect::tNodeEffect()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", func_001DFB38__11tNodeEffectRC8t4MatrixPC13tParticleData);
#ifdef SKIP_ASM
// Descriptive name: a matrix that must sit on a 16-byte boundary. Inferred: retail tests the matrix's address
// before it builds the vector for each of the seven products below (only the first test leaves an instruction).
static inline const t4Matrix& alignedMatrix(const t4Matrix& m)
{
    ASSERT((reinterpret_cast<int>(&m) & 0xF) == 0);
    return m;
}

// Sets the effect up from a particle effect's data, in the space of transform. A negative duration plays forever and
// starts at the longest life.
void tNodeEffect::func_001DFB38(const t4Matrix& transform, const tParticleData* data)
{
    TextureId = data->TextureId;
    BlendMode = data->BlendMode;
    float endTime = data->Duration < 0.0f ? data->Life + data->LifeR * 0.5f : data->Duration;
    // The effect lasts until its last particle dies.
    Unknown00 = data->Duration < 0.0f ? data->Duration : data->Duration + data->Life + data->LifeR * 0.5f;
    Emitter.init(data->NumParticles, data->NumBlur, endTime, data->BlurStep,
                 t4Vector(data->ForceX, data->ForceY, data->ForceZ, 0.0f), data->Damp);
    Emitter.setSize(data->Size - data->SizeR * 0.5f, data->Size + data->SizeR * 0.5f);
    Emitter.setLife(data->Life - data->LifeR * 0.5f, data->Life + data->LifeR * 0.5f);
    Emitter.randomize();
    Emitter.stopMotion();
    Emitter.Position = alignedMatrix(transform) * t4Vector(data->OffX, data->OffY, data->OffZ, 1.0f);
    Emitter.Xr0 = alignedMatrix(transform) * t4Vector(data->R0X, data->R0Y, data->R0Z, 0.0f);
    Emitter.Xr1 = alignedMatrix(transform) * t4Vector(data->R1X, data->R1Y, data->R1Z, 0.0f);
    Emitter.Position -= (Emitter.Xr0 + Emitter.Xr1) * 1.5f;
    Emitter.V0 = alignedMatrix(transform) * t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f) / data->Damp;
    Emitter.Vr0 = alignedMatrix(transform) * t4Vector(data->R0VX, data->R0VY, data->R0VZ, 0.0f) / data->Damp;
    Emitter.Vr1 = alignedMatrix(transform) * t4Vector(data->R1VX, data->R1VY, data->R1VZ, 0.0f) / data->Damp;
    Emitter.Vr2 = alignedMatrix(transform) * t4Vector(data->R2VX, data->R2VY, data->R2VZ, 0.0f) / data->Damp;
    Emitter.V0 -= (Emitter.Vr0 + Emitter.Vr1 + Emitter.Vr2) * 1.5f;
    Emitter.setColour(128.0f * t4Vector(data->StartColR, data->StartColG, data->StartColB, data->StartColA),
                      128.0f * t4Vector(data->EndColR, data->EndColG, data->EndColB, data->EndColA),
                      128.0f * t4Vector(data->R0R, data->R0G, data->R0B, data->R0A),
                      128.0f * t4Vector(data->R1R, data->R1G, data->R1B, data->R1A),
                      data->Life + data->LifeR * 0.5f);
    if (Unknown00 < 0.0f) {
        Emitter.setTime(endTime);
    } else {
        Emitter.setTime(0.0f);
    }
    Emitter.calcBoundBox(BoundBox);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", func_001E01A8__11tNodeEffectf);
#ifdef SKIP_ASM
// Sets how long the effect lasts; 0 stops the emitter without changing it.
void tNodeEffect::func_001E01A8(float duration)
{
    if (duration == 0.0f) {
        Emitter.setTime(0.0f);
    } else {
        Unknown00 = duration;
        Emitter.setTime(duration);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", _$_11tNodeEffect);
#ifdef SKIP_ASM
tNodeEffect::~tNodeEffect()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", func_001E0200__11tNodeEffect);
#ifdef SKIP_ASM
// Moves the particles on a sixtieth of a second; a negative duration never runs out.
void tNodeEffect::func_001E0200()
{
    if (Unknown00 == 0.0f) {
        return;
    }
    if (Unknown00 < 0.0f) {
        Emitter.stepContinous(1.0f / 60.0f);
    } else {
        Emitter.step(1.0f / 60.0f);
        Unknown00 -= 1.0f / 60.0f;
        if (Unknown00 < 0.0f) {
            Unknown00 = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", func_001E0298__11tNodeEffect);
#ifdef SKIP_ASM
// Draws the emitter unless its bounds are outside the view (SSX 3's cStaticEmitter::render).
void tNodeEffect::func_001E0298()
{
    if (D_00295E90.func_001BE110(BoundBox.MinPoint, BoundBox.MaxPoint) == 1) {
        return;
    }
    // The effect's blend mode as the graphics manager numbers them: 0 and 5 change places, and so do 1 and 3
    // (Tricky has a table of eleven here).
    int blendMode = bracket(0, BlendMode, 7);
    if (blendMode == 0) {
        blendMode = 5;
    } else if (blendMode == 5) {
        blendMode = 0;
    } else if (blendMode == 1) {
        blendMode = 3;
    } else if (blendMode == 3) {
        blendMode = 1;
    }
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED28(0, 0, 0.08f);
    D_00295E90.func_0011ED48(blendMode);
    D_00295E90.func_0011ECD8(
        reinterpret_cast<tGameParticleTextures*>(D_002852F8.getGame())->getParticleTexture(TextureId), 1);
    D_00295E90.func_0011ED88(Emitter);
    D_00295E90.func_0011ED28(0, 2, 0.08f);
    D_00295E90.func_0011ED38(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", writeToReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::writeToReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    values[0] = Unknown00;
    values[1] = Emitter.EndTime;
    data->write(reinterpret_cast<const char*>(values), sizeof(values));
}
#endif

INCLUDE_ASM("_Unknown/tu_001DC530", readFromReplayFrame__11tNodeEffectP14cBxReplayFrame);
#ifdef SKIP_ASM
void tNodeEffect::readFromReplayFrame(cBxReplayFrame* data)
{
    float values[2];
    data->read(reinterpret_cast<char*>(values), sizeof(values));
    Unknown00 = values[0];
    Emitter.EndTime = values[1];
}
#endif
