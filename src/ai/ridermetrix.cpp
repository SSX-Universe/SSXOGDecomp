#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/ridersequenceinfo.h"
#include "bxassert.h"
#include "main/game.h"
#include "replay/frame.h"
#include "replay/replay.h"
#include "main/gametable.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"

#include <string.h>

extern "C" {
void gGenTrickName(char* text, const tTrickName* trick);
float evLand(cRiderMetrix* scoring, int which, int fakie, int steep);
}
// The parts of a trick's name, by the fields of tTrickNameDef.
extern const char* gStrTrickNameMonster[];
extern const char* gStrTrickNameOrient[];
extern const char* D_00278D58[];
extern const char* gStrTrickNameSpin[];
extern const char* gStrTrickNameSpecial[];
extern const char* D_00278DB0[];
extern const char* gStrTrickNameFlip[];
extern const char* gStrTrickNameLand[];
extern const char* gStrTrickNameGrab[];
extern const char* gStrTrickNameRail[];
extern const char* gStrTrickNameRailspin[];
extern const char* D_00278FD0[];
extern const char* D_002C42A0[2]; // sized: in small data, so addressed off gp
extern int kRiderTrickIndex[];
extern cGameData gGameData;
extern tTrickName kTrickBooks[];
extern "C" int sprintf(char* buffer, const char* format, ...);
// The special tricks by the spin (which way and how far) and the flips; the second table for a steep take-off.
extern unsigned char gKickerSpecial[][7][4];
extern unsigned char gWallSpecial[][7][4];
// What the list of tricks reads of the rider's roster entry (descriptive name).
struct tScoringRiderEntry {
    char Unknown00[0x54];
    signed char Unknown54;
};
extern cBXAudio* gpBXAudio;
extern float D_002C4308[];

// tTrickNameDef's fields as one 64-bit word, which the writes here take it for (descriptive name).
struct tTrickNameBits {
    unsigned long special : 8;
    unsigned long grab : 8;
    unsigned long lateGrab : 8;
    unsigned long spin : 4;
    unsigned long postSpin : 4;
    unsigned long monster : 4;
    unsigned long railSpin : 4;
    unsigned long flip : 4;
    unsigned long rail : 4;
    unsigned long takeoff : 4;
    unsigned long land : 4;
    unsigned long reps : 3;
    unsigned long orient : 3;
    unsigned long toLate : 2;
};

// The two words of the sound object (gpBXAudio) a rail changes (descriptive names).
struct tRiderVoiceState {
    char Unknown00000[0x8BB38];
    int Unknown8BB38;
    int Unknown8BB3C;
};
extern "C" void func_00138540(cRiderMetrix* scoring, const tTrickName* trick);
#endif

INCLUDE_ASM("ai/ridermetrix", gGenTrickName);
#ifdef SKIP_ASM
// Writes a trick's name from the parts the tables give.
void gGenTrickName(char* text, const tTrickName* trick)
{
    const tTrickNameDef* name = reinterpret_cast<const tTrickNameDef*>(trick);
    sprintf(text, "%s%s%s%s%s%s%s%s%s%s%s%s%s%s", gStrTrickNameRail[name->rail], gStrTrickNameRailspin[name->railSpin], gStrTrickNameMonster[name->takeoff],
                  gStrTrickNameOrient[name->orient], D_00278D58[name->spin], gStrTrickNameSpin[name->reps], gStrTrickNameSpecial[name->flip],
                  D_00278DB0[name->special], gStrTrickNameFlip[name->postSpin], D_00278FD0[name->grab],
                  D_002C42A0[name->toLate], D_00278FD0[name->lateGrab], gStrTrickNameLand[name->land],
                  gStrTrickNameGrab[name->monster]);
}
#endif

INCLUDE_ASM("ai/ridermetrix", __12cRiderMetrix);
#ifdef SKIP_ASM
cRiderMetrix::cRiderMetrix()
{
    Rider = 0;
    reset();
    evReset();
}
#endif

INCLUDE_ASM("ai/ridermetrix", getCurTrickPower__12cRiderMetrix);
#ifdef SKIP_ASM
float cRiderMetrix::getCurTrickPower()
{
    float points = CurTrickPower * 0.6786545f;
    return points < 0.0f ? 0.0f : points;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getCurTrickPointsWithMult__12cRiderMetrix);
#ifdef SKIP_ASM
int cRiderMetrix::getCurTrickPointsWithMult()
{
    ASSERT(Multiplier >= 1.0f);
    float points = Multiplier * CurTrickPower * 0.6786545f;
    if (points < 0.0f) {
        return 0;
    }
    int score = EA::Math::floatToInt(points * 10000.0f + 5.0f);
    return score - score % 10;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getCurTrickPoints__12cRiderMetrix);
#ifdef SKIP_ASM
int cRiderMetrix::getCurTrickPoints()
{
    float points = CurTrickPower * 0.6786545f;
    if (points < 0.0f) {
        return 0;
    }
    int score = EA::Math::floatToInt(points * 10000.0f + 5.0f);
    return score - score % 10;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getShownTrickName__12cRiderMetrixPi);
