// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef MAIN_LOADMODULES_H
#define MAIN_LOADMODULES_H

// The loading screens (RTTI classes cFlakeSpinnerLoad and the eight screens derived from it). The file they were
// written in isn't known (SSX 3 has no counterpart), so they sit in the header of their unit.

#include "common.h"
#include "bx/asyncbigfile.h"
#include "bx/appman.h"
#include "shape.h"
#include "render/bxps2tex.h"
#include "render/font.h"
#include "_Unknown/tu_00196128.h"
#include "_Unknown/tu_001F8C98.h"

class cBXAudio;
class cPS2GraphicsMan;

// Four floats stored as a plain struct (4-byte aligned: retail copies it with ldl/ldr, not lq/sq).
struct tFloat4 {
    float X;
    float Y;
    float Z;
    float W;
    tFloat4() {}
    tFloat4(float x, float y, float z, float w)
    {
        X = x;
        Y = y;
        Z = z;
        W = w;
    }
};

// Embedded objects the loading screens construct with out-of-line constructors (no RTTI, no other evidence of
// their names; named after the address of their constructor).
// How a record of the object below turns its count into a value (descriptive names).
enum eUnknown1F0E58Type {
    RECORDTYPE_UP = 0,
    RECORDTYPE_DOWN = 1,
    RECORDTYPE_WAVE = 2, // a sine wave
    RECORDTYPE_LINE = 3, // from one value to the other, then stays
};

// One value that changes over time (named after the address of its constructor). Size 0x20.
class cUnknown1F0E58 {
public:
    cUnknown1F0E58();
    ~cUnknown1F0E58();
    bool func_001F0E80(); // steps it; true once its count has reached the end
    float func_001F0F48(); // its value

    /* 0x00 */ int Id; // -1 when free
    /* 0x04 */ int Start; // the step it starts in
    /* 0x08 */ int Frames; // how often it has been stepped
    /* 0x0C */ int End; // the count it ends at; in thousandths, the second value of the wave and the line
    /* 0x10 */ float Rate; // the frames for one count when above 1, otherwise the counts for a frame are 1 / Rate
    /* 0x14 */ int Count;
    /* 0x18 */ int Base; // the first value, in thousandths for the wave and the line
    /* 0x1C */ eUnknown1F0E58Type Type;
};

// Size 0x294: an object that takes its parameters in six ints (func_001F11C0) and is stepped each frame.
class cUnknown1F10C0 {
public:
    cUnknown1F10C0();
    ~cUnknown1F10C0();
    void func_001F11C0(int a, int b, int c, int d, int e, int f);
    void func_001F12D0(); // update
    void func_001F1258(); // removes every record
    void func_001F13B0(); // goes to the next step once every record of this one is over
    int func_001F1448(int id); // the word at 0x14 of the record with that id, 0 if there is none
    float func_001F1488(int id); // the value of the record with that id, 0 if there is none

    /* 0x000 */ int Step;
    /* 0x004 */ int NumActive; // the records of this step that are not over
    /* 0x008 */ int NumRecords;
    /* 0x00C */ int Finished;
    /* 0x010 */ int LastStep;
    /* 0x014 */ cUnknown1F0E58 Records[20];
};


// Where a spinner flake is drawn (the 0x1C bytes at 0xB8 of every loading screen and the 0x1C-byte elements of the
// array of the derived screens). Member names are descriptive guesses.
struct tSpinnerSlot {
    /* 0x00 */ int Id;
    /* 0x04 */ float ScaleX;
    /* 0x08 */ float ScaleY;
    /* 0x0C */ float X;
    /* 0x10 */ float Y;
    /* 0x14 */ float W;
    /* 0x18 */ float H;
    tSpinnerSlot()
    {
        Id = -1;
        ScaleX = 1.0f;
        ScaleY = 1.0f;
        X = 0.0f;
        Y = 0.0f;
        W = 1.0f;
        H = 1.0f;
    }
};

int func_001F9D28(void* application); // whether the textures are loaded

// A picture a loading screen takes from the picture archive.
struct tLoadPicture {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char File[0x25]; // its file in the archive
    /* 0x29 */ char Name[0x7];  // the name of its texture
    /* 0x30 */ int Texture;     // the texture's id, or -1
    void init()
    {
        Unknown00 = 0;
        File[0] = 0;
        Name[0] = 0;
        Texture = -1;
    }
};

int func_0019A7C0(const unsigned short* text); // the length of a text
void func_002459B0(int mode, char* file);  // the picture of a game mode
void func_00245A48(int track, char* file); // the picture of a track
void func_00245B68(int rider, char* file); // the picture of a rider

// The kinds of prize, by number (descriptive names; 4 is a board). An enum: func_0016C420 orders its stores to the kind
// freely against those to the ints beside it.
enum tPrizeKind {
    PRIZE_KIND_0,
    PRIZE_KIND_1,
    PRIZE_KIND_2,
    PRIZE_KIND_3,
    PRIZE_KIND_BOARD,
    PRIZE_KIND_5,
    PRIZE_KIND_6,
    PRIZE_KIND_7,
    PRIZE_KIND_8,
    PRIZE_KIND_9
};

// One of the prizes a race gave (0xC bytes); D_003353F8 is their number.
struct tAIUnknown335400 {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ tPrizeKind Unknown04;
    /* 0x8 */ int Unknown08; // its index
};
extern int D_003353F8;
extern tAIUnknown335400 D_00335400[];

