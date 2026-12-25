// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
// Included by ai/ai.h, after the types that the rider's members need. The rider's type info and inline functions are in ai/boarder
// in the original, so that unit implements this header.
#ifndef AI_BOARDER_H
#define AI_BOARDER_H
#pragma interface

#include "_Unknown/tu_001EAE80.h"
#include "_Unknown/tu_001EC068.h"

// A rider (what the game's rider list holds). RTTI name "8cBoarder" (type-info function 0x122EB0, vtable
// 0x367640); Tricky's boarder is SSX 3's cRider. Its RTTI bases are cBoarderCache (the vtable pointer at offset
// 0, vtable 0x3676F0, destructor 0x122FF8) and cBoarderState at 0x10 (a cReplayRecordHeader); the members of
// both are listed here as the rider's own for now.
class cBoarderCache {
public:
    virtual ~cBoarderCache();
    virtual void func_0010DDA0();
    virtual void func_0010DD98();
    virtual void func_0010DD90();
    virtual void func_0010DD88();
    virtual int func_0010DD80();
    virtual int getInputRecord();
};

// Descriptive name: a row of a matrix by value. Retail has the copy in line in functions 0x11A098, 0x11D4E8 and 0x136C48.
inline t4Vector getRow(const t4Matrix& matrix, int row)
{
    t4Vector v = matrix.Rows[row];
    return v;
}

// A matrix of the rider at 0x5760, unnamed: his constructor runs one for each of its rows. Size 0x40.
struct tAIUnknown5760 {
    /* 0x00 */ t4Vector Rows[4];
};

class cRiderAnim; // ai/boarderanim.h
class cHairAnim;

class cBoarder : public cBoarderCache, public cBoarderState {
public:
    void dropModel();
    void setEntry(int index, class tRosterEntry* entry);
    void stopRider(int arg);
    void updateBoost();
    void putAtPath(float height); // back to the AI path
    // The functions of the units at 0x1100D8-0x115308.
    void addNormalDivergence(const t4Vector& direction);
    void checkOpponentCollisions();
    // One rider pushing against another; true when it knocks this one over.
    int doOpponentCollision(cBoarder* other, tOpponentInfo* slot, const t4Vector& direction, float impulse);
    void doBump(const t4Vector& normal, int flag);
    void checkObjectCollisions();
    void turnFromCollision(const struct tIntersectInfo& info);
    void doObjectCollision(struct tInstanceRecord* inst, const struct tRiderFrame& hit, const struct tIntersectInfo& info,
                       float depth);
    void func_00110148();
    int checkTerrainCollision();
    void reactToCollision(const struct tRiderFrame& hit, const t4Vector& normal, float speed);
    void updateCollideInfo();
    void moveFromCollision(const t4Vector& offset);
    void setupLean(float turn);
    void setupRailBalance(float turn);
    void setupCrouchBrake(float first, float second);
    void moveCrouch(float value);
    void moveBrake(float value);
    void func_00111500();
    bool updateTweak(int hold, int trick); // the grab trick held on the pad
    void playPunchAnim(int first, int second);
    void playLeanAnim();
    void func_00111D30();
    void func_00111E20();
    void updateExtraAnim();
    void leaveGround();
    void applyJumpPop(float value);
    bool updateGround();
    void resetOrientation();
    void updateSkeleton();
    void poseBoard(t4Matrix& matrix, float); // the float is passed and not read
    bool checkLanding(const t4Vector& normal, float& angle, float& turn);
    void rotateOrientation(const t4Vector& axis, float angle);
    void updateOrientationImplicit(); // not written
    void updateLeanOffset();
    void endRailslide();
    void predictFlight(float time, t4Vector& position, t4Vector& velocity); // moves them on by a time
    void placeOnPath(float height);
    void startWipeout(const struct tRiderFrame* frame);
    // Descriptive name: the point a distance ahead of the rider, the way he moves. In line in functions 0x118610 and 0x118830:
    // written in place, they drop to 83.9% and 97.6%.
    t4Vector getAhead(float distance) const { return Position + distance * !Velocity; }

    // Descriptive name: retail forms the address of the counts before it reads one (cTrickTriggerNode), as a
    // function in line that returns them does.
    tAIUnknown5894& getUnknown83D0() { return *reinterpret_cast<tAIUnknown5894*>(RiderMetrix.Unknown60); }

    cBoarderAnim& getUnknown46C0() { return *reinterpret_cast<cBoarderAnim*>(UnknownPad46C0); }

    // Descriptive name: the scoring state at 0x8370 (SSX Tricky's member RiderMetrix).
    cRiderMetrix* getScoring() { return &RiderMetrix; }

