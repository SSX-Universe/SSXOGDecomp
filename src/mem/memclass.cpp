#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"
#include "filesys_state.h"
#include "stdio.h"

#endif

INCLUDE_ASM("mem/memclass", MEM_blockinfosize);
#ifdef SKIP_ASM
// The bytes a block of this class takes after its data: the class's extra, and the name when the class keeps names.
extern "C" int MEM_blockinfosize(const char* name, int flags)
{
    return MEM_infosize(name, flags);
}
#endif

INCLUDE_ASM("mem/memclass", MEM_initblock);
#ifdef SKIP_ASM
// Writes a block's header, end mark and name; returns the length of it all.
extern "C" int MEM_initblock(MEMBLOCK* block, const char* name, int size, int infosize, int type, MEMBLOCK* prev,
                             MEMBLOCK* next)
{
    block->signature = MEMSIG_BLOCK;
    block->next = next;
    block->prev = prev;
    block->type = type;
    block->size = size;
    char* tail = reinterpret_cast<char*>(block + 1) + size;
    if (type & MEMF_ENDMARK) {
        putm(tail, 0x42454E44, 4);
    }
    if (type & 0x800) {
        puti(tail + 0xC, 0, 4);
    }
    tail += infosize;
    if (name != 0 && (type & MEMF_NAME)) {
        libc__strcpy_newlib_(tail, name);
        tail += libc__strlen(tail) + 1;
    }
    return tail - reinterpret_cast<char*>(block);
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_reset);
#ifdef SKIP_ASM
extern "C" int MEMCLASS_reset(void)
{
    MEM_fill(memclass, 0, sizeof(memclass));
    return 1;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_create__FiPCcPviiiiiiiiPFv_i);
#ifdef SKIP_ASM
// Lays out a class over the memory: a low block holding the class, one free block and a high end block. Returns the
// free block's size. An allocation is aligned to defaultalign, or with MEMF_CLASSALIGN to alignment.
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int defaultalign, int alignment, int infosize,
                  int endmarks, int arg9, int names, int lock, int (*arg12)(void))
{
    char buf[256];
    int flags = classID;
    if (endmarks) {
        flags |= MEMF_ENDMARK;
    }
    if (names) {
        flags |= MEMF_NAME;
    }
    MEMBLOCK* bottom = static_cast<MEMBLOCK*>(memory);
    MEMCLASS* mem = reinterpret_cast<MEMCLASS*>(bottom + 1);
    FREEBLOCK* head = &mem->freehead;
    MEMBLOCK* block = reinterpret_cast<MEMBLOCK*>(
        ((reinterpret_cast<int>(reinterpret_cast<char*>(head) + (infosize + 0x50)) + 0x10 + (alignment - 1)) & -alignment) - 0x10);
    MEMBLOCK* top = reinterpret_cast<MEMBLOCK*>(reinterpret_cast<char*>(bottom) + size - (infosize + 0x30));
    sprintf(buf, "%s LOW", name);
    MEM_initblock(bottom, buf, sizeof(MEMCLASS), infosize, flags | MEMTYPE_SENTINEL, 0, block);
    MEM_initblock(block, 0, reinterpret_cast<char*>(top) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK), infosize,
                  flags, bottom, top);
    sprintf(buf, "%s HIGH", name);
    MEM_initblock(top, buf, 0, infosize, flags | MEMTYPE_SENTINEL | MEMF_FROMTOP, block, 0);
    memclass[classID & MEMF_CLASS] = mem;
    MEM_fill(mem, 0, sizeof(MEMCLASS));
    libc__strcpy_newlib_(mem->name, name);
    bottom->signature = MEMSIG_SENTINEL;
    top->signature = MEMSIG_SENTINEL;
    mem->freehead.signature = MEMSIG_SENTINEL;
    mem->freehead.nextfree = &mem->freehead;
    mem->freehead.prevfree = &mem->freehead;
    mem->freehead.size = 0x7FFFFFFF;
    mem->defaultalign = defaultalign;
    mem->align = alignment;
    mem->infosize = infosize;
    mem->flags = flags;
    mem->Unknown3C = arg12;
    mem->bottomblock = bottom;
    mem->topblock = top;
    mem->mutex = 0;
    FREE_add(mem, block);
    if (lock) {
        mem->mutex = createThreadLock();
    }
    return block->size;
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_freeblocks__Fi);
#ifdef SKIP_ASM
// Frees every block of a class but its end blocks.
void MEMCLASS_freeblocks(int classID)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(memclass[classID & MEMF_CLASS]->bottomblock);
    while (block) {
        if (!(block->type & MEMTYPE_SENTINEL)) {
            REAL__MEM_free(block + 1);
        }
        block = block->next;
    }
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_remove);
#ifdef SKIP_ASM
// Forgets a class, which must exist for a result of 1. Its memory stays the caller's.
extern "C" int MEMCLASS_remove(int classID)
{
    MEMCLASS** slot = &memclass[classID & MEMF_CLASS];
    MEMCLASS* mem = *slot;
    int result = 0;

    if (mem != 0) {
        if (mem->mutex) {
            destroyThreadLock(mem->mutex);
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
    for (i = 3; i < NUMMEMCLASSES && memclass[i] != 0; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("mem/memclass", MEM_largestunused__Fv);
#ifdef SKIP_ASM
// The size of the largest free block of the class of classID, or 0. The list's head has the
// largest size of all, so it ends the walk.
inline int MEM_largest(int classID)
{
    FREEBLOCK* block = memclass[classID & MEMF_CLASS]->freehead.nextfree;
    FREEBLOCK* found = 0;
    int largest = 0;
    for (;;) {
        if (block->size > largest) {
            if (block->signature == MEMSIG_SENTINEL) {
                break;
            }
            found = block;
            largest = found->size;
        }
        block = block->nextfree;
    }
    int size = 0;
    if (found) {
        size = found->size;
    }
    do { // a macro that is empty in this build, as in Tricky: it aligns the label before the return
    } while (0);
    return size;
}

// The most bytes that the default class's largest free block can hold (its header not counted), or 0.
int MEM_largestunused(void)
{
    return MEM_largest(mb_default);
}
#endif

INCLUDE_ASM("mem/memclass", MEMCLASS_largestunused__Fi);
#ifdef SKIP_ASM
// MEM_largestunused for the class of classID.
int MEMCLASS_largestunused(int classID)
{
    return MEM_largest(classID);
}
#endif

INCLUDE_ASM("mem/memclass", MEM_totalunused);
#ifdef SKIP_ASM
// The total free memory of the default class.
int MEM_totalunused(void)
{
    FREEBLOCK* block = memclass[mb_default & MEMF_CLASS]->freehead.nextfree;
    int total;
    for (total = 0; block->signature != MEMSIG_SENTINEL; block = block->nextfree) {
        total += block->size;
    }
    return total;
}
#endif
