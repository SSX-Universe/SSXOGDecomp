#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/riderplayer.h"
#include "input/input.h"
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
    float scale = Unknown160;
    scale /= full;
    if (scale < 1.0f) {
        turn *= scale;
    }
    float rate = bracket(0.1f, EA::Math::fAbs(turn - Lean.X) * 7.0173593f, 8.018349f);
    if (static_cast<unsigned int>(SurfaceType - 3) < 2) {
        rate *= 0.5999726f;
    }
    Lean.RateSlide(turn, rate);
}
#endif

INCLUDE_ASM("ai/boardercontrol", setupRailBalance__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::setupRailBalance(float turn)
{
    Lean.RateSlide(turn, bracket(0.1f, EA::Math::fAbs(turn - Lean.X) * 7.0173593f, 8.018349f));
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
void cBoarder::moveBrake(float value)
{
    if (BoostWarp == 0.0f && ControlState != CS_FinishLine) {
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
            float brake = Brake.X;
            brake = fabsf(Lean.Y * brake / turn);
            Brake.RateSlide(target, brake);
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
void cBoarder::releaseJump()
{
    endRailslide();
    switch (Unknown6CF4->CurrentAnimID) {
    case 0x47:
    case 0xA0:
    case 0xA1:
        AirCycle.set(1.0f - Crouch.X);
        Unknown6CF4->playRailDismount();
        setControlState(CS_Air);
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
    Handler->setSpeeds(forward, side);
    Handler->cSpinControl::IsLateSpin = 0;
    PrewindSpin.clear();
    PrewindFlip.clear();
    Unknown6CF4->playPrewindRelease();
    setControlState(CS_Spin);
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
    if (CurGrab != kIS_NoGrab) {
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
            if (isClipType(player->CurrentAnimID, kAnimCategory_Tweak)) {
                player->clearHoldFrame(kAnimCategory_Tweak);
            } else {
                if (!player->isCurrentAnimTweak()) {
                    if (Unknown6CF4->play(kAID_J_AIRT2S, 0, 5) == kAID_None) {
                        getScoring()->evGrabHold(Unknown6CF4->CurrentAnimID);
                    }
                }
                Unknown6CF4->clearHoldFrame(kAnimCategory_Grab);
            }
            TweakState = 0;
            CurGrab = kIS_NoGrab;
            GrabHoldTicks = 0;
        } else {
            player = Unknown6CF4;
            if (isClipType(player->CurrentAnimID, kAnimCategory_Grab) && player->isCurrentAnimTweak()) {
                Unknown6CF4->playTweak();
                getScoring()->setGrabPower(Unknown6CF4->CurrentAnimID);
                TweakState = 1;
            }
        }
    } else if (trick != kIS_NoGrab) {
        player = Unknown6CF4;
        if (!isClipType(player->CurrentAnimID, kAnimCategory_Tweak)) {
            player->FrameRateFactor = reinterpret_cast<const tRiderTrickView*>(Entry)->Unknown14 * 0.80578339f *
                                        0.003921569f +
                                    0.78212035f;
            int anim = kAID_None;
            switch (trick) {
            case kIS_CanadianBacon:
                anim = Unknown6CF4->play(kAID_T_CANADIAN, 0, 5);
                break;
            case kIS_ChickenSalad:
                anim = Unknown6CF4->play(kAID_T_CHICKENSALAD, 0, 5);
                break;
            case kIS_Crail:
                anim = Unknown6CF4->play(kAID_T_CRAIL, 0, 5);
                break;
            case kIS_Cross:
                anim = Unknown6CF4->play(kAID_T_CROSS, 0, 5);
                break;
            case kIS_Experimental:
                anim = Unknown6CF4->play(kAID_T_EXPERIMENT, 0, 5);
                break;
            case kIS_FlyingSquirrel:
                anim = Unknown6CF4->play(kAID_T_FLYINGSQUIRREL, 0, 5);
                break;
            case kIS_Iguana:
                anim = Unknown6CF4->play(kAID_T_IGUANA, 0, 5);
                break;
            case kIS_Indy:
                anim = Unknown6CF4->play(kAID_T_INDY, 0, 5);
                break;
            case kIS_Japan:
                anim = Unknown6CF4->play(kAID_T_JAPAN, 0, 5);
                break;
            case kIS_Lein:
                anim = Unknown6CF4->play(kAID_T_LEIN, 0, 5);
                break;
            case kIS_Melancholy:
                anim = Unknown6CF4->play(kAID_T_MELANCHOLY, 0, 5);
                break;
            case kIS_Method:
                anim = Unknown6CF4->play(kAID_T_METHOD, 0, 5);
                break;
            case kIS_Mute:
                anim = Unknown6CF4->play(kAID_T_MUTE, 0, 5);
                break;
            case kIS_Nosegrab:
                anim = Unknown6CF4->play(kAID_T_NOSEGRAB, 0, 5);
                break;
            case kIS_Nuclear:
                anim = Unknown6CF4->play(kAID_T_NUCLEAR, 0, 5);
                break;
            case kIS_RoastBeef:
                anim = Unknown6CF4->play(kAID_T_ROASTBEEF, 0, 5);
                break;
            case kIS_Rocket:
                anim = Unknown6CF4->play(kAID_T_ROCKET, 0, 5);
                break;
            case kIS_Seatbelt:
                anim = Unknown6CF4->play(kAID_T_SEATBELTAIR, 0, 5);
                break;
            case kIS_Skunk:
                anim = Unknown6CF4->play(kAID_T_SKUNK, 0, 5);
                break;
            case kIS_Slob:
                anim = Unknown6CF4->play(kAID_T_SLOBAIR, 0, 5);
                break;
            case kIS_Spaghetti:
                anim = Unknown6CF4->play(kAID_T_SPAGHETTI, 0, 5);
                break;
            case kIS_Stiffy:
                anim = Unknown6CF4->play(kAID_T_STIFFY, 0, 5);
                break;
            case kIS_Stalefish:
                anim = Unknown6CF4->play(kAID_T_STALEFISH, 0, 5);
                break;
            case kIS_Stalemaskey:
                anim = Unknown6CF4->play(kAID_T_STALEMASKY, 0, 5);
                break;
            case kIS_SwissCheese:
                anim = Unknown6CF4->play(kAID_T_SWISSCHEESE, 0, 5);
                break;
            case kIS_Tailgrab:
                anim = Unknown6CF4->play(kAID_T_TAILGRAB, 0, 5);
                break;
            }
            Unknown6CF4->FrameRateFactor = 1.0f;
            if (anim != kAID_None) {
                CurGrab = trick;
                TweakState = 0;
                GrabHoldTicks = 0;
                return 1;
            }
        }
    }
    cRiderAnim* current = Unknown6CF4;
    if (isClipType(current->CurrentAnimID, kAnimCategory_Grab) || isClipType(current->CurrentAnimID, kAnimCategory_Tweak)) {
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
// Shoves to one side or the other; which arm does it depends on whether he rides fakie.
void cBoarder::playPunchAnim(int left, int right)
{
    if (!left && !right) {
        return;
    }
    int state = ExtraAnim;
    if (state == kExtraAnim_PunchLeft || state == kExtraAnim_PunchRight) {
        return;
    }
    if (state != kExtraAnim_None) {
        cRiderAnim* player = Unknown6CF4;
        player->CurrentAnimID = removeCategory6Clips(&player->List);
        ExtraAnim = kExtraAnim_None;
    }
    Unknown6CF4->GraftingMask = 0x1FFE;
    if (left) {
        if (IsRidingFakie) {
            Unknown6CF4->play(kAID_R_PUSHTS, 0, 5);
        } else {
            Unknown6CF4->play(kAID_R_ELBOWHS, 0, 5);
        }
        ExtraAnim = kExtraAnim_PunchLeft;
    } else if (right) {
        if (IsRidingFakie) {
            Unknown6CF4->play(kAID_R_ELBOWHS, 0, 5);
        } else {
            Unknown6CF4->play(kAID_R_PUSHTS, 0, 5);
        }
        ExtraAnim = kExtraAnim_PunchRight;
    }
    Unknown6CF4->GraftingMask = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("ai/boardercontrol", playLeanAnim__8cBoarder);
#ifdef SKIP_ASM
// Now and then makes him wobble in a turn harder than he can hold.
void cBoarder::playLeanAnim()
{
    if (ExtraAnim != kExtraAnim_None) {
        return;
    }
    float turn = Lean.X;
    float size = fabsf(turn);
    if (size > 0.5502836f && turn * Lean.Y > 0.0f) {
        if (_AIrand() % 96 == 0) {
            float crouch = Crouch.X;
            ExtraAnim = kExtraAnim_Bobble;
            Unknown6CF4->GraftingMask = 0x1FE0;
            if (crouch < 0.2f) {
                Unknown6CF4->play(size > 0.8000276f ? kAID_R_BOBBLEL : kAID_R_BOBBLEM, 0, 5);
            } else if (crouch > 0.9f) {
                Unknown6CF4->play(kAID_R_BOBBLESM, 0, 5);
            }
            Unknown6CF4->GraftingMask = 0xFFFFFFFF;
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", playCheer__8cBoarder);
#ifdef SKIP_ASM
// Cheers when the boost bar is over half and one of the tricks shown was of kind 2.
void cBoarder::playCheer()
{
    if (ExtraAnim != kExtraAnim_None) {
        return;
    }
    if (BoostPowerBar > 0.5f) {
        if (Unknown6CF4->CurrentAnimID == kAID_RL_BASECYCLEFAST) {
            int found = 0;
            for (int i = 0; i < 10; i++) {
                if ((reinterpret_cast<tRiderScoringView*>(getScoring())->Tricks + i)->Kind == 2) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                Unknown6CF4->GraftingMask = 0x1FFE;
                Unknown6CF4->play(0x44, 0, 5);
                Unknown6CF4->GraftingMask = 0xFFFFFFFF;
                ExtraAnim = kExtraAnim_Cheer;
                gpBXAudio->SayCelebration(this);
            }
        }
    }
}

#endif

INCLUDE_ASM("ai/boardercontrol", playLandBobble__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playLandBobble()
{
    cRiderAnim* player = Unknown6CF4;
    if (player->CurrentAnimID != kAID_A_LANDBOBBLE && ExtraAnim == kExtraAnim_None) {
        player->GraftingMask = 0x1DC0;
        player->play(kAID_A_LANDBOBBLE, 0, 5);
        Unknown6CF4->GraftingMask = 0xFFFFFFFF;
        ExtraAnim = kExtraAnim_LandBobble;
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", updateExtraAnim__8cBoarder);
#ifdef SKIP_ASM
// Forgets the extra sequence once the player has moved on from it.
void cBoarder::updateExtraAnim()
{
    int id = Unknown6CF4->CurrentAnimID;
    switch (ExtraAnim) {
    case kExtraAnim_Bobble:
        if (static_cast<unsigned int>(id - kAID_R_BOBBLESM) >= 3) {
            ExtraAnim = kExtraAnim_None;
        }
        break;
    case kExtraAnim_PunchLeft:
    case kExtraAnim_PunchRight:
        if (static_cast<unsigned int>(id - kAID_R_PUSHTS) >= 2) {
            ExtraAnim = kExtraAnim_None;
        }
        break;
    case kExtraAnim_Cheer:
        if (id != 0x44) {
            ExtraAnim = kExtraAnim_None;
        }
        break;
    case kExtraAnim_HeadCheck:
        if (static_cast<unsigned int>(id - kAID_R_HEADCHECKTS) >= 2) {
            ExtraAnim = kExtraAnim_None;
        }
        break;
    case kExtraAnim_LandBobble:
        if (id != kAID_A_LANDBOBBLE) {
            ExtraAnim = kExtraAnim_None;
        }
        break;
    case kExtraAnim_Land:
        if (static_cast<unsigned int>(id - kAID_L_ARMS) >= 3) {
            ExtraAnim = kExtraAnim_None;
            playCheer();
        }
        break;
    case kExtraAnim_None:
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
