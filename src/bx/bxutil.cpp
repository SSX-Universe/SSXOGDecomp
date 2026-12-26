#include "common.h"
#include "bx/bxutil.h"

#ifdef SKIP_ASM
// EA's memory library (SSX 3's realmem.h has these layouts, from the PSP build).
struct MEMBLOCK {
    /* 0x0 */ unsigned short signature;
    /* 0x2 */ unsigned short type;
    /* 0x4 */ int size;
    /* 0x8 */ MEMBLOCK* next;
    /* 0xC */ MEMBLOCK* prev;
};
struct MEMCLASS {
    /* 0x00 */ char name[8];
    /* 0x08 */ MEMBLOCK* bottomblock;
};
extern "C" {
extern MEMCLASS* memclass[16]; // SSX 3's memclass
extern int mb_default; // the current memory class
const char* MEM_name(void* data); // the block's debug name, or 0
int MEM_checksum(const void* data, int size); // a checksum
int MEM_checkblock(MEMBLOCK* block); // checks the block: 0 bad, 1 good, 2 not checked
}
void debug_printf(const char* format, ...); // this game's printf

extern char kMemoryMapLine[]; // a line of "="
extern char kMemoryMapFormat[]; // the format of a block's line
extern const char* kBlockStatusNames[]; // what the block check found

#endif

INCLUDE_ASM("bx/bxutil", BXsrand__FUi);
#ifdef SKIP_ASM
void BXsrand(unsigned int seed)
{
    BXrandom.seed(seed);
}
#endif

INCLUDE_ASM("bx/bxutil", BXrand__Fv);
#ifdef SKIP_ASM
unsigned int BXrand()
{
    return BXrandom.random();
}
#endif

INCLUDE_ASM("bx/bxutil", seedAIRandom__FUi);
#ifdef SKIP_ASM
void seedAIRandom(unsigned int seed)
{
    AIrandom.seed(seed);
}
#endif

INCLUDE_ASM("bx/bxutil", _AIrand__Fv);
#ifdef SKIP_ASM
unsigned int _AIrand()
{
    return AIrandom.random();
}
#endif

INCLUDE_ASM("bx/bxutil", AIfrand__Fff);
#ifdef SKIP_ASM
// A float in [lo, hi): random mantissa bits with the exponent of 1.0 give a value in [1, 2).
float AIfrand(float lo, float hi)
{
    union {
        unsigned int i;
        float f;
    } value;

    value.i = (_AIrand() & 0x7FFFFF) | 0x3F800000;
    return lo + (hi - lo) * (value.f - 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", AIrangernd__Fff);
#ifdef SKIP_ASM
// A float in [c - r, c + r).
float AIrangernd(float c, float r)
{
    return c + r * AIfrand(-1.0f, 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", saveAIRandom__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void saveAIRandom(cBxReplayFrame* data)
{
    AIrandom.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("bx/bxutil", restoreAIRandom__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void restoreAIRandom(cBxReplayFrame* data)
{
    AIrandom.readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("bx/bxutil", printMemoryBlocks__Fv);
#ifdef SKIP_ASM
// Prints every block of the current memory class, then the totals. Tricky has an empty debug_printf in this
// place; this game's printf is debug_printf.
void printMemoryBlocks()
{
    int freeTotal = 0;
    int usedTotal = 0;

    debug_printf(kMemoryMapLine);
    debug_printf(kMemoryMapLine);

    for (MEMBLOCK* block = memclass[mb_default & 0xF]->bottomblock; block != 0; block = block->next) {
        void* data = block + 1;
        const char* name = "";
        const char* blockName = MEM_name(data);
        if (blockName != 0) {
            name = blockName;
        }

        if (block->type & 0x4000) {
            freeTotal += block->size;
            debug_printf(kMemoryMapFormat, "   SPACE ", data, block->size, (char*)block->next - (char*)block, block->type,
                          0, "-");
        } else {
            int checksum = 0;
            if (block->size != 0 && !(block->type & 0x8000)) {
                checksum = MEM_checksum(data, block->size);
            }
            const char* status = kBlockStatusNames[MEM_checkblock(block)];
            int span = block->next != 0 ? (char*)block->next - (char*)block : 0;
            usedTotal += span;
            debug_printf(kMemoryMapFormat, name, data, block->size, span, block->type, checksum, status);
        }
        debug_printf("\n");

        // Lets the output drain.
        for (int i = 3000000; i != 0; i--) {
        }
    }

    debug_printf("\nMemory used/free/total: %d/%d/%d\n", usedTotal, freeTotal, usedTotal + freeTotal);
    debug_printf(kMemoryMapLine);
}
#endif

INCLUDE_ASM("bx/bxutil", _GLOBAL_$I$BXsrand__FUi);
#ifdef SKIP_ASM
// The file's data, in retail's order. It is defined down here so that the static initialiser keeps its name.
cRandom BXrandom;
cRandom AIrandom;
char kMemoryMapLine[] = "\n===============================================================================================\n";
char kMemoryMapFormat[] = "%-48s %08lx %11ld %11ld %04x %04x %3s";
const char* kBlockStatusNames[] = { "BAD", "ok", "-" };
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
MEMCLASS* memclass[16] = { 0 };

int mb_default = 0;
// Nothing in the program refers to these.
int D_002C5AC4 = 0;
int D_002C5AC8 = 0;
#endif
