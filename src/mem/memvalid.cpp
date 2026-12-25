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
// 85.6%: checked against the assembly; the same logic. Registers and the layout of the returns differ
// Checks one block header: 0 when it is damaged, 2 for an end block, 1 otherwise.
extern "C" int MEM_checkblock(MEMBLOCK* block)
{
    unsigned int signature = block->signature;
    int result = 0;

    if (signature == 0x4253) {
        if (block->type & 0x8000) {
            return 2;
        }
        gHeapCheckError = 2;
    } else if (signature == 0x4246) {
        if (block->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            FREEBLOCK* other = free->nextfree;
            int ok = 0;

            if (MEM_validaddress(other, sizeof(FREEBLOCK), 0) &&
                (other->signature == signature || other->signature == 0x4253)) {
                ok = 1;
            } else {
                gHeapCheckError = 1;
            }
            result = ok;
            if (ok) {
                int both = 0;

                other = free->prevfree;
                if (MEM_validaddress(other, sizeof(FREEBLOCK), 0) &&
                    (other->signature == 0x4246 || other->signature == 0x4253)) {
                    both = 1;
                } else {
                    gHeapCheckError = 1;
                }
                result = both;
            }
        }
    } else if (signature == 0x424D) {
        if (!(block->type & 0x200)) {
            return 2;
        }
        if (getm(reinterpret_cast<char*>(block) + block->size + sizeof(MEMBLOCK), 4) == 0x42454E44) {
            return 1;
        }
        gHeapCheckError = 3;
    } else {
        gHeapCheckError = 4;
    }
    return result;
}
#endif

INCLUDE_ASM("mem/memvalid", MEM_validateclass);
#ifdef SKIP_ASM
// 80.5%: checked against the assembly; the same logic. The layout of the block checks differs
// Walks a class's blocks and free list; 0 when something doesn't link up.
extern "C" int MEM_validateclass(int classID)
{
    MEMCLASS* mem = memclass[classID & 0xF];
    if (mem->mutex) {
        takeThreadLock(mem->mutex);
    }
    MEMBLOCK* block = mem->bottomblock;
    int ok;

    do {
        ok = 0;
        if (MEM_checkblock(block)) {
            int linked = 0;

            ok = 1;
            if (block->signature == 0x4253) {
                if (block->type & 0x8000) {
                    linked = 2;
                } else {
                    gHeapCheckError = 2;
                }
            } else if (block->signature == 0x4246) {
                if (block->type & 0x4000) {
                    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);

                    linked = free->nextfree->prevfree == free && free->prevfree->nextfree == free;
                    if (!linked) {
                        gHeapCheckError = 5;
                    }
                }
            } else if (block->signature == 0x424D) {
                linked = block->next->prev == block && block->prev->next == block;
                if (!linked) {
                    gHeapCheckError = 5;
                }
            } else {
                gHeapCheckError = 4;
            }
            if (!linked) {
                ok = 0;
            }
        }
        if (ok) {
            block = block->next;
        }
    } while (block != 0 && ok);

    if (ok) {
        FREEBLOCK* head = &mem->freehead;
        FREEBLOCK* free = head;
        int closed = 0;

        do {
            free = free->nextfree;
        } while ((*reinterpret_cast<unsigned int*>(free) & 0x4000FFFF) == 0x40004246);
        if (free->signature == 0x4253) {
            do {
                free = free->prevfree;
            } while ((*reinterpret_cast<unsigned int*>(free) & 0x4000FFFF) == 0x40004246);
            closed = free == head;
        }
        if (!closed) {
            gHeapCheckError = 6;
        }
        ok = closed;
    }
    if (mem->mutex) {
        releaseThreadLock(mem->mutex);
    }
    return ok;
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
