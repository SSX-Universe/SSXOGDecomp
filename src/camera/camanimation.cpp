#include "common.h"
#include "ai/boarderanim.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "bx/appman.h"
#include "camera/camera.h"
#include "main/game.h"
#include "sound/asyncsys.h"

// The rider as these functions use it (src/ai/boarder.h is still SSX Tricky's layout).
class cBoarder {
public:
    void putAt(const t4Vector& position, const t4Vector& arg2, float arg4, float arg5, int arg3);

    /* 0x0000 */ char Unknown0000[0x6CF4];
    /* 0x6CF4 */ cRiderAnim* RiderAnim; // its animation player
};

#endif

// SSX Tricky's CamAnimation. Descriptive file name (the real one isn't known).
INCLUDE_ASM("camera/camanimation", __12CamAnimationPCcPPvT2);
#ifdef SKIP_ASM
CamAnimation::CamAnimation(const char* name, void** file, void** fallback)
{
    Animations = static_cast<tCamAnimationList*>(find(name, file, fallback, kCamRecord_Anim));
}
#endif

INCLUDE_ASM("camera/camanimation", __12CamAnimationPCcT1PPvT3);
#ifdef SKIP_ASM
CamAnimation::CamAnimation(const char* name, const char* suffix, void** file, void** fallback)
{
    Animations = static_cast<tCamAnimationList*>(findOfNode(name, suffix, file, fallback, kCamRecord_Anim));
}
#endif

INCLUDE_ASM("camera/camanimation", start__12CamAnimationibRC8t4Vectorf);
#ifdef SKIP_ASM
// Starts the first animation of the list on a rider, and keeps his place for the actors that are held at one.
void CamAnimation::start(int rider, bool isPlaced, const t4Vector& position, float angle)
{
    IsPlaced = static_cast<tBool>(static_cast<int>(isPlaced));
    Position = position;
    Angle = angle;
    Index = 0;
    Rider = rider;
    cBoarder* boarder = gApplication.getGame()->getRider(rider);
    int animation = Animations->Ids[Index];
    if (animation) {
        if (boarder->RiderAnim) {
            IsPlaying = kTrue;
            boarder->RiderAnim->play(animation, 0, kClipPoint_Start);
        }
    } else {
        IsPlaying = kFalse;
    }
}
#endif

INCLUDE_ASM("camera/camanimation", update__12CamAnimation);
#ifdef SKIP_ASM
// A frame: holds the rider at his place, and starts the next animation when one ends, from the first again after the
// last.
void CamAnimation::update()
{
    cBoarder* boarder = gApplication.getGame()->getRider(Rider);
    if (IsPlaced) {
        t4Vector zero(0.0f, 0.0f, 0.0f, 0.0f);
        boarder->putAt(Position, zero, Angle, 0.0f, 1);
    }
    if (boarder->RiderAnim) {
        if (boarder->RiderAnim->getClipProgress() >= 1.0f) {
            Index++;
            if (!Animations->Ids[Index]) {
                Index = 0;
            }
            boarder->RiderAnim->play(Animations->Ids[Index], 0, kClipPoint_Start);
        }
    }
}
#endif

INCLUDE_ASM("camera/camanimation", isDone__12CamAnimation);
#ifdef SKIP_ASM
// Whether the rider's animation has ended.
bool CamAnimation::isDone()
{
    cBoarder* boarder = gApplication.getGame()->getRider(Rider);
    if (boarder && boarder->RiderAnim && boarder->RiderAnim->getClipProgress() < 1.0f) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("camera/camanimation", _GLOBAL_$I$__12CamAnimationPCcPPvT2);

// No C++: this file's copy of ~CamAnimation, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camanimation", func_00160498);
// compiled as: _$_12CamAnimation

// No C++: this file's copy of ~cOfflineObject, whose name another address has, so the compiled one can't be paired with it.
INCLUDE_ASM("camera/camanimation", func_001604A0);
// compiled as: _$_14cOfflineObject

INCLUDE_ASM("camera/camanimation", camAnimationFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void camAnimationFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
