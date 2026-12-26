// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
#ifndef AI_BOARDERHANDLER_H
#define AI_BOARDERHANDLER_H
// No #pragma interface here: in retail the units that include this header keep the name strings of its classes (for
// _Unknown/tu_00114C00 those before cAIState's at 0x365040). They give the order of the classes: the motions and
// controls stand in the reverse of their declaration, their states in the order of theirs.

#include "ai/ai.h"
#include "ai/boardercmd.h"
#include "render/ps2graphicsman.h"
#include "math/quat.h"
#include "object/rigidbody.h"

class cBoardSpray;
struct tSurfData;
struct tIntersectInfo;
class cControllerNode;
class cRollerNode;
class cPlayerShadow;
class cPlayerIndicator;
class cVisualAnger;

// The rider's motion and control classes (all RTTI names, from the type-info functions at 0x120998-0x1239D0).
// cBoarderHandler derives from every one of them, and each has the rider as a virtual base, as SSX 3's motion and
// control classes have cRider: the pointer to the shared rider comes after the class's own state. The offsets in the
// comments are the ones in the class; the handler's offset of each is in its type-info record at 0x3677D8.

tquat func_001230F0(const tquat& a, const tquat& b); // the product a * b, as func_00102E80
t3Vector func_00123208(const t3vect& v, float scale);

// The saved states. Each derives from cReplayRecordHeader (their type info).
class cAirMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ char Unknown08[0x18];
};

class cGroundMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float ChatterTime; // where the board's chatter is, in radians (SSX 3's ChatterTime)
};

class cRailSlideMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float RailLeanAngle; // how far the rider leans on the rail, in degrees or radians (SSX 3's RailLeanAngle)
    /* 0x0C */ float RailTime; // the time on the rail in seconds (SSX 3's RailTime)
};

// How a wipe-out starts (unnamed).
// It is SSX 3's tCollideInfo (position, direction, reflection and speed of a hit).
struct tAIUnknownWipeOut {
    /* 0x00 */ t4Vector Unknown00;
    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ t4Vector Velocity;
    /* 0x30 */ float Unknown30;
};

class cWipeoutMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float InAirSec; // over 0.1 the slide sound is silent
    /* 0x0C */ float WipeoutSec;
    /* 0x10 */ float OnGroundSec;
    /* 0x14 */ float InputFlip;
    /* 0x18 */ float InputRoll;
    /* 0x20 */ tAIUnknownWipeOut WipeOut;
};

class cWipeOutRecoverMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

class cBumpControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float BumpAngle; // the spin a hard bump gives him
    /* 0x0C */ float BumpAngleDone; // the angle turned so far
};

class cCruiseControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float LookBehindSec; // the seconds since func_001033D0 last had something to do
    /* 0x0C */ int IsJumpHeld; // this game: set while a flag of the command holds (checked: cruise update)
    /* 0x10 */ // this game: the state is 0x10 bytes; SSX Tricky's int Unknown10 is left out
};

class cFinishLineControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int FinishState; // the step of the sequence after the finish
    /* 0x0C */ int FinishFrames; // the frames since
};

class cResetWaitControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float WaitSec; // the seconds waited
    /* 0x0C */ float ResetHeight;
    /* 0x10 */ float ResetAhead; // this game: the state is 0x14 bytes (checked: the bucket node is at 0x868)
    /* 0x14 */ // SSX Tricky's int Unknown14 is left out
};

class cLessonWaitControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // checked: the seconds update counts up
};

class cGateAnticipateControlState : public cReplayRecordHeader {
public:
    // SSX 3's names (its cGateControlState).
    /* 0x08 */ float HeldAtExtremeSec;
    /* 0x0C */ float CurThrustMin;
    /* 0x10 */ float CurThrustMax;
};

class cLandNormalControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float LandCrouch;
};

class cNaturalAirControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float StartLean; // the rider's Unknown214 when the control began
};

class cPrewindControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int IsAborted;
    /* 0x0C */ int Unknown0C; // this game only (checked: the virtual base pointer is at 0x10, func _$_15cPrewindControl)
};

class cRailSlideControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int RailTurn;
    /* 0x0C */ int TurnedAngle; // the angle turned so far, in degrees
    /* 0x10 */ int IsJumpHeld;
};

class cSpinControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int SpinState;
    /* 0x0C */ float OutOfSpinPercent;
    /* 0x10 */ float OutOfSpinAngle;
    /* 0x14 */ float MaxSpinSpeed;
    /* 0x18 */ float MinSpinSpeed;
    /* 0x1C */ float LeastSpinSpeed;
    /* 0x20 */ float MaxFlipSpeed;
    /* 0x24 */ float MinFlipSpeed;
    /* 0x28 */ float LeastFlipSpeed;
    /* 0x2C */ float SpinSpeed; // how fast he turns, in radians a second; its handler offset, as the rider has an Unknown2C
    /* 0x30 */ float FlipSpeed; // how fast he flips; its handler offset
    /* 0x34 */ float LandTurnAngle; // the angle about LandTurnAxis (func_0011DB00)
    /* 0x38 */ char Unknown38[8];
    /* 0x40 */ t4Vector LandTurnAxis;
    /* 0x50 */ int IsLateSpin; // checked: update reads it as an int
    /* 0x54 */ float Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ // this game: the state is 0x10 bytes smaller (checked: the next control is at 0x7C0). SSX Tricky's
    /* 0x60 */ // int Unknown60; int Unknown64; char Unknown68[8] are left out, which of them is not known
};

struct tBoarderRenderVector {
    tBoarderRenderVector() {}
    tBoarderRenderVector(float x, float y, float z, float w)
    {
        Values[0] = x;
        Values[1] = y;
        Values[2] = z;
        Values[3] = w;
    }
    // A colour, alpha first.
    tBoarderRenderVector(float alpha, const tRGB& colour)
    {
        Values[0] = alpha;
        Values[1] = colour.R;
        Values[2] = colour.G;
        Values[3] = colour.B;
    }
    void set(float alpha, const tRGB& colour) // descriptive name
    {
        Values[0] = alpha;
        Values[1] = colour.R;
        Values[2] = colour.G;
        Values[3] = colour.B;
    }
    tBoarderRenderVector& operator+=(const tBoarderRenderVector& v)
    {
        Values[0] += v.Values[0];
        Values[1] += v.Values[1];
        Values[2] += v.Values[2];
        Values[3] += v.Values[3];
        return *this;
    }

    /* 0x00 */ float Values[4];
};

// Descriptive name: a matrix kept as four vectors.
struct tBoarderRenderMatrix {
    /* 0x00 */ t4Vector Row0;
    /* 0x10 */ t4Vector Row1;
    /* 0x20 */ t4Vector Row2;
    /* 0x30 */ t4Vector Row3;
};

// The rings of up to seven matrices at 0x20 and 0x200 of the rider's drawing side. Size 0x1E0.
// descriptive name
struct tBoarderRenderRecord {
    tBoarderRenderRecord()
    {
        Count = 0;
        NextSlot = 0;
    }
    void clear()
    {
        Count = 0;
        NextSlot = 0;
    }
    void func_001F08D0(tBoarderRenderMatrix* newest); // draws it
    void setColour(float alpha, const tRGB& colour)
    {
        Colour.Values[0] = alpha;
        Colour.Values[1] = colour.R;
        Colour.Values[2] = colour.G;
        Colour.Values[3] = colour.B;
    } // descriptive name
    bool isDrawable() const { return Count >= 2; } // descriptive name
    tBoarderRenderMatrix* next() { return &Matrices[NextSlot]; }
    void add()
    {
        NextSlot = (NextSlot + 1) % 7;
        if (Count < 7) {
            Count++;
        }
    }
    void remove()
    {
        if (Count > 0) {
            Count--;
        }
    }

    /* 0x000 */ tBoarderRenderMatrix Matrices[7];
    /* 0x1C0 */ int NextSlot; // the slot the next matrix goes to
    /* 0x1C4 */ int Count; // the number of matrices in use
    /* 0x1C8 */ tBoarderRenderVector Colour; // the colour, alpha first
    /* 0x1D8 */ char Unknown1D8[8];
};

