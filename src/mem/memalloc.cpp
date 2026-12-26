#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"


// Called when no free block is large enough; returns 1 to try again (SSX 3's MEM_allocfailcallback).
extern int (*MEM_allocfailcallback)(const char* name, int size, int flags);
#endif

INCLUDE_ASM("mem/memalloc", REAL__MEM_alloc);
#ifdef SKIP_ASM
// Finds a free block (first fit, or with flag 0x20 the largest; flag 0x10 works from the top), places an aligned
// block in it and frees what is left over.
inline void* allocaligned(const char* name, int size, int align, int offset, int flags)
{
    MEMCLASS* mem = memclass[flags & MEMF_CLASS];
    char* result = 0;
    int retry = 0;
    int minsplit = 0x40; // the smallest left-over worth a free block

    if (size <= 0) {
        return 0;
    }
    do {
        retry = 0;
        if (mem->mutex) {
            takeThreadLock(mem->mutex);
        }
        int alignmask = mem->defaultalign - 1;
        int blockmask;
        if (align == 0) {
            if (flags & MEMF_CLASSALIGN) {
                blockmask = mem->align - 1;
            } else {
                blockmask = alignmask;
            }
        } else {
            blockmask = align - 1;
        }
        if (minsplit < mem->defaultalign) {
            minsplit = mem->defaultalign;
        }
        int info = MEM_infosize(name, flags);
        int header = blockmask + sizeof(MEMBLOCK);
        int length = size + info;
        int need = length + header;
        FREEBLOCK* head = &mem->freehead;
        FREEBLOCK* block;
        if (flags & MEMF_LARGEST) {
            int largest = need - 1;
            if (largest < 0) {
                largest = 0;
            }
            int top = flags & 0x10;
            FREEBLOCK* found = 0;
            if (!top) {
                FREEBLOCK* walk = head->nextfree;
                for (;;) {
                    if (largest < walk->size) {
                        if (walk->signature == MEMSIG_SENTINEL) {
                            break;
                        }
                        found = walk;
                        largest = found->size;
                    }
                    walk = walk->nextfree;
                }
            } else {
                FREEBLOCK* walk = head->prevfree;
                for (;;) {
                    if (largest < walk->size) {
                        if (walk->signature == MEMSIG_SENTINEL) {
                            break;
                        }
                        found = walk;
                        largest = found->size;
                    }
                    walk = walk->prevfree;
                }
            }
            block = found;
        } else {
            FREEBLOCK* walk = head;
            if (!(flags & MEMF_FROMTOP)) {
                do {
                    walk = walk->nextfree;
                } while (walk->size < need);
            } else {
                do {
                    walk = walk->prevfree;
                } while (walk->size < need);
            }
            block = walk->signature != MEMSIG_SENTINEL ? walk : 0;
        }
        if (block) {
            FREEBLOCK* prevfree = block->prevfree;
            FREEBLOCK* nextfree = block->nextfree;
            MEMBLOCK* rest = 0;
            int blocksize = block->size;
            prevfree->nextfree = nextfree;
            nextfree->prevfree = prevfree;
            block->type &= ~MEMTYPE_FREE;
            block->signature = MEMSIG_USED;
            MEMBLOCK save;
            save.next = block->next;
            save.prev = block->prev;
            if (flags & MEMF_FROMTOP) {
                result = reinterpret_cast<char*>(
                    ((reinterpret_cast<int>(block) + blocksize - length + offset) & ~blockmask) - offset);
                rest = reinterpret_cast<MEMBLOCK*>(block);
            } else {
                char* start = reinterpret_cast<char*>(block) + (blockmask + sizeof(MEMBLOCK));
                result = reinterpret_cast<char*>(((reinterpret_cast<int>(start) + offset) & ~blockmask) - offset);
            }
            // The block handed out reuses block, as in SSX 3.
            block = reinterpret_cast<FREEBLOCK*>(reinterpret_cast<MEMBLOCK*>(result) - 1);
            block->next = save.next;
            block->prev = save.prev;
            if (blocksize - need > minsplit) {
                if (flags & MEMF_FROMTOP) {
                    rest->next->prev = reinterpret_cast<MEMBLOCK*>(block);
                    block->next = rest->next;
                    block->prev = rest;
                    MEM_initblock(rest, 0, 0, 0, 0, rest->prev, reinterpret_cast<MEMBLOCK*>(block));
                    FREE_add(mem, rest);
                } else {
                    rest = reinterpret_cast<MEMBLOCK*>(
                        (reinterpret_cast<int>(result) + length + alignmask) & ~alignmask);
                    block->next->prev = rest;
                    block->prev->next = reinterpret_cast<MEMBLOCK*>(block);
                    MEM_initblock(rest, 0, 0, 0, 0, reinterpret_cast<MEMBLOCK*>(block), block->next);
                    FREE_add(mem, rest);
                    block->next = rest;
                }
            } else {
                block->next->prev = reinterpret_cast<MEMBLOCK*>(block);
                block->prev->next = reinterpret_cast<MEMBLOCK*>(block);
            }
            flags |= mem->flags & 0x700;
            if (!name) {
                flags &= ~MEMF_NAME;
            }
            MEM_initblock(reinterpret_cast<MEMBLOCK*>(result) - 1, name, size, mem->infosize, flags, block->prev,
                          block->next);
        } else if (MEM_allocfailcallback) {
            retry = MEM_allocfailcallback(name, size, flags);
        }
        if (mem->mutex) {
            releaseThreadLock(mem->mutex);
        }
    } while (retry == 1);
    return result;
}

