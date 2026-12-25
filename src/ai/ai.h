// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef AI_AI_H
#define AI_AI_H

// The inline constructors have out-of-line copies in ai/aistate and _Unknown/tu_00114C00.
#pragma interface

#include "math/vector.h"
#include "ai/animbank.h"
#include "path/pathsys.h"
#include "ai/skelsequence.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"

class cDebugMenu;
class cPlayerShadow;
struct tARGB;
class cPS2GraphicsMan;
union tComputerInput;
struct tAIUnknownWipeOut;
struct tCharModel;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "util/menu.h"
#include "main/gamedata.h"
#include "ui/overlayman.h"
#include "_Unknown/tu_00201B50.h"
#include "_Unknown/tu_00203E98.h"
#include "_Unknown/tu_001FECC8.h"
#include "ai/boarderstate.h"
#include "ai/trickname.h"
#include "ai/aistatehandler.h"
#include "ai/riderscore.h"
#include "_Unknown/tu_00168720.h"
#include "intersect/worldboarder.h"

class cAI;
class cPostAI;
class cPreAI;
class cVideoStreamMan;
class cParticleMan;
class cLessonMan;
class cAIWorld;
class cComputer;
class cPlayer;
class cInput;
union tComputerInput; // defined in ai/boarderstate.h or ai/computer.cpp
class cUnknownTextTable;
class tSequenceAnim;

// The AI's states: Tricky's names without its lesson-selection state (the handlers in cAI are in this order).
enum tAIState {
    AIS_Null = 0,
    AIS_PreRace = 1,
    AIS_StartRace = 2,
    AIS_Countdown = 3,
    AIS_Race = 4,
    AIS_EndRace = 5,
    AIS_LoadLesson = 6,
    AIS_PreLesson = 7,
    AIS_RestartLesson = 8,
    AIS_EndLesson = 9,
    AIS_ReplayEndRace = 10
};

// What the application global holds at 0x730 (unnamed): the running game. Only the pointers the AI follows.
class cBoarder;
class tRosterEntry;
#include "replay/replay.h"

class cBxCamera; // camera/camera.h
class cBoarderHandler;

// Descriptive names: whether an animation is played mirrored.
enum tAnimMirror {
    ANIM_NORMAL = 0,
    ANIM_MIRRORED = 1,
};

// One of the skeletons the rider's sequences move (unnamed): it takes up to ten animations at a time.
class cBoarderSkeleton {
public:
    // Descriptive name. By value: cSpinControl::loseFocus makes a copy before it takes the height.
    t3Vector getUnknown108() const { return Unknown108[0]; }

    void func_00267F08();
    cBoarderSkeleton() : Unknown380(1.0f), Unknown384(-1), Unknown390(0) {}
    void func_00202868();
    void func_00202930(tSequenceAnim* anim, float frame, float weight, int arg, float value, int count);
    void func_00202990();
    void func_002029D8();
    void func_00202B00();
    // Descriptive name.
    int getNumJoints() { return Unknown388 ? Unknown38C : 0; }
    t3Vector getMiddle() const { return Unknown108[0]; } // descriptive name

    /* 0x000 */ t3Vector Unknown000[22]; // the joints' angles
    /* 0x108 */ t3Vector Unknown108[22]; // the joints' positions; the first is the middle of the rider's turns
    /* 0x210 */ float Unknown210[30];    // the morph targets' weights
    /* 0x288 */ int Unknown288;          // set once the weights are filled
    /* 0x28C */ int Unknown28C; // the count of the animations
    /* 0x290 */ tSequenceAnim* Unknown290[10];
    /* 0x2B8 */ float Unknown2B8[10];
    /* 0x2E0 */ float Unknown2E0[10];
    /* 0x308 */ float Unknown308[10];
    /* 0x330 */ tAnimMirror Unknown330[10]; // an enum: func_00202930 stores one without reading the count again
    /* 0x358 */ int Unknown358[10];
    /* 0x380 */ float Unknown380;
    /* 0x384 */ int Unknown384; // which of an animation's children it takes (tSequenceFrames's Unknown08)
    /* 0x388 */ tAnimJoint* Unknown388; // the joints; 0 for a skeleton with weights only
    /* 0x38C */ int Unknown38C;         // how many joints or weights there are
    /* 0x390 */ int Unknown390; // the number of its first joint's bit in cBoarderAnim's Unknown01C
};

