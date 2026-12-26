#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realmem.h"
extern int gHeapCheckError; // why the last heap check failed
#endif

INCLUDE_ASM("mem/memvalid", MEM_checkblock);
#ifdef SKIP_ASM
// Whether a free list link points at a block header.
static inline int checkfreelink(FREEBLOCK* block)
{
    int valid = 0;

    if (MEM_validaddress(block, sizeof(FREEBLOCK), 0)) {
        int signature = block->signature;
        if (signature == MEMSIG_FREE || signature == MEMSIG_SENTINEL) {
            valid = 1;
        } else {
            gHeapCheckError = 1;
        }
    } else {
        gHeapCheckError = 1;
    }
    return valid;
}

// Checks one block header: 0 when it is damaged, 2 for a block with no end mark, 1 otherwise.
extern "C" int MEM_checkblock(MEMBLOCK* block)
{
    int valid = 0;
    FREEBLOCK* free;

    if (block->signature == MEMSIG_SENTINEL) {
        if (block->type & MEMTYPE_SENTINEL) {
            valid = 2;
        } else {
            gHeapCheckError = 2;
        }
    } else if (block->signature == MEMSIG_FREE) {
        if (block->type & MEMTYPE_FREE) {
            free = reinterpret_cast<FREEBLOCK*>(block)->nextfree;
            valid = checkfreelink(free);
            if (valid) {
                free = reinterpret_cast<FREEBLOCK*>(block)->prevfree;
                valid = checkfreelink(free);
            }
        }
    } else if (block->signature == MEMSIG_BLOCK) {
        if (block->type & MEMF_ENDMARK) {
            if (getm(reinterpret_cast<char*>(block) + (block->size + sizeof(MEMBLOCK)), 4) == 0x42454E44) {
                valid = 1;
            } else {
                gHeapCheckError = 3;
            }
        } else {
            valid = 2;
        }
    } else {
        gHeapCheckError = 4;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", MEM_validateclass);
#ifdef SKIP_ASM
// Whether a block's neighbours (a free block's list neighbours) link back to it.
static inline int checklinks(MEMBLOCK* block)
{
    int valid = 0;

    if (block->signature == MEMSIG_SENTINEL) {
        if (block->type & MEMTYPE_SENTINEL) {
            valid = 2;
        } else {
            gHeapCheckError = 2;
        }
    } else if (block->signature == MEMSIG_FREE) {
        if (block->type & MEMTYPE_FREE) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            valid = free->nextfree->prevfree == free && free->prevfree->nextfree == free;
            if (!valid) {
                gHeapCheckError = 5;
            }
        }
    } else if (block->signature == MEMSIG_BLOCK) {
        valid = block->next->prev == block && block->prev->next == block;
        if (!valid) {
            gHeapCheckError = 5;
        }
    } else {
        gHeapCheckError = 4;
    }
    return valid;
}

// Whether the free list leads back to its head in both directions.
static inline int checkfreelist(FREEBLOCK* block)
{
    int valid = 0;
    FREEBLOCK* head = block;

    do {
        block = block->nextfree;
    } while (block->signature == MEMSIG_FREE && (block->type & MEMTYPE_FREE));
    if (block->signature == MEMSIG_SENTINEL) {
        do {
            block = block->prevfree;
        } while (block->signature == MEMSIG_FREE && (block->type & MEMTYPE_FREE));
        valid = block == head;
    }
    if (!valid) {
        gHeapCheckError = 6;
    }
    return valid;
}

// Walks a class's blocks and free list; 0 when something doesn't link up.
extern "C" int MEM_validateclass(int classID)
{
    MEMCLASS* mem = memclass[classID & MEMF_CLASS];
    int valid;

    if (mem->mutex) {
        takeThreadLock(mem->mutex);
    }
    MEMBLOCK* block = static_cast<MEMBLOCK*>(mem->bottomblock);
    do {
        valid = 0;
        if (MEM_checkblock(block) && checklinks(block)) {
            valid = 1;
        }
        if (valid) {
            block = block->next;
        }
    } while (block && valid);
    if (valid) {
        valid = checkfreelist(&mem->freehead);
    }
    if (mem->mutex) {
        releaseThreadLock(mem->mutex);
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", MEM_validate);
#ifdef SKIP_ASM
// Checks every class.
extern "C" int MEM_validate(void)
{
    int ok = 1;

    for (int i = 0; i < 16 && ok; i++) {
        if (memclass[i] != 0) {
            ok = MEM_validateclass(i);
        }
    }
    return ok;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gHeapCheckError = 0;
#endif
