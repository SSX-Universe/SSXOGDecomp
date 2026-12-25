#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "bx/appman.h"
#include "camera/camera.h"
#include "main/game.h"

// The rider as these functions use it (src/ai/boarder.h is still SSX Tricky's layout).
class cBoarder {
public:
    void func_00109448(const t4Vector& position, const t4Vector& arg2, int arg3, float arg4, float arg5);

    /* 0x0000 */ char Unknown0000[0x6CF4];
    /* 0x6CF4 */ void* Unknown6CF4; // its animation player
};

int playBoarderClip(int player, int animation, int arg2, int arg3); // ai/boarderanim; the first is an address
class cUnknown151980 { // ai/boarderanim
public:
    float getClipProgress(); // how far the animation is, 1 at its end
};
#endif

// SSX Tricky's CamAnimation. Descriptive file name (the real one isn't known).
INCLUDE_ASM("camera/camanimation", __12CamAnimationPCcPPvT2);
#ifdef SKIP_ASM
CamAnimation::CamAnimation(const char* name, void** file, void** fallback)
{
    Animations = static_cast<tCamAnimationList*>(find(name, file, fallback, 1));
}
#endif

INCLUDE_ASM("camera/camanimation", __12CamAnimationPCcT1PPvT3);
#ifdef SKIP_ASM
CamAnimation::CamAnimation(const char* name, const char* suffix, void** file, void** fallback)
{
    Animations = static_cast<tCamAnimationList*>(func_00160B08(name, suffix, file, fallback, 1));
}
#endif

INCLUDE_ASM("camera/camanimation", func_00160260__12CamAnimationibRC8t4Vectorf);
#ifdef SKIP_ASM
void CamAnimation::func_00160260(int rider, bool flag, const t4Vector& position, float value)
{
    IsPlaced = flag;
    Position = position;
    Angle = value;
    Index = 0;
    Rider = rider;
    cBoarder* boarder = D_002852F8.getGame()->func_00189B78(rider);
    int animation = Animations->Ids[Index];
    if (animation) {
        if (boarder->Unknown6CF4) {
            IsPlaying = 1;
            playBoarderClip(reinterpret_cast<int>(boarder->Unknown6CF4), animation, 0, 5);
        }
    } else {
        IsPlaying = 0;
    }
}
#endif

INCLUDE_ASM("camera/camanimation", update__12CamAnimation);
#ifdef SKIP_ASM
void CamAnimation::update()
{
    cBoarder* boarder = D_002852F8.getGame()->func_00189B78(Rider);
    if (IsPlaced) {
        t4Vector zero(0.0f, 0.0f, 0.0f, 0.0f);
        boarder->func_00109448(Position, zero, 1, Angle, 0.0f);
    }
    if (boarder->Unknown6CF4) {
        if (reinterpret_cast<cUnknown151980*>(boarder->Unknown6CF4)->getClipProgress() >= 1.0f) {
            Index++;
            if (!Animations->Ids[Index]) {
                Index = 0;
            }
            playBoarderClip(reinterpret_cast<int>(boarder->Unknown6CF4), Animations->Ids[Index], 0, 5);
        }
    }
}
#endif

INCLUDE_ASM("camera/camanimation", func_001603D8__12CamAnimation);
#ifdef SKIP_ASM
bool CamAnimation::func_001603D8()
{
    cBoarder* boarder = D_002852F8.getGame()->func_00189B78(Rider);
    if (boarder && boarder->Unknown6CF4 && reinterpret_cast<cUnknown151980*>(boarder->Unknown6CF4)->getClipProgress() < 1.0f) {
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

INCLUDE_ASM("camera/camanimation", func_001604C8__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001604C8(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
