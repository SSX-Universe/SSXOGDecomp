#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
#include "render/bxps2tex.h"
extern "C" char D_00000000[]; // the VU1 program, at the start of micro memory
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
// 90%: retail keeps the address of VifPtr in a register and orders the packet header's stores otherwise
void cPS2GraphicsMan::RenderParticleEmitter(const tParticleEmitter& emitter)
{
    SetVu1Program(6, 0);
    D_00295E90.SetAlphaSort(2, 0);
    unsigned long* start = VifPtr;
    VifPtr += 4;
    start[0] = 0x10000017;
    start[1] = 0;
    start[2] = 0;
    start[3] = 0x6C14800000000000;
    copyQuadwords(VifPtr, reinterpret_cast<const unsigned long*>(&emitter), 20);
    *VifPtr++ = 0;
    *VifPtr++ = static_cast<unsigned long>((reinterpret_cast<unsigned int>(D_00000000) >> 3) | 0x14000000) << 32;
    *VifPtr++ = 0x1300000000000000;
    *VifPtr++ = 0;
    unsigned long* end = VifPtr;
    VifPtr += 2;
    mDrawStateMan->AddDMA(start, end, 0);
    D_00295E90.SetAlphaSort(0, 0);
    SetVu1Program(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", RenderSnowBoxFlakes__15cPS2GraphicsManRC12tSnowBoxData);
#ifdef SKIP_ASM
// Tricky's cPS2GraphicsMan::RenderSnowBoxFlakes.
// 92.4%: as RenderParticleEmitter
void cPS2GraphicsMan::RenderSnowBoxFlakes(const tSnowBoxData& data)
{
    SetVu1Program(7, 0);
    D_00295E90.SetAlphaSort(2, 0);
    unsigned long* start = VifPtr;
    VifPtr += 4;
    start[0] = 0x1000000C;
    start[1] = 0;
    start[2] = 0;
    start[3] = 0x6C09800000000000;
    copyQuadwords(VifPtr, reinterpret_cast<const unsigned long*>(&data), 9);
    *VifPtr++ = 0;
    *VifPtr++ = static_cast<unsigned long>((reinterpret_cast<unsigned int>(D_00000000) >> 3) | 0x14000000) << 32;
    *VifPtr++ = 0x1300000000000000;
    *VifPtr++ = 0;
    unsigned long* end = VifPtr;
    VifPtr += 2;
    mDrawStateMan->AddDMA(start, end, 0);
    ASSERT(this);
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
