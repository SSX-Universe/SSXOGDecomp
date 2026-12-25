#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
#include "realmem.h"
#endif
#ifdef SKIP_ASM
#include "realmem.h"
#include "bxassert.h"
#include "string.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "render/particleman.h"
#include "render/unknown295e90.h"
#include "ui/overlaycolours.h"
#include "math/vector2.h"
#include "bx/appman.h"
#include "main/game.h"

// A colour with float components, alpha first (descriptive name).
struct tARGB {
    tARGB(float a, float r, float g, float b) : A(a), R(r), G(g), B(b) {}
    float A;
    float R;
    float G;
    float B;
};
// What the game holds at 0x7C: only the texture the emitters' glow uses (descriptive names).
struct tParticleTextures {
    char Unknown00[0x70];
    int Glow;
};
struct tParticleGame {
    char Unknown00[0x7C];
    tParticleTextures* Textures;
};
#endif

INCLUDE_ASM("render/particleman", __12cParticleMani);
#ifdef SKIP_ASM
cParticleMan::cParticleMan(int bucket) : cBxObjNode(bucket)
{
    ActiveSlots = 0;
    int i;
    for (i = 11; i >= 0; i--) {
        Slots[i].Active = 0;
    }
    tDynamicParticle* pool = new ("dynamic particles", 0) tDynamicParticle[500];
    Pool = pool;
    FreeCount = 500;
    FreeList = pool;
    UsedCount = 0;
    pool[0].Prev = 0;
    for (i = 0; i < 499; i++) {
        pool[i].Next = &pool[i + 1];
        pool[i + 1].Prev = &pool[i];
    }
    pool[499].Next = 0;
}
#endif

INCLUDE_ASM("render/particleman", _$_12cParticleMan);
#ifdef SKIP_ASM
cParticleMan::~cParticleMan()
{
    ASSERT(FreeCount + UsedCount == 500);
    ActiveSlots = 0;
    tDynamicParticle* pool = Pool;
    int i;
    for (i = 11; i >= 0; i--) {
        Slots[i].Active = 0;
    }
    if (pool) {
        delete[] pool;
    }
    Pool = 0;
}
#endif

INCLUDE_ASM("render/particleman", allocParticle__12cParticleMan);
#ifdef SKIP_ASM
tDynamicParticle* cParticleMan::allocParticle()
{
    if (!FreeCount) {
        return 0;
    }
    tDynamicParticle* particle = FreeList;
    FreeList = FreeList->Next;
    if (FreeList != 0) {
        FreeList->Prev = 0;
    }
    FreeCount--;
    UsedCount++;
    return particle;
}
#endif

INCLUDE_ASM("render/particleman", freeParticle__12cParticleManP16tDynamicParticle);
#ifdef SKIP_ASM
int cParticleMan::freeParticle(tDynamicParticle* particle)
{
    ASSERT(FreeCount < 500);
    if (FreeList) {
        particle->Next = FreeList;
        FreeList->Prev = particle;
    } else {
        particle->Next = 0;
    }
    particle->Prev = 0;
    FreeList = particle;
    FreeCount++;
    UsedCount--;
    return 1;
}
#endif

INCLUDE_ASM("render/particleman", addSlot__12cParticleManPC17tParticleSettings);
#ifdef SKIP_ASM
int cParticleMan::addSlot(const tParticleSettings* settings)
{
    if (ActiveSlots >= 12) {
        return -1;
    }
    ActiveSlots++;
    int index = -1;
    int i;
    for (i = 0; i < 12; i++) {
        if (!Slots[i].Active) {
            index = i;
            break;
        }
    }
    tParticleSlot* slot = &Slots[i];
    slot->Active = 1;
    slot->Count = 0;
    slot->Head = 0;
    MEM_copy(&slot->Settings, settings, sizeof(tParticleSettings));
    return index;
}
#endif

INCLUDE_ASM("render/particleman", getSettings__12cParticleMani);
#ifdef SKIP_ASM
// 58.8%: checked against the assembly; the behaviour is the same; retail computes the slot and reads ActiveSlots
// before the range test.
tParticleSettings* cParticleMan::getSettings(int index)
{
    ASSERT(ActiveSlots);
    ASSERT(static_cast<unsigned int>(index) < 12);
    // Retail accepts 12 here, although addSlot only allocates indices 0 through 11.
    if (index < 0 || index > 12 || !Slots[index].Active) {
        return 0;
    }
    return &Slots[index].Settings;
}
#endif