// What the rider keeps at 0x79C: a pair of timers first (0x3F24 bytes, up to the next member).
class cBoarderModel {
public:
    cBoarderModel();
    ~cBoarderModel();
    void func_00123060(int first, int second);
    void func_002070A8();
    void func_00207F18(cPlayerShadow* shadow, const tARGB& colour, const tARGB& colour2);
    void func_002083D8(t4Matrix* matrix);
    void func_002083E8(t4Matrix* matrix);
    void func_002083F8(t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    t4Vector func_00208398(int part, int index, t4Matrix* matrices);
    void func_00207C30(int index);
    void func_00207E50(int index);
    void func_00208010(int index);
    void func_00208400();
    // Descriptive name. cFE3DCharacter's func_002663F8 needs it for the order of the address (w11).
    cBoarderSkeleton* getSkeleton(int index) { return &Skeletons[index]; }
    // Descriptive name. In line six times in func_00127D08 and about 50 times in the controls at 0x1000B8-0x108378: the bit of one
    // of the skeleton's bones in cBoarderAnim's Unknown01C.
    int getMask(int index, int bit) const
    {
        if (index < 0) {
            return 0;
        }
        return 1 << ((Skeletons + index)->Unknown390 + bit);
    }
    // Descriptive name. In line in functions 0x116AB8 and 0x2021F8, which read it through a pointer to this object.
    int isLoaded() const { return Unknown3F14; }
    void func_00207198(t4Matrix* matrices, float value);
    void func_00207B58(int count); // makes that many models
    void func_00208220(float value);
    void func_002082B8(cBoarderTextures* textures);
    void func_00208328(cBoarderTextures* textures);
    // Descriptive names: the rider loader has both inlined (without them its code differs).
    tCharModel* getModels() { return Unknown3F18; }
    void setLoaded(int loaded) { Unknown3F14 = loaded; }
    t4Matrix* getBoneMatrices() { return Unknown3D80; }
    cBoarderSkeleton* getSkeletons() { return Skeletons; }

    /* 0x00 */ cMdfMemBank First;
    /* 0x10 */ cMdfMemBank Second;
    /* 0x0020 */ int Unknown20; // the count of Skeletons
    /* 0x0024 */ cBoarderSkeleton Skeletons[17];
    /* 0x3CF8 */ cBoarderModelPart* Unknown3CF8[17]; // the parts by their ID, 0 for the ones he doesn't have
    /* 0x3D3C */ int PartSkeletons[17]; // which of Skeletons each part is posed with, by its ID, -1 for none
    /* 0x3D80 */ t4Matrix* Unknown3D80; // the bones' matrices
    /* 0x3D84 */ char Unknown3D84[0x190];
    /* 0x3F14 */ int Unknown3F14;
    /* 0x3F18 */ tCharModel* Unknown3F18; // the models, most detailed first
    /* 0x3F1C */ int Unknown3F1C;         // how many there are
    /* 0x3F20 */ tCharModel* Unknown3F20; // the shadow's
};
// What a rider holds at 0x46C0 (unnamed); func_0015F7C8 walks its world at 0x24. The rider's constructor builds
// the next object at 0x4838, so it is at most 0x178 bytes.
class cBoarderAnim {
public:
    cBoarderAnim();
    void setGraftingMask(unsigned int mask) { Unknown01C = mask; } // descriptive name
    void setFrameRateFactor(float factor) { Unknown018 = factor; } // SSX 3's name
    void setHeadingOffset(float angle) { HeadingOffset = minradian(angle); } // SSX 3's name
    // Descriptive name. In line in cRailSlideControl::gainFocus and function 0x107730, which take the address first.
    void setUnknown014(int value) { IsFlipped = value; }
    void clearGraftingMask() { Unknown01C = 0xFFFFFFFF; } // SSX 3's name
    void func_0015F7C8();
    void func_0015EE30();
    void startReplayCamera();
    void func_0015F300(cBoarderSequence* sequence);
    void func_0015F390(float value);
    void func_0015F440(cBoarderSequence* sequence, float delta);
    void func_00160058(cBxReplayFrame* frame);
    void isReplayCameraOn(cBxReplayFrame* frame);
    float func_0015FE70(int arg);

