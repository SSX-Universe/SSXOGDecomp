#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_0013CCA8", gainFocus__18cLessonWaitControli);
#ifdef SKIP_ASM
void cLessonWaitControl::gainFocus(int previous)
{
    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x34, 0, 5);
    cLessonWaitControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013CCA8", update__18cLessonWaitControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013CCA8", _GLOBAL_$I$gainFocus__18cLessonWaitControli);
