#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "render/vu0patch.h"
#include "common.h"
#include "bxassert.h"
#include "input/padcache.h"
#include "bx/asyncbigfile.h"

class cPS2GraphicsMan;

class cGame;
class cPS2BezierMan; // render/ps2bezierman.h
class cFE3D;
class cLoadModule;
class cFont;

// One model in the application's list. Size 0x84.
struct tModelName {
    /* 0x00 */ char Path[0x40]; // "data/models/%s.big"
    /* 0x40 */ char Name[0x40];
    /* 0x80 */ int Venue; // the Id of its record in gVenueRecords, a tVenue; descriptive name
};

// What the application keeps (unnamed): the list of the models' names. Size 0x638 (0x634 in SSX Tricky).
class cModelNameList {
public:
    cModelNameList();
    ~cModelNameList();
    void clear();
    int findName(const char* name);
    int fill();
    char* getPath(int index);
    int findId(int value);
    int getEntryId(int index);

    /* 0x000 */ int NumEntries; // how many entries are filled in
    /* 0x004 */ tModelName Entries[12];
    /* 0x634 */ int Unknown634; // this game only; cleared with the count
};
const char* getModelEntryName(cModelNameList* list, int index);

// Descriptive name: the game's language. The names and values are the ones of the debug menu's language list (_Unknown/
// tu_00186BB0); 0 loads data/lang/american.loc and 1 british.loc (cApplication::AlsoInitLocale_).
enum tLanguage {
    kLanguageAmerican = 0,
    kLanguageBritish = 1,
    kLanguageGerman = 2,
    kLanguageFrench = 3,
    kLanguageJapanese = 4
};

// The application (the object gpApplication points to). SSX Tricky's is a cAppMan, whose
// members and virtual functions this one doesn't have.
class cApplication {
public:
    cApplication(); // this game
    ~cApplication();
    void Init(const char* name); // this game (retail's name, from its message), as Purge and Run
    void Purge();
    void Run();
    void OnVBlankEnd(); // the end of the vertical blank
    void setReadsPads(int value);
    void openCourseArchive(int index);
    void endLoadModule();
    void loadTextTable(); // loads the text table
    void freeTextTable();
    void loadLanguage(int language);
    void setLanguage(int language);
    void runMemoryCardScreen(); // runs the start-up memory card screen
    void InitOnce();
    // Descriptive names; retail forms the application's address and then the list's.
    int findCourse(int course) { return ModelNames.findId(course); }
    const char* getCourseName(int index) { return getModelEntryName(&ModelNames, index); }
    void AlsoInitLocale_(int language);
    cGame* getGame() // descriptive name; inline in this game
    {
        ASSERT(Game != 0);
        return Game;
    }
    void InitLocale();
    void closeCourseArchive(); // closes the big file (main/game)

    // 0x788 bytes. TimerTick, GameRate and FracTick are SSX Tricky's names; the others are descriptive.
    /* 0x000 */ int VBlankHandler; // the vertical blank's interrupt handler
    /* 0x004 */ void* TextTable; // the text table (a cTextTable)
    /* 0x008 */ int TextTableSize;
    /* 0x00C */ const char* Name; // what Init is given
    /* 0x010 */ tLanguage Language; // the language
    /* 0x014 */ cModelNameList ModelNames; // the list of the models' names; descriptive name
    /* 0x64C */ cBigFile CourseArchive; // a big file's record
    /* 0x6D8 */ cPS2BezierMan* BezierMan; // the patch renderer (this game only)
    /* 0x6DC */ int TimerTick; // the vertical blanks since the game started, 60 a second
    /* 0x6E0 */ float GameRate; // updates a vertical blank; the debug menu's "Game Rate"
    /* 0x6E4 */ float FracTick; // the part of an update left over
    /* 0x6E8 */ int ReadsPads; // the vertical blank lets the pads be read
    /* 0x6EC */ cGame* Game; // the running game
    /* 0x6F0 */ struct tFE3DModule* FrontEnd; // the front end
    /* 0x6F4 */ cLoadModule* LoadModule; // the loading screen
    /* 0x6F8 */ int Unknown6F8;
    /* 0x6FC */ char BuildDate[0x80]; // the build's name and date
    /* 0x77C */ int Unknown77C;
    /* 0x780 */ int Unknown780;
    /* 0x784 */ int ShowsFrameRate; // renderGame draws "FPS=" when it is set; descriptive name
};

// This game's application is a global object, and code reads its members directly (610 references to it, 487 more
// to its game pointer), where SSX Tricky's goes through the pointer above.
extern cApplication gApplication; // descriptive name


#endif /* BX_APPMAN_H */