// Retail has the aligned allocator inlined, with no alignment and no offset asked for.
extern "C" void* REAL__MEM_alloc(const char* name, int size, int flags)
{
    return allocaligned(name, size, 0, 0, flags);
}
#endif

INCLUDE_ASM("mem/memalloc", REAL__MEM_free);
#ifdef SKIP_ASM
// Joins the block with a free block before and after it, then puts the result in its class's free list. Returns 1.
extern "C" int REAL__MEM_free(void* data)
{
    if (data) {
        MEMCLASS* mem = memclass[static_cast<MEMBLOCK*>(data)[-1].type & MEMF_CLASS];
        if (mem->mutex) {
            takeThreadLock(mem->mutex);
        }
        MEMBLOCK* block = static_cast<MEMBLOCK*>(data) - 1;
        MEMBLOCK* prev = block->prev;
        MEMBLOCK* next = block->next;
        if (prev->type & MEMTYPE_FREE) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(prev);
            FREEBLOCK* before = free->prevfree;
            FREEBLOCK* after = free->nextfree;
            before->nextfree = after;
            after->prevfree = before;
            prev->type &= ~MEMTYPE_FREE;
            prev->signature = MEMSIG_USED;
            block = prev;
            prev = block->prev;
            block->next = next;
            prev->next = block;
            next->prev = block;
        }
        if (next->type & MEMTYPE_FREE) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(next);
            next->type &= ~MEMTYPE_FREE;
            next->signature = MEMSIG_USED;
            FREEBLOCK* before = free->prevfree;
            FREEBLOCK* after = free->nextfree;
            before->nextfree = after;
            after->prevfree = before;
            next = next->next;
            block->prev = prev;
            block->next = next;
            next->prev = block;
        }
        FREE_add(mem, block);
        if (mem->mutex) {
            releaseThreadLock(mem->mutex);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("mem/memalloc", MEM_allocnamed);
#ifdef SKIP_ASM
extern "C" void* MEM_allocnamed(const char* name, int size, int flags)
{
    return REAL__MEM_alloc(name, size, flags);
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int (*MEM_allocfailcallback)(const char* name, int size, int flags) = 0;
#endif
