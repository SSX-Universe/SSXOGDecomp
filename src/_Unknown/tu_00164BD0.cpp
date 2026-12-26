// The nodes that play the sounds of the sound boxes (tu_001650F8.h).
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "main/game.h"
#include "_Unknown/tu_00164BD0.h"
#include "_Unknown/tu_001650F8.h"
#include "sound/bxaudio.h"
extern cBXAudio* gpBXAudio;
// The rider as startTargetSound reads it.
struct tSoundRiderView {
    /* 0x00 */ char Unknown00[0xE0];
    /* 0xE0 */ float Speed;
};
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", __12cActiveAudioi);
#ifdef SKIP_ASM
// Without a sound box yet.
cActiveAudio::cActiveAudio(int bucket)
    : cBxObjNode(bucket)
{
    Target = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _$_12cActiveAudio);
#ifdef SKIP_ASM
// Fades the sound out, if it goes on by itself.
cActiveAudio::~cActiveAudio()
{
    releaseTarget();
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", setTarget__12cActiveAudioP9tSoundBox);
#ifdef SKIP_ASM
// Takes a sound box over; the count for after the rider has left it is the box's, or 100.
int cActiveAudio::setTarget(tSoundBox* target)
{
    if (!target) {
        return 0;
    }
    int count = target->Ticks;
    Target = target;
    target->Flags |= kSoundBox_Active;
    TicksLeft = count;
    if (count <= 0) {
        TicksLeft = 100;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", releaseTarget__12cActiveAudio);
#ifdef SKIP_ASM
// Lets the target go, fading its sound out.
void cActiveAudio::releaseTarget()
{
    tSoundBox* target = Target;
    Target = 0;
    if (target) {
        if (target->Kind == kSoundBox_Sound) {
            bool looped = target->IsLooped == 1;
            if (looped) {
                gpBXAudio->BANKMONITOR_FadeOut(Sound, 0.5f);
            }
        }
        target->Flags &= ~kSoundBox_Active;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", update__12cActiveAudio);
#ifdef SKIP_ASM
// A frame: the node goes away when it has no target, or its countdown ends.
void cActiveAudio::update()
{
    if (!Target) {
        delete this;
    } else if ((Target->Flags & kSoundBox_RiderInside) == 0 && !countDown()) {
        delete this;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", render__12cActiveAudio);
#ifdef SKIP_ASM
// Nothing to draw.
void cActiveAudio::render()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", countDown__12cActiveAudio);
#ifdef SKIP_ASM
// One tick less; whether any are left.
int cActiveAudio::countDown()
{
    if (--TicksLeft < 0) {
        TicksLeft = 0;
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", startTargetSound__12cActiveAudioP9tSoundBox);
#ifdef SKIP_ASM
// Descriptive name (inferred): retail tests the kinds 1 and 2 as values, as an inline function's result.
static inline int hasKind(const tSoundBox* target, int kind)
{
    return target->Kind == kind;
}

// Starts the target's sound if the first rider is fast enough.
int cActiveAudio::startTargetSound(tSoundBox* target)
{
    const tSoundRiderView* rider = reinterpret_cast<const tSoundRiderView*>(gApplication.getGame()->getRider(0));
    if (rider->Speed * 0.036f >= target->MinSpeed * 0.0036f) {
        if (target->Kind == kSoundBox_Sound) {
            if (target->Bank >= 0 && target->Patch >= 0) {
                Sound = gpBXAudio->PlayEmitterSound(reinterpret_cast<tAudioEmitter*>(target));
                return Sound != -1;
            }
        } else if (hasKind(target, kSoundBox_1)) {
            return 0;
        } else if (hasKind(target, kSoundBox_2)) {
            return 0;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", __14cUnknown164E60i);
#ifdef SKIP_ASM
// The same as its base.
cUnknown164E60::cUnknown164E60(int bucket)
    : cActiveAudio(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _$_14cUnknown164E60);
#ifdef SKIP_ASM
// The same as its base.
cUnknown164E60::~cUnknown164E60()
{
    releaseTarget();
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", update__14cUnknown164E60);
#ifdef SKIP_ASM
// A frame: the count goes down even while the rider is in the box.
void cUnknown164E60::update()
{
    if (!Target) {
        delete this;
    } else if (!countDown()) {
        delete this;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", __14cUnknown164F60i);
#ifdef SKIP_ASM
// The same as its base.
cUnknown164F60::cUnknown164F60(int bucket)
    : cActiveAudio(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _$_14cUnknown164F60);
#ifdef SKIP_ASM
// The same as its base.
cUnknown164F60::~cUnknown164F60()
{
    releaseTarget();
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", update__14cUnknown164F60);
#ifdef SKIP_ASM
// The same as in cUnknown164E60.
void cUnknown164F60::update()
{
    if (!Target) {
        delete this;
    } else if (!countDown()) {
        delete this;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", _GLOBAL_$I$__12cActiveAudioi);

INCLUDE_ASM("_Unknown/tu_00164BD0", getUnknown18__12cActiveAudio);
#ifdef SKIP_ASM
// Accessor.
int cActiveAudio::getUnknown18()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", setUnknown18__12cActiveAudioi);
#ifdef SKIP_ASM
// Accessor.
void cActiveAudio::setUnknown18(int value)
{
    Unknown18 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", getSound__12cActiveAudio);
#ifdef SKIP_ASM
// Accessor.
int cActiveAudio::getSound()
{
    return Sound;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", setSound__12cActiveAudioi);
#ifdef SKIP_ASM
// Accessor.
void cActiveAudio::setSound(int sound)
{
    Sound = sound;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", getTicksLeft__12cActiveAudio);
#ifdef SKIP_ASM
// Accessor.
int cActiveAudio::getTicksLeft()
{
    return TicksLeft;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", setTicksLeft__12cActiveAudioi);
#ifdef SKIP_ASM
// Accessor.
void cActiveAudio::setTicksLeft(int ticks)
{
    TicksLeft = ticks;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", getTarget__12cActiveAudio);
#ifdef SKIP_ASM
// Accessor.
tSoundBox* cActiveAudio::getTarget()
{
    return Target;
}
#endif

INCLUDE_ASM("_Unknown/tu_00164BD0", putTarget__12cActiveAudioP9tSoundBox);
#ifdef SKIP_ASM
// Accessor.
void cActiveAudio::putTarget(tSoundBox* target)
{
    Target = target;
}
#endif
