#include "common.h"
#ifdef SKIP_ASM
#include "string.h"
#include "bxassert.h"
#include "realmem.h"

// Six pools that hand out 128-byte aligned blocks and are reset whole (descriptive names).
extern "C" {
extern int kPoolSizes[6]; // each pool's size
extern int gPoolUsed[6]; // what is used of it
static char* gBlockPools[6]; // the blocks
static char* gBlockPoolNext[6]; // where the next one goes
}
#include "_Unknown/tu_001EAE80.h"
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", resetMdfPool__Fi);
#ifdef SKIP_ASM
// Empties a pool.
void resetMdfPool(int pool)
{
    ASSERT(pool < 6);
    gPoolUsed[pool] = 0;
    gBlockPoolNext[pool] = reinterpret_cast<char*>((reinterpret_cast<int>(gBlockPools[pool]) + 0x7F) / 0x80 * 0x80);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", createMdfPools__Fv);
#ifdef SKIP_ASM
// Takes the memory of the six pools.
void createMdfPools()
{
    for (int i = 0; i < 6; i++) {
        gBlockPools[i] = new ("MdfPool", 0) char[kPoolSizes[i]];
        resetMdfPool(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", freeMdfPools__Fv);
#ifdef SKIP_ASM
// Gives it back.
void freeMdfPools()
{
    for (int i = 0; i < 6; i++) {
        delete gBlockPools[i];
        gBlockPools[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", allocFromMdfPool__FUii);
#ifdef SKIP_ASM
// Takes a block from a pool.
char* allocFromMdfPool(unsigned int pool, int size)
{
    ASSERT(pool < 6);
    int step = size / 0x80 * 0x80 + 0x80;
    gPoolUsed[pool] += step;
    ASSERT(gPoolUsed[pool] <= kPoolSizes[pool]);
    char* block = gBlockPoolNext[pool];
    gBlockPoolNext[pool] = block + step;
    return block;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", __16cBoarderTextures);
#ifdef SKIP_ASM
// A new table is empty.
cBoarderTextures::cBoarderTextures()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", _$_16cBoarderTextures);
#ifdef SKIP_ASM
// Empties the table; the textures stay with the graphics manager.
cBoarderTextures::~cBoarderTextures()
{
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", reset__16cBoarderTextures);
#ifdef SKIP_ASM
// Empties the table.
void cBoarderTextures::reset()
{
    NumTextures = 0;
    MEM_fill(TextureIds, -1, sizeof(TextureIds));
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// Each pool's size.
int kPoolSizes[6] = { 400000, 400000, 400000, 400000, 400000, 400000 };

int gPoolUsed[6] = { 0 };
#endif