// The rider's drawing side (RTTI name, type-info function 0x137040, vtable 0x369B20). Size 0x480.
class cBoarderRender : virtual public cBoarder {
public:
    cBoarderRender();
    virtual ~cBoarderRender();
    virtual void update();
    void updateLights();
    void updateStreamers();
    void updateLOD();
    void getHandPoints(tBoarderRenderMatrix* out);
    void getBoardPoints(tBoarderRenderMatrix* out);

    /* 0x000 */ // cBoarder virtual base pointer
    /* 0x004 */ int HasShadow;
    /* 0x008 */ cPlayerShadow* Shadow; // the shadow (0x180 bytes)
    /* 0x00C */ tBoarderValue HandGlow;
    /* 0x020 */ tBoarderRenderRecord HandStreamer;
    /* 0x200 */ tBoarderRenderRecord BoardStreamer;
    /* 0x3E0 */ cBoardSpray* Spray; // the rider's effects (0xC360 bytes)
    /* 0x3E4 */ cPlayerIndicator* Indicator; // the player's indicator (0x260 bytes)
    /* 0x3E8 */ int HasHandParticles; // set while the two particle systems below run
    /* 0x3EC */ int HandParticles[2]; // the ids of the two particle systems, by side
    /* 0x3F4 */ int ModelLOD; // the two levels of detail
    /* 0x3F8 */ int SecondLOD; // descriptive name
    /* 0x3FC */ tBoarderRenderVector Ambient; // descriptive name
    /* 0x40C */ tBoarderRenderVector LightColours[3]; // descriptive name
    /* 0x43C */ char Unknown43C[4];
    /* 0x440 */ tBoarderRenderVector LightDirections[3]; // descriptive name
    /* 0x470 */ tBoarderRenderVector TotalLight;
};

// Descriptive name: a vector times scale. With the product written in place, cGroundMotion::resolve (94.7%) and
// cRailSlideMotion::resolve keep the addresses of its temporaries in saved registers.
inline t4Vector scaled(const t4Vector& v, float scale) { return scale * v; }

// Handler offset 0x480 (motion state 1). Size 0x30.
class cAirMotion : virtual public cBoarder, private cAirMotionState {
public:
    void func_00109308(float turn, float lean, float fall);
    void playLandAnim(float turn, float lean, float fall);
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x4B0 (motion state 2). Size 0x10.
class cGroundMotion : virtual public cBoarder, private cGroundMotionState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    // SSX 3's names for the four.
    float getSnowForce(const tSurfData* surface, float depth, float depthSpeed, float time);
    float getBoostForce(const tSurfData* surface);
    float getSlipForce(const tSurfData* surface, float slipSpeed, float grip);
    float getDigForce(const tSurfData* surface, float speed, float slipSpeed, float lean);
};

// 0x4C0 (motion state 3). Size 0x20.
class cRailSlideMotion : virtual public cBoarder, private cRailSlideMotionState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x4E0 (motion state 4). Size 0x10.
class cStaticMotion : virtual public cBoarder {
public:
    void resolve();
};

// 0x4F0 (motion state 5). Size 0x100.
// Retail has cWipeoutMotionState as a private base (its type info), but cBoarder::func_0011D830 and
// cBXAudio::HandleWipeoutSlide use the state from outside, and how retail lets them isn't known.
class cWipeOutMotion : virtual public cBoarder, public cWipeoutMotionState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    t4Vector func_0010D6F8(); // gives the body the rider's mass, and returns the centre of it
    void func_0010DAD8(); // gives the body the rider's place and motion
    void setupBody(); // this game's functions of the class (ai/motion/wipeoutmotion)
    void playFallAnim();
    void hitRider(cBoarder* rider);
    void playGetUpAnim();
    void resolveBody(float time, struct tIntersectInfo* info);
    void stepBody(float time, struct tIntersectInfo* info);
    t4Vector setupMass();
    void hitNode(cControllerNode* node);
    void hitRoller(cRollerNode* roller);
    bool findGround();
    float getSnowForce(const tSurfData* surface, float depth, float depthSpeed); // the snow's push
    void func_0010EBC8(cBoarder* rider); // does nothing
    void func_0010EBD0(cControllerNode* node);
    void func_0010ED68(cRollerNode* roller);
    void func_0010F178();
    void func_0010F9A0(); // starts the animation for the way he falls
    void isPastFinishLine(float time, tIntersectInfo* info); // moves the body, and the rider with it
    void func_0010E190(float time, tIntersectInfo* result); // moves the body out of what it hits
    float func_0010FC88(const tSurfData* surface, float depth, float depthSpeed);
    bool func_0010FD58(); // looks for the ground under the body
    /* 0x64 */ char Unknown64[0xC];
    /* 0x70 */ cRigidBody Body; // the body that tumbles; descriptive name
};

