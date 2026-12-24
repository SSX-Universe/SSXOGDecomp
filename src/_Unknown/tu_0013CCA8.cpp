#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bxassert.h"
#endif

INCLUDE_ASM("_Unknown/tu_0013CCA8", gainFocus__18cLessonWaitControli);
#ifdef SKIP_ASM
// 89.3%: 1 row differs only in constants or offsets, 1 row differs in registers, 1 row differs in symbols, 2 rows
//   differ in code (60 bytes for 64); the control classes and the rider in src/ai/ still have SSX Tricky's layout.
#include "ui/overlaycolours.h"
void cLessonWaitControl::gainFocus(int previous)
{
    Unknown46C0.func_001514E0(0x1FF, 0, 5);
    cLessonWaitControlState::Unknown08 = 0;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's update__18cLessonWaitControlRC11tControlCmd (_Unknown/tu_00106500): no function of this game is paired with it
#ifdef SKIP_ASM
void cLessonWaitControl::update(const tControlCmd& cmd)
{
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013CCA8", update__18cLessonWaitControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013CCA8", _GLOBAL_$I$gainFocus__18cLessonWaitControli);
