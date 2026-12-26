// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef REALMEM_H
#define REALMEM_H

// The flags of an allocation, in the low 16 bits: the class id, how to look for a free block, and what follows the data. A
// block keeps them in MEMBLOCK::type, and MEMCLASS::flags has the ones that all blocks of a class get. Descriptive names.
#define MEMF_CLASS 0xF
#define MEMF_FROMTOP 0x10      // from the highest free block down
#define MEMF_LARGEST 0x20      // the largest free block, not the first that is big enough
#define MEMF_CLASSALIGN 0x40   // aligned to MEMCLASS::align, not to its defaultalign
#define MEMF_NAME 0x100        // the block's name
#define MEMF_ENDMARK 0x200     // the mark "BEND", which checksentinel looks for

// Memory functions of EA's REAL library (plain C).
#ifdef __cplusplus
extern "C" {
#endif
int MEM_tailsize(int type);

// Allocates size bytes from the pool; name is the debug name for the memory tracker.
void* REAL__MEM_alloc(const char* name, int size, int flags);
int REAL__MEM_free(void* block);

// A pool the game's own allocator hands blocks out of: the data of cBlockMan (bx/blockman.h), declared here for
// the C callers. This game has two (0x00298590 and 0x0028AC20; Tricky has one, D_00345E48). Size 0x10, so the
// pools are not reached through $gp.
struct tMemPool {
    /* 0x0 */ int Start;
    /* 0x4 */ int Size;
    /* 0x8 */ struct tBlockGroup* Groups;
    /* 0xC */ int NumGroups;
};
extern struct tMemPool gMemPool; // descriptive name
extern struct tMemPool gBlockMan;

// Allocates from the pool (unnamed in the pool's header; 0x002107C8).
void* MemPool_Alloc(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);

// Returns a block to the pool (unnamed).
void MemPool_Free(struct tMemPool* pool, void* block);

// Allocates from the second pool (unnamed; flags 0x0C000000 choose it).
void* blockManAlloc(struct tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6);

// The size of an allocated block (unnamed; 0x0023B460. Tricky's is func_002CD9B0 above).
int MEM_size(void* data);
// Clears size bytes (unnamed; 0x0023B918).
void MEM_clear(void* dest, int size);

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
        block = MemPool_Alloc(&gMemPool, size, flags, name, 0, 0);
    } else if (flags & 0x0C000000) {
        block = blockManAlloc(&gBlockMan, size, flags, name, 0, 0);
    } else {
        block = REAL__MEM_alloc(name, size, flags & 0x3FFFFFF);
    }
    // An allocation may only fail when the caller allowed it (the test survives from an assertion).
    ASSERT(block != 0 || (flags & 0x20000000));
    if (block != 0) {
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

int MEM_largestunused(void);
extern "C" unsigned int MEM_checksum(const void* source, int size); // a checksum
extern "C" const char* MEM_name(void* data); // the block's debug name, or 0
extern "C" int MEM_initadr(void* memory, int size); // the heap
extern void* gDefaultHeap; // the memory the classes were set up in
extern "C" void MEM_shutdown(void);
extern "C" int func_0023B458(void);
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int minBlock, int alignment, int infosize,
                    int endmarks, int arg9, int names, int lock, int (*arg12)(void));
extern "C" int MEM_validaddress(const void* address, int size, int flags);

#endif /* REALMEM_H */