// 0x5F0 (motion state 6). Size 0x10.
class cWipeOutRecoverMotion : virtual public cBoarder, private cWipeOutRecoverMotionState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x600 (control state 1). Size 0x10.
class cVoidControl : virtual public cBoarder {
public:
    void update(const tControlCmd& cmd);
};

// 0x610 (control state 2). Size 0x20.
class cBumpControl : virtual public cBoarder, private cBumpControlState {
public:
    // Descriptive name.
    void setSpin(float first, float second)
    {
        BumpAngle = first;
        BumpAngleDone = second;
    }

    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x630 (control state 3). Size 0x20.
class cCruiseControl : virtual public cBoarder, private cCruiseControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void func_001033D0();
    void func_00103660();
    void func_00103B88();
    void lookBehind();
};

// 0x650 (control state 4). Size 0x10.
class cChangeFakieControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x660 (control state 5). Size 0x10.
class cFakieCruiseControl : virtual public cBoarder {
public:
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x670 (control state 6). Size 0x20.
class cFinishLineControl : virtual public cBoarder, private cFinishLineControlState {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    int isFinishWaitOver();
    int isReactionDone();
};

// 0x810 (control state 22). Size 0x20.
class cResetWaitControl : virtual public cBoarder, public cResetWaitControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x690 (control state 7). Size 0x10.
class cGate2BaseControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
};

// 0x800 (control state 21). Size 0x10.
class cLessonWaitControl : virtual public cBoarder, private cLessonWaitControlState {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
};

// 0x6A0 (control state 8). Size 0x20.
class cGateAnticipateControl : virtual public cBoarder, private cGateAnticipateControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x6C0 (control state 9). Size 0x10.
class cGateLaunchControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
};

// 0x6D0 (control state 10). Size 0x10.
class cJumpControl : virtual public cBoarder {
public:
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x6E0 (control state 11). Size 0x10.
class cLandHardControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x6F0 (control state 12). Size 0x10.
class cLandNormalControl : virtual public cBoarder, private cLandNormalControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void setLandCrouch(float speed); // SSX Tricky's func_001049A0
};

// 0x700 (control state 13). Size 0x10.
class cNaturalAirControl : virtual public cBoarder, private cNaturalAirControlState {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x710 (control state 14). Size 0x10.
class cPrewindControl : virtual public cBoarder, private cPrewindControlState {
public:
    // Descriptive names, after the member: the state is a private base in retail, and the riders' code reads it.
    int getUnknown08() const { return IsAborted; }
    void setUnknown08(int value) { IsAborted = value; }
    int getUnknown0C() const { return Unknown0C; }
    void setUnknown0C(int value) { Unknown0C = value; }

    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void func_001055F0();
    void slidePrewind(float target, int flip, tBoarderValue* value, float rate); // SSX Tricky's func_00105A60
};

// 0x720 (control state 15). Size 0x20.
class cRailSlideControl;
extern "C" void turnOnRail(cRailSlideControl* control, bool side); // turns him a quarter round

class cRailSlideControl : virtual public cBoarder, private cRailSlideControlState {
public:
    friend void turnOnRail(cRailSlideControl* control, bool side);
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void func_00107628();
    void func_00107730(int arg);
    void func_00107FC8();
    void updateTurn();
};

// 0x740 (control state 16). Size 0x80.
class cSpinControl : virtual public cBoarder, public cSpinControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void func_00102800();
    int func_00102158(const tControlCmd& cmd);
    // Descriptive name.
    void setSpeeds(float spin, float flip)
    {
        SpinSpeed = spin;
        FlipSpeed = flip;
    }
};

// 0x7C0 (control state 17). Size 0x10.
class cSitAndWaitControl : virtual public cBoarder {
public:
    void update(const tControlCmd& cmd);
};

// 0x7D0 (control state 18). Size 0x10.
class cGetupFromSitControl : virtual public cBoarder {
public:
    void update(const tControlCmd& cmd);
};

