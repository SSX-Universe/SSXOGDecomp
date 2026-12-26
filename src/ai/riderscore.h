// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
#ifndef AI_RIDERSCORE_H
#define AI_RIDERSCORE_H

#include "ai/trickname.h"
#include "replay/recordheader.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum eHUDFXID {
    kHFX_None = 0,
    kHFX_LosePoints = 1,
    kHFX_EarnPoints = 2,
    kHFX_EarnRepeatPoints = 3,
    kHFX_AwardPoints = 6,
    kHFX_TrickName = 7,
    kHFX_RepeatTrickName = 8,
    kHFX_TimeBonus = 9,
    kHFX_TrickMultiplier = 12,
    kHFX_LapsLeft = 13,
};

class cBoarder;
class cBxReplayFrame;

// The rider's crowd and score members. They have a header of their own because ai/ai.h is an interface header: the
// destructors of these two are emitted by the unit that uses them, ai/boarder, after its constructor.

// The prediction of a rider's landing, at 0x57B0 of the rider (its size isn't known, 0x70 bytes reach the next one).
// SSX 3's name: the members and the calls are the same, but Tricky does its startLaunchIntoAir and simStep in one
// function, startLaunchIntoAir. Base from the size and marker in its first 8 bytes and its replay functions; retail has no
// type info for this class.
class cAirPredictor : public cReplayRecordHeader {
public:
    cAirPredictor();
    ~cAirPredictor() {}
    // Descriptive name. In line in the rider's constructor (__8cBoarder), which stores through a pointer to this
    // object kept in a register: a direct store to the rider's member doesn't give that.
    void setRider(cBoarder* rider) { Rider = rider; }
    // Descriptive name: a copy, as cBxCamera::func_00174010 has in line.
    t3Vector getUnknown10() const { return asVector3(GuessLandPosition); }
    // In line in resolve__14cWipeOutMotion, which reaches the two through a pointer to this object, and the members
    // after them directly.
    float getUnknown08() const { return AirTimeLeft; }
    float getUnknown4C() const { return CurAirTime; }
    float getUnknown50() const { return ApexTimeLeft; }
    t4Vector getLandNormal() const { return GuessLandNormal; } // descriptive name; by value in line in cComputer's
    int getUnknown40() const { return GuessLandSurface; }
    float getUnknown44() const { return TotalAirTime; } // in line in cBXAudio::Lift, through a pointer too
    void reset();
    void startLaunchIntoAir();
    void updateTimes();
    void land();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);

    /* 0x08 */ float AirTimeLeft; // the time until he lands; read by the audio (cBXAudio::GetCrowdTrickLevel); descriptive name
    /* 0x10 */ t4Vector GuessLandPosition; // where he lands
    /* 0x20 */ t4Vector GuessLandVelocity; // his velocity then; compared with where he faces
    /* 0x30 */ t4Vector GuessLandNormal; // a direction: the rider's normal is this, tipped up (func_0011DB00)
    /* 0x40 */ int GuessLandSurface;      // a type
    /* 0x44 */ float TotalAirTime; // the audio reads it at the rider's 0x57F4 (func_002174F8)
    /* 0x48 */ float ApexTime;
    /* 0x4C */ float CurAirTime; // the audio fades the music over it and ApexTimeLeft (func_0021B828)
    /* 0x50 */ float ApexTimeLeft; // descriptive name
    /* 0x54 */ char Unknown54[0xC];
    /* 0x60 */ cBoarder* Rider; // the rider; descriptive name
    /* 0x64 */ char Unknown64[0xC];
};
// descriptive name
struct tRiderScoreEvent {
    tRiderScoreEvent() { Type = 0; }
    int getType() const { return Type; } // descriptive name; as a plain member the HUD's two tests of it are merged
    int getValue() const { return Value; } // descriptive name
    // Descriptive names. In line in func_00157330, which computes the event's address as for a member's call.
    float getProgress() const { return Time / Duration; }
    void set(int type, int value, int arg, float duration)
    {
        Type = type;
        Value = value;
        Duration = duration;
        Time = 0.0f;
        BasePoints = arg;
    }

    /* 0x00 */ int Type;
    /* 0x04 */ int Value; // descriptive name: what the HUD shows, mostly points
    /* 0x08 */ float Duration; // descriptive names: the HUD shakes by Time / Duration
    /* 0x0C */ float Time;
    /* 0x10 */ int BasePoints; // points; they pick the colour the HUD draws a landed score in
};