void func_0014EED0(void* record, float x, float y, int flags, float scaleX, float scaleY); // draws a picture record
void func_001FC178(void* record, float x, float y, float width, float height, int flags);
void func_001FC728(void* record, float x, float y, float width, float height, int flags, float a, float b);
float func_00250E98(float angle); // a sine or cosine, as func_00250D60 is
extern int D_0032CA50;

// The text ids of the two-player screen (0xE81 to 0xE84, set each time).
extern int D_003463F8[4];

void ASYNCFILE_setcallback(int handle, void (*callback)(int));
int ASYNCFILE_load(const char* name, int flags);
int ASYNCFILE_getstatus(int handle);
int ASYNCFILE_cancel(int handle);
int ASYNCFILE_release(int handle, void** out, int* size);

// The path of the picture archive the loading screens open (data/textures/ps2load.big).
extern char D_003463D8[];

// The sound system object (D_002C56E8).
extern cBXAudio* D_002C56E8;

// This game's loading screens (main/loadmodules, 0x2167D8-0x217948), written from its assembly. They are not
// Tricky's: a module here has four virtual functions and draws from the vertical-blank handler while the main
// thread loads. Only cLoadModule's name is known (Tricky's RTTI); the others are named after their constructors.

class cUnknownTextTable;
class cLoadModule;

// The module the vertical-blank handler draws, or 0 (0x2C58B4). It is volatile: retail does not move its reads
// into a delay slot.
extern cLoadModule* volatile D_002C58B4;
// Nonzero when the track screen shows its tips (0x2C58B0).
extern int D_002C58B0;

// The base of the modules that run while something loads (Tricky's RTTI name; vtable 0x2BDA18, size 4).
class cLoadModule {
public:
    cLoadModule();
    virtual ~cLoadModule();
    virtual void func_00216B18() = 0; // one frame: called from the handler
    virtual void func_002168F8(); // called before the module stops; empty here

    void func_00216818(); // starts drawing it
    void func_00216870(); // stops drawing it
    static void func_002168C8(); // the handler's call

    // vtable pointer at 0x0
};

// The screen with "Loading..." and the bar, and the base of the other three (vtable 0x2BD9F0, size 0x68). Tricky's
// counterpart is probably cFlakeSpinnerLoad. The handler reads Fade while the main thread waits on it.
class cUnknown216900 : public cLoadModule {
public:
    cUnknown216900();
    virtual ~cUnknown216900();
    virtual void func_00216B18();
    virtual void func_002168F8(); // 0x216E50: waits for the screen to fade in
    virtual void func_00217110() = 0; // draws the background

    void func_00216E88(float angle); // draws the bar

    /* 0x04 */ cFont Font;
    /* 0x38 */ int Texture; // "blay" of data/textures/hud.ssh
    /* 0x3C */ float Unknown3C; // goes up by 1/60 a frame
    /* 0x40 */ volatile float Fade; // 0 to 1
    /* 0x44 */ int Unknown44; // nonzero: fade in; zero: fade out
    /* 0x48 */ tARGB Unknown48; // the colour the screen fades from when Unknown44 is zero
    /* 0x58 */ tARGB Unknown58; // and when it is nonzero
};

// The screen with data/textures/load.ssh behind it (vtable 0x2BD9C8, size 0x6C). Probably Tricky's cFirstLoad.
class cUnknown216FF8 : public cUnknown216900 {
public:
    cUnknown216FF8();
    virtual ~cUnknown216FF8();
    virtual void func_00217110();

    /* 0x68 */ int Background;
};

// A box of wrapped text (unnamed; its functions are at 0x19AA08-0x19B0B8). Size 0x144C.
class cUnknown19AA08 {
public:
    cUnknown19AA08();
    ~cUnknown19AA08();
    void func_0019AA58(); // draws it
    void func_0019AEE0(); // empties it
    void func_0019AF18(cFont* font);
    void func_0019AF40(float x, float y, float w, float h);
    void func_0019AF58(const unsigned short* text);
    void func_0019B0B8(float scaleX, float scaleY);
    // Descriptive name (an inline of the original, inferred: the track screen's constructor stores the three through
    // the box's address).
    void setUnknown1420(int a, int b, int c)
    {
        Unknown1424 = b;
        Unknown1420 = a;
        Unknown1428 = c;
    }

    /* 0x0000 */ char Unknown0000[0x1420];
    /* 0x1420 */ int Unknown1420;
    /* 0x1424 */ int Unknown1424;
    /* 0x1428 */ int Unknown1428;
    /* 0x142C */ char Unknown142C[0x20];
};

// The screen for a track, with its picture and a tip that changes every four seconds (vtable 0x2BD9A0,
// size 0x14C8).
class cUnknown2171B0 : public cUnknown216900 {
public:
    cUnknown2171B0(int track);
    virtual ~cUnknown2171B0();
    virtual void func_00216B18(); // 0x217468
    virtual void func_002168F8(); // 0x217538: waits for the last tip
    virtual void func_00217110(); // 0x217570

    /* 0x0068 */ int Track;
    /* 0x006C */ cUnknown19AA08 Text;
    /* 0x14B8 */ int Picture; // which of the nine track pictures
    /* 0x14BC */ int Background;
    /* 0x14C0 */ volatile float Unknown14C0; // the time the tip has been up
    /* 0x14C4 */ volatile int Unknown14C4; // the tip
};

// The screen with a rider's picture (vtable 0x2BD978, size 0x6C).
class cUnknown217618 : public cUnknown216900 {
public:
    cUnknown217618(int rider);
    virtual ~cUnknown217618();
    virtual void func_00217110(); // 0x217770

    /* 0x68 */ int Background;
};

#endif /* MAIN_LOADMODULES_H */
