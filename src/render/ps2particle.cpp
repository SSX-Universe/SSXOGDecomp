#include "common.h"
#ifdef SKIP_ASM
#include "render/graphicsman.h"
#include "render/bxps2tex.h"
extern "C" char Vu1DrawParticles[]; // the VU1 programs' starts, by their addresses in micro memory
extern "C" char Vu1DrawSnowBox[];
#include "realmem.h"
#endif

INCLUDE_ASM("render/ps2particle", RenderParticleEmitter__15cPS2GraphicsManRC16tParticleEmitter);
#ifdef SKIP_ASM
// Descriptive name: copies count quadwords into the packet.
static inline void copyQuadwords(unsigned long*& dst, const unsigned long* src, int count)
{
    for (int i = count - 1; i != -1; i--) {
        *dst++ = *src++;
        *dst++ = *src++;
    }
}

// Tricky's cPS2GraphicsMan::RenderParticleEmitter: sends the emitter to VU1 and runs the particle program.
void cPS2GraphicsMan::RenderParticleEmitter(const tParticleEmitter& emitter)
{
    SetVu1Program(6, 0);
    gGraphicsMan.SetAlphaSort(2, 0);
    unsigned long** vifPtr = &VifPtr;
    unsigned long* start = *vifPtr;
    start[0] = 0x10000017;
    start[1] = 0;
    start[2] = 0;
    start[3] = 0x6C14800000000000;
    *vifPtr += 4;
    copyQuadwords(*vifPtr, reinterpret_cast<const unsigned long*>(&emitter), 20);
    *(*vifPtr)++ = 0;
    *(*vifPtr)++ = static_cast<unsigned long>((reinterpret_cast<unsigned int>(Vu1DrawParticles) >> 3) | 0x14000000) << 32;
    *(*vifPtr)++ = 0x1300000000000000;
    *(*vifPtr)++ = 0;
    unsigned long* end = *vifPtr;
    *vifPtr += 2;
    mDrawStateMan->AddDMA(start, end, 0);
    gGraphicsMan.SetAlphaSort(0, 0);
    SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("render/ps2particle", RenderSnowBoxFlakes__15cPS2GraphicsManRC12tSnowBoxData);
#ifdef SKIP_ASM
// Tricky's cPS2GraphicsMan::RenderSnowBoxFlakes.
void cPS2GraphicsMan::RenderSnowBoxFlakes(const tSnowBoxData& data)
{
    SetVu1Program(7, 0);
    gGraphicsMan.SetAlphaSort(2, 0);
    unsigned long** vifPtr = &VifPtr;
    unsigned long* start = *vifPtr;
    start[0] = 0x1000000C;
    start[1] = 0;
    start[2] = 0;
    start[3] = 0x6C09800000000000;
    *vifPtr += 4;
    copyQuadwords(*vifPtr, reinterpret_cast<const unsigned long*>(&data), 9);
    *(*vifPtr)++ = 0;
    *(*vifPtr)++ = static_cast<unsigned long>((reinterpret_cast<unsigned int>(Vu1DrawSnowBox) >> 3) | 0x14000000) << 32;
    *(*vifPtr)++ = 0x1300000000000000;
    *(*vifPtr)++ = 0;
    unsigned long* end = *vifPtr;
    *vifPtr += 2;
    mDrawStateMan->AddDMA(start, end, 0);
    gGraphicsMan.SetAlphaSort(0, 0);
    SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("render/ps2particle", particleSetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void particleSetTexture(cGraphicsMan*, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("render/ps2particle", particleSetAlphaSort__FP12cGraphicsManii);
#ifdef SKIP_ASM
void particleSetAlphaSort(cGraphicsMan*, int value, int value2)
{
    gPS2GraphicsMan.SetAlphaSort(value, value2);
}
#endif

INCLUDE_ASM("render/ps2particle", particleSetPixelTest__FP12cGraphicsManiif);
#ifdef SKIP_ASM
void particleSetPixelTest(cGraphicsMan*, int value, int value2, float f)
{
    gPS2GraphicsMan.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("render/ps2particle", particleSetDepthMask__FP12cGraphicsMani);
#ifdef SKIP_ASM
void particleSetDepthMask(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("render/ps2particle", particleSetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void particleSetBlendMode(cGraphicsMan*, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("render/ps2particle", particleRenderEmitter__FP12cGraphicsManRC16tParticleEmitter);
#ifdef SKIP_ASM
void particleRenderEmitter(cGraphicsMan*, const tParticleEmitter& emitter)
{
    gPS2GraphicsMan.RenderParticleEmitter(emitter);
}
#endif

INCLUDE_ASM("render/ps2particle", particleFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void particleFreeBlock(void* block)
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
