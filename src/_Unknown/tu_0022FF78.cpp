#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"
#endif

INCLUDE_ASM("_Unknown/tu_0022FF78", func_0022FF78);
#ifdef SKIP_ASM
// Sets a voice's low-pass cutoff (a fraction: 1 or more means no filter), adding or removing the filter.
extern "C" void func_0022FF78(int voice, float cutoff)
{
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];

    if (cutoff < 1.0f) {
        if (psmv->plps == 0) {
            psmv->plps = static_cast<SFILTERNODE*>(SNDMEMI_allocz(0x1C));
            psmv->plps->restorefn = 0;
            psmv->plps->priority = 0;
            func_00232BE8(psmv->plps);
            SFILTER_add(&psmv->filterhead, psmv->plps);
        }
        func_00232C08(psmv->plps, cutoff);
    } else if (psmv->plps != 0) {
        SFILTER_remove(&psmv->filterhead, psmv->plps);
        SNDMEMI_free(psmv->plps);
        psmv->plps = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022FF78", SFILTER_add);
#ifdef SKIP_ASM
// Puts a filter into a chain, before the first one of the same priority or higher.
extern "C" void SFILTER_add(SFILTERNODE** head, SFILTERNODE* node)
{
    SFILTERNODE* next = *head;
    SFILTERNODE* previous = 0;

    if (next != 0 && next->priority < node->priority) {
        previous = next;
        while ((next = previous->pfnnext) != 0 && next->priority < node->priority) {
            previous = next;
        }
    }
    node->pfnnext = next;
    if (previous == 0) {
        *head = node;
    } else {
        previous->pfnnext = node;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022FF78", SFILTER_remove);
#ifdef SKIP_ASM
// 54.0%: same calls as retail; how some values are loaded, stored or computed differs, and registers
extern "C" void SFILTER_remove(SFILTERNODE** head, SFILTERNODE* node)
{
    SFILTERNODE* previous = *head;

    if (previous == node) {
        *head = previous->pfnnext;
        return;
    }
    while (previous->pfnnext != 0 && previous->pfnnext != node) {
        previous = previous->pfnnext;
    }
    if (previous->pfnnext == node) {
        previous->pfnnext = node->pfnnext;
    }
}
#endif
