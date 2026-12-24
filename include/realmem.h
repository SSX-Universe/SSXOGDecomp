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

// The pool the game's own allocator hands blocks out of (D_00345E48, 0x1C0 bytes of its header unknown). Only the
// start and size of the pool's range are known.
struct tMemPool {
    /* 0x0 */ int Start;
    /* 0x4 */ int Size;
    /* 0x8 */ char Unknown08[0x1B8]; // the rest of the header; it also keeps this game's pools out of small data
};
extern struct tMemPool D_00345E48;

// Allocates from the pool (unnamed in the pool's header; 0x0023D3B0).
void* MemPool_Alloc(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);

// Returns a block to the pool (unnamed; 0x0023D420).
void func_0023D420(struct tMemPool* pool, void* block);

// This game (SSX 2000) has two pools where Tricky has one, each with its own allocation function, one function that
// frees into either, and REAL's allocator, free and fill under this game's addresses (all unnamed).
extern struct tMemPool D_00298590;
extern struct tMemPool D_0028AC20;
void* func_002107C8(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);
void* func_00210840(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);
void func_002108C0(struct tMemPool* pool, void* block);
void* func_0023A448(const char* name, int size, int flags); // Tricky's REAL__MEM_alloc
int func_0023A998(void* block); // Tricky's REAL__MEM_free
void func_0023BBD0(void* dest, unsigned int value, int size); // Tricky's MEM_fill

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

// Allocates from the game's pool (bit 0x40000000 of flags) or from REAL (the low 26 bits are its flags), and
// fills the block: with zeros if the sign bit of flags is set, otherwise with fill (0xDEADC0DE for `new`,
// 0xDEADC0ED for `new[]`), so uninitialised reads show up. Inline, as in retail.
inline void* gameAlloc(unsigned int size, const char* name, int flags, unsigned int fill)
{
    // This game's version: the first pool for bit 0x40000000, the second for either of the bits 0x0C000000.
    void* block;
    if (flags & 0x40000000) {
        block = func_002107C8(&D_00298590, size, flags, name, 0, 0);
    } else if (flags & 0x0C000000) {
        block = func_00210840(&D_0028AC20, size, flags, name, 0, 0);
    } else {
        block = func_0023A448(name, size, flags & 0x3FFFFFF);
    }
    if (block == 0) {
        // An allocation may only fail when the caller allowed it (the test survives from an assertion).
        ASSERT(flags & 0x20000000);
    } else if (flags & 0x80000000) {
        func_0023BBD0(block, 0, size);
    } else {
        func_0023BBD0(block, fill, size);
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
