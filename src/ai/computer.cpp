// ---- from SSX Tricky's src/ai/computer.cpp ----
#include "common.h"
#ifdef SKIP_ASM
#endif
#ifdef SKIP_ASM
#include "ai/computer.h"
#include "bxassert.h"
#include "ai/ai.h"
#include "string.h"
#include "main/gametable.h"
// The table main/gamedata.h still declares under SSX Tricky's address.
extern cGameData gGameData;
#include "main/loadmodules.h"
#include "math/eamath.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

unsigned int _AIrand(); // a random number
float fCos(float angle); // cosine

extern tRaceRoster gRoster; // gGameData.Roster by a symbol of its own

// Descriptive name: whether a roll of 0 to 99, less 16, comes out below a rider's skill.
static inline bool rollSkill(int skill)
{
    return static_cast<int>(_AIrand() % 100 - 16) < skill;
}

// Descriptive name: -1, 0 or 1, for a direction's sign with a dead zone of a half around zero.
static inline int direction(float value)
{
    return value < -0.5f ? -1 : (value > 0.5f ? 1 : 0);
}

// Descriptive name: a value kept inside a range, as clampTrack in object/railmannode.cpp does for integers.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}

// Descriptive name: whether an angle in degrees is just short of or just past a whole number of periods.
static inline int turnSize(int x) { return x > -1 ? x : -x; } // descriptive name
static inline bool isNearTurn(int angle, int period)
{
    int rest = turnSize(angle) % period;
    return period - 20 < rest || rest < 5;
}

// The seconds before landing by which a rider of this skill has his trick set (descriptive names).
static inline float getSkillTime(int skill)
{
    float speed = skill * 0.805783391f * (1.0f / 255.0f) + 0.782120347f;
    ASSERT(0.0f < speed);
    return 0.8f / speed;
}
static inline float getJumpTime(int fixed, const tRosterEntry* entry)
{
    if (fixed) {
        return 0.3f;
    }
    return getSkillTime(entry->Stats[kAbility_GrabSpeed]);
}


// The byte of a rider's roster entry that is read here.
#endif

// ---- from SSX Tricky's src/ai/player.cpp ----
#include "common.h"
#ifdef SKIP_ASM
#endif
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "input/input.h"
#include "main/gametable.h"
#include "main/lessonman.h"
#include "main/loadmodules.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "ui/overlayman.h"
#include "realmem.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

#endif

INCLUDE_ASM("ai/computer", __9cComputerii);
#ifdef SKIP_ASM
// 88.6%: not analysed; the members the constructor sets up still partly have SSX Tricky's types.
cComputer::cComputer(const int bucket) : cBoarderHandler(bucket)
{
    Init();
}
#endif

INCLUDE_ASM("ai/computer", Init__9cComputer);
#ifdef SKIP_ASM
// Starts to follow the path.
void cComputer::Init()
{
    mIsSpinTrick = 0;
    mIsGonnaMessUp = 0;
    mIsNaturalAir = 0;
    Driver = kDriver_Computer;
    mSpinAxis = 0.0f;
    mFlipAxis = 0.0f;
    mGrabID = kIS_NoGrab;
    mDesiredSpeed = 0.0f;
    mWanderTime = 0;
    mBadHeadingTime = 0;
    initSkill();
    mTargetID = -1;
    mAccuracy = BaseAccuracy;
    CurrentHandler = _9cComputer$mCruiseLogic[kCruise_FollowPath];
    HandlerIndex = kCruise_FollowPath;
}
#endif

INCLUDE_ASM("ai/computer", initAlways__9cComputer);
#ifdef SKIP_ASM
// Starts over, as the rider and as the computer.
void cComputer::initAlways()
{
    Init();
    cBoarder::initAlways();
}
#endif

INCLUDE_ASM("ai/computer", getSkill__9cComputer);
#ifdef SKIP_ASM
// 89.5%: not analysed. How well he rides: nothing in semi-pro, else by his accuracy.
float cComputer::getSkill()
{
    if (gRoster.Difficulty == kDifficulty_SemiPro) {
        return 0.0f;
    }
    if (mAccuracy != 1.0f) {
        return mAccuracy / 1.104f;
    }
    return 1.0f;
}
#endif

