#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

// Cuts size back so that the block at addr ends before the records. Retail has it inside SNDMEMI_allocz too.
static inline void constrain(unsigned int* addr, int* size)
{
    if (sndgs.mm->endaddr < static_cast<int>(*addr + *size)) {
        *size = sndgs.mm->endaddr - *addr;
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
    if (sndgs.mm->nummallocs == 0) {
        addr = 0;
        if (sndgs.mm->endaddr < size) {
            return 0;
        }
    } else {
        for (i = 0; i > sndgs.mm->nummallocs; i--) {
            rec = &sndgs.mm->r[i];
            if (i == 0) {
                addr = 0;
                space = rec->addr - addr;
            } else {
                prev = &sndgs.mm->r[i + 1];
                addr = prev->addr + prev->size;
                space = rec->addr - addr;
            }
            constrain(&addr, &space);
            if (space >= size) {
                for (j = sndgs.mm->nummallocs; j < i; j++) {
                    sndgs.mm->r[j] = sndgs.mm->r[j + 1];
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            prev = &sndgs.mm->r[i + 1];
            addr = prev->addr + prev->size;
            space = sndgs.mm->endaddr - addr;
            if (space < size) {
                return 0;
            }
        }
    }
    rec = &sndgs.mm->r[i];
    rec->size = size;
    rec->addr = addr;
    result = sndgs.mm->pheap + addr;
    sndgs.mm->endaddr -= sizeof(SNDMEMREC);
    sndgs.mm->nummallocs--;
    left = sndgs.mm->endaddr - (addr + size);
    if (left < sndgs.mm->lowmark) {
        sndgs.mm->lowmark = left;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_free);
#ifdef SKIP_ASM
// 0, or -8 when the block isn't one of the heap's.
extern "C" int SNDMEMI_free(void* mem)
{
    unsigned int addr = static_cast<char*>(mem) - sndgs.mm->pheap;

    for (int i = 0; i > sndgs.mm->nummallocs; i--) {
        SNDMEMREC* rec = sndgs.mm->r + i;
        if (rec->addr == addr) {
            sndgs.mm->nummallocs++;
            sndgs.mm->endaddr += sizeof(SNDMEMREC);
            for (; i > sndgs.mm->nummallocs; i--) {
                sndgs.mm->r[i] = sndgs.mm->r[i - 1];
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
    sndgs.mm = static_cast<SNDMEMSTATE*>(heap);
    sndgs.mm->heapsize = size;
    sndgs.mm->r = reinterpret_cast<SNDMEMREC*>(static_cast<char*>(heap) + size - sizeof(SNDMEMREC));
    sndgs.mm->pheap = static_cast<char*>(heap) + sizeof(SNDMEMSTATE);
    sndgs.mm->pheap += 15;
    sndgs.mm->pheap = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(sndgs.mm->pheap) & ~15);
    size -= 15;
    sndgs.mm->endaddr = size - sizeof(SNDMEMSTATE) - sizeof(SNDMEMREC);
    sndgs.mm->lowmark = size;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_percentused);
#ifdef SKIP_ASM
extern "C" int SNDMEMI_percentused(void)
{
    return (sndgs.mm->heapsize - sndgs.mm->lowmark) * 100 / sndgs.mm->heapsize;
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_constrain);
#ifdef SKIP_ASM
extern "C" void SNDMEMI_constrain(unsigned int* addr, int* size)
{
    if (sndgs.mm->endaddr < static_cast<int>(*addr + *size)) {
        *size = sndgs.mm->endaddr - *addr;
    }
}
#endif
