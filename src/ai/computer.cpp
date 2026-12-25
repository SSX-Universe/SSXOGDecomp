// ---- from SSX Tricky's src/ai/computer.cpp ----
#include "common.h"
#ifdef SKIP_ASM
#endif
#ifdef SKIP_ASM
#include "ai/computer.h"
#include "bxassert.h"
#include "ai/ai.h"
#include "string.h"
#include "main/gamedata.h"
// The table main/gamedata.h still declares under SSX Tricky's address.
extern cGameData gGameData;
#include "main/loadmodules.h"
#include "math/eamath.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

unsigned int _AIrand(); // a random number
float fCos(float angle); // cosine

// The part of the game's settings object that the mode is in (gGameData + 0x1278).
struct tComputerSettings {
    /* 0x000 */ char Unknown000[0x278];
    /* 0x278 */ int Mode;
};
extern tComputerSettings D_0027B810;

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

extern int D_0027BA9C[]; // not small data

// The computer's input word in the air and in a spin (descriptive names).
struct tComputerSpinView {
    unsigned int Buttons : 8;
    unsigned int Unknown8 : 4;
    int Spin : 6;
    int Flip : 6;
};
struct tComputerAirView {
    unsigned int Buttons : 8;
    unsigned int Unknown8 : 3;
    unsigned int Left : 1;
    unsigned int Right : 1;
    unsigned int Unknown13 : 1;
    int Turn : 6;
    int Tilt : 6;
};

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
    return getSkillTime(entry->Stats[6]);
}

// The race that is set up: the part of the game's settings object (gGameData) from 0x1278.
struct tComputerRace {
    char Unknown000[0x278];
    int Mode;
    char Unknown27C[8];
    int Round; // the heat in the upper half
    char Unknown288[4];
    int Difficulty;
};
struct tComputerSettingsView {
    char Unknown0000[0x1278];
    tComputerRace Race;
};
static inline tComputerRace& computerRace(cGameData& table)
{
    return reinterpret_cast<tComputerSettingsView&>(table).Race;
}

// The byte of a rider's roster entry that is read here.
struct tComputerEntry {
    char Unknown00[0x1C];
    unsigned char Unknown1C;
};
#endif

// ---- from SSX Tricky's src/ai/player.cpp ----
#include "common.h"
#ifdef SKIP_ASM
#endif
#ifdef SKIP_ASM
#include "ai/player.h"
#include "ai/ai.h"
#include "input/input.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "main/loadmodules.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "ui/overlayman.h"
#include "realmem.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

// The inputs of the tricks: three tables for each value of a roster entry's Unknown5C, with rows of four values.
extern int D_00333098[][3][15][4];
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
void cComputer::Init()
{
    mIsSpinTrick = 0;
    mIsGonnaMessUp = 0;
    mIsNaturalAir = 0;
    Driver = tUnknown41C_0;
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
void cComputer::initAlways()
{
    Init();
    cBoarder::initAlways();
}
#endif

INCLUDE_ASM("ai/computer", getSkill__9cComputer);
#ifdef SKIP_ASM
// 89.5%: not analysed.
float cComputer::getSkill()
{
    if (!D_0027BA9C[0]) {
        return 0.0f;
    }
    if (mAccuracy != 1.0f) {
        return mAccuracy / 1.104f;
    }
    return 1.0f;
}
#endif

INCLUDE_ASM("ai/computer", getControlCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getControlCmd(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tComputerInput));
    updateTimeWarp(setupWarp());
    switch (ControlState) {
    case 5:
        input->Sit.Unknown8 = kFullStick;
        break;
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
    case 18:
        getCruiseCmd(input);
        break;
    case 14:
        getPrewindCmd(input);
        break;
    case 13:
        getNaturalAirCmd(input);
        break;
    case 10:
        getJumpCmd(input);
        break;
    case 16:
        getSpinCmd(input);
        break;
    case 19:
        getAirControlCmd(input);
        break;
    case 20:
        getWipeoutCmd(input);
        break;
    case 21:
        input->Ground.Unknown0 = checkForReset();
        break;
    case 15:
        getRailslideCmd(input);
        break;
    case 8:
        getGateCmd(input);
        break;
    case 9:
    case 17:
        input->Rail.Unknown0 = kFullStick;
        break;
    case 1:
    case 6:
    case 7:
    case 22:
    case 23:
        break;
    }
    updateSkill();
}
#endif

