#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/riderplayer.h"
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "main/game.h"
#include "sound/bxaudio.h"
#include "object/broadphasebox.h"
#include "intersect/worldboarder.h"
#include "ai/computer.h"
#include "bxassert.h"
#include "ai/riderscore.h"
#include "ui/overlaycolours.h"

unsigned int _AIrand(); // a random number
// The byte of a rider's roster entry that is read here.
struct tRiderValueView {
    char Unknown00[0x1A];
    unsigned char Unknown1A;
};
// What the handler keeps for a spin (at 0x750).
struct tRiderSpin {
    char Unknown00[0x2C];
    float Unknown2C;
    float Unknown30;
};
static inline bool isClipType(int clip, int type) { return gRiderSequenceInfo[clip].AnimCategory == type; }
// The byte of a rider's roster entry that sets how fast a grab is played.
struct tRiderTrickView {
    char Unknown00[0x14];
    unsigned char Unknown14;
};
// An entry of the trick list the scoring state holds (0x8370 + 0x100).
struct tRiderTrick {
    int Kind;
    char Unknown04[0xC];
};
struct tRiderScoringView {
    char Unknown000[0x100];
    tRiderTrick Tricks[10];
};
#endif

INCLUDE_ASM("ai/boardercontrol", setupLean__8cBoarderf);
#ifdef SKIP_ASM
// 94.6%: checked against the assembly; retail loads the clamps' upper limit before the first test, and tests the
// first clamp with the other sense; agrees with retail when run (200 trials, 100% covered).
static inline float Clamp(float value, float low, float high)
{
    return value < low ? low : (high < value ? high : value);
}

void cBoarder::setupLean(float turn)
{
    if (BoostWarp == 0.0f) {
        turn = Clamp(turn, -0.9051856f, 0.9051856f);
    }
    float full = 1138.2727f;
    if (BoardKind != 2) {
        full = 1119.0095f;
        if (BoardKind == 0) {
            full = 1134.9739f;
        }
    }
    float scale = Unknown160 / full;
    if (scale < 1.0f) {
        turn *= scale;
    }
    float rate = Clamp(fabsf(turn - Lean.X) * 7.0173593f, 0.1f, 8.018349f);
    if (static_cast<unsigned int>(SurfaceType - 3) < 2) {
        rate *= 0.5999726f;
    }
    Lean.RateSlide(turn, rate);
}
#endif

INCLUDE_ASM("ai/boardercontrol", setupRailBalance__8cBoarderf);
#ifdef SKIP_ASM
// 86.3%: checked against the assembly; the behaviour is the same; retail loads the clamp's upper limit before the
// first test.
void cBoarder::setupRailBalance(float turn)
{
    float rate = Clamp(fabsf(turn - Lean.X) * 7.0173593f, 0.1f, 8.018349f);
    Lean.RateSlide(turn, rate);
}
#endif