INCLUDE_ASM("ai/computer", getControlCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// The stick and the buttons for this frame, by the state the rider is in: the computer steers with the same commands
// as a player.
void cComputer::getControlCmd(tControlCmd* cmd)
{
    MEM_fill(cmd, 0, sizeof(tControlCmd));
    updateTimeWarp(setupWarp());
    switch (ControlState) {
    case CS_FakieCruise:
        cmd->CruiseCmd.CruiseTurn = kFullStick;
        break;
    case CS_Bump:
    case CS_Cruise:
    case CS_ChangeFakie:
    case CS_LandHard:
    case CS_LandNormal:
    case CS_GetupFromSit:
        getCruiseCmd(cmd);
        break;
    case CS_Prewind:
        getPrewindCmd(cmd);
        break;
    case CS_NaturalAir:
        getNaturalAirCmd(cmd);
        break;
    case CS_Jump:
        getJumpCmd(cmd);
        break;
    case CS_Spin:
        getSpinCmd(cmd);
        break;
    case CS_Air:
        getAirControlCmd(cmd);
        break;
    case CS_Wipeout:
        getWipeoutCmd(cmd);
        break;
    case CS_WipeoutRecover:
        cmd->WipeoutCmd.Reset = checkForReset();
        break;
    case CS_Railslide:
        getRailslideCmd(cmd);
        break;
    case CS_GateAnticipate:
        getGateCmd(cmd);
        break;
    case CS_GateLaunch:
    case CS_SitAndWait:
        cmd->GateCmd.Anticipate = kFullStick;
        break;
    case CS_Void:
    case CS_FinishLine:
    case CS_Gate2Base:
    case CS_LessonWait:
    case CS_ResetWait:
        break;
    }
    updateSkill();
}
#endif

INCLUDE_ASM("ai/computer", getGateCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Rocks in the gate, and pulls back and pushes at the right time before the start; a weak rider does it late.
void cComputer::getGateCmd(tControlCmd* cmd)
{
    float left = -gApplication.getGame()->AI->EventTimer;
    if (left < (mAccuracy == 1.0f ? 30.0f : mAccuracy / 3.2585914f * 30.0f)) {
        cmd->GateCmd.Anticipate = kFullStick;
        return;
    }
    if (left < (mAccuracy == 1.0f ? 60.0f : mAccuracy / 3.2585914f * 60.0f)) {
        cmd->GateCmd.Anticipate = -kFullStick;
        return;
    }
    if (GateRock.X == 0.0f || mDesiredSpeed == 0.0f) {
        mDesiredSpeed = -1.0f;
    } else if (GateRock.X == 1.0f) {
        mDesiredSpeed = 1.0f;
    }
    cmd->GateCmd.Anticipate = static_cast<int>(mDesiredSpeed * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", getPrewindCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// 73.3%: not analysed. Holds the jump until the path says to let go, with the spin and flip he has chosen.
void cComputer::getPrewindCmd(tControlCmd* cmd)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 50.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_Jump) {
            if (mask & 1 << PE_Jump) {
                if (Speed < mDesiredSpeed - 138.88889f) {
                    cmd->PrewindCmd.BoostHeld = 1;
                }
                cmd->PrewindCmd.JumpHeld = 1;
            }
            break;
        }
    }
    cmd->PrewindCmd.PrewindTurn = static_cast<int>(calcTurn(IntersectPos) * 31.0f);
    cmd->PrewindCmd.PrewindSpin = static_cast<int>(mSpinAxis * 31.0f);
    cmd->PrewindCmd.PrewindFlip = static_cast<int>(mFlipAxis * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", getJumpCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
void cComputer::getJumpCmd(tControlCmd* cmd)
{
}
#endif

INCLUDE_ASM("ai/computer", getCruiseCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// 87.2%: not analysed.
void cComputer::getCruiseCmd(tControlCmd* cmd)
{
    cmd->CruiseCmd.Reset = checkForReset();
    int value;
    if (checkForPunching(&value)) {
        cmd->CruiseCmd.ShoveRight = value;
        cmd->CruiseCmd.ShoveLeft = value ^ 1;
    }
    (this->*CurrentHandler)(cmd);
}
#endif

INCLUDE_ASM("ai/computer", getNaturalAirCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Turns to the path shortly before he lands.
void cComputer::getNaturalAirCmd(tControlCmd* cmd)
{
    mIsNaturalAir = 1;
    mIsSpinTrick = 0;
    mIsGonnaMessUp = 0;
    if (AirPredictor.getAirTimeLeft() < 0.5f) {
        cmd->NaturalAirCmd.CruiseTurn = static_cast<int>(-calcTurn(IntersectPos) * 31.0f);
        mGrabID = kIS_NoGrab;
    }
}
#endif

INCLUDE_ASM("ai/computer", getWipeoutCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Only asks to be put back, when it is time.
void cComputer::getWipeoutCmd(tControlCmd* cmd)
{
    cmd->WipeoutCmd.AirTurn = 0;
    cmd->WipeoutCmd.AirTilt = 0;
    cmd->WipeoutCmd.Reset = checkForReset();
}
#endif

INCLUDE_ASM("ai/computer", getRailslideCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Balances on the rail and jumps where the path says. When he is steady, a rider with enough trick ability spins on
// it.
void cComputer::getRailslideCmd(tControlCmd* cmd)
{
    int passed;
    int wantsSpin;
    int wantsFlip;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &wantsSpin, &wantsFlip) && passed) {
        cmd->RailslideCmd.JumpPressed = 1;
        setupPrewindState(wantsSpin, wantsFlip);
        return;
    }
    float turn = clamp(-Side.Vector.Z * 2.0f, -1.0f, 1.0f);
    float size = EA::Math::fAbs(turn);
    if (size > 0.1f) {
        cmd->RailslideCmd.RailBalance = static_cast<int>(turn * 31.0f);
    } else if (rollSkill(Entry->Stats[kAbility_Trick])) {
        cmd->RailslideCmd.SpinMode = 1;
        if (mSpinAxis == 0.0f) {
            mSpinAxis = turn;
        }
        float away = mSpinAxis < 0.0f ? 1.0f : -1.0f;
        cmd->RailslideCmd.RailBalance = static_cast<int>(away * 31.0f);
    }
}
#endif

INCLUDE_ASM("ai/computer", getAirControlCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// The buttons in the air: the trick held, a hit at a rider alongside, and turning to the landing.
void cComputer::getAirControlCmd(tControlCmd* cmd)
{
    float time = AirPredictor.getAirTimeLeft();
    int none = kIS_NoGrab;
    if (mGrabID != none) {
        float needed;
        if (mIsGonnaMessUp) {
            needed = 0.3f;
        } else {
            needed = getSkillTime(Entry->Stats[kAbility_GrabSpeed]);
        }
        if (time < needed) {
            mGrabID = none;
        }
    }
    cmd->AirCmd.GrabID = mGrabID;
    if (mGrabID != kIS_NoGrab) {
        return;
    }
    if (mIsNaturalAir) {
        float needed = getSkillTime(Entry->Stats[kAbility_GrabSpeed]);
        if (needed < AirPredictor.getCurAirTime() && needed < time) {
            mGrabID = chooseRandomGrab();
            mIsNaturalAir = 0;
        }
    }
    int side;
    if (checkForPunching(&side)) {
        cmd->AirCmd.ShoveRight = side & 1;
        cmd->AirCmd.ShoveLeft = (side ^ 1) & 1;
    }
    cmd->AirCmd.AirTurn = static_cast<int>(-calcTurn(IntersectPos) * 31.0f);
    t4Vector landing = AirPredictor.getLandNormal();
    cmd->AirCmd.AirTilt = static_cast<int>(-calcTilt(landing) * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", getSpinCmd__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// Holds the spin and the flip until there is just time to finish the turn before landing.
void cComputer::getSpinCmd(tControlCmd* cmd)
{
    float time = AirPredictor.getAirTimeLeft();
    if (mIsSpinTrick) {
        if (mFlipAxis != 0.0f) {
            int angle = static_cast<int>(FlipAngle * 57.2957764f);
            if (angle < 0) {
                angle = -angle;
            }
            int rest = angle % 360;
            if (340 < rest || rest < 5) {
                if (time < 6.2831855f / EA::Math::fAbs(Handler->FlipSpeed)) {
                    mFlipAxis = 0.0f;
                }
            }
        }
        if (mSpinAxis != 0.0f) {
            int angle = static_cast<int>(SpinAngle * 57.2957764f);
            int period = 180;
            if (BoardKind == kBoard_Alpine) {
                period = 360;
            }
            if (angle < 0) {
                angle = -angle;
            }
            int rest = angle % period;
            if (period - 20 < rest || rest < 5) {
                if (time < period * 0.0174532924f / EA::Math::fAbs(Handler->SpinSpeed)) {
                    mSpinAxis = 0.0f;
                }
            }
        }
    }
    int none = kIS_NoGrab;
    if (mGrabID != none) {
        float needed;
        if (mIsGonnaMessUp) {
            needed = 0.3f;
        } else {
            needed = getSkillTime(Entry->Stats[kAbility_GrabSpeed]);
        }
        if (time < needed) {
            mGrabID = none;
        }
    }
    cmd->SpinCmd.Spin = static_cast<int>(mSpinAxis * 31.0f);
    cmd->SpinCmd.Flip = static_cast<int>(mFlipAxis * 31.0f);
    cmd->SpinCmd.GrabID = mGrabID;
}
#endif

INCLUDE_ASM("ai/computer", checkForRail__9cComputer);
#ifdef SKIP_ASM
// Whether a rail begins on the part of the path he has just passed.
int cComputer::checkForRail()
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 0.0f,
                                                     &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_Railslide) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", checkForJumpEvent__9cComputerPfPiT2T2);
#ifdef SKIP_ASM
// A jump on the path up to 3 metres ahead: the speed it asks for, whether he is at it, and whether it is one to spin
// and to flip on.
bool cComputer::checkForJumpEvent(float* speed, int* passed, int* wantsSpin, int* wantsFlip)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 300.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_Jump) {
            int arg = events[i]->Arg;
            *speed = (arg >> 2) * 27.777777f;
            *wantsSpin = (arg >> 1) & 1;
            *wantsFlip = arg & 1;
            *passed = events[i]->ParamStart <= PathParam;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForSpeedZone__9cComputerPfPi);
#ifdef SKIP_ASM
// A speed that the path asks for up to 6 metres ahead, and whether he is there.
bool cComputer::checkForSpeedZone(float* speed, int* passed)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 600.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == PE_SpeedZone) {
            *speed = events[i]->Arg * 27.777777f;
            *passed = PathParam >= events[i]->ParamStart;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForPunching__9cComputerPi);
#ifdef SKIP_ASM
// Looks for a rider beside this one to hit: returns whether there is one, and which side it is on.
bool cComputer::checkForPunching(int* side)
{
    if (ExtraAnim == kExtraAnim_PunchLeft || ExtraAnim == kExtraAnim_PunchRight) {
        return false;
    }
    if (gApplication.getGame()->AI->Tick % 60 != 0) {
        return false;
    }
    float roll = _AIrand() % 100;
    if (20.0f < roll * (mAccuracy != 1.0f ? 1.0f - mAccuracy / 61.050213f : 0.0f)) {
        return false;
    }
    if (gRoster.Mode == kGameModePracticeKnockdown) {
        int skill = Entry->Stats[1];
        if (!(static_cast<int>(_AIrand() % 100 - 90) < skill)) {
            return false;
        }
    } else {
        int skill = Entry->Stats[1];
        if (!(static_cast<int>(_AIrand() % 100 - 48) < skill)) {
            return false;
        }
    }
    for (int i = 0; i < gApplication.getGame()->AI->NumberOfRidersAllocated; i++) {
        if (i != AIIndex && Slots[i].XYDist < 200.0f) {
            float across = minradian(Heading - Slots[i].Theta);
            if (0.523598790f < EA::Math::fAbs(across) && EA::Math::fAbs(across) < 2.61799383f) {
                *side = 0.0f < across ? 1 : 0;
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForTargets__9cComputerPi);
#ifdef SKIP_ASM
// Picks a rider within 5 metres to go for, one in front before others; riders on the same special board leave each
// other alone. value gets whether he is to be hit.
bool cComputer::checkForTargets(int* value)
{
    if (mTargetID >= 0) {
        if (Slots[mTargetID].XYDist > 750.0f || PathDistXY > 500.0f) {
            mTargetID = -1;
        }
    }
    if (mTargetID < 0 && PathDistXY < 450.0f && gApplication.getGame()->AI->Tick % 12 == 0) {
        float best = 1e10f;
        for (int i = 0; i < gApplication.getGame()->AI->NumberOfRidersAllocated; i++) {
            if (i != AIIndex) {
                cBoarder* other = gApplication.getGame()->getRider(i);
                if (other->Entry->SpecialBoard == Entry->SpecialBoard && other->Entry->SpecialBoard != 8) {
                    continue;
                }
                float distance = Slots[i].XYDist;
                if (!(distance > 500.0f)) {
                    int hit = checkForAttack(i);
                    float ahead = fCos(minradian(Slots[i].Theta - Heading));
                    if (hit) {
                        distance *= __builtin_fabsf(ahead) + 1.0f;
                    } else {
                        distance *= 1.0f - ahead;
                    }
                    if (distance <= best) {
                        *value = hit;
                        best = distance;
                        mTargetID = i;
                    }
                }
            }
        }
    }
    return mTargetID >= 0;
}
#endif

INCLUDE_ASM("ai/computer", checkForAttack__9cComputeri);
#ifdef SKIP_ASM
// Whether to go for a rider: always in knockdown, else only if the two have hit each other since the last time. (The
// count is compared with the ability times 0.)
bool cComputer::checkForAttack(int index)
{
    if (gRoster.Mode == kGameModePracticeKnockdown) {
        return true;
    }
    if (Slots[index].NumHits > Entry->Stats[14] * 0.0f) {
        Slots[index].NumHits = 0;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", isFarBehind__9cComputer);
#ifdef SKIP_ASM
// Whether he is further behind the rider he is matched with than allowed.
int cComputer::isFarBehind()
{
    int index = CheckID;
    if (index >= 0) {
        tOpponentInfo* slot = &Slots[index];
        if (slot->XYDist * fCos(slot->Theta - PathHeading + 3.1415927f) < LoCheckOffset) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", isFarAhead__9cComputer);
#ifdef SKIP_ASM
// Whether he is further ahead of the rider he is matched with than allowed.
int cComputer::isFarAhead()
{
    int index = CheckID;
    if (index >= 0) {
        tOpponentInfo* slot = &Slots[index];
        if (slot->XYDist * fCos(slot->Theta - PathHeading + 3.1415927f) > HiCheckOffset) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", checkForReset__9cComputer);
#ifdef SKIP_ASM
// Whether the rider has been stuck, or going the wrong way, for long enough to be put back on the course.
bool cComputer::checkForReset()
{
    float angle = minradian(PathHeading - Heading);
    if (mTargetID < 0 && EA::Math::fAbs(angle) > 1.0471976f) {
        mBadHeadingTime++;
    } else {
        mBadHeadingTime = 0;
    }
    bool wrong = mBadHeadingTime > 60;
    if (MotionState == MS_Wipeout) {
        wrong = false;
        mWanderTime++;
    } else if (MotionState == MS_Railslide && mBadHeadingTime > 0) {
        return true;
    } else if (gRoster.Mode == kGameModePracticeKnockdown) {
        if (PathDistXY < 1500.0f) {
            mWanderTime = 0;
        } else {
            mWanderTime++;
        }
    } else if (MotionState == MS_Air || MotionState == MS_WipeoutRecover || PathDistXY < 1000.0f) {
        wrong = false;
        mWanderTime = 0;
        if (MotionState == MS_Air && AirPredictor.getCurAirTime() > 30.0f) {
            return true;
        }
    } else {
        mWanderTime++;
    }
    bool stuck = false;
    if (wrong) {
        stuck = true;
    } else {
        float time = mWanderTime;
        if ((mAccuracy == 1.0f ? time : time * (mAccuracy / 31.410845f)) > 222.0f) {
            stuck = true;
        }
    }
    switch (ControlState) {
    case 20:
    case 21:
        stuck = (stuck || isFarBehind()) && !isFarAhead();
        break;
    default:
        stuck = stuck && mTargetID < 0;
        break;
    }
    return stuck;
}
#endif

INCLUDE_ASM("ai/computer", setupPrewindState__9cComputerii);
#ifdef SKIP_ASM
// Picks what the rider does in the next jump: by his trick ability a spin or flip, either way round, and a grab.
void cComputer::setupPrewindState(int wantsSpin, int wantsFlip)
{
    int spin = 0;
    mGrabID = kIS_NoGrab;
    if (wantsSpin || wantsFlip) {
        spin = rollSkill(Entry->Stats[kAbility_Trick]);
    }
    mIsSpinTrick = spin;
    mIsGonnaMessUp = (_AIrand() % 100) * (mAccuracy == 1.0f ? 0.0f : 1.0f - mAccuracy / 3.03295708f) > 20.0f;
    mIsNaturalAir = 0;
    if (rollSkill(Entry->Stats[kAbility_Trick])) {
        mGrabID = chooseRandomGrab();
    } else {
        mGrabID = kIS_NoGrab;
    }
    if (mIsSpinTrick) {
        mSpinAxis = wantsSpin ? 1.0f : 0.0f;
        mFlipAxis = wantsFlip ? 1.0f : 0.0f;
        if (_AIrand() & 1) {
            mSpinAxis = -mSpinAxis;
        }
        if (_AIrand() & 1) {
            mFlipAxis = -mFlipAxis;
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", setupCrouch__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// 62.7%: not analysed.
void cComputer::setupCrouch(tControlCmd* cmd)
{
    float scale;
    if (mAccuracy == 1.0f) {
        scale = 1.0f;
    } else {
        scale = mAccuracy / 2.211699f;
    }
    if (Speed < 833.3333f) {
        scale = 1.0f;
    }
    cmd->CruiseCmd.CruiseCrouch = static_cast<int>(scale * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", setupRecklessCrouch__9cComputerP11tControlCmd);
#ifdef SKIP_ASM
// 65.6%: not analysed.
void cComputer::setupRecklessCrouch(tControlCmd* cmd)
{
    float scale;
    if (mAccuracy == 1.0f) {
        scale = 1.0f;
    } else {
        scale = mAccuracy / 2.211699f;
    }
    if (Speed < 833.3333f) {
        scale = 1.0f;
    }
    cmd->CruiseCmd.CruiseCrouch = static_cast<int>(scale * 31.0f);
    cmd->CruiseCmd.BoostHeld = 1;
}
#endif

INCLUDE_ASM("ai/computer", setupWarp__9cComputer);
#ifdef SKIP_ASM
// 83.4%: not analysed.
// How fast his time runs (cBoarder::TimeWarp): faster when he is too far behind the rider he is matched with, slower
// when he is too far ahead.
float cComputer::setupWarp()
{
    int index = CheckID;
    if (index < 0) {
        return 1.0f;
    }
    ASSERT(LoCheckOffset < HiCheckOffset);
    tOpponentInfo* slot = &Slots[index];
    float ahead = -slot->XYDist * fCos(slot->Theta - PathHeading);
    float speed;
    if (ahead < LoCheckOffset) {
        speed = ((ahead - LoCheckOffset) / LoCheckOffset + 1.0f) * 1.1359849f;
    } else if (ahead > HiCheckOffset) {
        speed = 1.0f / (ahead - HiCheckOffset);
        speed *= 2.0487268f;
    } else {
        speed = 1.0f;
    }
    return clamp(speed, 0.7592164f, 1.1961861f);
}
#endif

INCLUDE_ASM("ai/computer", updateSkill__9cComputer);
#ifdef SKIP_ASM
// Once a second: rides better or worse by whether he is ahead of the rider he is matched with.
void cComputer::updateSkill()
{
    cGame* game = gApplication.getGame();
    if (game->AI->Tick % 60 == 0) {
        int index = CheckID;
        if (index < 0) {
            mAccuracy = BaseAccuracy;
        } else if (game->getRider(index)->RaceRanking < RaceRanking) {
            mAccuracy = BaseAccuracy;
        } else {
            mAccuracy = LeadAccuracy;
        }
        ASSERT(mAccuracy > 0.0f);
        ASSERT(mAccuracy <= 1.0f);
    }
}
#endif

INCLUDE_ASM("ai/computer", initSkill__9cComputer);
#ifdef SKIP_ASM
// The rider's two skill factors for the mode, the round and the difficulty.
void cComputer::initSkill()
{
    tRaceRoster& race = *gGameData.getRoster();
    if (race.Mode == kGameModeCircuitRace) {
        int round = race.HeatAndCourse & 0xFFFF;
        unsigned int heat = static_cast<unsigned int>(race.HeatAndCourse) >> 16;
        if (round < 4) {
            LeadAccuracy = 0.40481392f;
            BaseAccuracy = 0.75485283f;
        } else if (round < 6) {
            LeadAccuracy = 0.7084023f;
            BaseAccuracy = 0.9092155f;
        } else {
            LeadAccuracy = 1.0f;
            BaseAccuracy = 1.0f;
        }
        float scale = 1.0f;
        // Retail's jump table has six equal entries: the cases are written out.
        switch (heat) {
        case 0:
            scale = 1.0f;
            break;
        case 1:
            scale = 1.0f;
            break;
        case 2:
            scale = 1.0f;
            break;
        case 3:
            scale = 1.0f;
            break;
        case 4:
            scale = 1.0f;
            break;
        case 5:
            scale = 1.0f;
            break;
        }
        LeadAccuracy *= scale;
        BaseAccuracy *= scale;
    } else if (race.Mode == kGameModePracticeRace) {
        if (race.Difficulty == 0) {
            LeadAccuracy = 0.27413622f;
            BaseAccuracy = 0.6069216f;
        } else if (race.Difficulty == 1) {
            LeadAccuracy = 0.60664713f;
            BaseAccuracy = 0.8423254f;
        } else {
            LeadAccuracy = 1.0f;
            BaseAccuracy = 1.0f;
        }
    } else {
        LeadAccuracy = 0.50875026f;
        BaseAccuracy = 1.0f;
    }
    if (LeadAccuracy > 1.0f) {
        LeadAccuracy = 1.0f;
    }
    if (BaseAccuracy > 1.0f) {
        BaseAccuracy = 1.0f;
    }
    ASSERT(LeadAccuracy > 0.0f);
    ASSERT(BaseAccuracy > 0.0f);
}
#endif

INCLUDE_ASM("ai/computer", writeToReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes its state to a frame of the replay.
void cComputer::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::writeToReplayFrame(data);
    cComputerState* state = this;
    state->StateSize = sizeof(cComputerState);
    state->StateMarker = 0xDEADBEFD;
    data->write(reinterpret_cast<const char*>(state), sizeof(cComputerState));
}
#endif

INCLUDE_ASM("ai/computer", readFromReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads its state back from a frame of the replay.
void cComputer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(static_cast<cComputerState*>(this)), sizeof(cComputerState));
    ASSERT(cComputerState::StateSize == sizeof(cComputerState));
    setCruiseLogic(HandlerIndex);
}
#endif

INCLUDE_ASM("ai/computer", _GLOBAL_$I$__9cComputerii);


INCLUDE_ASM("ai/computer", setCruiseLogic__9cComputeri);


INCLUDE_ASM("ai/computer", _$_9cComputer);
#ifdef SKIP_ASM
// 83.5%: not analysed.
cComputer::~cComputer()
{
}
#endif

INCLUDE_ASM("ai/computer", func_00122090__Fv);
#ifdef SKIP_ASM
// This function and the five after it are the file's copies of cBoarderCache's empty virtual functions.
int func_00122090()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", func_00122098__Fv);
#ifdef SKIP_ASM
int func_00122098()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", func_001220A0__Fv);
#ifdef SKIP_ASM
void func_001220A0()
{
}
#endif

INCLUDE_ASM("ai/computer", func_001220A8__Fv);
#ifdef SKIP_ASM
void func_001220A8()
{
}
#endif

INCLUDE_ASM("ai/computer", func_001220B0__Fv);
#ifdef SKIP_ASM
void func_001220B0()
{
}
#endif

INCLUDE_ASM("ai/computer", func_001220B8__Fv);
#ifdef SKIP_ASM
void func_001220B8()
{
}
#endif

INCLUDE_ASM("ai/computer", computerFreeBlock);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
extern "C" void computerFreeBlock(void* block)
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