INCLUDE_ASM("ai/computer", getGateCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getGateCmd(tComputerInput* input)
{
    float left = -D_002852F8.getGame()->AI->EventTimer;
    if (left < (mAccuracy == 1.0f ? 30.0f : mAccuracy / 3.2585914f * 30.0f)) {
        input->Rail.Unknown0 = kFullStick;
        return;
    }
    if (left < (mAccuracy == 1.0f ? 60.0f : mAccuracy / 3.2585914f * 60.0f)) {
        input->Rail.Unknown0 = -kFullStick;
        return;
    }
    if (GateRock.X == 0.0f || mDesiredSpeed == 0.0f) {
        mDesiredSpeed = -1.0f;
    } else if (GateRock.X == 1.0f) {
        mDesiredSpeed = 1.0f;
    }
    input->Rail.Unknown0 = static_cast<int>(mDesiredSpeed * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", getPrewindCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 73.3%: not analysed.
void cComputer::getPrewindCmd(tComputerInput* input)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 50.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 14) {
            if (mask & 0x4000) {
                if (Unknown160 < mDesiredSpeed - 138.88889f) {
                    input->Steer.Unknown3 = 1;
                }
                input->Steer.Unknown1 = 1;
            }
            break;
        }
    }
    input->Steer.Unknown16 = static_cast<int>(calcTurn(IntersectPos) * 31.0f);
    input->Steer.Unknown4 = static_cast<int>(mSpinAxis * 31.0f);
    input->Steer.Unknown10 = static_cast<int>(mFlipAxis * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", getJumpCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getJumpCmd(tComputerInput* input)
{
}
#endif

INCLUDE_ASM("ai/computer", getCruiseCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 87.2%: not analysed.
void cComputer::getCruiseCmd(tComputerInput* input)
{
    input->Ground.Unknown0 = checkForReset();
    int value;
    if (checkForPunching(&value)) {
        input->Attack.Unknown7 = value;
        input->Attack.Unknown6 = value ^ 1;
    }
    (this->*CurrentHandler)(input);
}
#endif

INCLUDE_ASM("ai/computer", getNaturalAirCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getNaturalAirCmd(tComputerInput* input)
{
    mIsNaturalAir = 1;
    mIsSpinTrick = 0;
    mIsGonnaMessUp = 0;
    if (AirPredictor.getUnknown08() < 0.5f) {
        input->Sit.Unknown8 = static_cast<int>(-calcTurn(IntersectPos) * 31.0f);
        mGrabID = kIS_NoGrab;
    }
}
#endif

INCLUDE_ASM("ai/computer", getWipeoutCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getWipeoutCmd(tComputerInput* input)
{
    input->Ground.Unknown1 = 0;
    input->Ground.Unknown7 = 0;
    input->Ground.Unknown0 = checkForReset();
}
#endif

INCLUDE_ASM("ai/computer", getRailslideCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::getRailslideCmd(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (checkForJumpEvent(&mDesiredSpeed, &passed, &left, &right) && passed) {
        input->Air.Unknown1 = 1;
        setupPrewindState(left, right);
        return;
    }
    float turn = clamp(-Side.Vector.Z * 2.0f, -1.0f, 1.0f);
    float size = EA::Math::fAbs(turn);
    if (size > 0.1f) {
        input->Air.Unknown5 = static_cast<int>(turn * 31.0f);
    } else if (rollSkill(Entry->Stats[kAbility_Trick])) {
        input->Air.Unknown3 = 1;
        if (mSpinAxis == 0.0f) {
            mSpinAxis = turn;
        }
        float away = mSpinAxis < 0.0f ? 1.0f : -1.0f;
        input->Air.Unknown5 = static_cast<int>(away * 31.0f);
    }
}
#endif

INCLUDE_ASM("ai/computer", getAirControlCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 79.7%: checked against the assembly; the behaviour is the same; the two skill-time blocks are laid out
// differently (4 bytes short), and retail reaches the landing point as 0x30 from an address part way into the
// rider.
// The buttons in the air: the trick held, a hit at a rider alongside, and turning to the landing.
void cComputer::getAirControlCmd(tComputerInput* input)
{
    float time = AirPredictor.getUnknown08();
    if (mGrabID != 0x1A) {
        if (time < getJumpTime(mIsGonnaMessUp, Entry)) {
            mGrabID = 0x1A;
        }
    }
    reinterpret_cast<tComputerSpinView*>(input)->Buttons = mGrabID;
    if (mGrabID != 0x1A) {
        return;
    }
    if (mIsNaturalAir) {
        float needed = getSkillTime(Entry->Stats[6]);
        if (needed < AirPredictor.getUnknown4C() && needed < time) {
            mGrabID = chooseRandomGrab();
            mIsNaturalAir = 0;
        }
    }
    int side;
    if (checkForPunching(&side)) {
        reinterpret_cast<tComputerAirView*>(input)->Right = side & 1;
        reinterpret_cast<tComputerAirView*>(input)->Left = (side ^ 1) & 1;
    }
    reinterpret_cast<tComputerAirView*>(input)->Turn = EA::Math::floatToInt(-calcTurn(IntersectPos) * 31.0f);
    t4Vector landing = AirPredictor.GuessLandNormal;
    reinterpret_cast<tComputerAirView*>(input)->Tilt = EA::Math::floatToInt(-calcTilt(landing) * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", getSpinCmd__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 58.5%: checked against the assembly; the behaviour is the same; the registers and the order around the two turn
// tests; retail keeps the period in a register for the flip's remainder too.
// Holds the spin and the flip until there is just time to finish the turn before landing.
void cComputer::getSpinCmd(tComputerInput* input)
{
    float time = AirPredictor.getUnknown08();
    if (mIsSpinTrick) {
        if (mFlipAxis != 0.0f) {
            int angle = EA::Math::floatToInt(FlipAngle * 57.2957764f);
            int rest = __builtin_abs(angle) % 360;
            if (340 < rest || rest < 5) {
                if (time < 6.2831855f / EA::Math::fAbs(Handler->FlipSpeed)) {
                    mFlipAxis = 0.0f;
                }
            }
        }
        if (mSpinAxis != 0.0f) {
            int angle = EA::Math::floatToInt(SpinAngle * 57.2957764f);
            int period = 180;
            if (BoardKind == 2) {
                period = 360;
            }
            if (isNearTurn(angle, period)) {
                if (time < period * 0.0174532924f / EA::Math::fAbs(Handler->SpinSpeed)) {
                    mSpinAxis = 0.0f;
                }
            }
        }
    }
    if (mGrabID != 0x1A) {
        if (time < getJumpTime(mIsGonnaMessUp, Entry)) {
            mGrabID = 0x1A;
        }
    }
    reinterpret_cast<tComputerSpinView*>(input)->Spin = EA::Math::floatToInt(mSpinAxis * 31.0f);
    reinterpret_cast<tComputerSpinView*>(input)->Flip = EA::Math::floatToInt(mFlipAxis * 31.0f);
    reinterpret_cast<tComputerSpinView*>(input)->Buttons = mGrabID;
}
#endif

INCLUDE_ASM("ai/computer", checkForRail__9cComputer);
#ifdef SKIP_ASM
int cComputer::checkForRail()
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 0.0f,
                                                     &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 18) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", checkForJumpEvent__9cComputerPfPiT2T2);
#ifdef SKIP_ASM
bool cComputer::checkForJumpEvent(float* angle, int* passed, int* left, int* right)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 300.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 14) {
            int arg = events[i]->Arg;
            *angle = (arg >> 2) * 27.777777f;
            *left = (arg >> 1) & 1;
            *right = arg & 1;
            *passed = events[i]->ParamStart <= PathParam;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForSpeedZone__9cComputerPfPi);
#ifdef SKIP_ASM
bool cComputer::checkForSpeedZone(float* angle, int* passed)
{
    tPathEventNode** events;
    int mask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + 600.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 16) {
            *angle = events[i]->Arg * 27.777777f;
            *passed = PathParam >= events[i]->ParamStart;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForPunching__9cComputerPi);
#ifdef SKIP_ASM
// 80.0%: checked against the assembly; the behaviour is the same; retail reads the game through
// %lo(D_002852F8+0x6EC), indexes the rider afresh in the loop (ours steps a pointer and tests the loop twice) and
// uses other float registers.
// Looks for a rider beside this one to hit: returns whether there is one, and which side it is on.
bool cComputer::checkForPunching(int* side)
{
    if (Unknown1E0 == 2 || Unknown1E0 == 3) {
        return false;
    }
    if (D_002852F8.getGame()->AI->Tick % 60 != 0) {
        return false;
    }
    float roll = _AIrand() % 100;
    float chance = mAccuracy != 1.0f ? 1.0f - mAccuracy / 61.050213f : 0.0f;
    if (20.0f < roll * chance) {
        return false;
    }
    if (D_0027B810.Mode == 0) {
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
    cGame* game = D_002852F8.getGame();
    for (int i = 0; i < game->AI->NumberOfRidersAllocated; i++) {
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
bool cComputer::checkForTargets(int* value)
{
    if (mTargetID >= 0) {
        if (Slots[mTargetID].XYDist > 750.0f || PathDistXY > 500.0f) {
            mTargetID = -1;
        }
    }
    if (mTargetID < 0 && PathDistXY < 450.0f && D_002852F8.getGame()->AI->Tick % 12 == 0) {
        float best = 1e10f;
        for (int i = 0; i < D_002852F8.getGame()->AI->NumberOfRidersAllocated; i++) {
            if (i != AIIndex) {
                cBoarder* other = D_002852F8.getGame()->getRider(i);
                if (other->Entry->Unknown50 == Entry->Unknown50 && other->Entry->Unknown50 != 8) {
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
bool cComputer::checkForAttack(int index)
{
    if (D_0027B810.Mode == 0) {
        return true;
    }
    if (Slots[index].Unknown0C > reinterpret_cast<tComputerEntry*>(Entry)->Unknown1C * 0.0f) {
        Slots[index].Unknown0C = 0;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", isFarBehind__9cComputer);
#ifdef SKIP_ASM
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
    } else if (D_0027B810.Mode == 0) {
        if (PathDistXY < 1500.0f) {
            mWanderTime = 0;
        } else {
            mWanderTime++;
        }
    } else if (MotionState == MS_Air || MotionState == MS_WipeoutRecover || PathDistXY < 1000.0f) {
        wrong = false;
        mWanderTime = 0;
        if (MotionState == MS_Air && AirPredictor.getUnknown4C() > 30.0f) {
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
// Picks what the rider does in the next jump: a trick for the better riders, and which ways it spins.
void cComputer::setupPrewindState(int left, int right)
{
    int spin = 0;
    mGrabID = kIS_NoGrab;
    if (left || right) {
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
        mSpinAxis = left ? 1.0f : 0.0f;
        mFlipAxis = right ? 1.0f : 0.0f;
        if (_AIrand() & 1) {
            mSpinAxis = -mSpinAxis;
        }
        if (_AIrand() & 1) {
            mFlipAxis = -mFlipAxis;
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", setupCrouch__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 62.7%: not analysed.
void cComputer::setupCrouch(tComputerInput* input)
{
    float scale;
    if (mAccuracy == 1.0f) {
        scale = 1.0f;
    } else {
        scale = mAccuracy / 2.211699f;
    }
    if (Unknown160 < 833.3333f) {
        scale = 1.0f;
    }
    input->Tuck.Unknown14 = static_cast<int>(scale * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", setupRecklessCrouch__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 65.6%: not analysed.
void cComputer::setupRecklessCrouch(tComputerInput* input)
{
    float scale;
    if (mAccuracy == 1.0f) {
        scale = 1.0f;
    } else {
        scale = mAccuracy / 2.211699f;
    }
    if (Unknown160 < 833.3333f) {
        scale = 1.0f;
    }
    input->Tuck.Unknown14 = static_cast<int>(scale * 31.0f);
    input->Tuck.Unknown4 = 1;
}
#endif

INCLUDE_ASM("ai/computer", setupWarp__9cComputer);
#ifdef SKIP_ASM
// 83.4%: not analysed.
// How fast the rider should go for how far ahead the rider he follows is.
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
// 95.0%: checked against the assembly; the behaviour is the same; the closing assertions' compares and the epilogue
// are arranged differently.
void cComputer::updateSkill()
{
    cGame* game = D_002852F8.getGame();
    if (game->AI->Tick % 60 == 0) {
        int index = CheckID;
        if (index < 0) {
            mAccuracy = BaseAccuracy;
        } else if (game->getRider(index)->RaceRanking < RaceRanking) {
            mAccuracy = BaseAccuracy;
        } else {
            mAccuracy = LeadAccuracy;
        }
    }
    ASSERT(mAccuracy > 0.0f);
    ASSERT(mAccuracy <= 1.0f);
}
#endif

INCLUDE_ASM("ai/computer", initSkill__9cComputer);
#ifdef SKIP_ASM
// The rider's two skill factors for the mode, the round and the difficulty.
void cComputer::initSkill()
{
    tComputerRace& race = computerRace(gGameData);
    if (race.Mode == 4) {
        int round = race.Round & 0xFFFF;
        unsigned int heat = static_cast<unsigned int>(race.Round) >> 16;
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
    } else if (race.Mode == 2) {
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
// No reference to this function or to the next one is known.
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
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
