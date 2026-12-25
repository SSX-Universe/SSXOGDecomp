#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
extern int gHeapCheckError; // why the last heap check failed
extern "C" {
int MEM_validaddress(const void* address, int size, int flags);
int getm(const void* data, int bytes);
}
#endif

INCLUDE_ASM("mem/memvalid", MEM_checkblock);
#ifdef SKIP_ASM
// Whether a free list link points at a block header.
static inline int checkfreelink(FREEBLOCK* block)
{
    int valid = 0;

    if (MEM_validaddress(block, sizeof(FREEBLOCK), 0) &&
        (block->signature == 0x4246 || block->signature == 0x4253)) {
        valid = 1;
    } else {
        gHeapCheckError = 1;
    }
    return valid;
}

// 93%: only registers differ (retail: result s0, block s1). valid holds the free list pointers too, as retail's registers show
// Checks one block header: 0 when it is damaged, 2 for a block with no end mark, 1 otherwise.
extern "C" int MEM_checkblock(MEMBLOCK* block)
{
    int valid = 0;

    if (block->signature == 0x4253) {
        if (block->type & 0x8000) {
            valid = 2;
        } else {
            gHeapCheckError = 2;
        }
    } else if (block->signature == 0x4246) {
        if (block->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            valid = reinterpret_cast<int>(free->nextfree);
            valid = checkfreelink(reinterpret_cast<FREEBLOCK*>(valid));
            if (valid) {
                valid = reinterpret_cast<int>(free->prevfree);
                valid = checkfreelink(reinterpret_cast<FREEBLOCK*>(valid));
            }
        }
    } else if (block->signature == 0x424D) {
        if (block->type & 0x200) {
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
    int error;

    if (block->signature == 0x4253) {
        if (block->type & 0x8000) {
            valid = 2;
        } else {
            error = 2;
            goto fail;
        }
    } else if (block->signature == 0x4246) {
        if (block->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            valid = free->nextfree->prevfree == free && free->prevfree->nextfree == free;
            if (!valid) {
                error = 5;
                goto fail;
            }
        }
    } else if (block->signature == 0x424D) {
        valid = block->next->prev == block && block->prev->next == block;
        if (!valid) {
            error = 5;
                goto fail;
        }
    } else {
        error = 4;
        goto fail;
    }
    return valid;
fail:
    gHeapCheckError = error;
    return valid;
}

// Whether the free list leads back to its head in both directions.
static inline int checkfreelist(FREEBLOCK* block)
{
    int valid = 0;
    FREEBLOCK* head = block;

    do {
        block = block->nextfree;
    } while (block->signature == 0x4246 && (block->type & 0x4000));
    if (block->signature == 0x4253) {
        do {
            block = block->prevfree;
        } while (block->signature == 0x4246 && (block->type & 0x4000));
        valid = block == head;
    }
    if (!valid) {
        gHeapCheckError = 6;
    }
    return valid;
}

// 94%: retail keeps the free and the used block's link tests apart, ours shares their tail
// Walks a class's blocks and free list; 0 when something doesn't link up.
extern "C" int MEM_validateclass(int classID)
{
    MEMCLASS* mem = memclass[classID & 0xF];
    int valid;

    if (mem->mutex) {
        takeThreadLock(mem->mutex);
    }
    MEMBLOCK* block = mem->bottomblock;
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
