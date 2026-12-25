#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ui/overlaycolours.h"

unsigned int _AIrand();
#endif

INCLUDE_ASM("ai/control/lessonwaitcontrol", gainFocus__18cLessonWaitControli);
#ifdef SKIP_ASM
void cLessonWaitControl::gainFocus(int previous)
{
    Unknown6CF4->play(0x34, 0, 5);
    cLessonWaitControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("ai/control/lessonwaitcontrol", update__18cLessonWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// While the rider waits in a lesson: a new idle clip, picked at random, a second after the last one ended.
void cLessonWaitControl::update(const tControlCmd& cmd)
{
    if (Unknown6CF4->CurrentAnimID == 0x10) {
        cLessonWaitControlState::Unknown08 += 1.0f / 60.0f;
        if (cLessonWaitControlState::Unknown08 > 1.0f) {
            cLessonWaitControlState::Unknown08 = 0.0f;
            switch (_AIrand() % 15) {
            case 0:
                Unknown6CF4->play(0x17, 0, 5);
                break;
            case 1:
                Unknown6CF4->play(0x18, 0, 5);
                break;
            case 2:
                Unknown6CF4->play(0xF, 0, 5);
                break;
            case 3:
                Unknown6CF4->play(0x19, 0, 5);
                break;
            case 4:
                Unknown6CF4->play(0x1A, 0, 5);
                break;
            case 5:
                Unknown6CF4->play(0x1B, 0, 5);
                break;
            case 6:
                Unknown6CF4->play(0x1C, 0, 5);
                break;
            case 7:
                Unknown6CF4->play(0x11, 0, 5);
                break;
            case 8:
                Unknown6CF4->play(0x1D, 0, 5);
                break;
            case 9:
                Unknown6CF4->play(0x1E, 0, 5);
                break;
            case 10:
                Unknown6CF4->play(0x1F, 0, 5);
                break;
            case 11:
                Unknown6CF4->play(0x21, 0, 5);
                break;
            case 12:
                Unknown6CF4->play(0x22, 0, 5);
                break;
            case 13:
                Unknown6CF4->play(0x24, 0, 5);
                break;
            case 14:
                Unknown6CF4->play(0x26, 0, 5);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/control/lessonwaitcontrol", _GLOBAL_$I$gainFocus__18cLessonWaitControli);