INCLUDE_ASM("render/particleman", func_001E0AE8__12cParticleMani);
#ifdef SKIP_ASM
// 87.2%: checked against the assembly; the behaviour is the same; retail reads the slot through this plus the index
// times the size, ours through a pointer to the slot.
static inline bool checkIndex(int index)
{
    ASSERT(static_cast<unsigned int>(index) < 12);
    return true;
}
int cParticleMan::func_001E0AE8(int index)
{
    int active = ActiveSlots;
    ASSERT(active);
    ASSERT(checkIndex(index));
    tParticleSlot* slot = &Slots[index];
    if (!active) {
        return 0;
    }
    if (!slot->Active) {
        return 1;
    }
    if (Slots[index].Count) {
        tDynamicParticle* particle = Slots[index].Head;
        while (particle) {
            tDynamicParticle* next = particle->Next;
            freeParticle(particle);
            particle = next;
        }
        Slots[index].Count = 0;
        Slots[index].Head = 0;
    }
    ActiveSlots--;
    Slots[index].Active = 0;
    return 1;
}
#endif

INCLUDE_ASM("render/particleman", updateSlot__12cParticleManiRC8t4VectorT2);
#ifdef SKIP_ASM
// 96.7%: checked against the assembly; the behaviour is the same; retail computes the slot and reads ActiveSlots
// before the range test, and two stores of the new particle are in another order; agrees with retail when run (300 trials, 100% covered).
// Moves an emitter to position, moves its particles on a tick, removes those whose time is up and makes new ones.
int cParticleMan::updateSlot(int index, const t4Vector& position, const t4Vector& velocity)
{
    ASSERT(index < 12);
    if (!ActiveSlots || !Slots[index].Active) {
        return 0;
    }
    tParticleSlot* slot = &Slots[index];
    tParticleSettings* settings = &slot->Settings;
    slot->Settings.LastPosition = slot->Settings.Position;
    slot->Settings.Position = position;
    settings->Position.Vector.W = 1.0f;
    slot->Settings.Velocity = velocity + 0.14930607f * (position - slot->Settings.LastPosition - velocity);
    settings->Velocity.Vector.W = 1.0f;
    tDynamicParticle* particle = slot->Head;
    while (particle) {
        if (particle->Life == 0) {
            if (!particle->Prev) {
                if (particle->Next) {
                    particle->Next->Prev = 0;
                }
                slot->Head = particle->Next;
            } else if (!particle->Next) {
                particle->Prev->Next = 0;
            } else {
                particle->Prev->Next = particle->Next;
                particle->Next->Prev = particle->Prev;
            }
            // Retail goes on to move the freed particle and to follow its Next, and leaves Count as it was.
            freeParticle(particle);
        }
        particle->Colour += particle->ColourStep;
        particle->Size += particle->SizeStep;
        particle->LastPosition = particle->Position;
        particle->Velocity = particle->Velocity * slot->Settings.Damp;
        particle->Position += particle->Velocity + slot->Settings.Force;
        particle->Position.Vector.W = 1.0f;
        particle->Life--;
        particle = particle->Next;
    }
    float amount = settings->Count + settings->CountR * frand(-1.0f, 1.0f) + settings->CountRest;
    int count = static_cast<int>(amount);
    settings->CountRest = amount - static_cast<float>(count);
    for (int i = 0; i < count; i++) {
        int life = settings->Life + static_cast<int>(settings->LifeR * frand(-1.0f, 1.0f));
        float startSize = settings->StartSize + settings->StartSizeR * frand(-1.0f, 1.0f);
        // Taken here to keep the order of the random numbers.
        float endSize = settings->EndSize + settings->EndSizeR * frand(-1.0f, 1.0f);
        t4Vector startColour;
        t4Vector endColour;
        startColour = settings->StartColour + settings->StartColourR * frand(-1.0f, 1.0f);
        endColour = settings->EndColour + settings->EndColourR * frand(-1.0f, 1.0f);
        particle = allocParticle();
        if (!particle) {
            return 1;
        }
        particle->Life = life;
        float step = 1.0f / static_cast<float>(life);
        particle->Colour = startColour;
        particle->StartColour = startColour;
        particle->ColourStep = (endColour - startColour) * step;
        particle->Velocity = settings->Velocity;
        particle->Position = settings->Position;
        particle->LastPosition = settings->Position;
        particle->Prev = 0;
        particle->SizeStep = (endSize - startSize) * step;
        particle->Size = startSize;
        particle->Next = slot->Head;
        if (slot->Head) {
            slot->Head->Prev = particle;
        }
        slot->Head = particle;
        slot->Count++;
    }
    return 1;
}
#endif

