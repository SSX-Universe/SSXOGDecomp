#include "common.h"
#include "bx/blockman.h"

INCLUDE_ASM("bx/blockman", __9cBlockMan);
#ifdef SKIP_ASM
cBlockMan::cBlockMan()
{
    Start = 0;
    Size = 0;
    Groups = 0;
    NumGroups = 0;
}
#endif

INCLUDE_ASM("bx/blockman", init__9cBlockManiPC14tBlockPoolDesc);
#ifdef SKIP_ASM
// Allocates one buffer holding the group table and every group's blocks (each with its header), and links each
// group's blocks into a free list.
void cBlockMan::init(int numPools, const tBlockPoolDesc* descs)
{
    Size = 0;
    for (int i = 0; i < numPools; i++) {
        Size += descs[i].NumBlocks * (allignSize(descs[i].BlockSize) + sizeof(tMemBlock));
    }
    int tableSize = allignSize(numPools * sizeof(tBlockGroup));
    Size += tableSize;
    char* memory = new ("BlockManMem", 0) char[Size];
    NumGroups = numPools;
    Start = reinterpret_cast<int>(memory);
    Groups = reinterpret_cast<tBlockGroup*>(memory);
    memory += tableSize;
    for (int pool = 0; pool < numPools; pool++) {
        int blockSize = allignSize(descs[pool].BlockSize);
        Groups[pool].FreeBlocks = reinterpret_cast<tMemBlock*>(memory);
        Groups[pool].MemBlock = memory;
        Groups[pool].Size = blockSize;
        blockSize += sizeof(tMemBlock);
        Groups[pool].NumBlocks = descs[pool].NumBlocks;
        memory += Groups[pool].NumBlocks * blockSize;
        for (int j = 0; j < Groups[pool].NumBlocks; j++) {
            tMemBlock* block = reinterpret_cast<tMemBlock*>(Groups[pool].MemBlock + j * blockSize);
            tMemBlock* next = reinterpret_cast<tMemBlock*>(Groups[pool].MemBlock + (j + 1) * blockSize);
            block->Next = j == Groups[pool].NumBlocks - 1 ? 0 : next;
        }
    }
    ASSERT(memory == reinterpret_cast<char*>(Start) + Size);
}
#endif

INCLUDE_ASM("bx/blockman", func_00210780__9cBlockMan);
#ifdef SKIP_ASM
void cBlockMan::func_00210780()
{
    if (Start) {
        delete[] reinterpret_cast<char*>(Start);
    }
    Start = 0;
    Size = 0;
    Groups = 0;
    NumGroups = 0;
}
#endif

INCLUDE_ASM("bx/blockman", MemPool_Alloc);
#ifdef SKIP_ASM
// Takes a free block from the first group whose blocks are big enough and still has one; 0 when none does.
void* MemPool_Alloc(tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6)
{
    cBlockMan* man = static_cast<cBlockMan*>(pool);
    ASSERT(man->Start != 0);
    for (int i = 0; i < man->NumGroups; i++) {
        if (man->Groups[i].Size >= size && man->Groups[i].FreeBlocks) {
            tMemBlock* block = man->Groups[i].FreeBlocks;
            block->Group = i;
            man->Groups[i].FreeBlocks = block->Next;
            block->Name = name;
            block->Unknown08 = arg5;
            block->Unknown0C = arg6;
            return block + 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/blockman", func_00210840);
#ifdef SKIP_ASM
// MemPool_Alloc for the second pool: its last group is only used when flags has bit 0x04000000.
void* func_00210840(tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6)
{
    cBlockMan* man = static_cast<cBlockMan*>(pool);
    ASSERT(man->Start != 0);
    int numGroups = man->NumGroups;
    if (!(flags & 0x04000000)) {
        numGroups--;
    }
    for (int i = 0; i < numGroups; i++) {
        if (man->Groups[i].Size >= size && man->Groups[i].FreeBlocks) {
            tMemBlock* block = man->Groups[i].FreeBlocks;
            block->Group = i;
            man->Groups[i].FreeBlocks = block->Next;
            block->Name = name;
            block->Unknown08 = arg5;
            block->Unknown0C = arg6;
            return block + 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/blockman", func_002108C0);
#ifdef SKIP_ASM
// Puts a block back on the free list of its group.
void func_002108C0(tMemPool* pool, void* data)
{
    cBlockMan* man = static_cast<cBlockMan*>(pool);
    ASSERT(man->Start != 0);
    tMemBlock* block = static_cast<tMemBlock*>(data) - 1;
    int index = block->Group;
    tBlockGroup* group = &man->Groups[index];
    ASSERT(index >= 0 && index < man->NumGroups);
    unsigned int offset = reinterpret_cast<char*>(block) - group->MemBlock;
    unsigned int blockSize = group->Size + sizeof(tMemBlock);
    ASSERT(offset % blockSize == 0);
    ASSERT(offset / blockSize < group->NumBlocks);
    block->Next = group->FreeBlocks;
    group->FreeBlocks = block;
}
#endif

INCLUDE_ASM("bx/blockman", _GLOBAL_$I$__9cBlockMan);
#ifdef SKIP_ASM
// The first pool, constructed here; the second (D_0028AC20) has no constructor call. realmem.h declares both as
// plain tMemPool for its C interface, so the object is defined under another C++ name with retail's symbol.
// To be removed when the pools are declared as cBlockMan in a header of the game's own.
cBlockMan BlockManPool asm("D_00298590");
#endif

INCLUDE_ASM("bx/blockman", func_00210938__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool it came from, otherwise to REAL. A copy of an inline function of a header
// (other units end with the same code); nothing in this file calls it.
void func_00210938(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
