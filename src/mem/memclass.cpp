#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"
#include "stdio.h"

extern int D_002C5AC0; // the default memory flags
#endif

INCLUDE_ASM("mem/memclass", func_0023AB60);
#ifdef SKIP_ASM
// 99.8%: same calls, offsets and constants; registers, instruction order or layout differ
// The bytes a block of this class takes after its data: the class's extra, and the name when the class keeps names.
extern "C" int func_0023AB60(const char* name, int flags)
{
    MEMCLASS* mem = D_002A33C8[flags & 0xF];
    int length = 0;

    if (name != 0 && (mem->flags & 0x100)) {
        length = libc__strlen(name) + 1;
    }
    return mem->infosize + length;
}
#endif

INCLUDE_ASM("mem/memclass", MEM_initblock);
#ifdef SKIP_ASM
// 80.8%: the constants still differ (scripts/behaviour_diff.py)
// Writes a block's header, end mark and name; returns the length of it all.
extern "C" int MEM_initblock(MEMBLOCK* block, const char* name, int size, int infosize, int type, MEMBLOCK* prev,
                             MEMBLOCK* next)
{
    char* tail = reinterpret_cast<char*>(block) + size + sizeof(MEMBLOCK);

    block->signature = 0x424D;
    block->next = next;
    block->prev = prev;
    block->type = type;
    block->size = size;
    if (type & 0x200) {
        func_0023BA74(tail, 0x42454E44, 4);
    }
    if (type & 0x800) {
        func_0023BA9C(tail + 0xC, 0, 4);
    }
    tail += infosize;
    if (name != 0 && (type & 0x100)) {
        libc__strcpy_newlib_(tail, name);
        tail += libc__strlen(name) + 1;
    }
    return tail - reinterpret_cast<char*>(block);
}
#endif

INCLUDE_ASM("mem/memclass", func_0023AC98);
#ifdef SKIP_ASM
extern "C" int func_0023AC98(void)
{
    MEM_fill(D_002A33C8, 0, sizeof(D_002A33C8));
    return 1;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_create__FiPCcPviiiiiiiiPFv_i);
#ifdef SKIP_ASM
// 77.8%: the calls and constants still differ (scripts/behaviour_diff.py)
// Lays out a class over the memory: a low block holding the class, one free block and a high end block. Returns the
// free block's size.
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int minBlock, int alignment, int infosize,
                  int endmarks, int arg9, int names, int lock, int (*arg12)(void))
{
    char buf[256];
    int flags = classID;
    if (endmarks) {
        flags |= 0x200;
    }
    if (names) {
        flags |= 0x100;
    }
    MEMBLOCK* bottom = static_cast<MEMBLOCK*>(memory);
    MEMCLASS* mem = reinterpret_cast<MEMCLASS*>(bottom + 1);
    MEMBLOCK* block = reinterpret_cast<MEMBLOCK*>(
        ((reinterpret_cast<int>(reinterpret_cast<char*>(bottom) + (infosize + 0x54)) + 0x30 + (alignment - 1)) &
         -alignment) -
        0x10);
    MEMBLOCK* top = reinterpret_cast<MEMBLOCK*>(reinterpret_cast<char*>(bottom) + size - (infosize + 0x30));
    sprintf(buf, "%s LOW", name);
    MEM_initblock(bottom, buf, sizeof(MEMCLASS), infosize, flags | 0x8000, 0, block);
    MEM_initblock(block, 0, reinterpret_cast<char*>(top) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK), infosize,
                  flags, bottom, top);
    sprintf(buf, "%s HIGH", name);
    MEM_initblock(top, buf, 0, infosize, flags | 0x8010, block, 0);
    D_002A33C8[classID & 0xF] = mem;
    MEM_fill(mem, 0, sizeof(MEMCLASS));
    libc__strcpy_newlib_(mem->name, name);
    mem->bottomblock = bottom;
    mem->topblock = top;
    mem->bottomblock->signature = 0x4253;
    mem->topblock->signature = 0x4253;
    mem->freehead.signature = 0x4253;
    mem->freehead.nextfree = &mem->freehead;
    mem->freehead.prevfree = &mem->freehead;
    mem->freehead.size = 0x7FFFFFFF;
    mem->defaultalign = minBlock;
    mem->align = alignment;
    mem->infosize = infosize;
    mem->flags = flags;
    mem->Unknown3C = arg12;
    mem->mutex = 0;
    FREE_add(mem, block);
    if (lock) {
        mem->mutex = createThreadLock();
    }
    return block->size;
}
#endif

INCLUDE_ASM("mem/memclass", func_0023AF58__Fi);
#ifdef SKIP_ASM
// Frees every block of a class but its end blocks.
void func_0023AF58(int classID)
{
    MEMBLOCK* block = D_002A33C8[classID & 0xF]->bottomblock;
    while (block) {
        if (!(block->type & 0x8000)) {
            REAL__MEM_free(block + 1);
        }
        block = block->next;
    }
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_remove);
#ifdef SKIP_ASM
extern "C" int MEMCLASS_remove(int classID)
{
    MEMCLASS** slot = &D_002A33C8[classID & 0xF];
    MEMCLASS* mem = *slot;
    int result = 0;

    if (mem != 0) {
        if (mem->mutex) {
            func_0023EA58(mem->mutex);
        }
        MEM_fill(mem, 0, 0x40);
        *slot = 0;
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_getfree__Fv);
#ifdef SKIP_ASM
// The first unused class id from 3 up.
int MEMCLASS_getfree(void)
{
    int i;
    for (i = 3; i < 16 && D_002A33C8[i] != 0; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("mem/memclass", MEM_largestunused__Fv);
#ifdef SKIP_ASM
// 81.1%: the constants still differ (scripts/behaviour_diff.py)
// The size of the default class's largest free block with its header, or 0. The list's head (signature 0x4253) has
// the largest size of all, so it ends the walk.
int MEM_largestunused(void)
{
    FREEBLOCK* block = D_002A33C8[D_002C5AC0 & 0xF]->freehead.nextfree;
    FREEBLOCK* found = 0;
    int largest = 0;
    for (;;) {
        if (block->size - 16 > largest) {
            if (block->signature == 0x4253) {
                break;
            }
            found = block;
            largest = found->size - 16;
        }
        block = block->nextfree;
    }
    return found ? found->size : 0;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_largestunused__Fi);
#ifdef SKIP_ASM
// 81.1%: the constants still differ (scripts/behaviour_diff.py)
// MEM_largestunused for the class of classID.
int MEMCLASS_largestunused(int classID)
{
    FREEBLOCK* block = D_002A33C8[classID & 0xF]->freehead.nextfree;
    FREEBLOCK* found = 0;
    int largest = 0;
    for (;;) {
        if (block->size - 16 > largest) {
            if (block->signature == 0x4253) {
                break;
            }
            found = block;
            largest = found->size - 16;
        }
        block = block->nextfree;
    }
    return found ? found->size : 0;
}
#endif

INCLUDE_ASM("mem/memclass", MEM_totalunused);
#ifdef SKIP_ASM
// The total free memory of the default class.
int MEM_totalunused(void)
{
    FREEBLOCK* block = D_002A33C8[D_002C5AC0 & 0xF]->freehead.nextfree;
    int total;
    for (total = 0; block->signature != 0x4253; block = block->nextfree) {
        total += block->size;
    }
    return total;
}
#endif
