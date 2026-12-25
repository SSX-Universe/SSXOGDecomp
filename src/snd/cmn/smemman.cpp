#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

// Cuts size back so that the block at addr ends before the records. Retail has it inside SNDMEMI_allocz too.
static inline void constrain(unsigned int* addr, int* size)
{
    if (D_0029A808.mm->endaddr < static_cast<int>(*addr + *size)) {
        *size = D_0029A808.mm->endaddr - *addr;
    }
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_allocz);
#ifdef SKIP_ASM
// 78.4%: same logic, checked against the assembly; register choice and instruction order differ
// Takes the lowest gap that is big enough, below the first allocation or between two, else the space above the last one.
// The records are kept at the top of the heap, counting down. 0 when there is no room.
extern "C" void* SNDMEMI_allocz(int size)
{
    SNDMEMREC* rec;
    SNDMEMREC* prev;
    char* result;
    int space;
    unsigned int addr;
    int left;
    int i = 0;
    int j;
    int found = 0;

    size += 15;
    size &= ~15;
    if (D_0029A808.mm->nummallocs == 0) {
        addr = 0;
        if (D_0029A808.mm->endaddr < size) {
            return 0;
        }
    } else {
        for (i = 0; i > D_0029A808.mm->nummallocs; i--) {
            rec = &D_0029A808.mm->r[i];
            if (i == 0) {
                addr = 0;
                space = rec->addr - addr;
            } else {
                prev = &D_0029A808.mm->r[i + 1];
                addr = prev->addr + prev->size;
                space = rec->addr - addr;
            }
            constrain(&addr, &space);
            if (space >= size) {
                for (j = D_0029A808.mm->nummallocs; j < i; j++) {
                    D_0029A808.mm->r[j] = D_0029A808.mm->r[j + 1];
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            prev = &D_0029A808.mm->r[i + 1];
            addr = prev->addr + prev->size;
            space = D_0029A808.mm->endaddr - addr;
            if (space < size) {
                return 0;
            }
        }
    }
    rec = &D_0029A808.mm->r[i];
    rec->size = size;
    rec->addr = addr;
    result = D_0029A808.mm->pheap + addr;
    D_0029A808.mm->endaddr -= sizeof(SNDMEMREC);
    D_0029A808.mm->nummallocs--;
    left = D_0029A808.mm->endaddr - (addr + size);
    if (left < D_0029A808.mm->lowmark) {
        D_0029A808.mm->lowmark = left;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_free);
#ifdef SKIP_ASM
// 0, or -8 when the block isn't one of the heap's.
extern "C" int SNDMEMI_free(void* mem)
{
    unsigned int addr = static_cast<char*>(mem) - D_0029A808.mm->pheap;

    for (int i = 0; i > D_0029A808.mm->nummallocs; i--) {
        SNDMEMREC* rec = D_0029A808.mm->r + i;
        if (rec->addr == addr) {
            D_0029A808.mm->nummallocs++;
            D_0029A808.mm->endaddr += sizeof(SNDMEMREC);
            for (; i > D_0029A808.mm->nummallocs; i--) {
                D_0029A808.mm->r[i] = D_0029A808.mm->r[i - 1];
            }
            return 0;
        }
    }
    return -8;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_init);
#ifdef SKIP_ASM
extern "C" void SNDMEMI_init(void* heap, int size)
{
    D_0029A808.mm = static_cast<SNDMEMSTATE*>(heap);
    D_0029A808.mm->heapsize = size;
    D_0029A808.mm->r = reinterpret_cast<SNDMEMREC*>(static_cast<char*>(heap) + size - sizeof(SNDMEMREC));
    D_0029A808.mm->pheap = static_cast<char*>(heap) + sizeof(SNDMEMSTATE);
    D_0029A808.mm->pheap += 15;
    D_0029A808.mm->pheap = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(D_0029A808.mm->pheap) & ~15);
    size -= 15;
    D_0029A808.mm->endaddr = size - sizeof(SNDMEMSTATE) - sizeof(SNDMEMREC);
    D_0029A808.mm->lowmark = size;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_percentused);
#ifdef SKIP_ASM
extern "C" int SNDMEMI_percentused(void)
{
    return (D_0029A808.mm->heapsize - D_0029A808.mm->lowmark) * 100 / D_0029A808.mm->heapsize;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_constrain);
#ifdef SKIP_ASM
extern "C" void SNDMEMI_constrain(unsigned int* addr, int* size)
{
    if (D_0029A808.mm->endaddr < static_cast<int>(*addr + *size)) {
        *size = D_0029A808.mm->endaddr - *addr;
    }
}
#endif
