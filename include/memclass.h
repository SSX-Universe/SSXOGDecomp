// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef MEMCLASS_H
#define MEMCLASS_H

// The memory classes (heaps) of EA's REAL library (src/mem, plain C). Struct and member names are SSX 3's.
#include "realmem.h"
#include "string.h"

// Descriptive name.
#define NUMMEMCLASSES 16

// The bits of MEMBLOCK::type beside the flags of the allocation (MEMF_... in realmem.h). Descriptive names.
#define MEMTYPE_FREE 0x4000    // only in a block: it is in the free list
#define MEMTYPE_SENTINEL 0x8000 // only in a block: one of the two at the ends of the class's memory

// What a block starts with, two letters in memory. Descriptive names.
#define MEMSIG_BLOCK 0x424D    // "MB": in use
#define MEMSIG_FREE 0x4246     // "FB": in the free list
#define MEMSIG_USED 0x424F     // "OB": just taken out of the free list
#define MEMSIG_SENTINEL 0x4253 // "SB": an end block, or the free list's head

// The header in front of every block a memory class hands out. Size 0x10.
struct MEMBLOCK {
    /* 0x0 */ unsigned short signature; // 0x424D ("MB"), 0x424F while its state changes, 0x4253 for the two end blocks
    /* 0x2 */ unsigned short type;      // the class id and the allocation flags; 0x4000 free, 0x8000 an end block
    /* 0x4 */ int size;
    /* 0x8 */ MEMBLOCK* next;
    /* 0xC */ MEMBLOCK* prev;
};

// A free block: a block header followed by the free list links. Size 0x18.
struct FREEBLOCK {
    /* 0x00 */ unsigned short signature; // 0x4246 ("FB")
    /* 0x02 */ unsigned short type;
    /* 0x04 */ int size;
    /* 0x08 */ MEMBLOCK* next;
    /* 0x0C */ MEMBLOCK* prev;
    /* 0x10 */ FREEBLOCK* nextfree;
    /* 0x14 */ FREEBLOCK* prevfree;
};

// A memory class, kept just after its low block's header. Size 0x40.
struct MEMCLASS {
    /* 0x00 */ char name[8];
    /* 0x08 */ void* bottomblock;
    /* 0x0C */ void* topblock;
    /* 0x10 */ FREEBLOCK freehead; // the free list's head, in address order
    /* 0x28 */ int defaultalign;
    /* 0x2C */ int align;
    /* 0x30 */ int infosize;
    /* 0x34 */ int flags;
    /* 0x38 */ int mutex; // a semaphore of createThreadLock, or 0
    /* 0x3C */ int (*Unknown3C)(void); // the last argument of func_002CD278 (func_002CD790)
};

// The memory classes by class id (SSX 3's memclass).
extern MEMCLASS* memclass[16];

extern "C" {
// This game's names.
void destroyThreadLock(int mutex);
void takeThreadLock(int mutex);
void releaseThreadLock(int mutex);
int createThreadLock(void);
char* libc__strcpy_newlib_(char* dest, const char* src);
void MEM_fill(void* dest, unsigned int value, int size);
void putm(void* dest, unsigned int value, int bytes);
void puti(void* dest, unsigned int value, int bytes);
int MEM_checkblock(MEMBLOCK* block);
int MEM_validateclass(int classID);
// Writes a block's header, end mark and name; returns the length of it all.
int MEM_initblock(MEMBLOCK* block, const char* name, int size, int infosize, int type, MEMBLOCK* prev, MEMBLOCK* next);
// Changes the size of a block in place, as far as the free memory after it allows. Returns data.

int MEMCLASS_remove(int classID);
int MEM_totalunused(void);

// Setting up and removing the classes (tu_002CD798.cpp).
void* libc__malloc(unsigned int size);
}

// The bytes a block of the class of flags takes after its data: the class's extra, and the name when the class
// keeps names. MEM_blockinfosize is its out of line form; retail has it inlined in the allocator.
inline int MEM_infosize(const char* name, int flags)
{
    MEMCLASS* mem = memclass[flags & 0xF];
    int length = 0;

    if (name != 0 && (mem->flags & 0x100)) {
        length = libc__strlen(name) + 1;
    }
    return mem->infosize + length;
}

// Links a block into its class's free list, which is kept in address order, searching from the nearer end
// (SSX 3's name; inlined in retail).
inline void FREE_add(MEMCLASS* mem, MEMBLOCK* block)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
    FREEBLOCK* next = &mem->freehead;
    FREEBLOCK* prev = next;
    int size = reinterpret_cast<char*>(block->next) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK);
    char* first = reinterpret_cast<char*>(next->nextfree);
    char* last = reinterpret_cast<char*>(next->prevfree);
    if (first + static_cast<unsigned int>(last - first) / 2 < reinterpret_cast<char*>(block)) {
        do {
            prev = prev->prevfree;
        } while (free < prev);
        next = prev->nextfree;
    } else {
        do {
            next = next->nextfree;
        } while (next < free);
        prev = next->prevfree;
    }
    free->size = size;
    free->nextfree = next;
    free->prevfree = prev;
    prev->nextfree = free;
    next->prevfree = free;
    free->type |= 0x4000;
    free->signature = 0x4246;
}

extern "C" unsigned int geti(const void* data, int bytes); // reads size bytes at any alignment
extern "C" unsigned int getm(const void* source, int bytes); // a big-endian number

#endif /* MEMCLASS_H */
