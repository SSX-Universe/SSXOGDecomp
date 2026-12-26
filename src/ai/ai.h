// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef AI_AI_H
#define AI_AI_H

// The inline constructors have out-of-line copies in ai/aistate and _Unknown/tu_00114C00.
#pragma interface

#include "math/vector.h"
#include "path/pathsys.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"

class cDebugMenu;
class cPlayerShadow;
struct tARGB;
class cPS2GraphicsMan;
union tControlCmd;
struct tAIUnknownWipeOut;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "util/menu.h"
#include "main/gametable.h"
#include "ui/overlayman.h"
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
class cTextTable;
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
