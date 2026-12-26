#include "common.h"
#include "render/dmachain.h"

// VU1 microprogram entry points.
extern char Vu1DrawModelFirst[];
extern char Vu1DrawModelNext[];

INCLUDE_ASM("render/dmachain", RebaseChainRefs__FPUl);
#ifdef SKIP_ASM
// Walks a DMA chain and rebases every REF tag's address onto the chain start, returning the address after the RET
// tag's data. Tag ids 0, 2, 4, 5 and 7 don't advance, so a chain with one never ends.
unsigned long* RebaseChainRefs(unsigned long* chain)
{
    unsigned long* tagPtr = chain;
    int done = 0;
    unsigned long tag;

    do {
        tag = *tagPtr;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: // CNT
            tagPtr += 2;
            tagPtr += qwc * 2;
            break;
        case 3: // REF
            *tagPtr = ((unsigned long)(unsigned int)((char*)chain + addr) << 32) | (*tagPtr & 0xFFFFFFFF);
            tagPtr += 2;
            break;
        case 6: // RET
            tagPtr += 2;
            tagPtr += qwc * 2;
            done = 1;
            break;
        }
    } while (done == 0);
    return tagPtr;
}
#endif

INCLUDE_ASM("render/dmachain", fixupModelChain__FPUlii);
#ifdef SKIP_ASM
// The same walk for a model's chain: a REF tag that points at addrA or addrB becomes a call of one of the two VU1
// microprograms and is counted into the CNT block before it; any other REF tag is rebased onto the chain start.
unsigned long* fixupModelChain(unsigned long* chain, int addrA, int addrB)
{
    unsigned int programA = reinterpret_cast<unsigned int>(Vu1DrawModelFirst) >> 3;
    unsigned int programB = reinterpret_cast<unsigned int>(Vu1DrawModelNext) >> 3;
    unsigned long* hdr = 0;
    unsigned long* tagPtr = chain;
    int done = 0;
    unsigned long tag;

    do {
        tag = *tagPtr;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: // CNT
            hdr = tagPtr;
            tagPtr += 2;
            tagPtr += qwc * 2;
            break;
        case 3: // REF
            if (addr == addrA) {
                unsigned long head = *hdr;
                *hdr = (head & 0xFFFF0000) | (((int)head + 1) & 0xFFFF);
                *tagPtr = 0;
                tagPtr++;
                *tagPtr = (unsigned long)(programA | 0x14000000) << 32;
                tagPtr++;
            } else if (addr == addrB) {
                unsigned long head = *hdr;
                *hdr = (head & 0xFFFF0000) | (((int)head + 1) & 0xFFFF);
                *tagPtr = 0;
                tagPtr++;
                *tagPtr = (unsigned long)(programB | 0x14000000) << 32;
                tagPtr++;
            } else {
                *tagPtr = ((unsigned long)(unsigned int)((char*)chain + addr) << 32) | (*tagPtr & 0xFFFFFFFF);
                tagPtr += 2;
            }
            break;
        case 6: // RET
            tagPtr += 2;
            tagPtr += qwc * 2;
            done = 1;
            break;
        }
    } while (done == 0);
    return tagPtr;
}
#endif