INCLUDE_ASM("render/particleman", func_001E10C8__12cParticleMani);
#ifdef SKIP_ASM
// 96.6%: checked against the assembly; the behaviour is the same; retail computes the slot and reads ActiveSlots
// before the range test.
// Draws an emitter: a glow at its position, then its particles.
int cParticleMan::func_001E10C8(int index)
{
    ASSERT(index < 12);
    if (!ActiveSlots || !Slots[index].Active) {
        return 0;
    }
    tParticleSlot* slot = &Slots[index];
    tDynamicParticle* particle = slot->Head;
    D_00295E90.func_0011ECD8(reinterpret_cast<tParticleGame*>(D_002852F8.getGame())->Textures->Glow, 1);
    D_00295E90.func_0011ED78(slot->Settings.Position, t2Vector(18.871937f, 18.871937f), t2Vector(0.0f, 0.0f),
                  t2Vector(0.5f, 0.5f),
                  tARGB(slot->Settings.Brightness * 1.6129689f + 0.37703115f, 0.9979741f, 0.998004f, 0.9905221f));
    D_00295E90.func_0011ECD8(slot->Settings.TextureId, 1);
    while (particle) {
        D_00295E90.func_0011ED78(particle->Position, t2Vector(particle->Size, particle->Size), t2Vector(0.0f, 0.0f),
                      t2Vector(1.0f, 1.0f),
                      tARGB(particle->Colour.Vector.X, particle->Colour.Vector.Y, particle->Colour.Vector.Z,
                            particle->Colour.Vector.W));
        particle = particle->Next;
    }
    return 1;
}
#endif

INCLUDE_ASM("render/particleman", update__12cParticleMan);
#ifdef SKIP_ASM
void cParticleMan::update()
{
}
#endif

INCLUDE_ASM("render/particleman", render__12cParticleMan);
#ifdef SKIP_ASM
void cParticleMan::render()
{
    if (ActiveSlots) {
        D_00295E90.func_0011ED48(GM_BLEND_ALPHA);
        D_00295E90.func_0011ED08(2, 0);
        D_00295E90.func_0011ED28(0, 0, 0.08f);
        D_00295E90.func_0011ED38(1);
        for (int i = 0; i < 12; i++) {
            if (Slots[i].Active) {
                func_001E10C8(i);
            }
        }
        D_00295E90.func_0011ED48(GM_BLEND_ALPHA);
        D_00295E90.func_0011ED28(0, 2, 0.08f);
        D_00295E90.func_0011ED38(0);
        D_00295E90.func_0011ED08(0, 0);
    }
}
#endif

INCLUDE_ASM("render/particleman", _GLOBAL_$I$__12cParticleMani);


INCLUDE_ASM("render/particleman", func_001E13E8__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E13E8(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("render/particleman", func_001E1408__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_001E1408(cUnknown295E90*, int value, int value2)
{
    D_002913B0.func_001C5310(value, value2);
}
#endif

INCLUDE_ASM("render/particleman", func_001E1418__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E1418(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("render/particleman", func_001E1428__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E1428(cUnknown295E90*, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("render/particleman", func_001E1438__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E1438(cUnknown295E90*, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("render/particleman", func_001E1448__FP14cUnknown295E90RC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
void func_001E1448(cUnknown295E90*, const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1, const tARGB& colour)
{
    D_002913B0.func_001CA890(position, size, uv0, uv1, colour);
}
#endif

INCLUDE_ASM("render/particleman", func_001E1458__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E1458(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