// The counts of a rider's run (unnamed): the part at 0x74 of cRiderMetrix, cleared in one go.
struct tAIUnknown5894 {
    /* 0x00 */ int Unknown00; // the total of Angle30
    /* 0x04 */ int Unknown04; // the total of Angle34
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int AwardPoints;
    /* 0x24 */ int Awards500;
    /* 0x28 */ int Awards2000;
    /* 0x2C */ int Awards5000;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ float Unknown50; // seconds
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C; // the longest of the times added to Unknown50
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ float Unknown68;
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ tTrickNameDef Unknown74; // the trick Unknown70 was scored by
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ int Unknown84[6]; // tricks by the level of their points (func_0019E7A0)
    /* 0x9C */ char Unknown9C[0x20];
};

// The name of a trick as the tables give it (descriptive name; 8 bytes, 4-byte aligned).
struct tTrickName {
    union {
        unsigned char Bytes[4];
        int Word0;
    };
    unsigned int Word1;
};

// One of the messages the scoring state shows (descriptive name).
struct tScoreMessage {
    tScoreMessage() { Type = 0; }
    void set(int type, int value, float duration) // descriptive name
    {
        Type = type;
        Value = value;
        Duration = duration;
        Time = 0.0f;
    }
    int Type;
    int Value;
    float Duration;
    float Time;
};

// The rider's scoring state as this game has it (the class the rider keeps at 0x8370; src/ai/riderscore.h is SSX
// Tricky's). 0x1A0 of it is written to the replay. Member names are descriptive.
class cRiderMetrix {
public:
    cRiderMetrix();
    ~cRiderMetrix() {}
    float getCurTrickPower();
    int getCurTrickPointsWithMult();
    int getCurTrickPoints();
    char* getShownTrickName(int* flag);
    void reset();
    float evReset();
    float evAddPoints(int points);
    void addTimeBonus(float value);
    void evCheckpoint(int kind, float value);
    void showLapsLeft(int count);
    void func_00136E80();
    void evCollectMultiplier(float multiplier);
    void evFrag();
    void addSpeed(float value);
    void evSpin(int angle);
    void evFlip(int angle);
    float evLateSpin(int arg);
    float evTakeoff(int arg, int a, int b, int c);
    void func_001377B8();
    void evGrabHold(int clip);
    void setGrabPower(int clip);
    void evReleaseGrab(int clip);
    float evWipeout(bool value);
    void update();
    void resetCurTrick();
    void addTrick(const tTrickName* trick, bool bonus);
    int roundToHalfTurn(int angle);
    void addGrab(int id);
    int addToHistory(const tTrickName* trick);
    void removeHUDfx(int type);
    void addHUDfx(int type, int value, float duration);
    int buildTrickName(tTrickName* trick, int a, int b, int c);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    bool isCommentedOn();

    /* 0x000 */ int StateSize;
    /* 0x004 */ int StateMarker;
    /* 0x008 */ int Unknown08;
    /* 0x00C */ int ScoreIsZero; // descriptive name
    /* 0x010 */ int InitTrickIsFakie;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ int InitTrickRailslideMode;
    /* 0x020 */ float CurTrickPower; // the trick's points, in ten thousands over 0.679
    /* 0x024 */ float Multiplier;
    /* 0x028 */ float Unknown28;
    /* 0x02C */ int Spin;
    /* 0x030 */ int Flip;
    /* 0x034 */ int CurGrabHoldTicks; // descriptive name
    /* 0x038 */ int CurTrickRailTicks; // descriptive name
    /* 0x03C */ int Unknown3C;
    /* 0x040 */ int CurTrickAirTicks;
    /* 0x044 */ int BestSpin;
    /* 0x048 */ int BestFlip;
    /* 0x04C */ int Grabs[3];
    /* 0x058 */ tTrickName Name;
    /* 0x060 */ int Unknown60[5];
    /* 0x074 */ int Unknown74;
    /* 0x078 */ int Unknown78;
    /* 0x07C */ int Unknown7C;
    /* 0x080 */ int Unknown80;
    /* 0x084 */ int Unknown84;
    /* 0x088 */ int Unknown88;
    /* 0x08C */ int Unknown8C;
    /* 0x090 */ int Unknown90;
    /* 0x094 */ int Unknown94;
    /* 0x098 */ int Unknown98;
    /* 0x09C */ int Unknown9C;
    /* 0x0A0 */ int UnknownA0;
    /* 0x0A4 */ int UnknownA4;
    /* 0x0A8 */ int UnknownA8;
    /* 0x0AC */ int UnknownAC[4];
    /* 0x0BC */ float UnknownBC;
    /* 0x0C0 */ float UnknownC0;
    /* 0x0C4 */ int UnknownC4;
    /* 0x0C8 */ int UnknownC8[2];
    /* 0x0D0 */ int UnknownD0;
    /* 0x0D4 */ tTrickName History[5];
    /* 0x0FC */ int HistoryNext;
    /* 0x100 */ tScoreMessage Messages[10];
    /* 0x1A0 */ cBoarder* Rider;
    /* 0x1A4 */ char Text[0x40];
};

#endif /* AI_RIDERSCORE_H */