#ifdef SKIP_ASM
char* cRiderMetrix::getShownTrickName(int* flag)
{
    *flag = 0;
    for (int i = 0; i < 10; i++) {
        int type = Messages[i].Type;
        *flag = type == kHFX_RepeatTrickName;
        if (*flag || type == kHFX_TrickName) {
            return Text;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/ridermetrix", reset__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::reset()
{
    MEM_fill(Unknown60, 0, 0x74);
    UnknownC4 = -1;
    tScoreMessage* message = Messages;
    for (int i = 0; i < 10; i++, message++) {
        message->Type = kHFX_None;
    }
    MEM_fill(History, 0, 0x28);
    ScoreIsZero = 0;
    HistoryNext = 0;
    Multiplier = 1.0f;
    Unknown28 = 1.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evReset__12cRiderMetrix);
#ifdef SKIP_ASM
float cRiderMetrix::evReset()
{
    int score = getCurTrickPointsWithMult();
    if (score > 0) {
        addHUDfx(kHFX_LosePoints, score, 1.5f);
    }
    resetCurTrick();
    Unknown74++;
    return -0.11108152f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evAddPoints__12cRiderMetrixi);
#ifdef SKIP_ASM
float cRiderMetrix::evAddPoints(int points)
{
    Unknown7C += points;
    addHUDfx(kHFX_AwardPoints, points, 2.5f);
    if (points == 500) {
        Unknown80++;
    }
    if (points == 2000) {
        Unknown84++;
    }
    if (points == 5000) {
        Unknown88++;
    }
    return 0.04001183f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", addTimeBonus__12cRiderMetrixf);
#ifdef SKIP_ASM
void cRiderMetrix::addTimeBonus(float value)
{
    addHUDfx(kHFX_TimeBonus, EA::Math::floatToInt(value), 2.5f);
    if (EA::Math::floatToInt(value) == 1) {
        Unknown8C++;
    }
    if (EA::Math::floatToInt(value) == 5) {
        Unknown90++;
    }
    if (EA::Math::floatToInt(value) == 10) {
        Unknown94++;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evCheckpoint__12cRiderMetrixif);
#ifdef SKIP_ASM
void cRiderMetrix::evCheckpoint(int kind, float value)
{
    gpBXAudio->SayCheckpoint();
    if (kind) {
        addHUDfx(kHFX_CheckpointTime, EA::Math::floatToInt(value), 2.5f);
    } else {
        addHUDfx(kHFX_CheckpointLead, EA::Math::floatToInt(-value), 5.0f);
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", showLapsLeft__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::showLapsLeft(int count)
{
    if (count >= 2) {
        addHUDfx(kHFX_LapsLeft, count, 2.5f);
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00136E80__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::func_00136E80()
{
    if (isCommentedOn()) {
        gpBXAudio->func_001F1698();
    }
    addHUDfx(0xE, -1, 1.5f);
}
#endif

INCLUDE_ASM("ai/ridermetrix", evCollectMultiplier__12cRiderMetrixf);
#ifdef SKIP_ASM
void cRiderMetrix::evCollectMultiplier(float multiplier)
{
    ASSERT(multiplier >= 1.0f);
    if (EA::Math::floatToInt(multiplier) == 2) {
        Unknown98++;
    }
    if (EA::Math::floatToInt(multiplier) == 3) {
        Unknown9C++;
    }
    if (EA::Math::floatToInt(multiplier) == 5) {
        UnknownA0++;
    }
    if (Multiplier < multiplier) {
        addHUDfx(kHFX_TrickMultiplier, EA::Math::floatToInt(multiplier), -1.0f);
        Multiplier = multiplier;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evFrag__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::evFrag()
{
    UnknownA4++;
    addHUDfx(kHFX_Frag, 0, 1.5f);
}
#endif

INCLUDE_ASM("ai/ridermetrix", addSpeed__12cRiderMetrixf);
#ifdef SKIP_ASM
void cRiderMetrix::addSpeed(float value)
{
    UnknownBC += value * 0.0360000022f;
    UnknownC0 += 1.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evSpin__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::evSpin(int angle)
{
    Spin = angle;
    int rounded = roundToHalfTurn(angle < 0 ? -angle : angle);
    if (BestSpin < rounded) {
        BestSpin = rounded;
        CurTrickPower += 0.07035434f;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evFlip__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::evFlip(int angle)
{
    Flip = angle;
    int rounded = roundToHalfTurn(angle < 0 ? -angle : angle);
    if (BestFlip < rounded && rounded % 360 == 0) {
        BestFlip = rounded;
        CurTrickPower += 0.24898997f;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evGrabHold__12cRiderMetrixi);
#ifdef SKIP_ASM
// A grab starts: its points by how many the trick already has, and the rate they grow at by the clip.
void cRiderMetrix::evGrabHold(int clip)
{
    int count;
    for (count = 0; count < 3; count++) {
        if (Grabs[count] == 0) {
            break;
        }
    }
    CurGrabHoldTicks = 0;
    CurTrickPower += (count + 1) * 0.04229752f;
    switch (clip) {
    case kAID_T_CANADIAN:
    case kAID_T_CHICKENSALAD:
    case kAID_T_CRAIL:
    case kAID_T_IGUANA:
    case kAID_T_MELANCHOLY:
    case kAID_T_ROCKET:
    case kAID_T_SKUNK:
    case kAID_T_SLOBAIR:
    case kAID_T_SPAGHETTI:
    case kAID_T_STALEMASKY:
    case kAID_T_SWISSCHEESE:
    case kAID_TW_INDY:
    case kAID_TW_METHOD:
    case kAID_TW_MUTE:
    case kAID_TW_STALEFISH:
        Unknown28 = 2.0f;
        break;
    case kAID_TW_CANADIAN:
    case kAID_TW_CHICKENSALAD:
    case kAID_TW_CRAIL:
    case kAID_TW_IGUANA:
    case kAID_TW_MELANCHOLY:
    case kAID_TW_ROCKET:
    case kAID_TW_SKUNK:
    case kAID_TW_SLOBAIR:
    case kAID_TW_SPAGHETTI:
    case kAID_TW_STALEMASKY:
    case kAID_TW_SWISSCHEESE:
        Unknown28 = 4.0f;
        break;
    case kAID_T_CROSS:
    case kAID_T_EXPERIMENT:
    case kAID_TW_FLYINGSQUIRREL:
    case kAID_TW_STIFFY:
        Unknown28 = 2.5f;
        break;
    case kAID_TW_CROSS:
    case kAID_TW_EXPERIMENT:
        Unknown28 = 5.0f;
        break;
    case kAID_T_FLYINGSQUIRREL:
    case kAID_T_STIFFY:
        Unknown28 = 1.25f;
        break;
    case kAID_T_INDY:
    case kAID_T_METHOD:
    case kAID_T_MUTE:
    case kAID_T_STALEFISH:
        Unknown28 = 1.0f;
        break;
    case kAID_T_JAPAN:
    case kAID_T_LEIN:
    case kAID_T_NUCLEAR:
    case kAID_T_ROASTBEEF:
    case kAID_T_SEATBELTAIR:
        Unknown28 = 1.5f;
        break;
    case kAID_TW_JAPAN:
    case kAID_TW_LEIN:
    case kAID_TW_NUCLEAR:
    case kAID_TW_ROASTBEEF:
    case kAID_TW_SEATBELTAIR:
        Unknown28 = 3.0f;
        break;
    case kAID_T_NOSEGRAB:
    case kAID_T_TAILGRAB:
        Unknown28 = 1.75f;
        break;
    case kAID_TW_NOSEGRAB:
    case kAID_TW_TAILGRAB:
        Unknown28 = 3.5f;
        break;
    default:
        ASSERT(0);
        break;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", setGrabPower__12cRiderMetrixi);
#ifdef SKIP_ASM
// The rate a grab's points grow at, by the clip.
void cRiderMetrix::setGrabPower(int clip)
{
    switch (clip) {
    case kAID_T_CANADIAN:
    case kAID_T_CHICKENSALAD:
    case kAID_T_CRAIL:
    case kAID_T_IGUANA:
    case kAID_T_MELANCHOLY:
    case kAID_T_ROCKET:
    case kAID_T_SKUNK:
    case kAID_T_SLOBAIR:
    case kAID_T_SPAGHETTI:
    case kAID_T_STALEMASKY:
    case kAID_T_SWISSCHEESE:
    case kAID_TW_INDY:
    case kAID_TW_METHOD:
    case kAID_TW_MUTE:
    case kAID_TW_STALEFISH:
        Unknown28 = 2.0f;
        break;
    case kAID_TW_CANADIAN:
    case kAID_TW_CHICKENSALAD:
    case kAID_TW_CRAIL:
    case kAID_TW_IGUANA:
    case kAID_TW_MELANCHOLY:
    case kAID_TW_ROCKET:
    case kAID_TW_SKUNK:
    case kAID_TW_SLOBAIR:
    case kAID_TW_SPAGHETTI:
    case kAID_TW_STALEMASKY:
    case kAID_TW_SWISSCHEESE:
        Unknown28 = 4.0f;
        break;
    case kAID_T_CROSS:
    case kAID_T_EXPERIMENT:
    case kAID_TW_FLYINGSQUIRREL:
    case kAID_TW_STIFFY:
        Unknown28 = 2.5f;
        break;
    case kAID_TW_CROSS:
    case kAID_TW_EXPERIMENT:
        Unknown28 = 5.0f;
        break;
    case kAID_T_FLYINGSQUIRREL:
    case kAID_T_STIFFY:
        Unknown28 = 1.25f;
        break;
    case kAID_T_INDY:
    case kAID_T_METHOD:
    case kAID_T_MUTE:
    case kAID_T_STALEFISH:
        Unknown28 = 1.0f;
        break;
    case kAID_T_JAPAN:
    case kAID_T_LEIN:
    case kAID_T_NUCLEAR:
    case kAID_T_ROASTBEEF:
    case kAID_T_SEATBELTAIR:
        Unknown28 = 1.5f;
        break;
    case kAID_TW_JAPAN:
    case kAID_TW_LEIN:
    case kAID_TW_NUCLEAR:
    case kAID_TW_ROASTBEEF:
    case kAID_TW_SEATBELTAIR:
        Unknown28 = 3.0f;
        break;
    case kAID_T_NOSEGRAB:
    case kAID_T_TAILGRAB:
        Unknown28 = 1.75f;
        break;
    case kAID_TW_NOSEGRAB:
    case kAID_TW_TAILGRAB:
        Unknown28 = 3.5f;
        break;
    default:
        ASSERT(0);
        break;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evReleaseGrab__12cRiderMetrixi);
#ifdef SKIP_ASM
// A grab ends: it goes into the trick, and its time into the run's total.
void cRiderMetrix::evReleaseGrab(int clip)
{
    if (CurGrabHoldTicks >= 0) {
        int id = 0;
        switch (clip) {
        case kAID_T_CANADIAN:
            id = 1;
            break;
        case kAID_TW_CANADIAN:
            id = 2;
            break;
        case kAID_T_CHICKENSALAD:
            id = 3;
            break;
        case kAID_TW_CHICKENSALAD:
            id = 4;
            break;
        case kAID_T_CRAIL:
            id = 5;
            break;
        case kAID_TW_CRAIL:
            id = 6;
            break;
        case kAID_T_CROSS:
            id = 7;
            break;
        case kAID_TW_CROSS:
            id = 8;
            break;
        case kAID_T_EXPERIMENT:
            id = 9;
            break;
        case kAID_TW_EXPERIMENT:
            id = 10;
            break;
        case kAID_T_FLYINGSQUIRREL:
            id = 11;
            break;
        case kAID_TW_FLYINGSQUIRREL:
            id = 12;
            break;
        case kAID_T_IGUANA:
            id = 13;
            break;
        case kAID_TW_IGUANA:
            id = 14;
            break;
        case kAID_T_INDY:
            id = 15;
            break;
        case kAID_TW_INDY:
            id = 16;
            break;
        case kAID_T_JAPAN:
            id = 17;
            break;
        case kAID_TW_JAPAN:
            id = 18;
            break;
        case kAID_T_LEIN:
            id = 19;
            break;
        case kAID_TW_LEIN:
            id = 20;
            break;
        case kAID_T_MELANCHOLY:
            id = 21;
            break;
        case kAID_TW_MELANCHOLY:
            id = 22;
            break;
        case kAID_T_METHOD:
            id = 23;
            break;
        case kAID_TW_METHOD:
            id = 24;
            break;
        case kAID_T_MUTE:
            id = 25;
            break;
        case kAID_TW_MUTE:
            id = 26;
            break;
        case kAID_T_NOSEGRAB:
            id = 27;
            break;
        case kAID_TW_NOSEGRAB:
            id = 28;
            break;
        case kAID_T_NUCLEAR:
            id = 29;
            break;
        case kAID_TW_NUCLEAR:
            id = 30;
            break;
        case kAID_T_ROASTBEEF:
            id = 31;
            break;
        case kAID_TW_ROASTBEEF:
            id = 32;
            break;
        case kAID_T_ROCKET:
            id = 33;
            break;
        case kAID_TW_ROCKET:
            id = 34;
            break;
        case kAID_T_SEATBELTAIR:
            id = 35;
            break;
        case kAID_TW_SEATBELTAIR:
            id = 36;
            break;
        case kAID_T_SKUNK:
            id = 37;
            break;
        case kAID_TW_SKUNK:
            id = 38;
            break;
        case kAID_T_SLOBAIR:
            id = 39;
            break;
        case kAID_TW_SLOBAIR:
            id = 40;
            break;
        case kAID_T_SPAGHETTI:
            id = 41;
            break;
        case kAID_TW_SPAGHETTI:
            id = 42;
            break;
        case kAID_T_STIFFY:
            id = 43;
            break;
        case kAID_TW_STIFFY:
            id = 44;
            break;
        case kAID_T_STALEFISH:
            id = 45;
            break;
        case kAID_TW_STALEFISH:
            id = 46;
            break;
        case kAID_T_STALEMASKY:
            id = 47;
            break;
        case kAID_TW_STALEMASKY:
            id = 48;
            break;
        case kAID_T_SWISSCHEESE:
            id = 49;
            break;
        case kAID_TW_SWISSCHEESE:
            id = 50;
            break;
        case kAID_T_TAILGRAB:
            id = 51;
            break;
        case kAID_TW_TAILGRAB:
            id = 52;
            break;
        }
        addGrab(id);
        Unknown60[2]++;
        *reinterpret_cast<float*>(&UnknownAC[1]) += CurGrabHoldTicks * (1.0f / 60.0f);
        CurGrabHoldTicks = -1;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evLateSpin__12cRiderMetrixi);
#ifdef SKIP_ASM
float cRiderMetrix::evLateSpin(int arg)
{
    tTrickName trick;
    if (buildTrickName(&trick, 0, arg, 0)) {
        addTrick(&trick, addToHistory(&trick) > 0);
    }
    Spin = 0;
    Flip = 0;
    BestSpin = 0;
    BestFlip = 0;
    Unknown3C = 0;
    InitTrickRailslideMode = 0;
    CurGrabHoldTicks = -1;
    CurTrickRailTicks = -1;
    MEM_fill(Grabs, 0, sizeof(Grabs));
    evTakeoff(arg, 0, 0, 1);
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evTakeoff__12cRiderMetrixiiii);
#ifdef SKIP_ASM
// A rail starts or ends: the rail left is named and scored, then the new one noted.
float cRiderMetrix::evTakeoff(int arg, int a, int b, int c)
{
    if (isCommentedOn()) {
        tRiderVoiceState* voice = reinterpret_cast<tRiderVoiceState*>(gpBXAudio);
        voice->Unknown8BB38 = 0;
        voice->Unknown8BB3C = 1;
    }
    float result = 0.0f;
    if (InitTrickRailslideMode != 0) {
        Spin = roundToHalfTurn(Spin);
        int halves = __builtin_abs(Spin / 180);
        Unknown60[3]++;
        *reinterpret_cast<float*>(&UnknownAC[2]) += CurTrickRailTicks * (1.0f / 60.0f);
        tTrickName name;
        MEM_fill(&name, 0, sizeof(name));
        reinterpret_cast<tTrickNameBits*>(&name)->rail = a;
        reinterpret_cast<tTrickNameBits*>(&name)->railSpin = halves;
        addTrick(&name, false);
        func_00138540(this, &name);
        result = getCurTrickPower();
        int points = getCurTrickPointsWithMult();
        if (points > 0) {
            addHUDfx(kHFX_EarnPoints, points, 2.5f);
            UnknownD0 += points;
            if (UnknownC4 < points) {
                UnknownC4 = points;
                *reinterpret_cast<tTrickName*>(UnknownC8) = name;
            }
        }
        resetCurTrick();
        Multiplier = arg ? 1.3f : 1.0f;
    }
    if (CurTrickAirTicks < 0) {
        CurTrickAirTicks = 0;
    }
    InitTrickIsFakie = arg;
    Unknown14 = b;
    InitTrickRailslideMode = a;
    Unknown18 = c;
    return result;
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_001377B8__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::func_001377B8()
{
    if (!Unknown3C) {
        Unknown3C = 1;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evLand);
#ifdef SKIP_ASM
// A trick is landed (which: it goes on as a rail or manual): it is named and its points counted, less the more
// often it was done lately; a rider who did not land it (Unknown418 not negative) gets nothing.
float evLand(cRiderMetrix* scoring, int which, int fakie, int steep)
{
    tTrickName trick;
    int repeats = 0;
    int named = scoring->buildTrickName(&trick, which, fakie, steep);
    if (named) {
        if (scoring->InitTrickRailslideMode) {
            scoring->CurTrickPower += 0.19987728f;
        }
        if (which) {
            scoring->CurTrickPower += 0.18031093f;
        }
        if (scoring->Unknown18 == 0) {
            repeats = scoring->addToHistory(&trick);
        }
        scoring->addTrick(&trick, repeats > 0);
        func_00138540(scoring, &trick);
    } else {
        repeats = 0;
    }
    if (scoring->Rider->FinishTime >= 0) {
        scoring->resetCurTrick();
        scoring->Multiplier = 1.0f;
        return 0.0f;
    }
    float result = scoring->getCurTrickPower() / (repeats + 1);
    scoring->Unknown60[0] += __builtin_abs(scoring->Spin);
    scoring->Unknown60[1] += __builtin_abs(scoring->Flip);
    int points = scoring->getCurTrickPointsWithMult() / (repeats + 1);
    if (points > 0) {
        if (repeats > 0) {
            scoring->addHUDfx(kHFX_EarnRepeatPoints, points, 2.5f);
        } else {
            scoring->addHUDfx(kHFX_EarnPoints, points, 2.5f);
        }
        scoring->UnknownD0 += points;
        scoring->Unknown60[4]++;
    }
    if (named && scoring->UnknownC4 < points) {
        scoring->UnknownC4 = points;
        *reinterpret_cast<tTrickName*>(scoring->UnknownC8) = trick;
    }
    float time = scoring->CurTrickAirTicks * (1.0f / 60.0f);
    if (time > 0.0f) {
        *reinterpret_cast<float*>(&scoring->UnknownAC[0]) += time;
        if (*reinterpret_cast<float*>(&scoring->UnknownAC[3]) < time) {
            *reinterpret_cast<float*>(&scoring->UnknownAC[3]) = time;
        }
    }
    if (which) {
        int count = scoring->CurTrickRailTicks;
        scoring->resetCurTrick();
        scoring->CurTrickRailTicks = count + 1;
    } else {
        scoring->resetCurTrick();
    }
    scoring->InitTrickRailslideMode = which;
    scoring->Multiplier = 1.0f;
    return result;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evWipeout__12cRiderMetrixb);
#ifdef SKIP_ASM
float cRiderMetrix::evWipeout(bool value)
{
    if (value) {
        UnknownA8++;
        addHUDfx(kHFX_Death, 0, 1.5f);
    } else {
        Unknown78++;
    }
    int score = getCurTrickPointsWithMult();
    if (score > 0) {
        addHUDfx(kHFX_LosePoints, score, 1.5f);
    }
    resetCurTrick();
    return D_002C4308[0];
}
#endif

INCLUDE_ASM("ai/ridermetrix", update__12cRiderMetrix);
#ifdef SKIP_ASM
// One frame.
void cRiderMetrix::update()
{
    if (CurTrickAirTicks >= 0) {
        CurTrickAirTicks++;
    }
    if (CurGrabHoldTicks >= 0) {
        ASSERT(Unknown28 >= 1.0f);
        CurGrabHoldTicks++;
        CurTrickPower += Unknown28 * 0.000766731042f;
    }
    if (CurTrickRailTicks >= 0) {
        CurTrickRailTicks++;
        CurTrickPower += 0.0021361208f;
    }
    if (Unknown3C > 0) {
        Unknown3C++;
    }
    int flag = ScoreIsZero;
    tScoreMessage* message = Messages;
    for (int i = 0; i < 10; i++, message++) {
        if (message->Type) {
            if (message->Duration > 0.0f) {
                message->Time += 0.016666668f;
                if (message->Duration <= message->Time) {
                    message->Type = kHFX_None;
                }
            }
        }
    }
    if (flag) {
        UnknownD0 = 0;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", resetCurTrick__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::resetCurTrick()
{
    Spin = 0;
    Flip = 0;
    BestSpin = 0;
    BestFlip = 0;
    CurTrickPower = 0.0f;
    Unknown3C = 0;
    InitTrickRailslideMode = 0;
    CurGrabHoldTicks = -1;
    CurTrickRailTicks = -1;
    CurTrickAirTicks = -1;
    Multiplier = 1.0f;
    MEM_fill(Grabs, 0, sizeof(Grabs));
    removeHUDfx(kHFX_TrickMultiplier);
}
#endif

INCLUDE_ASM("ai/ridermetrix", addTrick__12cRiderMetrixPC10tTrickNameb);
#ifdef SKIP_ASM
void cRiderMetrix::addTrick(const tTrickName* trick, bool bonus)
{
    Name = *trick;
    gGenTrickName(Text, trick);
    if (isCommentedOn()) {
        if (bonus) {
            gpBXAudio->SayRepeatedTrick();
        } else {
            gpBXAudio->SayTrick(reinterpret_cast<tSpeechTrick*>(const_cast<tTrickName*>(trick)), getCurTrickPointsWithMult());
        }
    }
    if (bonus) {
        addHUDfx(kHFX_RepeatTrickName, 0, 3.000296f);
    } else {
        addHUDfx(kHFX_TrickName, 0, 3.000296f);
    }
    if ((trick->Word1 & 0xF00000) == 0x300000 || (trick->Word1 & 0xF0000) == 0x20000 ||
        (trick->Word1 & 0xF0000) == 0x30000 || (trick->Word1 & 0xC0000000) == 0x40000000) {
        func_00136E80();
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", roundToHalfTurn__12cRiderMetrixi);
#ifdef SKIP_ASM
// The angle rounded to a half turn.
int cRiderMetrix::roundToHalfTurn(int angle)
{
    int rest = angle % 180;
    if (rest < -90) {
        int base = angle - 180;
        angle = base - rest;
    } else if (rest > 90) {
        int base = angle + 180;
        angle = base - rest;
    } else {
        angle -= rest;
    }
    return angle;
}
#endif

INCLUDE_ASM("ai/ridermetrix", addGrab__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::addGrab(int id)
{
    for (int i = 0; i < 3; i++) {
        if (Grabs[i] == id || Grabs[i] == 0) {
            Grabs[i] = id;
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", addToHistory__12cRiderMetrixPC10tTrickName);
#ifdef SKIP_ASM
// Counts how often the trick is among the last five, and adds it to them.
int cRiderMetrix::addToHistory(const tTrickName* trick)
{
    int word0 = trick->Word0;
    unsigned int word1 = trick->Word1;
    int count = 0;
    for (int i = 0; i < 5; i++) {
        const tTrickName& entry = History[i];
        unsigned int entryWord1 = entry.Word1;
        if (entry.Word0 == word0 && entryWord1 == word1 && trick->Bytes[2] != 0x35 && trick->Bytes[0] != 0x5C) {
            count++;
        }
    }
    History[HistoryNext] = *trick;
    HistoryNext = (HistoryNext + 1) % 5;
    return count;
}
#endif

INCLUDE_ASM("ai/ridermetrix", removeHUDfx__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::removeHUDfx(int type)
{
    for (int i = 9; i >= 0; i--) {
        if (Messages[9 - i].Type == type) {
            Messages[9 - i].Type = kHFX_None;
        }
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", addHUDfx__12cRiderMetrixiif);
#ifdef SKIP_ASM
// last searches.
// Adds a message, in the place of one of its kind or of an old one.
void cRiderMetrix::addHUDfx(int type, int value, float duration)
{
    float one = 1.0f;
    int slot = -1;
    if (type == kHFX_TrickName || type == kHFX_RepeatTrickName) {
        for (int i = 0; i < 10; i++) {
            ASSERT(i >= 0);
            if ((*(Messages + i)).Type == kHFX_TrickName) {
                slot = i;
                break;
            }
            if ((*(Messages + i)).Type == kHFX_RepeatTrickName) {
                slot = i;
                break;
            }
        }
    }
    if (type == kHFX_TrickMultiplier) {
        for (int i = 0; i < 10; i++) {
            if ((*(Messages + i)).Type == kHFX_TrickMultiplier) {
                slot = i;
                break;
            }
        }
    }
    if (slot < 0) {
        for (int i = 0; i < 10; i++) {
            if ((*(Messages + i)).Type == kHFX_None) {
                slot = i;
                break;
            }
            if ((*(Messages + i)).Time / (*(Messages + i)).Duration < one) {
                slot = i;
            }
        }
    }
    (*(Messages + slot)).set(type, value, duration);
}
#endif

INCLUDE_ASM("ai/ridermetrix", buildTrickName__12cRiderMetrixP10tTrickNameiii);
#ifdef SKIP_ASM
// Names the trick from what was done in the air or on the rail. True when there is something to score.
int cRiderMetrix::buildTrickName(tTrickName* trick, int which, int fakie, int steep)
{
    MEM_fill(trick, 0, sizeof(tTrickName));
    tTrickNameDef* name = reinterpret_cast<tTrickNameDef*>(trick);
    if (InitTrickIsFakie) {
        Spin = -Spin;
    }
    if (InitTrickRailslideMode == kRSM_BS) {
        Flip = -Flip;
    }
    Spin = roundToHalfTurn(Spin);
    Flip = roundToHalfTurn(Flip);
    int unknown = 0;
    int matched = 0;
    int flips = __builtin_abs(Flip / 360);
    int halves = __builtin_abs(Spin / 180);
    // how many of the flips have a turn and a half of spin of their own
    int column = halves;
    int row = flips;
    while (flips > 0 && halves >= 3) {
        flips--;
        halves -= 3;
        matched++;
    }
    flips = row;
    halves = column;
    if (Spin > 0 || halves >= 11) {
        column += 10;
    }
    if (Flip < 0 || row >= 4) {
        row += 3;
    }
    int grabs;
    for (grabs = 0; grabs < 3; grabs++) {
        if (Grabs[grabs] == 0) {
            break;
        }
    }
    if (InitTrickRailslideMode) {
        if (InitTrickIsFakie) {
            name->takeoff = 3;
        } else {
            name->takeoff = 2;
        }
    } else if (InitTrickIsFakie) {
        name->takeoff = 1;
    }
    if (column < 21 && row < 7) {
        if (Unknown14 && steep) {
            name->special = gWallSpecial[column][row][0];
        } else {
            name->special = gKickerSpecial[column][row][0];
        }
    } else {
        unknown = 1;
    }
    if (!name->special) {
        if (halves > 0) {
            if (Spin > 0) {
                name->orient = 2;
            } else {
                name->orient = 1;
            }
        }
        if (!flips) {
            name->spin = halves;
        }
        name->reps = flips;
        if (flips > 0) {
            if (matched > 0 && matched == flips) {
                if (Flip > 0) {
                    name->flip = 4;
                } else {
                    name->flip = 3;
                }
            } else if (Flip > 0) {
                name->flip = 1;
            } else {
                name->flip = 2;
            }
        }
    }
    if (flips > 0 && halves != flips * 3 && halves < 11) {
        name->postSpin = halves;
    }
    if (which) {
        name->land = 3;
    } else if (!name->special && (!matched || name->postSpin)) {
        if (fakie && !InitTrickIsFakie) {
            name->land = 2;
        } else if (!halves && !flips && grabs > 0) {
            name->land = 1;
        }
    }
    if (grabs > 0) {
        name->grab = Grabs[0];
        if (grabs >= 2) {
            name->toLate = 1;
            if (grabs == 2) {
                name->lateGrab = Grabs[1];
            } else {
                name->lateGrab = 0x35;
            }
        }
    }
    if (unknown) {
        MEM_fill(trick, 0, sizeof(tTrickName));
        name->special = 0x5C;
    }
    return flips > 0 || halves > 0 || grabs > 0;
}
#endif

INCLUDE_ASM("ai/ridermetrix", writeToReplayFrame__12cRiderMetrixP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRiderMetrix::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateSize = 0x1A0;
    StateMarker = 0xDEADBF20;
    frame->write(reinterpret_cast<const char*>(this), 0x1A0);
}
#endif

INCLUDE_ASM("ai/ridermetrix", readFromReplayFrame__12cRiderMetrixP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRiderMetrix::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x1A0);
    ASSERT(StateSize == 0x1A0);
    gGenTrickName(Text, &Name);
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_001384C8);
#ifdef SKIP_ASM
// Whether the rider's animation allows it (descriptive account).
extern "C" int func_001384C8(void* object, int clip)
{
    switch (clip) {
    case 0:
        return 0;
    case 15:
    case 16:
    case 23:
    case 24:
    case 25:
    case 26:
    case 45:
    case 46:
        return 1;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00138508);
#ifdef SKIP_ASM
extern "C" int func_00138508(void* object, int clip)
{
    switch (clip) {
    case 0:
    case 15:
    case 16:
    case 23:
    case 24:
    case 25:
    case 26:
    case 45:
    case 46:
        return 0;
    default:
        return 1;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00138540);
#ifdef SKIP_ASM
// A track's list of tricks to do; descriptive names.
struct tTrickTicks {
    int index;     // into kRiderTrickIndex
    int wanted[2]; // thirty bits in each word
    int ticked[2];
};

// Ticks the trick off in the track's list of tricks to do, without the parts the list does not look at.
void func_00138540(cRiderMetrix* scoring, const tTrickName* trick)
{
    tTrickName name = *trick;
    tTrickNameBits* bits = reinterpret_cast<tTrickNameBits*>(&name);
    if ((name.Word1 & 0xF0000) == 0x10000) {
        bits->takeoff = 0;
    }
    bits->toLate = 0;
    bits->orient = 0;
    if ((name.Word1 & 0xF00000) == 0x200000) {
        bits->land = 0;
    }
    if ((name.Word1 & 0xF00000) == 0x100000) {
        bits->land = 0;
    }
    if ((name.Word1 & 0x7000000) == 0x1000000) {
        bits->reps = 0;
    }
    cBoarder* rider = scoring->Rider;
    if (gApplication.getGame()->Replay && gApplication.getGame()->Replay->isPlayback()) {
        return;
    }
    if (gApplication.getGame()->LessonMan) {
        return;
    }
    int player = reinterpret_cast<const tScoringRiderEntry*>(rider->Entry)->Unknown54;
    if (player < 0) {
        return;
    }
    int* done = gGameData.getTrickBook(player);
    int* done2 = gGameData.getNewTricks(
        reinterpret_cast<const tScoringRiderEntry*>(scoring->Rider->Entry)->Unknown54);
    int found = -1;
    for (int i = kRiderTrickIndex[done[0]] * 50; i < (kRiderTrickIndex[done[0]] + 1) * 50; i++) {
        if (name.Word0 == kTrickBooks[i].Word0 && name.Word1 == kTrickBooks[i].Word1) {
            found = i % 50;
            break;
        }
    }
    if (found == -1) {
        return;
    }
    tTrickTicks* book = reinterpret_cast<tTrickTicks*>(done);
    int high = found >= 0x1F;
    if (high) {
        found -= 30;
    }
    if ((book->ticked[high] >> found) & 1) {
        return;
    }
    if ((book->wanted[high] >> found) & 1) {
        return;
    }
    book->ticked[high] |= 1 << found;
    done2[high] |= 1 << found;
    gpBXAudio->PlayTrickGoalSound();
}
#endif

INCLUDE_ASM("ai/ridermetrix", isCommentedOn__12cRiderMetrix);
#ifdef SKIP_ASM
// Whether the rider is the one followed and not in a replayed part.
bool cRiderMetrix::isCommentedOn()
{
    ASSERT(Rider);
    bool result = false;
    cBoarder* rider = Rider;
    if (gApplication.getGame()->isFocusRider(rider->AIIndex)) {
        result = false;
        if (Rider->FinishTime < 0) {
            result = true;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("ai/ridermetrix", _GLOBAL_$I$gGenTrickName);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// Each rider's trick book: 50 names a run.
tTrickName kTrickBooks[400] = {
    { { { 0, 0x2B, 0, 0 } }, 0 }, { { { 0, 0x2F, 0, 0 } }, 0 }, { { { 0, 0x27, 0, 0 } }, 0 },
    { { { 0, 9, 0, 0 } }, 0 }, { { { 0, 0x1C, 0, 0 } }, 0 }, { { { 0, 0x2A, 0, 0 } }, 0 },
    { { { 0, 0x33, 0, 0 } }, 0 }, { { { 0, 0x31, 0, 0 } }, 0 }, { { { 0, 0x29, 0, 0 } }, 0 },
    { { { 0, 6, 0, 0 } }, 0 }, { { { 0, 0xB, 0, 2 } }, 0 }, { { { 0, 0x33, 0x2B, 0 } }, 0 },
    { { { 0, 0x31, 0x2F, 0 } }, 0 }, { { { 0, 0x13, 0x33, 0 } }, 0 }, { { { 0, 0x29, 5, 0 } }, 0 },
    { { { 0, 0x27, 9, 0 } }, 0 }, { { { 0, 0x19, 0, 2 } }, 0 }, { { { 0, 0x31, 0, 2 } }, 0 },
    { { { 0, 0x1B, 0, 1 } }, 0 }, { { { 0, 0x27, 0xB, 0 } }, 0 }, { { { 0, 0x31, 0x30, 0 } }, 0x00000100 },
    { { { 0, 0, 0, 0 } }, 0x00000400 }, { { { 0, 0x34, 0, 4 } }, 0 }, { { { 0, 0x30, 0, 0x20 } }, 0x00000200 },
    { { { 0, 0x33, 0, 0 } }, 0x00000100 }, { { { 0, 0x27, 0, 0x10 } }, 0x00000100 },
    { { { 0, 0x2C, 0, 0x10 } }, 0x00000100 }, { { { 0, 0x32, 0, 4 } }, 0 }, { { { 0, 0x2C, 0, 5 } }, 0 },
    { { { 0, 0x14, 0, 0 } }, 0x00000200 }, { { { 0, 0x14, 0x29, 0x20 } }, 0x00000100 },
    { { { 0, 0xA, 0x27, 0x20 } }, 0x00000200 }, { { { 0, 9, 0, 0x40 } }, 0x00000400 },
    { { { 0, 0x34, 0x1C, 5 } }, 0 }, { { { 0, 0x18, 6, 0x20 } }, 0x00000100 }, { { { 0, 0x10, 0, 7 } }, 0 },
    { { { 0, 5, 0, 0x40 } }, 0x00000400 }, { { { 0, 0, 0, 0 } }, 0x00000300 },
    { { { 0, 0x33, 0, 0 } }, 0x00000400 }, { { { 0, 0x31, 0, 6 } }, 0 },
    { { { 0, 0x1B, 0x2C, 0x40 } }, 0x00000300 }, { { { 0, 9, 0x32, 0x40 } }, 0x00000400 },
    { { { 0, 0xC, 0xF, 0x40 } }, 0x02000200 }, { { { 0, 6, 0, 0 } }, 0x02000300 },
    { { { 0, 0x2B, 0xB, 0 } }, 0x00000300 }, { { { 0, 0x10, 0x17, 0x50 } }, 0x00000300 },
    { { { 0, 0, 0, 0x80 } }, 0x00000300 }, { { { 0, 0, 0, 0x60 } }, 0x00000400 },
    { { { 0, 0x33, 0x1B, 0x70 } }, 0x00000400 }, { { { 0, 0x31, 0, 0 } }, 0x02000400 },
    { { { 0, 0x2B, 0, 0 } }, 0 }, { { { 0, 0xB, 0, 0 } }, 0 }, { { { 0, 1, 0, 0 } }, 0 },
    { { { 0, 5, 0, 0 } }, 0 }, { { { 0, 0x21, 0, 0 } }, 0 }, { { { 0, 0x11, 0, 0 } }, 0 },
    { { { 0, 4, 0, 0 } }, 0 }, { { { 0, 0x2C, 0, 0 } }, 0 }, { { { 0, 2, 0, 0 } }, 0 }, { { { 0, 0, 0, 2 } }, 0 },
    { { { 0, 0xA, 0, 0 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000200 }, { { { 0, 1, 0, 3 } }, 0 },
    { { { 0, 0xF, 0, 3 } }, 0 }, { { { 0, 0x1B, 0x33, 1 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000100 },
    { { { 0, 0, 0, 4 } }, 0 }, { { { 0, 0x2D, 0, 0 } }, 0x00000200 }, { { { 0, 0x19, 0, 2 } }, 0 },
    { { { 0, 0xC, 0, 2 } }, 0 }, { { { 0, 2, 0, 3 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000400 },
    { { { 0, 0x1C, 0, 5 } }, 0 }, { { { 0, 0x34, 0, 4 } }, 0 }, { { { 0, 0x1A, 0, 0 } }, 0x00000200 },
    { { { 0, 0x22, 0, 0 } }, 0x00000100 }, { { { 0, 0x2C, 0, 4 } }, 0 }, { { { 0, 0x2F, 3, 3 } }, 0 },
    { { { 0, 0x12, 0, 0 } }, 0x00000100 }, { { { 0, 6, 0, 5 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000300 },
    { { { 0, 0x2F, 0, 5 } }, 0 }, { { { 0, 0xC, 0, 5 } }, 0 }, { { { 0, 0x2E, 0, 0 } }, 0x00000300 },
    { { { 0, 0x2C, 0, 0x20 } }, 0x00000100 }, { { { 0, 0x2F, 0, 7 } }, 0 }, { { { 0, 0x10, 0, 6 } }, 0 },
    { { { 0, 0x18, 0, 0 } }, 0x02000200 }, { { { 0, 0x1C, 0, 0 } }, 0x00000400 },
    { { { 0, 0xC, 0, 0 } }, 0x00000300 }, { { { 0, 0x30, 0, 0x20 } }, 0x00000200 },
    { { { 0, 0x18, 0x12, 0x20 } }, 0x00000100 }, { { { 0, 9, 0, 0x40 } }, 0x00000400 }, { { { 0, 4, 0, 5 } }, 0 },
    { { { 0, 0x2D, 0x35, 0x20 } }, 0x00000200 }, { { { 0, 0xB, 0x10, 0 } }, 0x02000200 },
    { { { 6, 0x2D, 0, 0x50 } }, 0 }, { { { 0, 9, 4, 0x40 } }, 0x00000400 }, { { { 0, 3, 0x2E, 0 } }, 0x02000300 },
    { { { 0, 0x34, 0x1C, 5 } }, 0 }, { { { 0, 0x17, 0, 0 } }, 0 }, { { { 0, 0x1B, 0, 0 } }, 0 },
    { { { 0, 0x1D, 0, 0 } }, 0 }, { { { 0, 0x21, 0, 0 } }, 0 }, { { { 0, 7, 0, 0 } }, 0 },
    { { { 0, 0x10, 0, 0 } }, 0 }, { { { 0, 0x14, 0, 0 } }, 0 }, { { { 0, 6, 0, 0 } }, 0 },
    { { { 0, 8, 0, 0 } }, 0 }, { { { 0, 0, 0, 2 } }, 0 }, { { { 0, 0x10, 0, 2 } }, 0 }, { { { 0, 7, 0, 2 } }, 0 },
    { { { 0, 0x12, 0, 1 } }, 0 }, { { { 0, 0x2D, 0x19, 1 } }, 0 }, { { { 0, 0xF, 0, 0 } }, 0x00000100 },
    { { { 0, 0xB, 0, 2 } }, 0 }, { { { 0, 6, 0, 2 } }, 0 }, { { { 0, 8, 0, 2 } }, 0 },
    { { { 0, 0, 0, 0 } }, 0x00000200 }, { { { 0, 0, 0, 0 } }, 0x00000100 }, { { { 0, 0x12, 0, 0 } }, 0x00000200 },
    { { { 0, 0x1D, 0, 3 } }, 0 }, { { { 0, 0x1D, 0x14, 4 } }, 0 }, { { { 0, 0x34, 0x17, 0x20 } }, 0x00000200 },
    { { { 0, 0x13, 0, 0 } }, 0x00000100 }, { { { 0, 0, 0, 0x20 } }, 0x00000200 }, { { { 0, 0, 0, 6 } }, 0 },
    { { { 0, 0x1E, 0, 2 } }, 0 }, { { { 0, 0x2D, 0, 4 } }, 0 }, { { { 0, 0x34, 0x1C, 0 } }, 0 },
    { { { 0, 0xB, 0, 0x20 } }, 0x00000200 }, { { { 0, 0x33, 0xA, 0x20 } }, 0x00000100 },
    { { { 0, 0xB, 0xA, 0x20 } }, 0x00000100 }, { { { 0, 9, 6, 4 } }, 0 }, { { { 0, 0x18, 0, 0x20 } }, 0x00000100 },
    { { { 0, 0, 0, 0 } }, 0x00000400 }, { { { 0, 0, 0, 0 } }, 0x00000300 }, { { { 0, 0, 0, 0x40 } }, 0x00000300 },
    { { { 0, 8, 0, 0 } }, 0x00000100 }, { { { 0, 0x21, 0, 0 } }, 0x02000200 }, { { { 0, 8, 0, 0 } }, 0x02000100 },
    { { { 0, 0x34, 0x1C, 5 } }, 0 }, { { { 0, 7, 0xC, 0x40 } }, 0x02000100 }, { { { 0, 0, 0, 0 } }, 0x03000200 },
    { { { 0, 0x34, 0, 0 } }, 0x00000300 }, { { { 0, 0x1C, 0x34, 0 } }, 0x00000200 },
    { { { 0, 0x18, 0, 0x20 } }, 0x02000100 }, { { { 0, 7, 0x1E, 0 } }, 0x02000200 },
    { { { 0, 0x10, 7, 0x40 } }, 0x02000100 }, { { { 0, 0, 0, 0 } }, 0x02000300 }, { { { 0, 0xB, 0, 0 } }, 0 },
    { { { 0, 0x2D, 0, 0 } }, 0 }, { { { 0, 0x2B, 0, 0 } }, 0 }, { { { 0, 0x1D, 0, 0 } }, 0 },
    { { { 0, 5, 0, 0 } }, 0 }, { { { 0, 0x11, 0, 0 } }, 0 }, { { { 0, 2, 0, 0 } }, 0 },
    { { { 0, 0x22, 0, 0 } }, 0 }, { { { 0, 0x16, 0, 0 } }, 0 }, { { { 0, 6, 0, 0 } }, 0 },
    { { { 0, 0x1E, 0, 2 } }, 0 }, { { { 0, 0x10, 0, 3 } }, 0 }, { { { 0, 9, 1, 0 } }, 0 },
    { { { 0, 0xB, 0, 2 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000200 }, { { { 0, 0x33, 0, 2 } }, 0 },
    { { { 0, 0, 0, 0 } }, 0x00000100 }, { { { 0, 0x19, 0, 0 } }, 0x00000200 }, { { { 0, 1, 0, 2 } }, 0 },
    { { { 0, 1, 0x11, 0 } }, 0 }, { { { 0, 0x1D, 0, 0 } }, 0x00000100 }, { { { 0, 0xB, 0, 4 } }, 0 },
    { { { 0, 0x15, 0, 4 } }, 0 }, { { { 0, 0, 0, 0x20 } }, 0x00000100 }, { { { 0, 0xF, 0, 0 } }, 0x00000200 },
    { { { 0, 0x11, 0, 0 } }, 0x00000100 }, { { { 0, 0x2B, 0, 4 } }, 0 }, { { { 0, 0xA, 0, 3 } }, 0 },
    { { { 0, 0x21, 0, 3 } }, 0 }, { { { 0, 1, 0, 4 } }, 0 }, { { { 0, 0x1B, 0, 0x20 } }, 0x00000200 },
    { { { 0, 0x15, 0x1D, 5 } }, 0 }, { { { 0, 0x1C, 0, 5 } }, 0 }, { { { 0, 0xA, 0, 0 } }, 0x00000200 },
    { { { 0, 2, 0, 5 } }, 0 }, { { { 0, 0x2B, 0xB, 5 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000300 },
    { { { 0, 0x33, 0, 0 } }, 0x00000100 }, { { { 0, 0x2B, 0, 5 } }, 0 }, { { { 0, 0x16, 0, 0x20 } }, 0x00000200 },
    { { { 0, 2, 0, 0 } }, 0x00000400 }, { { { 0, 1, 0x11, 0 } }, 0x00000400 },
    { { { 0, 0x33, 0x1C, 0 } }, 0x00000300 }, { { { 0, 0x11, 0x35, 0 } }, 0x00000400 },
    { { { 0, 0xA, 0x15, 0 } }, 0x00000400 }, { { { 0, 0xA, 0x12, 5 } }, 0 }, { { { 0, 9, 0, 0x40 } }, 0x02000100 },
    { { { 0, 0x15, 0x1D, 0 } }, 0x00000300 }, { { { 0, 0x15, 0, 0 } }, 0x02000400 },
    { { { 0, 1, 0x11, 0 } }, 0x02000300 }, { { { 0, 0x33, 0, 0 } }, 0 }, { { { 0, 0xD, 0, 0 } }, 0 },
    { { { 0, 0x11, 0, 0 } }, 0 }, { { { 0, 5, 0, 0 } }, 0 }, { { { 0, 1, 0, 0 } }, 0 }, { { { 0, 9, 0, 0 } }, 0 },
    { { { 0, 0x10, 0, 0 } }, 0 }, { { { 0, 0x34, 0, 0 } }, 0 }, { { { 0, 6, 0, 0 } }, 0 },
    { { { 0, 0x14, 0, 0 } }, 0 }, { { { 0, 0x2C, 0, 2 } }, 0 }, { { { 0, 0x1B, 0x33, 2 } }, 0 },
    { { { 0, 0x33, 0, 4 } }, 0 }, { { { 0, 0x2D, 0xF, 0 } }, 0x00000200 }, { { { 0, 0x20, 0, 2 } }, 0 },
    { { { 0, 0, 0, 3 } }, 0 }, { { { 0, 2, 0, 2 } }, 0 }, { { { 0, 0, 0, 0x20 } }, 0x00000200 },
    { { { 0, 0, 0, 0x20 } }, 0x00000100 }, { { { 0, 0x2D, 0, 2 } }, 0 }, { { { 0, 0x2D, 0x19, 4 } }, 0 },
    { { { 0, 0, 0, 0 } }, 0x00000400 }, { { { 0, 0, 0, 0 } }, 0x00000300 },
    { { { 0, 0x18, 0, 0x20 } }, 0x00000200 }, { { { 0, 0xD, 0, 5 } }, 0 }, { { { 0, 0x33, 0, 0 } }, 0x00000400 },
    { { { 0, 0x2D, 0xF, 0x20 } }, 0x00000200 }, { { { 0, 0x11, 0, 4 } }, 0 }, { { { 0, 1, 0, 0 } }, 0x00000200 },
    { { { 0, 0x2B, 0, 0x10 } }, 0x00000100 }, { { { 0, 0x1A, 0, 0 } }, 0x02000100 },
    { { { 0, 0x17, 0x35, 5 } }, 0 }, { { { 0, 0x21, 0, 0 } }, 0x00000400 }, { { { 0, 9, 0, 5 } }, 0 },
    { { { 0, 0x33, 0, 0 } }, 0x00000300 }, { { { 0, 0x11, 0x21, 0x20 } }, 0x00000100 },
    { { { 0, 0x19, 0, 0 } }, 0x00000400 }, { { { 0, 0xF, 0, 5 } }, 0 }, { { { 0, 0x19, 0xF, 0x20 } }, 0x00000200 },
    { { { 0, 0x1B, 0, 0x20 } }, 0x00000200 }, { { { 0, 0x1A, 0x10, 6 } }, 0 }, { { { 6, 0, 0, 0x50 } }, 0 },
    { { { 0, 0xA, 0, 6 } }, 0 }, { { { 0, 9, 0, 0 } }, 0x02000300 }, { { { 0, 0x17, 0xF, 0 } }, 0x02000400 },
    { { { 0, 0x13, 0, 6 } }, 0 }, { { { 0, 0, 0, 0x50 } }, 0x00000400 }, { { { 0, 9, 0, 0 } }, 0x02000200 },
    { { { 0, 6, 0, 0x40 } }, 0x00000400 }, { { { 0, 0, 0, 0x60 } }, 0x00000400 }, { { { 0, 0x2D, 0, 0 } }, 0 },
    { { { 0, 0x19, 0, 0 } }, 0 }, { { { 0, 0x1F, 0, 0 } }, 0 }, { { { 0, 0x21, 0, 0 } }, 0 },
    { { { 0, 0xD, 0, 0 } }, 0 }, { { { 0, 0x11, 0, 0 } }, 0 }, { { { 0, 0x34, 0, 0 } }, 0 },
    { { { 0, 0x20, 0, 0 } }, 0 }, { { { 0, 0x22, 0, 0 } }, 0 }, { { { 0, 0x17, 0, 1 } }, 0 },
    { { { 0, 0x33, 0, 3 } }, 0 }, { { { 0, 0, 0, 3 } }, 0 }, { { { 0, 0xF, 0, 2 } }, 0 },
    { { { 0, 0x1B, 0, 1 } }, 0 }, { { { 0, 0x1F, 0, 2 } }, 0 }, { { { 0, 0x13, 0, 1 } }, 0 },
    { { { 0, 5, 0, 3 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000200 }, { { { 0, 0x1B, 0x34, 0 } }, 0 },
    { { { 0, 0, 0, 4 } }, 0 }, { { { 0, 0, 0, 5 } }, 0 }, { { { 0, 0, 0, 0x20 } }, 0x00000200 },
    { { { 0, 0x1F, 0x33, 0 } }, 0x00000100 }, { { { 0, 0xB, 0, 4 } }, 0 }, { { { 0, 0xF, 0, 0 } }, 0x00000100 },
    { { { 0, 0x1B, 0, 4 } }, 0 }, { { { 0, 0xB, 0, 0x20 } }, 0x00000100 }, { { { 0, 0, 0, 0x40 } }, 0x00000400 },
    { { { 0, 0x2B, 0, 0 } }, 0x00000200 }, { { { 0, 5, 0, 4 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000400 },
    { { { 0, 0xD, 0, 5 } }, 0 }, { { { 0, 0x13, 0x2D, 0x20 } }, 0x00000100 }, { { { 0, 0, 0, 0 } }, 0x00000300 },
    { { { 0, 0x20, 0, 5 } }, 0 }, { { { 0, 9, 5, 0x10 } }, 0x00000200 }, { { { 0, 0xB, 0x2B, 5 } }, 0 },
    { { { 0, 0x1B, 0x19, 0x20 } }, 0x00000200 }, { { { 0, 0x13, 0, 0 } }, 0x00000300 },
    { { { 0, 0x1C, 0, 0x20 } }, 0x00000100 }, { { { 0, 0, 0, 0x70 } }, 0x00000400 },
    { { { 0, 0x19, 0, 0 } }, 0x02000300 }, { { { 0, 9, 0, 0x40 } }, 0x00000400 }, { { { 0x1F, 0, 0, 0x70 } }, 0 },
    { { { 0, 0x1F, 0x13, 0 } }, 0x00000300 }, { { { 0, 0xA, 9, 0x20 } }, 0x00000100 },
    { { { 0, 9, 0x33, 0x20 } }, 0x00000100 }, { { { 0, 0x21, 0, 0x60 } }, 0x00000400 },
    { { { 0, 0x1B, 0x2C, 0x40 } }, 0x00000300 }, { { { 0, 0x17, 0, 0 } }, 0x03000100 },
    { { { 0, 0xF, 0, 0 } }, 0 }, { { { 0, 0x2D, 0, 0 } }, 0 }, { { { 0, 0x33, 0, 0 } }, 0 },
    { { { 0, 0x2B, 0, 0 } }, 0 }, { { { 0, 0xB, 0, 0 } }, 0 }, { { { 0, 0x15, 0, 0 } }, 0 },
    { { { 0, 0x11, 0, 0 } }, 0 }, { { { 0, 9, 0, 0 } }, 0 }, { { { 0, 0x34, 0, 0 } }, 0 },
    { { { 0, 6, 0, 0 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000200 }, { { { 0, 0x11, 0, 3 } }, 0 },
    { { { 0, 0, 0, 4 } }, 0 }, { { { 0, 0xF, 0, 3 } }, 0 }, { { { 0, 0x11, 0, 0 } }, 0x00000200 },
    { { { 0, 0x2B, 0, 3 } }, 0 }, { { { 0, 5, 0, 0 } }, 0x00000100 }, { { { 0, 0, 0, 0 } }, 0x00000100 },
    { { { 0, 9, 0, 3 } }, 0 }, { { { 0, 0x31, 0, 1 } }, 0 }, { { { 0, 5, 0, 0x20 } }, 0x00000200 },
    { { { 0, 0x16, 0, 4 } }, 0 }, { { { 0, 0x10, 0, 0x10 } }, 0x00000100 }, { { { 0, 0, 0, 6 } }, 0 },
    { { { 0, 0x31, 0, 5 } }, 0 }, { { { 0, 0x33, 0, 0 } }, 0x00000100 }, { { { 0, 0xB, 0, 0x20 } }, 0x00000100 },
    { { { 0, 0x34, 0, 5 } }, 0 }, { { { 0, 0x1F, 0, 0x10 } }, 0x00000200 }, { { { 0, 0xA, 0, 0 } }, 0x00000200 },
    { { { 0, 0x2B, 0, 5 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000400 }, { { { 0, 0xC, 0, 5 } }, 0 },
    { { { 0, 0x1C, 0, 0x20 } }, 0x00000200 }, { { { 0, 6, 0, 4 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000300 },
    { { { 0, 0x2C, 0, 0 } }, 0x00000300 }, { { { 0, 0x20, 0, 5 } }, 0 }, { { { 0, 0x33, 0, 0 } }, 0x00000400 },
    { { { 0, 0xF, 0x19, 0x20 } }, 0x00000100 }, { { { 0, 0x33, 0x1C, 0x10 } }, 0x00000200 },
    { { { 0, 0x34, 0x1C, 6 } }, 0 }, { { { 0, 0x18, 0x12, 0x20 } }, 0x00000100 },
    { { { 0, 0xC, 0xF, 0 } }, 0x02000200 }, { { { 0, 0x2C, 0x2D, 0 } }, 0x02000100 },
    { { { 0, 9, 0x2C, 0x50 } }, 0x00000300 }, { { { 0x19, 0x33, 0, 0x50 } }, 0 }, { { { 6, 0x12, 0, 0x50 } }, 0 },
    { { { 0, 0x31, 0x16, 0x40 } }, 0x00000400 }, { { { 0, 0x1B, 0x12, 0x40 } }, 0x00000300 },
    { { { 0, 0x19, 0, 0 } }, 0 }, { { { 0, 0x33, 0, 0 } }, 0 }, { { { 0, 0x2B, 0, 0 } }, 0 },
    { { { 0, 0xB, 0, 0 } }, 0 }, { { { 0, 5, 0, 0 } }, 0 }, { { { 0, 0x27, 0, 0 } }, 0 },
    { { { 0, 0x21, 0, 0 } }, 0 }, { { { 0, 0x18, 0, 0 } }, 0 }, { { { 0, 0x1A, 0, 0 } }, 0 },
    { { { 0, 0xC, 0, 0 } }, 0 }, { { { 0, 5, 0, 3 } }, 0 }, { { { 0, 0xA, 0, 0 } }, 0 },
    { { { 0, 0x1D, 0, 2 } }, 0 }, { { { 0, 0x22, 0, 1 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000200 },
    { { { 0, 0x2D, 0, 3 } }, 0 }, { { { 0, 0x13, 0x1D, 1 } }, 0 }, { { { 0, 0x2B, 0, 2 } }, 0 },
    { { { 0, 0x34, 0, 2 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000100 }, { { { 0, 9, 0, 4 } }, 0 },
    { { { 0, 0x2C, 0, 4 } }, 0 }, { { { 0, 0x18, 0, 5 } }, 0 }, { { { 0, 0x1A, 0, 0 } }, 0x00000200 },
    { { { 0, 0x12, 0, 0 } }, 0x00000100 }, { { { 0, 0xB, 0, 5 } }, 0 }, { { { 0, 0x27, 0, 4 } }, 0 },
    { { { 0, 0x13, 0, 0 } }, 0x00000100 }, { { { 0, 0x21, 0, 0 } }, 0x00000200 }, { { { 0, 0, 0, 6 } }, 0 },
    { { { 0, 0x34, 0, 5 } }, 0 }, { { { 0, 0, 0, 0 } }, 0x00000400 }, { { { 0, 0, 0, 0 } }, 0x00000300 },
    { { { 0, 0x1E, 0, 0 } }, 0x00000400 }, { { { 0, 9, 0x27, 0x20 } }, 0x00000100 },
    { { { 0, 6, 0, 0 } }, 0x00000300 }, { { { 0, 0x1A, 0, 0 } }, 0x00000300 },
    { { { 0, 0x22, 0, 0x20 } }, 0x00000100 }, { { { 0, 6, 0, 0 } }, 0x00000400 },
    { { { 0, 0xA, 0, 0 } }, 0x00000300 }, { { { 0, 0x1D, 0x13, 0x20 } }, 0x00000100 },
    { { { 0, 0x1E, 0x14, 0x20 } }, 0x00000200 }, { { { 0, 0x2C, 0, 0x40 } }, 0x00000400 },
    { { { 0, 0xB, 0x2C, 0 } }, 0x00000400 }, { { { 0, 0xC, 0xA, 0 } }, 0x00000400 },
    { { { 6, 0x19, 0x2B, 0x50 } }, 0 }, { { { 0x19, 0x2B, 5, 0x50 } }, 0 }, { { { 0, 0x1C, 0, 0 } }, 0x02000300 },
    { { { 0, 0xC, 0, 5 } }, 0 }, { { { 0, 0x2E, 0, 0 } }, 0x02000300 },
};

const char* gStrTrickNameMonster[4] = { "", "Switch ", "Rail To ", "Rail To Switch " };

const char* gStrTrickNameOrient[4] = { "", "FS ", "BS ", 0 };

const char* gStrTrickNameSpin[4] = { "", "", "Double ", "Triple " };

const char* gStrTrickNameSpecial[6] = { "", "Front Flip ", "Back Flip ", "Rodeo ", "Misty ", 0 };

const char* gStrTrickNameFlip[12] = {
    "", "180 ", "360 ", "540 ", "720 ", "900 ", "1080 ", "1260 ", "1440 ", "1620 ", "1800 ", 0,
};

const char* gStrTrickNameLand[4] = { "", "Air", "To Fakie", "To Rail" };

const char* gStrTrickNameGrab[8] = {
    "", "Take a Seat", "Trouble at the Ranch", "Have a Nice Trip", "Look Mom, No Control", "That was Weak",
    "Simply Brutal", "Tumbleina",
};

const char* gStrTrickNameRail[6] = { "", "50/50 Rail ", "Switch 50/50 Rail ", "BS Rail ", "FS Rail ", 0 };

const char* gStrTrickNameRailspin[12] = {
    "", "180 ", "360 ", "540 ", "720 ", "900 ", "1080 ", "1260 ", "1440 ", "1620 ", "1800 ", 0,
};

unsigned char gKickerSpecial[21][7][4] = {
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 6, 0, 0, 0 }, { 0x10, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x19, 0, 0, 0 }, { 0x23, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x11, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x24, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 7, 0, 0, 0 }, { 0x12, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1A, 0, 0, 0 }, { 0x25, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 8, 0, 0, 0 }, { 0x13, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1B, 0, 0, 0 }, { 0x2B, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 9, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1C, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xA, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1D, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x14, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x27, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xB, 0, 0, 0 }, { 0x15, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1E, 0, 0, 0 }, { 0x28, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x16, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x29, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xC, 0, 0, 0 }, { 0x17, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1F, 0, 0, 0 }, { 0x2A, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xD, 0, 0, 0 }, { 0x18, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x20, 0, 0, 0 }, { 0x2B, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xE, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x21, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xF, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x22, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

unsigned char gWallSpecial[21][7][4] = {
    { { 0, 0, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 2, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 5, 0, 0, 0 }, { 6, 0, 0, 0 }, { 0x10, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x19, 0, 0, 0 }, { 0x23, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x11, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x24, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 7, 0, 0, 0 }, { 0x12, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1A, 0, 0, 0 }, { 0x25, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 8, 0, 0, 0 }, { 0x13, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1B, 0, 0, 0 }, { 0x2B, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 9, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1C, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xA, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1D, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 3, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x14, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x27, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xB, 0, 0, 0 }, { 0x15, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1E, 0, 0, 0 }, { 0x28, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x16, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x29, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xC, 0, 0, 0 }, { 0x17, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x1F, 0, 0, 0 }, { 0x2A, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xD, 0, 0, 0 }, { 0x18, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x20, 0, 0, 0 }, { 0x2B, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xE, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x21, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0xF, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0x22, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

const char* D_00278D58[12] = {
    "", "180 ", "360 ", "540 ", "720 ", "900 ", "1080 ", "1260 ", "1440 ", "1620 ", "1800 ", 0,
};

const char* D_00278DB0[94] = {
    "", "Crippler ", "Egg Flip ", "Mc Twist ", "Haakon Flip ", "Wetcat ", "Full On ", "Breakdancer ",
    "Scratch Artist ", "Famous ", "DJ ", "Mindless ", "Banzai ", "Shiny ", "Torpedo ", "Twister ", "Nose Picker ",
    "Horrifying ", "Gross ", "Backwash ", "Ambulance Trip ", "Ligament ", "Cartilage ", "Hospitalized ",
    "Life Insurance ", "Tripped Out ", "Plain Brown Wrapper ", "Brown Bag ", "Lunch Box ", "Grab Bag ",
    "Crippled Squirrel ", "Montezuma ", "Homesick ", "Double Jointed ", "Spider ", "Chunks ", "Heimlich ",
    "Gargle ", "Sick ", "Shell Cracker ", "Deathwish ", "Iron Lung ", "Multiple Fracture ", "Roadkill ",
    "Blind Date ", "Weird Uncle ", "QA Social Life ", "Pants Down ", "Hobomotion ", "Bucktooth ", "Tee Hee ",
    "Baby Brudda ", "Game Breaker ", "Return of the Ex ", "Tatoo ", "1-900-4-FLIP ", "Salesman ", "1-800-4-FLIP ",
    "Crybaby ", "Dun Dishes ", "Keep on Truckin ", "Redneck ", "Daymaker ", "Sensai ", "Little Friend ",
    "Pretty Boy ", "Lo Rider ", "Grub ", "L8R Werk ", "Nicky Nicky ", "Vixen ", "Klinger ", "Neutered ", "Meow ",
    "Will Back Flip for Food ", "Spank ", "The White Bomb ", "Executive Design ", "Beans and Beer ",
    "Canadian Beer ", "Trippy Duuuude ", "Litterbox ", "Pants Down 2 ", "Baby Taker ", "Out Runem ",
    "Shoulda Pulled Over ", "Pants Down 3 ", "Unwanted Shower ", "Present for Boss ", "Classy ",
    "Future Endeavors ", "The Ultimate Cheeze ", "???", 0,
};

const char* D_00278FD0[54] = {
    "", "Canadian Bacon ", "Canadian BACK Bacon ", "Chicken Salad ", "RUBBER Chicken Salad ", "Crail ",
    "HOLY Crail ", "Cross ", "Cross THE ROAD ", "Experimental ", "UNETHICAL Experimental ", "Flying Squirrel ",
    "SKINNED Flying Squirrel ", "Iguana ", "Iguana KABOB ", "Indy ", "SINFUL Indy ", "Japan ", "MADE IN Japan ",
    "Lein ", "MEAN Lein ", "Melancholy ", "GLEEFUL Melancholy ", "Method ", "Method MADNESS ", "Mute ",
    "MUTATION ", "Nosegrab ", "NOSEBLEED ", "Nuclear ", "Nuclear REACTOR ", "Roast Beef ", "Roast Beef JERKY ",
    "Rocket ", "Rocket BOOSTER ", "Seatbelt ", "BUCKLED Seatbelt ", "Skunk ", "FUNKY Skunk ", "Slob ",
    "TOTAL Slob ", "Spaghetti ", "MEATBALLED Spaghetti ", "Stiffy ", "IFFY Stiffy ", "Stalefish ",
    "FILET O'Stalefish ", "Stalemaskey ", "FRESH Stalemaskey ", "Swiss Cheese ", "RIPE Swiss Cheese ", "Tailgrab ",
    "Tail WAG ", "Combo Grab ",
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char* D_002C42A0[2] = {"", "To Late "};
float D_002C4308[1] = { -0.0f };
#endif
