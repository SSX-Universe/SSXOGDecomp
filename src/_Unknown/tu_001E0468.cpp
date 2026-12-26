#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
#include "render/bxps2tex.h"
extern "C" char Vu1DrawParticles[]; // the VU1 programs' starts, by their addresses in micro memory
extern "C" char Vu1DrawSnowBox[];
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", RenderParticleEmitter__15cPS2GraphicsManRC16tParticleEmitter);
#ifdef SKIP_ASM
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
    D_00295E90.SetAlphaSort(2, 0);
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
    D_00295E90.SetAlphaSort(0, 0);
    SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", RenderSnowBoxFlakes__15cPS2GraphicsManRC12tSnowBoxData);
#ifdef SKIP_ASM
// Tricky's cPS2GraphicsMan::RenderSnowBoxFlakes.
void cPS2GraphicsMan::RenderSnowBoxFlakes(const tSnowBoxData& data)
{
    SetVu1Program(7, 0);
    D_00295E90.SetAlphaSort(2, 0);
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
    D_00295E90.SetAlphaSort(0, 0);
    SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06C8__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E06C8(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06E8__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_001E06E8(cUnknown295E90*, int value, int value2)
{
    D_002913B0.SetAlphaSort(value, value2);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06F8__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E06F8(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.SetPixelTest(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0708__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E0708(cUnknown295E90*, int value)
{
    D_002913B0.SetDepthMask(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0718__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E0718(cUnknown295E90*, int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0728__FP14cUnknown295E90RC16tParticleEmitter);
#ifdef SKIP_ASM
void func_001E0728(cUnknown295E90*, const tParticleEmitter& emitter)
{
    D_002913B0.RenderParticleEmitter(emitter);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0738__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E0738(void* block)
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