INCLUDE_ASM("ai/boardercontrol", setupCrouchBrake__8cBoarderff);
#ifdef SKIP_ASM
void cBoarder::setupCrouchBrake(float first, float second)
{
    if (first > 0.0f && Brake.X != 0.0f) {
        Brake.RateSlide(0.0f, 5.0353317f);
    } else if (second != 0.0f && Crouch.X > 0.0f) {
        Crouch.RateSlide(0.0f, 5.002488f);
    } else {
        moveCrouch(first);
        moveBrake(second);
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", moveCrouch__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::moveCrouch(float value)
{
    if (value > 0.0f && Brake.X != 0.0f) {
        value = 0.0f;
    }
    float rate = fabsf(value - Crouch.X);
    rate = rate < 0.1f ? 0.1f : rate;
    Crouch.RateSlide(value, rate * 5.002488f);
}
#endif

static inline float atLeast(float value, float least) { return value < least ? least : value; }
INCLUDE_ASM("ai/boardercontrol", moveBrake__8cBoarderf);
#ifdef SKIP_ASM
// 98.70%: checked against the assembly; the behaviour is the same; retail keeps the address of Brake and uses other
// float registers.
void cBoarder::moveBrake(float value)
{
    if (BoostWarp == 0.0f && ControlState != 6) {
        value = Clamp(value, -1.0f, 1.0f);
    }
    float target = value;
    float turn = Lean.X;
    float goal = Lean.Z;
    if (target != 0.0f && Crouch.X > 0.0f) {
        target = 0.0f;
    }
    if ((goal < 0.0f && target > 0.0f) || (goal > 0.0f && target < 0.0f)) {
        target = -value;
        if ((turn > 0.0f && goal < 0.0f) || (turn < 0.0f && goal > 0.0f)) {
            Brake.RateSlide(target, fabsf(Lean.Y * Brake.X / turn));
        }
    }
    float rate = atLeast(fabsf(target - Brake.X), 0.1f);
    if (target == 0.0f) {
        rate = 1.1f - rate;
    }
    Brake.RateSlide(target, rate * 5.0353317f);
}
#endif

INCLUDE_ASM("ai/boardercontrol", releaseJump__8cBoarder);
#ifdef SKIP_ASM
// 96.00%: checked against the assembly; the behaviour is the same; retail reloads the handler pointer for the last
// store in another register.
void cBoarder::releaseJump()
{
    endRailslide();
    switch (Unknown6CF4->CurrentAnimID) {
    case 0x47:
    case 0xA0:
    case 0xA1:
        AirCycle.set(1.0f - Crouch.X);
        Unknown6CF4->playRailDismount();
        setControlState(0x13);
        return;
    case 0xAA:
    case 0xAB:
        PrewindFlip.X = -PrewindFlip.X;
        break;
    }
    float scale = (reinterpret_cast<tRiderValueView*>(Entry)->Unknown1A * 0.6741781f * (1.0f / 255.0f) +
                   0.5449139f) * 11.5171995f;
    float forward = scale * PrewindSpin.X;
    float side = scale * (2.0f / 3.0f) * PrewindFlip.X;
    if (BoardKind == 2) {
        forward *= 2.0f / 3.0f;
    }
    if (IsRidingFakie) {
        side = -side;
    }
    register cSpinControlState* spin = &reinterpret_cast<cSpinControlState&>(*static_cast<cSpinControl*>(Handler));
    spin->FlipSpeed = side;
    spin->SpinSpeed = forward;
    PrewindSpin.clear();
    PrewindFlip.clear();
    cSpinControl* handler = static_cast<cSpinControl*>(Handler);
    handler->IsLateSpin = 0.0f;
    Unknown6CF4->playPrewindRelease();
    setControlState(0x10);
}
#endif

INCLUDE_ASM("ai/boardercontrol", updateTweak__8cBoarderii);
#ifdef SKIP_ASM
// Runs the grab trick held on the pad: starts its clip, holds it, lets it go and scores it. Returns whether the clip
// of a trick is still playing.
bool cBoarder::updateTweak(int hold, int trick)
{
    if (TweakState == 3) {
        if (!(0.0f < Velocity.Vector.Z)) {
            return 0;
        }
        TweakState = 0;
    }
    cRiderAnim* player;
    if (CurGrab != 0x1A) {
        if (Unknown6CF4->isCurrentAnimTweak()) {
            if (GrabHoldTicks == 0) {
                getScoring()->evGrabHold(Unknown6CF4->CurrentAnimID);
            }
            GrabHoldTicks++;
            gpBXAudio->Tweak(this);
        }
        if (hold && TweakState == 0 && !Unknown6CF4->isCurrentAnimTweak()) {
            TweakState = 2;
            return 1;
        }
        if (hold == (TweakState != 0)) {
            if (CurGrab == trick) {
                return 1;
            }
        }
        if (CurGrab != trick || TweakState != 0) {
            gpBXAudio->FadeRiderSound(this);
            player = Unknown6CF4;
            if (isClipType(player->CurrentAnimID, 0x10)) {
                player->clearHoldFrame(0x10);
            } else {
                if (!player->isCurrentAnimTweak()) {
                    if (Unknown6CF4->play(0x52, 0, 5) == 0x1A6) {
                        getScoring()->evGrabHold(Unknown6CF4->CurrentAnimID);
                    }
                }
                Unknown6CF4->clearHoldFrame(0xF);
            }
            TweakState = 0;
            CurGrab = 0x1A;
            GrabHoldTicks = 0;
        } else {
            player = Unknown6CF4;
            if (isClipType(player->CurrentAnimID, 0xF) && player->isCurrentAnimTweak()) {
                Unknown6CF4->playTweak();
                getScoring()->setGrabPower(Unknown6CF4->CurrentAnimID);
                TweakState = 1;
            }
        }
    } else if (trick != 0x1A) {
        player = Unknown6CF4;
        if (!isClipType(player->CurrentAnimID, 0x10)) {
            player->FrameRateFactor = reinterpret_cast<const tRiderTrickView*>(Entry)->Unknown14 * 0.80578339f *
                                        0.003921569f +
                                    0.78212035f;
            int anim = 0x1A6;
            switch (trick) {
            case 0:
                anim = Unknown6CF4->play(0xB8, 0, 5);
                break;
            case 1:
                anim = Unknown6CF4->play(0xB9, 0, 5);
                break;
            case 2:
                anim = Unknown6CF4->play(0xBA, 0, 5);
                break;
            case 3:
                anim = Unknown6CF4->play(0xBB, 0, 5);
                break;
            case 4:
                anim = Unknown6CF4->play(0xD1, 0, 5);
                break;
            case 5:
                anim = Unknown6CF4->play(0xBC, 0, 5);
                break;
            case 6:
                anim = Unknown6CF4->play(0xBD, 0, 5);
                break;
            case 7:
                anim = Unknown6CF4->play(0xBE, 0, 5);
                break;
            case 8:
                anim = Unknown6CF4->play(0xBF, 0, 5);
                break;
            case 9:
                anim = Unknown6CF4->play(0xC0, 0, 5);
                break;
            case 10:
                anim = Unknown6CF4->play(0xC1, 0, 5);
                break;
            case 11:
                anim = Unknown6CF4->play(0xC2, 0, 5);
                break;
            case 12:
                anim = Unknown6CF4->play(0xC3, 0, 5);
                break;
            case 13:
                anim = Unknown6CF4->play(0xC4, 0, 5);
                break;
            case 14:
                anim = Unknown6CF4->play(0xC5, 0, 5);
                break;
            case 15:
                anim = Unknown6CF4->play(0xC6, 0, 5);
                break;
            case 16:
                anim = Unknown6CF4->play(0xC7, 0, 5);
                break;
            case 17:
                anim = Unknown6CF4->play(0xC8, 0, 5);
                break;
            case 18:
                anim = Unknown6CF4->play(0xC9, 0, 5);
                break;
            case 19:
                anim = Unknown6CF4->play(0xCA, 0, 5);
                break;
            case 20:
                anim = Unknown6CF4->play(0xCB, 0, 5);
                break;
            case 21:
                anim = Unknown6CF4->play(0xCE, 0, 5);
                break;
            case 22:
                anim = Unknown6CF4->play(0xCC, 0, 5);
                break;
            case 23:
                anim = Unknown6CF4->play(0xCD, 0, 5);
                break;
            case 24:
                anim = Unknown6CF4->play(0xCF, 0, 5);
                break;
            case 25:
                anim = Unknown6CF4->play(0xD0, 0, 5);
                break;
            }
            Unknown6CF4->FrameRateFactor = 1.0f;
            if (anim != 0x1A6) {
                CurGrab = trick;
                TweakState = 0;
                GrabHoldTicks = 0;
                return 1;
            }
        }
    }
    cRiderAnim* current = Unknown6CF4;
    if (isClipType(current->CurrentAnimID, 0xF) || isClipType(current->CurrentAnimID, 0x10)) {
        if (current->isCurrentAnimEventJustSet(7)) {
            getScoring()->evReleaseGrab(Unknown6CF4->CurrentAnimID);
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boardercontrol", playPunchAnim__8cBoarderii);
#ifdef SKIP_ASM
// Starts one of the two grab animations, mirrored by the rider's stance.
void cBoarder::playPunchAnim(int first, int second)
{
    if (!first && !second) {
        return;
    }
    int state = Unknown1E0;
    if (state == 2 || state == 3) {
        return;
    }
    if (state != 0) {
        cRiderAnim* player = Unknown6CF4;
        player->CurrentAnimID = removeCategory6Clips(&player->List);
        Unknown1E0 = 0;
    }
    Unknown6CF4->GraftingMask = 0x1FFE;
    if (first) {
        if (IsRidingFakie) {
            Unknown6CF4->play(0x3A, 0, 5);
        } else {
            Unknown6CF4->play(0x3B, 0, 5);
        }
        Unknown1E0 = 2;
    } else if (second) {
        if (IsRidingFakie) {
            Unknown6CF4->play(0x3B, 0, 5);
        } else {
            Unknown6CF4->play(0x3A, 0, 5);
        }
        Unknown1E0 = 3;
    }
    Unknown6CF4->GraftingMask = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("ai/boardercontrol", playLeanAnim__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playLeanAnim()
{
    if (Unknown1E0 != 0) {
        return;
    }
    float turn = Lean.X;
    float size = fabsf(turn);
    if (size > 0.5502836f && turn * Lean.Y > 0.0f) {
        if (_AIrand() % 96 == 0) {
            float crouch = Crouch.X;
            Unknown1E0 = 1;
            Unknown6CF4->GraftingMask = 0x1FE0;
            if (crouch < 0.2f) {
                Unknown6CF4->play(size > 0.8000276f ? 0x3E : 0x3D, 0, 5);
            } else if (crouch > 0.9f) {
                Unknown6CF4->play(0x3C, 0, 5);
            }
            Unknown6CF4->GraftingMask = 0xFFFFFFFF;
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", func_00111D30__8cBoarder);
#ifdef SKIP_ASM
// 92.7%: checked against the assembly; the behaviour is the same; retail takes the trick list's address again
// inside the loop.
void cBoarder::func_00111D30()
{
    if (Unknown1E0 != 0) {
        return;
    }
    if (BoostPowerBar > 0.5f) {
        if (Unknown6CF4->CurrentAnimID == 0x34) {
            int found = 0;
            for (int i = 0; i < 10; i++) {
                if (reinterpret_cast<tRiderScoringView*>(getScoring())->Tricks[i].Kind == 2) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                Unknown6CF4->GraftingMask = 0x1FFE;
                Unknown6CF4->play(0x44, 0, 5);
                Unknown6CF4->GraftingMask = 0xFFFFFFFF;
                Unknown1E0 = 4;
                gpBXAudio->SayCelebration(this);
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", func_00111E20__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00111E20()
{
    cRiderAnim* player = Unknown6CF4;
    if (player->CurrentAnimID != 0x45 && Unknown1E0 == 0) {
        player->GraftingMask = 0x1DC0;
        player->play(0x45, 0, 5);
        Unknown6CF4->GraftingMask = 0xFFFFFFFF;
        Unknown1E0 = 6;
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", updateExtraAnim__8cBoarder);
#ifdef SKIP_ASM
// Forgets the extra animation once the player has moved on from it.
void cBoarder::updateExtraAnim()
{
    int id = Unknown6CF4->CurrentAnimID;
    switch (Unknown1E0) {
    case 1:
        if (static_cast<unsigned int>(id - 0x3C) >= 3) {
            Unknown1E0 = 0;
        }
        break;
    case 2:
    case 3:
        if (static_cast<unsigned int>(id - 0x3A) >= 2) {
            Unknown1E0 = 0;
        }
        break;
    case 4:
        if (id != 0x44) {
            Unknown1E0 = 0;
        }
        break;
    case 5:
        if (static_cast<unsigned int>(id - 0x42) >= 2) {
            Unknown1E0 = 0;
        }
        break;
    case 6:
        if (id != 0x45) {
            Unknown1E0 = 0;
        }
        break;
    case 7:
        if (static_cast<unsigned int>(id - 0x3F) >= 3) {
            Unknown1E0 = 0;
            func_00111D30();
        }
        break;
    case 0:
        break;
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", _GLOBAL_$I$setupLean__8cBoarderf);

INCLUDE_ASM("ai/boardercontrol", clearHoldFrame__11cAnimPlayeri);
#ifdef SKIP_ASM
void cAnimPlayer::clearHoldFrame(int value)
{
    List.clearHoldFramesOfType(value);
}
#endif