    void func_0015F020();
    int func_0015EEC0(int layer);
    void func_0015EEF8(float delta);
    void func_0015EF48(int value);
    void func_0015EF98(int kind);
    void func_0015F050();
    int func_0015F060(cBoarderSequence* sequence, tSkelSequenceList* list, int id, int offset, int start);
    void func_0015F5B8(cBoarderSequence* sequence);
    t4Vector func_0015FA40(int layer);
    int func_0015FB08(int id);
    void func_0015FBB8(int id, int mark);
    int startBackwardFast(int id, int arg, int frames);
    int startIdle(int layer);
    float func_0015FDE0(int mark, int layer);
    float func_0015FEC8(int layer);
    int func_0015FF40(int layer);
    int func_0015FFB8(int bit, int layer);
    int func_00160008(int bit, int layer);
    void func_00161340(cBoarderSequence* sequence, float delta);
    void func_00161348(cBoarderSequence* sequence, float delta);
    void func_00161350(cBoarderSequence* sequence, float delta);
    void func_00161358(cBoarderSequence* sequence, float delta);
    void func_00160680(cBoarderSequence* sequence, float delta);
    void func_001605A0(cBoarderSequence* sequence, float delta);
    void func_00161300(cBoarderSequence* sequence);
    void func_00161118(cBoarderSequence* sequence, float delta);
    void func_00160140(cBoarderSequence* sequence);
    void func_001601D0(cBoarderSequence* sequence);
    void func_00160B20(cBoarderSequence* sequence);
    void func_00160AF0(cBoarderSequence* sequence);
    int func_00161360(cBoarderSequence* sequence);
    int func_001613A0(cBoarderSequence* sequence);
    int func_00161400(cBoarderSequence* sequence);
    int func_00161528(cBoarderSequence* sequence);
    int func_00161568(cBoarderSequence* sequence);
    int func_001615A8(cBoarderSequence* sequence);
    int func_001615E8(cBoarderSequence* sequence);
    int func_00161640(cBoarderSequence* sequence, int id);

    /* 0x000 */ int StateSize;
    /* 0x004 */ int StateMarker;
    /* 0x008 */ int SequenceIds[3];
    /* 0x014 */ int IsFlipped;
    /* 0x018 */ float Unknown018;
    /* 0x01C */ unsigned int Unknown01C; // SSX 3's GraftingMask
    /* 0x020 */ float HeadingOffset;
    /* 0x024 */ cBoarder* Unknown24; // the rider
    /* 0x028 */ tSkelSequenceList Layers[3];
};
#include "ai/boarder.h"
#include "ai/boarderhandler.h"

#include "main/game.h"

// Unnamed functions of the game's own code the AI calls.
void func_0013BAD8(const char* name);
void func_00180350(cGame* game);
void func_00181D50(cGame* game);
void resetHandlerEffects(cBoarderHandler* object);
cBxCamera* func_00181470(int id);
void func_00180B58(cGame* game);

// Unnamed globals the AI code reads.
class cBXAudio;
extern cBXAudio* gpBXAudio; // the sound system object
void debug_printf(const char* format, ...); // the game's own printf
extern tRaceLoadList D_0032EDC0;
extern int D_0032E5EC;
// A record of the table at 0x332F28 (0x1C bytes).
class tAIUnknownRecord {
public:
    /* 0x00 */ int Unknown00; // the id cModelNameList finds the model by
    /* 0x04 */ const char* Unknown04; // the name the venue screen shows
    /* 0x08 */ char Unknown08[4];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ const char* Unknown10; // a string read by setTitleString
    /* 0x14 */ const char* Unknown14; // the model's file name
    /* 0x18 */ char Unknown18[4];
};
extern tAIUnknownRecord D_00332F28[];
void func_0016C228(cWorldCircuit* out, int count, tRosterEntry* entries);

// The state block the replay saves (a base of cAI), 0x0C into the cAI: 0x20 bytes, marker 0xDEADBEF1.
class cAIState : public cReplayRecordHeader {
public:
    /* 0x08 */ float EventTimer; // the race time; descriptive name
    /* 0x0C */ int Tick;
    /* 0x10 */ int SortIndex;        // the next number for a sorted object node
    /* 0x14 */ int NoSortIndex;      // the same for the others
    /* 0x18 */ tAIState CurrentAIState;
    /* 0x1C */ tAIState PreviousAIState; // the state whose handler was last entered
};


#include "ai/aimanager.h"

#endif /* AI_AI_H */
