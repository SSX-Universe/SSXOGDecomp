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

INCLUDE_ASM("_Unknown/tu_001D7CE8", __14cUnknown1D7CE8);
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
