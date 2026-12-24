#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
extern "C" char D_00000000[]; // the VU1 program, at the start of micro memory
extern "C" void func_001D39E8(void* list, unsigned long* start, unsigned long* end, int unknown);
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0468__14cUnknown2913B0RC16tParticleEmitter);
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
void cUnknown2913B0::func_001E0468(const tParticleEmitter& emitter)
{
    func_001CB238(6, 0);
    D_00295E90.func_0011ED08(2, 0);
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
    func_001D39E8(Unknown08, start, end, 0);
    D_00295E90.func_0011ED08(0, 0);
    func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0598__14cUnknown2913B0RC12tSnowBoxData);
#ifdef SKIP_ASM
// Tricky's cPS2GraphicsMan::RenderSnowBoxFlakes.
// 90%: as func_001E0468
void cUnknown2913B0::func_001E0598(const tSnowBoxData& data)
{
    func_001CB238(7, 0);
    D_00295E90.func_0011ED08(2, 0);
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
    func_001D39E8(Unknown08, start, end, 0);
    D_00295E90.func_0011ED08(0, 0);
    func_001CB238(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06C8__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
// This file's copy of the inline that passes SetTexture on.
void func_001E06C8(cUnknown295E90*, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06E8__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_001E06E8(cUnknown295E90*, int value, int value2)
{
    D_002913B0.func_001C5310(value, value2);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E06F8__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_001E06F8(cUnknown295E90*, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0708__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E0708(cUnknown295E90*, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0718__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_001E0718(cUnknown295E90*, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0728__FP14cUnknown295E90RC16tParticleEmitter);
#ifdef SKIP_ASM
void func_001E0728(cUnknown295E90*, const tParticleEmitter& emitter)
{
    D_002913B0.func_001E0468(emitter);
}
#endif

INCLUDE_ASM("_Unknown/tu_001E0468", func_001E0738__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001E0738(void* block)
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
