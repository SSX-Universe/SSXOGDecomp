// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef REALMEM_H
#define REALMEM_H

// Memory functions of EA's REAL library (plain C).
#ifdef __cplusplus
extern "C" {
#endif
int func_002CE2C0(const void* data, int size, int flags);
int func_002CD790(void);
int MEM_tailsize(int type);
int func_002CD9B0(void* data);
int func_002CDA10(void* data);

// Allocates size bytes from the pool; name is the debug name for the memory tracker.
void* REAL__MEM_alloc(const char* name, int size, int flags);
int REAL__MEM_free(void* block);

// A pool the game's own allocator hands blocks out of. Only the start and size of the pool's range are known.
// This game has two (0x00298590 and 0x0028AC20; Tricky has one, D_00345E48). The header is longer than these
// two words (Tricky's notes say 0x1C0 bytes): it must be over 8 bytes here, since retail doesn't reach the
// pools through $gp.
struct tMemPool {
    /* 0x0 */ int Start;
    /* 0x4 */ int Size;
    /* 0x8 */ char Unknown08[0x1B8]; // the rest of the header; it also keeps this game's pools out of small data
};
extern struct tMemPool D_00298590;
extern struct tMemPool D_0028AC20;

// Allocates from the pool (unnamed in the pool's header; 0x002107C8).
void* MemPool_Alloc(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);

// The size of an allocated block (unnamed; 0x0023B460. Tricky's is func_002CD9B0 above).
int func_0023B460(void* data);
// Clears size bytes (unnamed; 0x0023B918).
void func_0023B918(void* dest, int size);

// Allocates from the second pool (unnamed; 0x00210840, the same arguments).
void* func_00210840(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);

// Returns a block to the pool (unnamed).
void func_002108C0(struct tMemPool* pool, void* block);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "string.h"
#include "bxassert.h"

// Whether the block lies in the pool.
// Descriptive name: isInPool.
static inline int isInPool(const tMemPool* pool, const void* block)
{
    int offset = reinterpret_cast<int>(block) - pool->Start;
    return offset > 0 && offset < pool->Size;
}

// Allocates from the game's first pool (bit 0x40000000 of flags), its second pool (either of the bits 0x0C000000:
// with constant flags the test folds away, bx/asyncbigfile passes its caller's flags and has it) or from REAL (the
// low 26 bits are its flags), and fills the block: with zeros if the sign bit of flags is set, otherwise with fill
// (0xDEADC0DE for `new`, 0xDEADC0ED for `new[]`), so uninitialised reads show up. Running out is only allowed
// with bit 0x20000000. Inline, as in retail.
inline void* gameAlloc(unsigned int size, const char* name, int flags, unsigned int fill)
{
    void* block;
    if (flags & 0x40000000) {
        block = MemPool_Alloc(&D_00298590, size, flags, name, 0, 0);
    } else if (flags & 0x0C000000) {
        block = func_00210840(&D_0028AC20, size, flags, name, 0, 0);
    } else {
        block = REAL__MEM_alloc(name, size, flags & 0x3FFFFFF);
    }
    if (block == 0) {
        ASSERT(flags & 0x20000000);
    } else {
        if (flags & 0x80000000) {
            MEM_fill(block, 0, size);
        } else {
            MEM_fill(block, fill, size);
        }
    }
    return block;
}

inline void* operator new(unsigned int size, const char* name, int flags)
{
    return gameAlloc(size, name, flags, 0xDEADC0DE);
}

inline void* operator new[](unsigned int size, const char* name, int flags)
{
    return gameAlloc(size, name, flags, 0xDEADC0ED);
}
#endif

#endif /* REALMEM_H */