    // This game's functions.
    void expireAnimation();
    void updateAnimation();
    void func_00107C60();
    void func_00109D20(char* name);
    void flagEventBoostPowerUp(float value);
    void putAtGate(int arg);
    void awardKnockdown();
    cBoarder();
    virtual ~cBoarder();
    virtual void update();
    virtual void initAlways(); // the reset
    virtual void getControlCmd(tComputerInput* input);
    virtual void flagEventPathEvent(tPathEventNode* event);
    virtual void rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void rumble(float value);
    virtual float getSkill();
    virtual void beginHighlight(); // slot 0x78: no argument
    virtual void setTrickScore(float value);
    virtual void endHighlight(); // slot 0x88: no argument
    virtual void clearHighlights();
    virtual void func_0010DB80();
    void getAirTurn(float* first, float* second); // not written
    void func_00117180();
    void func_00117190();
    bool isLandableSurface(int type);
    float mixByte(float from, float to, unsigned char amount);
    void func_00129628();
    void func_00126748();
    void func_001166F0();
    void func_00123FC8();
    void func_00129500();
    void resetToPath(float time);
    void func_0011DB00(t4Vector& axis, float& angle);
    bool func_00124920(cBoarder* other, tOpponentInfo* slot, const t4Vector& direction, float impulse);
    void func_00124DD0(const t4Vector& normal, int arg);
    void func_001257A0(const t4Vector& normal);
    void func_00125088();
    void func_00125A00(struct tInstanceRecord* inst, const tAIUnknownWipeOut& hit, const struct tIntersectInfo& info,
                       float depth);
    void func_00125CB8();
    bool func_00126250();
    void func_00126540(const tAIUnknownWipeOut& hit, const t4Vector& normal, float speed);
    void func_00125C48(const t4Vector& vector);
    void func_0012B340(t4Vector& position, t4Vector& velocity, float time, int fine);
    void func_001267A0(const t4Vector& offset);
    bool func_00128AE8(); // whether there is ground under the board
    void func_00126948(float value);
    bool func_001272E8(bool start, int tweak);
    void func_00126AC8(float value);
    void func_00126B38(float first, float second);
    void func_00126C00(float value);
    void func_00126C78(float value);
    void func_00126E30();
    void func_00126FC0();
    void func_00127298();
    void func_00127918(float x, float y);
    void func_00127D08();
    void func_00127E80();
    void func_00128150();
    void func_00128470();
    void func_001284E0(float value);
    void func_00128E20();
    void func_00128E90(const t4Vector& axis, float angle);
    void func_00129008();
    void func_0012AE18(float value);
    bool func_0012BA78(const t4Vector& normal, float& angle, float& turn);
    void func_0012BEE0();
    void launchFromGate();
    void waitAtGate(int flag);
    void setControlState(int arg);
    void func_00116A68(int count, tRosterEntry* entry);
    int func_00122D38();
    void func_00122D40(int value);
    int getViewIndex();
    void setViewIndex(int value);
    int getControlState();
    int getMotionState();
    int getBoardNumber();
    int getDriver();
    int getFinishTime();
    void clearFinishTime();
    void clearPrevGridCell();
    void savePrevGridCell();
    bool hasChangedGridCell();
    bool isPastFinishLine();
    float getTotalPathDistance();
    bool func_0011F430();
    void func_0011F440(int value);
    int func_0011F468();
    void extendSpeedBoost(float value);
    void extendTrickBoost(float value);
    void setPaths(cEventPath* first, cAIPath* second);
    void func_0011F3B8(int flag, float value);
    void doFinishEvent();
    void flagEventPathCheckpoint(int amount);
    void updateGridCell();
    void setupBoostWarp(bool first, bool second);
    int getLead();
    bool isRecord();
    void func_0011F3F8(int flag);
    void resetEffects();
    void setMotionState(int arg);
    void func_00116A88(int flag);
    void recordWipeout();
    void func_0011E9A0();
    void func_0011AFA8();
    void putAtLessonGate();
    void addShowoffBoost(float value);
    void flagEventAddPoints(int points);
    cBxCamera* getViewCamera();
    void putAt(const t4Vector& position, const t4Vector& vector, int flag, float value, float arg);
    int hasFinishedWaiting();
    int hasReacted();
    bool func_0011F488();
    void updateTimeWarp(float value);
    void func_0011B018(float value);
    void func_0011A840(int arg);
    void flagEventTrickMultiplier(float value);
    void flagEventTimeBonus(float value);
    bool func_00109420();
    int chooseBasicGrab();
    int chooseRandomGrab();
    float getMass();
    float getStartGateHorizOffset();
    float getStartGateKneeOffset();
    int getRaceTime();
    void func_0011EA70(cBoarder* other);
    void func_0011EAF8(cBoarder* other);
    void func_0011EBF8(cBoarder* other);
    void SetTextureClamp(cBoarder* other);
    void func_0011EF00(int which);
    void func_0011EFD8();
    float getDistanceLeft();
    void func_0011F050(cBoarder* other);
    t4Vector getRaisedDirection(const t4Vector& vector);
    void updateHairAnim();
    void func_0011D830(const tAIUnknownWipeOut& wipeOut);
    int estimateFinishTime();
    void func_00116A18(int flag);
    void startReset(float first, float second);
    void func_00119C90(float first, float second, int third);
    void updateAIPath();
    void updateTrackPath();
    void checkTrackPathSwitch(int leave);
    void func_00118C08(float ahead);
    void func_0011A098(const t4Matrix& start);
    void checkAIPathSwitch(int arg);
    void func_00119220(float value, int arg);
    void putAtDistance(float first, float second, int third);
    void func_0011A020(float first, float second, int index);
    void func_0011B1F8();
    void func_00117170();
    // THIS GAME's layout. The comments are offsets in the rider; the member names are SSX Tricky's. "checked": retail
    // shows the member there (the constructor __8cBoarder, the reset initAlways, pairs of identical code).
    // "unchecked": the place follows from the neighbours only.
    /* 0x000 */ // vtable pointer (cBoarderCache's), checked
    /* 0x010 */ // cBoarderState (0x390 bytes, 16-byte aligned), checked
    /* 0x3A0 */ cBoarderSphereTree SphereTree; // checked
    /* 0x610 */ t4vect BoxCorners[2]; // unchecked. the corners the box at 0x630 is set to; descriptive name
    /* 0x630 */ cBroadPhaseBox BroadPhaseBox; // checked. its edges follow BoxCorners; descriptive name
    /* 0x6B8 */ int SoundMotionState; // unchecked. the motion type the sound last started with; descriptive name
    /* 0x6BC */ int Unknown78C; // unchecked. the same
    /* 0x6C0 */ int GlideSurface; // unchecked. the surface type the sound last started with
    /* 0x6C4 */ int CarveSurface; // unchecked. the same
    /* 0x6C8 */ float LastLandSpeed; // unchecked. the landing and wipeout sounds take their volume from it
    /* 0x6CC */ tUnknown1EE3E8 Model; // checked: the model object; descriptive name
    char UnknownPad6CE8[0x6CF4 - 0x6CC - sizeof(tUnknown1EE3E8)];
    /* 0x6CF4 */ cRiderAnim* Unknown6CF4; // checked. an animation player (writeBoarderAnimStates writes it to the replay)
    /* 0x6CF8 */ cHairAnim* Unknown6CF8;  // checked. a second one
    /* 0x6CFC */ tUnknown1EB0C0 Textures; // checked; descriptive name
    char UnknownPad6D5C[sizeof(cBoarderTextures) - sizeof(tUnknown1EB0C0)];
    /* ...... */ char UnknownPad46C0[sizeof(cBoarderAnim)]; // SSX Tricky's animation sequences: not here, or unknown
    char UnknownPad72A0[0x75B0 - 0x6CFC - sizeof(cBoarderTextures) - sizeof(cBoarderAnim)];
    /* 0x75B0 */ t4Matrix BoardMatrix; // checked (place); descriptive name
    /* 0x75F0 */ t4Matrix RiderMatrix; // unchecked; descriptive name
    /* 0x7630 */ t4Matrix DefaultBones[50]; // checked; descriptive name
    /* 0x82B0 */ tAIUnknown5760 BoardCorners; // unchecked; descriptive name
    /* 0x82F0 */ cEventPath* TrackPath; // checked
    /* 0x82F4 */ cAIPath* AIPath; // checked
    /* 0x82F8 */ char Unknown57A8[8];
    /* 0x8300 */ cAirPredictor AirPredictor; // checked
    /* 0x8370 */ cRiderMetrix RiderMetrix; // checked; the counts of the run are its part from 0x60 (0x83D0)
    char UnknownPad8554[0x8584 - 0x8370 - sizeof(cRiderMetrix)];
    /* 0x8584 */ cBoarderHandler* Handler; // checked; descriptive name
    /* 0x8588 */ int BoardSoundsMuted; // unchecked; descriptive name
    /* 0x858C */ int mWipeoutSlideHandle; // unchecked; descriptive name
};

#endif /* AI_BOARDER_H */