// Descriptive name: a control SSX Tricky's handler does not have, at 0x7E0 (control state 18 in this game's switches;
// its functions are func_0013BDE0, func_0013BE88, func_0013CB20 and func_0013CB48). Checked: its place and size.
struct tUnknown7E0ControlState : public cReplayRecordHeader {
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14; // checked: update reads it as an int
    /* 0x18 */ int Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24; // with Unknown20 and 28, the axis the rider turns back about
    /* 0x28 */ float Unknown28;
    /* 0x2C */ char Unknown2C_[4];
};

class cUnknown7E0Control : virtual public cBoarder, public tUnknown7E0ControlState {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void updateAxisInput(float input, float rate, float& direction, tBoarderValue& value);
};

// 0x7E0 (control state 19). Size 0x10.
class cWipeOutControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x7F0 (control state 20). Size 0x10.
class cWipeOutRecoverControl : virtual public cBoarder {
public:
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// The rider's handler (RTTI name; type-info function 0x11F628, vtable 0x3661F0; cPlayer and cComputer derive from it).
// The bucket node, the last base, is at 0x868 here (the nodes of object/railmannode cast from it).
// Its counterpart in SSX 3 is cRiderHandler.
// THIS GAME's offsets of the bases, all checked against the handler's switches (loseMotionState-updateControl) and its
// replay functions (func_00106178, func_00106370): cBoarderRender 0x0, cAirMotion 0x480, cGroundMotion 0x4B0,
// cRailSlideMotion 0x4C0, cStaticMotion 0x4E0, cWipeOutMotion 0x4F0, cWipeOutRecoverMotion 0x5F0, cVoidControl 0x600,
// then the controls 0x610, 0x630, 0x650, 0x660, 0x670, 0x690, 0x6A0, 0x6C0, 0x6D0, 0x6E0, 0x6F0, 0x700, 0x710, 0x730,
// 0x750, 0x7C0, 0x7D0, 0x7E0, 0x820, 0x830, 0x840 and 0x850. The offsets in the classes' comments below are SSX
// Tricky's from 0x720 on. Unchecked: what is inside each class (the control and motion units).
class cBoarderHandler : virtual public cBoarder,
                        public cBoarderRender,
                        public cAirMotion,
                        public cGroundMotion,
                        public cRailSlideMotion,
                        public cStaticMotion,
                        public cWipeOutMotion,
                        public cWipeOutRecoverMotion,
                        public cVoidControl,
                        public cBumpControl,
                        public cCruiseControl,
                        public cChangeFakieControl,
                        public cFakieCruiseControl,
                        public cFinishLineControl,
                        public cGate2BaseControl,
                        public cGateAnticipateControl,
                        public cGateLaunchControl,
                        public cJumpControl,
                        public cLandHardControl,
                        public cLandNormalControl,
                        public cNaturalAirControl,
                        public cPrewindControl,
                        public cRailSlideControl,
                        public cSpinControl,
                        public cSitAndWaitControl,
                        public cGetupFromSitControl,
                        public cUnknown7E0Control,
                        public cWipeOutControl,
                        public cWipeOutRecoverControl,
                        public cLessonWaitControl,
                        public cResetWaitControl,
                        public cBxSortObjNode {
public:
    // The default bucket only serves cPlayer and cComputer until their own constructors are declared.
    cBoarderHandler(short bucket = 0);
    virtual ~cBoarderHandler();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void _setMotionState(int state);
    void renderEffects(); // draws the rider (ai/boarderrender)
    void _setControlState(int state);
    void loseMotionState(int next);
    void gainMotionState(int previous);
    void loseControlState(int next);
    void gainControlState(int previous);
    void resolveMotion();
    void updateControl(const tControlCmd& cmd);
    void func_001364D0();
    void addTrail(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    void addLanding(float speed);
    tBoarderRenderVector* getLightDirection(int index);
    tBoarderRenderVector* getLightColour(int index);
    tBoarderRenderVector* getAmbient();
    tBoarderRenderVector* getTotalLight();
    void clearStreamers();
    void render();
};

void func_00106DC0(cBoarder* rider); // empty

#endif /* AI_BOARDERHANDLER_H */
