// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// ai/boarderrender compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INPUT_INPUT_H
#define INPUT_INPUT_H

#include "common.h"
#include "input/padcache.h"

// SSX Tricky's names; only the values this game's code was seen to share.
enum eInputStates {
    kIS_NoGrab = 26,
};

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum ePadAnalog {
    ANALOG_JOY_L_ALL = 63,
    ANALOG_JOY_R_ALL = 4032,
    ANALOG_ALL_X = 29127,
    ANALOG_ALL_POS = 0x12492,
    ANALOG_ALL_NEG = 0x24924,
    ANALOG_PAD_ALL = 0x3F000,
};

// Reads one pad through tables of button masks, set up from a text file. The vtable pointer sits at the end
// (0x1FC here, GCC 2.x layout; the object is 0x200 bytes). Only the members used by decompiled code are declared.
// This game: 48 button entries (Tricky: 41), so the axes are at 0x184, and 15 axes (Tricky: 16) with nothing
// after them; the parser has 21, 15 and 15 pairs.
class cInput {
public:
    // One of the 15 entries at 0x184 (descriptive name).
    struct tAxis {
        int Flags;
        int Inverted;
    };

    // Virtual slots in the order of the retail vtable; each takes an index into the tables.
    virtual bool checkExact(int index);
    virtual bool checkAny(int index);
    virtual bool checkExactPressed(int index);
    virtual bool checkAnyPressed(int index);

    bool func_00179758(int index);
    bool func_001797A8(int index);
    int func_00179780(int index);
    int func_001797D0(int index);
    float func_001797F8(int index);
    float readAxis(int index);
    float getAxis(int index);
    void setButtons(int index, unsigned int value, int others);
    void setAxis(int index, int flags, int inverted);
    void func_00179850(int index, int value);
    void func_0017A290(unsigned int* values, int* masks, tAxis* axes); // copies its three tables out
    void func_0017A2F8(unsigned int* values, int* masks, tAxis* axes); // the reverse
    int func_0017A358(int index);
    unsigned int func_0017A368(int index);
    cPadDevice* func_00182190();
    void func_00182198();
    int func_001821A8();

    /* 0x000 */ cPadDevice* Pad;
    /* 0x004 */ unsigned int Values[48]; // -1: unused
    /* 0x0C4 */ int Masks[48];
    /* 0x184 */ tAxis Axes[15];
    /* 0x1FC */ // vtable pointer
};

// A pair of values read from a config text file.
struct tInputPair {
    int First;
    int Second;
};

// Reads the pad config text: entries of button names turned into masks (unnamed). Only the members used by
// decompiled code are declared.
class cPadConfigParser {
public:
    cPadConfigParser() : NumA(0), NumB(0), NumC(0) {}
    ~cPadConfigParser() {}

    int loadFile(int index); // reads a button map file
    int parseButtons(const char* names);
    void addBool(const char* first, const char* second);
    int getBoolButtons(int index);
    int getBoolOthers(int index);
    void addBoolGrab(const char* first, const char* second);
    void addAnalog(const char* first, const char* second);
    int getAnalogInputs(int index);
    int getAnalogInverted(int index);
    int getBoolGrabButtons(int index);
    int getBoolGrabOthers(int index);
    int skipSpace();
    int findEntry(const char* name);
    int isAtEnd();
    int nextLine();
    void parse(); // parses its text

    /* 0x00 */ const char* Text;
    /* 0x04 */ int Remaining; // characters left in Text
    /* 0x08 */ int NumA;
    /* 0x0C */ int NumB;
    /* 0x10 */ int NumC;
    /* 0x14 */ tInputPair A[21];
    /* 0x84 */ tInputPair B[15];
    /* 0xFC */ tInputPair C[15];
};

// The free functions of input.cpp that take a cInput (ai/ai calls them by these names).
extern "C" {
void setDefaults(cInput* input, cPadDevice* pad); // sets up the pad and the default controls
int func_00181638(cInput* input, int index);
int isAny(cInput* input, int index);
int func_00181688(cInput* input, int index);
int isAnyPressed(cInput* input, int index);
}

#endif /* INPUT_INPUT_H */
