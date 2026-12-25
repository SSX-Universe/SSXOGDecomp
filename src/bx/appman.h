// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "_Unknown/tu_00256188.h"
#include "common.h"
#include "bxassert.h"
#include "input/padcache.h"
#include "bx/asyncbigfile.h"
#include "ui/overlayrecord.h"
#include "_Unknown/tu_001F8C98.h"

class cPS2GraphicsMan;
class cTransitionMan;

// What the application points to at 0x6D8 (unnamed; this game only): the settings the debug menu's "Bezier
// Options" change. Only what decompiled code uses is declared.
class cUnknown6D8 {
public:
    /* 0x000 */ char Unknown000[0x10];
    /* 0x010 */ float NearLOD; // descriptive names, from the debug menu's captions
    /* 0x014 */ float FarLOD;
    /* 0x018 */ float FarDist;
    /* 0x01C */ bool WireMode;
    /* 0x020 */ int Unknown020;
    /* 0x024 */ int Unknown024;
    /* 0x028 */ bool Tesselate;
    /* 0x02C */ char Unknown02C[0x590];
    /* 0x5BC */ int Unknown5BC;
};
class cGame;
class cFE3D;
class cLoadModule;
class cFont;

// One model in the application's list. Size 0x84.
struct tAIUnknown64Entry {
    /* 0x00 */ char Path[0x40]; // "data/models/%s.big"
    /* 0x40 */ char Name[0x40];
    /* 0x80 */ int Unknown80;
};

// What the application keeps (unnamed): the list of the models' names. Size 0x638 (0x634 in SSX Tricky).
class cModelNameList {
public:
    cModelNameList();
    ~cModelNameList();
    void func_0018AD90();
    int findName(const char* name);
    int fill();
    char* getPath(int index);
    int findId(int value);
    int func_0018AEA8(int index);

    /* 0x000 */ int Unknown000; // how many entries are filled in
    /* 0x004 */ tAIUnknown64Entry Unknown004[12];
    /* 0x634 */ int Unknown634; // this game only; cleared with the count
};
const char* getModelEntryName(cModelNameList* list, int index);

// The particle textures (unnamed; the application keeps it at 0x30, allocated as "EffectsLoader"). Size 0x98.
class cEffectsLoader {
public:
    cEffectsLoader();
    ~cEffectsLoader() {}

    /* 0x00 */ int Textures[38];
};

// The base of the execution managers (the object that runs the game's timer and load threads). Its vtable
// pointer is at 0 and it has no data. Slots 1-4 are pure virtual.
class cExecutionMan {
public:
    virtual ~cExecutionMan();
    virtual void init() = 0;
    virtual void purge() = 0;
    virtual void wait() = 0; // SSX 3 name for slot 3 (cAppMan::mainLoop waits on it)
    virtual void wakeup() = 0;
};

// Base of the game's modules (7 slots; slot 4 has a body, the rest are pure virtual in retail's vtable). Only the
// vtable pointer is known; the module classes put their members from 0x4.
class cGameModule {
public:
    virtual ~cGameModule();
    virtual void Init() = 0;
    virtual int unknownSlot2() = 0;
    virtual int unknownSlot3() = 0;
    virtual void func_00182068();
    virtual void unknownSlot5() = 0;
    virtual int unknownSlot6() = 0; // renders; whether it did
};

// Runs the game's modules (SSX 3 name). Tricky's has its vtable pointer at 0x2C, after its members. Only what
// decompiled code uses is declared.
class cAppMan {
public:
    cAppMan(cExecutionMan* executionMan);
    void OnVBlankEnd();
    virtual ~cAppMan();
    virtual void Init(int argc, char** argv) = 0;
    virtual void Purge() = 0;
    virtual cGameModule* CreateModule() = 0;
    int Run(int argc, char** argv);
    void RunModule();
    static cAppMan* getAppMan();
    void func_0017C6B8(cLoadModule* module);
    void func_0017C998();
    void func_0017C908();
    void func_0017CB40();

    /* 0x00 */ cGameModule* ActiveModule; // SSX 3 name: the module that is running
    /* 0x04 */ cLoadModule* Module; // the loading screen
    /* 0x08 */ int LoadStep; // the loading screens test it against 8 and 9; descriptive name
    /* 0x0C */ volatile int LoadState; // SSX 3 name: set by the load thread (kLoadFinished = 2, kLoadEnd = 3)
    /* 0x10 */ int TimerTick;
    /* 0x14 */ int MaxUpdateSteps;
    /* 0x18 */ float GameRate;
    /* 0x1C */ float FracTick;
    /* 0x20 */ int Quit; // set to leave Run; descriptive name
    /* 0x24 */ cPadCache* Pads;
    /* 0x28 */ cExecutionMan* ExecutionMan;
    // vtable pointer at 0x2C
};

