#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
extern int D_002C5A2C; // why the last heap check failed
extern "C" {
int func_0023BFE8(const void* address, int size, int flags);
int func_0023B9EC(const void* data, int bytes);
}
#endif

INCLUDE_ASM("mem/memvalid", func_0023B4D8);
#ifdef SKIP_ASM
// 85.6%: same calls, offsets and constants; registers, instruction order or layout differ
// Checks one block header: 0 when it is damaged, 2 for an end block, 1 otherwise.
extern "C" int func_0023B4D8(MEMBLOCK* block)
{
    unsigned int signature = block->signature;
    int result = 0;

    if (signature == 0x4253) {
        if (block->type & 0x8000) {
            return 2;
        }
        D_002C5A2C = 2;
    } else if (signature == 0x4246) {
        if (block->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            FREEBLOCK* other = free->nextfree;
            int ok = 0;

            if (func_0023BFE8(other, sizeof(FREEBLOCK), 0) &&
                (other->signature == signature || other->signature == 0x4253)) {
                ok = 1;
            } else {
                D_002C5A2C = 1;
            }
            result = ok;
            if (ok) {
                int both = 0;

                other = free->prevfree;
                if (func_0023BFE8(other, sizeof(FREEBLOCK), 0) &&
                    (other->signature == 0x4246 || other->signature == 0x4253)) {
                    both = 1;
                } else {
                    D_002C5A2C = 1;
                }
                result = both;
            }
        }
    } else if (signature == 0x424D) {
        if (!(block->type & 0x200)) {
            return 2;
        }
        if (func_0023B9EC(reinterpret_cast<char*>(block) + block->size + sizeof(MEMBLOCK), 4) == 0x42454E44) {
            return 1;
        }
        D_002C5A2C = 3;
    } else {
        D_002C5A2C = 4;
    }
    return result;
}
#endif

INCLUDE_ASM("mem/memvalid", func_0023B638);
#ifdef SKIP_ASM
// 80.5%: the constants still differ (scripts/behaviour_diff.py)
// Walks a class's blocks and free list; 0 when something doesn't link up.
extern "C" int func_0023B638(int classID)
{
    MEMCLASS* mem = D_002A33C8[classID & 0xF];
    if (mem->mutex) {
        takeThreadLock(mem->mutex);
    }
    MEMBLOCK* block = mem->bottomblock;
    int ok;

    do {
        ok = 0;
        if (func_0023B4D8(block)) {
            int linked = 0;

            ok = 1;
            if (block->signature == 0x4253) {
                if (block->type & 0x8000) {
                    linked = 2;
                } else {
                    D_002C5A2C = 2;
                }
            } else if (block->signature == 0x4246) {
                if (block->type & 0x4000) {
                    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);

                    linked = free->nextfree->prevfree == free && free->prevfree->nextfree == free;
                    if (!linked) {
                        D_002C5A2C = 5;
                    }
                }
            } else if (block->signature == 0x424D) {
                linked = block->next->prev == block && block->prev->next == block;
                if (!linked) {
                    D_002C5A2C = 5;
                }
            } else {
                D_002C5A2C = 4;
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
            D_002C5A2C = 6;
        }
        ok = closed;
    }
    if (mem->mutex) {
        func_0023EA60(mem->mutex);
    }
    return ok;
}
#endif

INCLUDE_ASM("mem/memvalid", func_0023B858);
#ifdef SKIP_ASM
// 42.5%: the constants and offsets still differ (scripts/behaviour_diff.py)
// Checks every class.
extern "C" int func_0023B858(void)
{
    int ok = 1;

    for (int i = 0; i < 16; i++) {
        if (D_002A33C8[i] != 0) {
            ok = func_0023B638(i);
        }
        if (!ok) {
            break;
        }
    }
    return ok;
}
#endif
