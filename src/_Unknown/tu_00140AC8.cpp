#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/aiworld.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "object/objunknown346488.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"

#ifdef SKIP_ASM

tquat func_00250A48(const tquat& from, const tquat& to, float amount);
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__16cRailSlideMotioni (_Unknown/tu_0010B068): no function of this game is paired with it
#ifdef SKIP_ASM
// 85.6%: retail has the range test as a value and inverts it (`xori`), not a branch on the test itself.
void cRailSlideMotion::gainFocus(int previous)
{
    Unknown08 = 0.0f;
    Unknown0C = 0.0f;
    Unknown284.RateSlide(0.0f, 1.6666666f);
}
#endif
#endif
#endif

INCLUDE_ASM("_Unknown/tu_00140AC8", gainFocus__16cRailSlideMotioni);
#ifdef SKIP_ASM
// 85.6%: retail has the range test as a value and inverts it (`xori`), not a branch on the test itself.
void cRailSlideMotion::gainFocus(int previous)
{
    if (Unknown1DC != 3 && Unknown1DC != 4) {
        cRailSlideMotionState::Unknown08 = 40.0f;
    } else {
        cRailSlideMotionState::Unknown08 = 103.0f;
    }
    Unknown0C = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00140AC8", resolve__16cRailSlideMotion);

INCLUDE_ASM("_Unknown/tu_00140AC8", writeToReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideMotionState* state = this;
    state->StateSize = sizeof(cRailSlideMotionState);
    state->StateMarker = 0xDEADBF15;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cRailSlideMotionState));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame (_Unknown/tu_0010B068): no function of this game is paired with it
#ifdef SKIP_ASM
void cRailSlideMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideMotionState*>(this)), sizeof(cRailSlideMotionState));
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_00140AC8", readFromReplayFrame__16cRailSlideMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideMotionState*>(this)), sizeof(cRailSlideMotionState));
    ASSERT(cRailSlideMotionState::StateSize == sizeof(cRailSlideMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00140AC8", _GLOBAL_$I$gainFocus__16cRailSlideMotioni);


INCLUDE_ASM("_Unknown/tu_00140AC8", func_00141760__5tquatffff);
#ifdef SKIP_ASM
tquat& tquat::func_00141760(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif
