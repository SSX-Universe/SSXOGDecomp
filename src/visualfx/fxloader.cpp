#include "common.h"
#ifdef SKIP_ASM
#include "render/unknown295e90.h"
#include "string.h"

extern "C" void REAL__MEM_free(void* block);
extern "C" void* func_00237408(const char* file, int flags); // opens a shape file
extern "C" SHAPE* func_0023BFF0(void* file, const char* name);

// One of the particle textures: the shape's name and how it is added.
struct tParticleTexture {
    char Name[8];
    int Flags;
};
extern tParticleTexture kParticleTextures[34];

// The particle textures (placeholder name after its constructor's address).
class cUnknown1D7CE8 {
public:
    cUnknown1D7CE8();

    int Textures[34];
};
#endif

INCLUDE_ASM("visualfx/fxloader", __14cUnknown1D7CE8);
#ifdef SKIP_ASM
cUnknown1D7CE8::cUnknown1D7CE8()
{
    void* file = func_00237408("data/textures/particle.ssh", 0x10);
    for (int i = 0; i < 34; i++) {
        Textures[i] = D_00295E90.func_001BE538(func_0023BFF0(file, kParticleTextures[i].Name), kParticleTextures[i].Name,
                                               kParticleTextures[i].Flags);
    }
    REAL__MEM_free(file);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The particle system's pictures.
tParticleTexture kParticleTextures[34] = {
    { "part", 0 }, { "snfl", 0 }, { "clod", 0 }, { "spry", 0 }, { "halo", 0 }, { "brk1", 0 }, { "brk2", 0 },
    { "brk3", 0 }, { "ndl1", 0 }, { "ndl2", 0 }, { "swd1", 0 }, { "swd2", 0 }, { "swp1", 0 }, { "swp2", 0 },
    { "cnf1", 0 }, { "cnf2", 0 }, { "blb1", 0 }, { "blb2", 0 }, { "str1", 0 }, { "str2", 0 }, { "str3", 0 },
    { "nois", 0 }, { "strk", 0 }, { "tral", 0 }, { "ex06", 0 }, { "ex07", 0 }, { "ex08", 0 }, { "ex09", 0 },
    { "lens", 0 }, { "blnk", 0 }, { "mip1", 2 }, { "mip1", 1 }, { "mip2", 1 }, { "beam", 0 },
};
#endif