// Descriptive name: the game's language. The names and values are the ones of the debug menu's language list (_Unknown/
// tu_00186BB0); 0 loads data/lang/american.loc and 1 british.loc (cApplication::AlsoInitLocale_).
enum tLanguage {
    kLanguageAmerican = 0,
    kLanguageBritish = 1,
    kLanguageGerman = 2,
    kLanguageFrench = 3,
    kLanguageJapanese = 4
};

// The application (the object D_00337C58 points to): cAppMan plus the game's systems in SSX Tricky; in this
// game it has none of cAppMan (below). Only the members used by decompiled code are declared.
class cApplication {
public:
    cApplication(); // this game
    ~cApplication();
    void Init(const char* name); // this game (retail's name, from its message), as Purge and Run
    void Purge();
    void Run();
    void func_00183960(); // the end of the vertical blank
    void func_001839D0(int value);
    void openCourseArchive(int index);
    void func_00184088();
    void func_001840E0(); // loads the text table
    void freeTextTable();
    void func_001841B8(int language);
    void func_00184218(int language);
    void func_00185178(); // runs the start-up memory card screen
    void InitOnce();
    void AlsoInitLocale_(int language);
    void func_0017B848(int index);
    void func_0017B8A8();
    void func_0017B938();
    void func_0017C2E0();
    int func_0017C360(int index);
    int func_0017C380(int value);
    const char* func_0017C3A8(int index);
    char* func_0017C2A0();
    int func_0017C2A8();
    void func_0017C2B0();
    int func_0017C2C0();
    void func_0017C2C8();
    int func_0017C2D8();
    cFont* func_0017C2E8();
    cFont* func_0017C2F0();
    int func_0017C2F8();
    void* func_0017C300();
    bool func_0017C308();
    bool func_0017C318();
    cTransitionMan* func_0017C328();
    void* func_0017C330();
    cPS2GraphicsMan* func_0017C338();
    cFE3D* func_0017C340();
    cGame* func_0017C348();
    cGame* getGame() // descriptive name; inline in this game
    {
        ASSERT(Game != 0);
        return Game;
    }
    void func_0017C350(cGame* value);
    void func_0017C358(cFE3D* value);
    int func_0017C3A0();
    void func_0017C118();
    float func_0017B970();
    void func_0017B980(float value);
    void InitLocale();
    void func_0018A188(); // closes the big file (main/game)

    // This game's layout (the object is global, D_002852F8, 0x788 bytes). It has none of cAppMan's members and no
    // vtable pointer: the language is at 0x10 (util/menu reads it as D_00285308), the model name list at 0x14, the
    // big file's record at 0x64C and the running game at 0x6EC. The members keep SSX Tricky's names where they
    // have a counterpart there.
    /* 0x000 */ int Unknown000; // the vertical blank's interrupt handler
    /* 0x004 */ void* TextTable; // the text table (a cUnknownTextTable)
    /* 0x008 */ int TextTableSize;
    /* 0x00C */ const char* Unknown00C; // what Init is given
    /* 0x010 */ tLanguage Language; // the language
    /* 0x014 */ cModelNameList ModelNames; // the list of the models' names; descriptive name
    /* 0x64C */ cBigFile CourseArchive; // a big file's record
    /* 0x6D8 */ cUnknown6D8* Unknown6D8; // the patch renderer's settings (this game only)
    /* 0x6DC */ int Unknown6DC; // a tick count (sound/bxaudio times the punch sound with it)
    /* 0x6E0 */ float Unknown6E0; // the debug menu's "Game Rate" (this game only)
    union {
        /* 0x6E4 */ cPictureMan* Unknown728; // SSX Tricky's
        /* 0x6E4 */ float Unknown6E4; // this game: the loading screen's frames owed
    };
    /* 0x6E8 */ int Unknown6E8; // nonzero: the vertical blank reads the pads (SSX Tricky's Unknown72C is here)
    /* 0x6EC */ cGame* Game; // the running game
    /* 0x6F0 */ class cUnknown165B58* Unknown6F0; // the front end
    /* 0x6F4 */ cLoadModule* Unknown6F4; // the loading screen
    /* 0x6F8 */ int Unknown6F8;
    /* 0x6FC */ char Unknown6FC[0x80]; // the build's name and date
    /* 0x77C */ int Unknown77C;
    /* 0x780 */ int Unknown780;
    /* 0x784 */ int Unknown784;
};

// The application object: the one running (cAppMan's constructor stores its this).
extern cApplication* D_00337C58;
// This game's application is a global object, and code reads its members directly (610 references to it, 487 more
// to its game pointer, D_002859E4), where SSX Tricky's goes through the pointer above.
extern cApplication D_002852F8;

// Record `index` (0x1C bytes each, from base + 8) of the application's member at 0x728 (unnamed); a
// negative index gives a fixed default record.
void* func_001F9E50(void* base, int index);

#endif /* BX_APPMAN_H */
