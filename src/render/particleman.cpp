#include "common.h"
#ifdef SKIP_ASM
#include "render/graphicsman.h"
#include "realmem.h"
#endif
#ifdef SKIP_ASM
#include "realmem.h"
#include "bxassert.h"
#include "string.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "render/particleman.h"
#include "render/bxps2tex.h"
#include "render/graphicsman.h"
#include "ui/overlaycolours.h"
#include "math/vector2.h"
#include "bx/appman.h"
#include "main/game.h"
#include "visualfx/effectsloader.h"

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
// Returns -1 if all slots are taken. The rider's hands (ai/boarderrender.cpp) don't check for that and use it as
// an index.
int cParticleMan::addSlot(const tParticleSettings* settings)
{
    if (ActiveSlots >= MAX_PARTICLE_SLOTS) {
        return -1;
    }
    ActiveSlots++;
    int index = -1;
    int i;
    for (i = 0; i < MAX_PARTICLE_SLOTS; i++) {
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
tParticleSettings* cParticleMan::getSettings(int index)
{
    ASSERT(ActiveSlots);
    ASSERT(index >= 0 && index < 12);
    ASSERT(Slots[index].Active == 1);
    // Retail accepts 12 here, although addSlot only allocates indices 0 through 11.
    if (index < 0 || index > MAX_PARTICLE_SLOTS || !Slots[index].Active) {
        return 0;
    }
    return &Slots[index].Settings;
}
#endif

INCLUDE_ASM("render/particleman", removeSlot__12cParticleMani);
#ifdef SKIP_ASM
// Takes a slot's particles away and frees the slot.
int cParticleMan::removeSlot(int index)
{
    ASSERT(ActiveSlots);
    ASSERT(index >= 0 && index < 12);
    ASSERT(Slots[index].Active == 1);
    if (!ActiveSlots) {
        return 0;
    }
    if (!Slots[index].Active) {
        return 1;
    }
    if (Slots[index].Count) {
        ASSERT(Slots[index].Head);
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
// Moves an emitter to position, moves its particles on a tick, removes those whose time is up and makes new ones.
int cParticleMan::updateSlot(int index, const t4Vector& position, const t4Vector& velocity)
{
    ASSERT(ActiveSlots);
    ASSERT(index >= 0 && index < 12);
    ASSERT(Slots[index].Active == 1);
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
                ASSERT(slot->Head == particle);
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
        particle->SizeStep = (endSize - startSize) * step;
        particle->Size = startSize;
        particle->Prev = 0;
        particle->Next = slot->Head;
        if (slot->Head) {
            ASSERT(slot->Count > 0);
            slot->Head->Prev = particle;
        }
        slot->Head = particle;
        slot->Count++;
    }
    return 1;
}
#endif

INCLUDE_ASM("render/particleman", renderSlot__12cParticleMani);
#ifdef SKIP_ASM
// Draws an emitter: a glow at its position, then its particles.
int cParticleMan::renderSlot(int index)
{
    ASSERT(ActiveSlots);
    ASSERT(index >= 0 && index < 12);
    ASSERT(Slots[index].Active == 1);
    if (!ActiveSlots || !Slots[index].Active) {
        return 0;
    }
    tParticleSlot* slot = &Slots[index];
    tDynamicParticle* particle = slot->Head;
    gGraphicsMan.BoarderRenderSetTexture(gApplication.getGame()->EffectsLoader->Textures[28], 1);
    gGraphicsMan.DrawSprite(slot->Settings.Position, t2Vector(18.871937f, 18.871937f), t2Vector(0.0f, 0.0f),
                  t2Vector(0.5f, 0.5f),
                  tARGB(slot->Settings.Brightness * 1.6129689f + 0.37703115f, 0.9979741f, 0.998004f, 0.9905221f));
    gGraphicsMan.BoarderRenderSetTexture(slot->Settings.TextureId, 1);
    while (particle) {
        gGraphicsMan.DrawSprite(particle->Position, t2Vector(particle->Size, particle->Size), t2Vector(0.0f, 0.0f),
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
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.SetAlphaSort(2, 0);
        gGraphicsMan.SetPixelTest(0, 0, 0.08f);
        gGraphicsMan.SetDepthMask(1);
        for (int i = 0; i < MAX_PARTICLE_SLOTS; i++) {
            if (Slots[i].Active) {
                renderSlot(i);
            }
        }
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.SetPixelTest(0, 2, 0.08f);
        gGraphicsMan.SetDepthMask(0);
        gGraphicsMan.SetAlphaSort(0, 0);
    }
}
#endif

INCLUDE_ASM("render/particleman", _GLOBAL_$I$__12cParticleMani);


INCLUDE_ASM("render/particleman", particleManSetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void particleManSetTexture(cGraphicsMan*, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("render/particleman", particleManSetAlphaSort__FP12cGraphicsManii);
#ifdef SKIP_ASM
void particleManSetAlphaSort(cGraphicsMan*, int value, int value2)
{
    gPS2GraphicsMan.SetAlphaSort(value, value2);
}
#endif

INCLUDE_ASM("render/particleman", particleManSetPixelTest__FP12cGraphicsManiif);
#ifdef SKIP_ASM
void particleManSetPixelTest(cGraphicsMan*, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("render/particleman", particleManSetDepthMask__FP12cGraphicsMani);
#ifdef SKIP_ASM
void particleManSetDepthMask(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("render/particleman", particleManSetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void particleManSetBlendMode(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("render/particleman", particleManDrawSprite__FP12cGraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
void particleManDrawSprite(cGraphicsMan*, const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1, const tARGB& colour)
{
    gPS2GraphicsMan.DrawSprite(position, size, uv0, uv1, colour);
}
#endif

INCLUDE_ASM("render/particleman", particleManFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void particleManFreeBlock(void* block)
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
