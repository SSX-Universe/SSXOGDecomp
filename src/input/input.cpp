#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#endif
#include "input/input.h"
#include "math/eamath.h"
#include "filesys.h"
#include "realmem.h"
#include "stdio.h"
#include "string.h"
#include "bxassert.h"

// The pad button names a config file can use, with their masks.
struct tPadButtonName {
    const char* Name;
    int Mask;
};
extern tPadButtonName kPadButtonNames[49];

// C string functions (unnamed).
int libc__strlen(const char* text);
extern "C" int func_0025BF10(const char* a, const char* b, int length);
extern "C" int sprintf(char* out, const char* format, ...);
extern "C" int FILE_exists(const char* path);                   // whether the file exists

INCLUDE_ASM("input/input", setDefaults);
#ifdef SKIP_ASM
// Attaches the pad and sets the default buttons and axes.
extern "C" void setDefaults(cInput* input, cPadDevice* pad)
{
    input->Pad = pad;
    pad->Key = 0;
    pad->LastButtons |= pad->Buttons;
    input->setButtons(0, -1, 0);
    input->setButtons(1, -1, 0);
    input->setButtons(2, -1, 0);
    input->setButtons(3, -1, 0);
    input->setButtons(4, -1, 0);
    input->setButtons(5, -1, 0);
    input->setButtons(6, -1, 0);
    input->setButtons(7, -1, 0);
    input->setButtons(8, -1, 0);
    input->setButtons(9, -1, 0);
    input->setButtons(10, -1, 0);
    input->setButtons(11, -1, 0);
    input->setButtons(12, -1, 0);
    input->setButtons(13, -1, 0);
    input->setButtons(14, -1, 0);
    input->setButtons(15, -1, 0);
    input->setButtons(16, -1, 0);
    input->setButtons(17, -1, 0);
    input->setButtons(18, -1, 0);
    input->setButtons(19, -1, 0);
    input->setButtons(20, -1, 0);
    input->setButtons(21, -1, 0);
    input->setButtons(22, -1, 0);
    input->setButtons(23, -1, 0);
    input->setButtons(24, -1, 0);
    input->setButtons(25, -1, 0);
    input->setButtons(27, 0x3600, 0);
    input->setButtons(28, 0x800, 0);
    input->setButtons(29, 0x4000, 0);
    input->setButtons(30, -1, 0);
    input->setButtons(31, 0x20, 0);
    input->setButtons(32, 0x40, 0);
    input->setButtons(33, 0x40, 0);
    input->setButtons(34, 0x1000, 0);
    input->setButtons(35, 0x2000, 0);
    input->setButtons(36, 0x10, 0);
    input->setButtons(37, 0x10, 0);
    input->setButtons(38, 0x10, 0);
    input->setButtons(39, 0x10, 0);
    input->setButtons(40, -1, 0x3600);
    input->setButtons(41, 0x100, 0);
    input->setButtons(42, 0x801, 0);
    input->setButtons(43, 0x200, 0);
    input->setButtons(44, 0x400, 0);
    input->setButtons(45, 0x200, 0);
    input->setButtons(46, 0x400, 0);
    input->setButtons(47, 0x40, 0);
    input->setAxis(0, 0x20020, 0x1);
    input->setAxis(1, 0x10010, 0);
    input->setAxis(2, 0x1001, 0x1);
    input->setAxis(3, 0x8008, 0x1);
    input->setAxis(4, 0x1001, 0);
    input->setAxis(5, 0x40, 0);
    input->setAxis(6, 0, 0);
    input->setAxis(7, 0, 0);
    input->setAxis(8, 0, 0);
    input->setAxis(9, 0x1001, 0);
    input->setAxis(10, 0x8008, 0);
    input->setAxis(11, 0, 0);
    input->setAxis(12, 0x1001, 0x1);
    input->setAxis(13, 0x8008, 0x1);
    input->setAxis(14, 0x8008, 0);
}
#endif

INCLUDE_ASM("input/input", func_00181638);
#ifdef SKIP_ASM
extern "C" int func_00181638(cInput* input, int index)
{
    return input->checkExact(index);
}
#endif

INCLUDE_ASM("input/input", isAny);
#ifdef SKIP_ASM
extern "C" int isAny(cInput* input, int index)
{
    return input->checkAny(index);
}
#endif

INCLUDE_ASM("input/input", func_00181688);
#ifdef SKIP_ASM
extern "C" int func_00181688(cInput* input, int index)
{
    return input->checkExactPressed(index);
}
#endif

INCLUDE_ASM("input/input", isAnyPressed);
#ifdef SKIP_ASM
extern "C" int isAnyPressed(cInput* input, int index)
{
    return input->checkAnyPressed(index);
}
#endif

INCLUDE_ASM("input/input", getAxis__6cInputi);
#ifdef SKIP_ASM
float cInput::getAxis(int index)
{
    return readAxis(index);
}
#endif

INCLUDE_ASM("input/input", setButtons__6cInputiUii);
#ifdef SKIP_ASM
void cInput::setButtons(int index, unsigned int value, int others)
{
    Values[index] = value;
    Masks[index] = others | value;
}
#endif

INCLUDE_ASM("input/input", setAxis__6cInputiii);
#ifdef SKIP_ASM
void cInput::setAxis(int index, int flags, int inverted)
{
    Axes[index].Inverted = inverted;
    Axes[index].Flags = flags;
}
#endif

INCLUDE_ASM("input/input", checkExact__6cInputi);
#ifdef SKIP_ASM
// Whether the buttons held match the entry exactly.
bool cInput::checkExact(int index)
{
    return (Pad->Buttons & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", checkAny__6cInputi);
#ifdef SKIP_ASM
// Whether any of the entry's buttons is held.
bool cInput::checkAny(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Buttons & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", checkExactPressed__6cInputi);
#ifdef SKIP_ASM
// Like checkExact, for the buttons that went down since last time.
bool cInput::checkExactPressed(int index)
{
    return (Pad->Buttons & ~Pad->LastButtons & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", checkAnyPressed__6cInputi);
#ifdef SKIP_ASM
// Like checkAny, for the buttons that went down since last time.
bool cInput::checkAnyPressed(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Buttons & ~Pad->LastButtons & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", readAxis__6cInputi);
#ifdef SKIP_ASM
// The value of an axis entry: the first of its pad inputs that is not zero, negated, zeroed when it points the
// wrong way for the entry or is inside the dead zone.
float cInput::readAxis(int index)
{
    unsigned int flags = Axes[index].Flags;
    float value = 0.0f;

    if (flags & ANALOG_PAD_ALL) {
        value = -((flags & ANALOG_ALL_X) ? Pad->DirectionX : Pad->DirectionY);
    }
    if (value == 0.0f && (flags & ANALOG_JOY_L_ALL)) {
        value = -((flags & ANALOG_ALL_X) ? Pad->LeftStickX : Pad->LeftStickY);
    }
    if (value == 0.0f && (flags & ANALOG_JOY_R_ALL)) {
        value = -((flags & ANALOG_ALL_X) ? Pad->RightStickX : Pad->RightStickY);
    }
    if (((flags & ANALOG_ALL_POS) && value < 0.0f) || ((flags & ANALOG_ALL_NEG) && value > 0.0f)
        || 0.38046828f > EA::Math::fAbs(value)) {
        value = 0.0f;
    } else if (Axes[index].Inverted) {
        value = -value;
    }
    return value;
}
#endif

INCLUDE_ASM("input/input", loadFile__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::loadFile(int index)
{
    char path[0x50];
    sprintf(path, "data/config/btnmap%d.dat", index);
    if (!FILE_exists(path)) {
        return 0;
    }
    char* text = static_cast<char*>(REAL__loadfileadr_(path, 0));
    if (!text) {
        return 0;
    }
    int size = MEM_size(text);
    Text = text;
    Remaining = size;
    parse();
    delete[] text;
    return 1;
}
#endif

INCLUDE_ASM("input/input", parse__16cPadConfigParser);
#ifdef SKIP_ASM
void cPadConfigParser::parse()
{
    char first[0x50];
    char second[0x50];
    char format[] = "{%*[ \t]%*[a-zA-Z],%*[ \t](%[0-9a-zA-Z_| \t]),%*[ \t](%[0-9a-zA-Z_| \t])";
    NumA = 0;
    NumB = 0;
    NumC = 0;
    if (findEntry("IS_BOOL")) {
        while (!isAtEnd() && skipSpace()) {
            if (sscanf(Text, format, first, second) == 2) {
                addBool(first, second);
            }
            if (!nextLine()) {
                break;
            }
        }
    }
    if (findEntry("IS_BOOLGRAB")) {
        while (!isAtEnd() && skipSpace()) {
            if (sscanf(Text, format, first, second) == 2) {
                addBoolGrab(first, second);
            }
            if (!nextLine()) {
                break;
            }
        }
    }
    if (findEntry("IS_ANALOG")) {
        while (!isAtEnd() && skipSpace()) {
            if (sscanf(Text, format, first, second) == 2) {
                addAnalog(first, second);
            }
            if (!nextLine()) {
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("input/input", findEntry__16cPadConfigParserPCc);
#ifdef SKIP_ASM
// Skips ahead to the entry called name and past its '{'; whether it was found.
int cPadConfigParser::findEntry(const char* name)
{
    do {
        if (!skipSpace()) {
            break;
        }
        if (func_0025BF10(Text, name, libc__strlen(name)) == 0) {
            if (!nextLine() || !skipSpace()) {
                break;
            }
            if (func_0025BF10(Text, "{", 1) == 0) {
                if (!nextLine()) {
                    break;
                }
                return 1;
            }
        }
    } while (nextLine());
    return 0;
}
#endif

INCLUDE_ASM("input/input", parseButtons__16cPadConfigParserPCc);
#ifdef SKIP_ASM
// Turns a list of button names (separated by blanks, tabs or '|') into the mask of those buttons; stops at the
// first name it doesn't know. A name only has to start the text here (SSX Tricky also checks what follows it).
int cPadConfigParser::parseButtons(const char* names)
{
    int mask = 0;
    while (*names != 0) {
        int i;
        for (i = 0; i < 49; i++) {
            if (func_0025BF10(names, kPadButtonNames[i].Name, libc__strlen(kPadButtonNames[i].Name)) == 0) {
                mask |= kPadButtonNames[i].Mask;
                names += libc__strlen(kPadButtonNames[i].Name);
                break;
            }
        }
        if (i >= 49) {
            break;
        }
        while (*names != 0 && (*names == ' ' || *names == '|' || *names == '\t')) {
            names++;
        }
    }
    return mask;
}
#endif

INCLUDE_ASM("input/input", addBool__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addBool(const char* first, const char* second)
{
    ASSERT(NumA < 21);
    A[NumA].First = parseButtons(first);
    A[NumA].Second = parseButtons(second);
    NumA++;
}
#endif

INCLUDE_ASM("input/input", getBoolButtons__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolButtons(int index)
{
    ASSERT(index < 21);
    return A[index].First;
}
#endif

INCLUDE_ASM("input/input", getBoolOthers__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolOthers(int index)
{
    ASSERT(index < 21);
    return A[index].Second;
}
#endif

INCLUDE_ASM("input/input", addBoolGrab__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addBoolGrab(const char* first, const char* second)
{
    ASSERT(NumB < 15);
    B[NumB].First = parseButtons(first);
    B[NumB].Second = parseButtons(second);
    NumB++;
}
#endif

INCLUDE_ASM("input/input", addAnalog__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
void cPadConfigParser::addAnalog(const char* first, const char* second)
{
    ASSERT(NumC < 15);
    C[NumC].First = parseButtons(first);
    C[NumC++].Second = parseButtons(second) != 0;
}
#endif

INCLUDE_ASM("input/input", getAnalogInputs__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogInputs(int index)
{
    ASSERT(index < 15);
    return C[index].First;
}
#endif

INCLUDE_ASM("input/input", getAnalogInverted__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogInverted(int index)
{
    ASSERT(index < 15);
    return C[index].Second;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabButtons__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabButtons(int index)
{
    ASSERT(index < 15);
    return B[index].First;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabOthers__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabOthers(int index)
{
    ASSERT(index < 15);
    return B[index].Second;
}
#endif

INCLUDE_ASM("input/input", skipSpace__16cPadConfigParser);
#ifdef SKIP_ASM
// Skips the white space at the read position; whether any text is left.
int cPadConfigParser::skipSpace()
{
    if (Remaining <= 0) {
        return 0;
    }
    while (*Text != 0 && *Text <= ' ' && Remaining > 0) {
        Remaining--;
        Text++;
    }
    return Remaining > 0;
}
#endif

INCLUDE_ASM("input/input", isAtEnd__16cPadConfigParser);
#ifdef SKIP_ASM
// Whether the text is at the end of an entry ("};") or has run out; moves past the "};".
int cPadConfigParser::isAtEnd()
{
    if (Remaining <= 0) {
        return 0;
    }
    if (skipSpace()) {
        if (func_0025BF10(Text, "};", 2) != 0) {
            return 0;
        }
        nextLine();
    }
    return 1;
}
#endif

INCLUDE_ASM("input/input", nextLine__16cPadConfigParser);
#ifdef SKIP_ASM
// Moves to the start of the next line; whether any text is left.
int cPadConfigParser::nextLine()
{
    if (Remaining <= 0) {
        return 0;
    }
    while (*Text != 0 && *Text != '\n' && Remaining > 0) {
        Remaining--;
        Text++;
    }
    if (*Text != 0) {
        Remaining--;
        Text++;
    }
    return Remaining > 0;
}
#endif

INCLUDE_ASM("input/input", func_00182190__6cInput);
#ifdef SKIP_ASM
cPadDevice* cInput::func_00182190()
{
    return Pad;
}
#endif

INCLUDE_ASM("input/input", func_00182198__6cInput);
#ifdef SKIP_ASM
void cInput::func_00182198()
{
    Pad->Key = 0;
}
#endif

INCLUDE_ASM("input/input", func_001821A8__6cInput);
#ifdef SKIP_ASM
int cInput::func_001821A8()
{
    return Pad->Key;
}
#endif

INCLUDE_ASM("input/input", func_001821B8__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001821B8(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The names a pad config file gives the buttons.
tPadButtonName kPadButtonNames[49] = {
    { "J_UP", 1 }, { "J_DOWN", 2 }, { "J_RIGHT", 4 }, { "J_LEFT", 8 }, { "J_BUTTONA", 0x10 },
    { "J_BUTTONB", 0x20 }, { "J_BUTTONC", 0x40 }, { "J_START", 0x80 }, { "J_STOP", 0x100 }, { "J_BUTTOND", 0x800 },
    { "J_LSHIFT2", 0x1000 }, { "J_RSHIFT2", 0x2000 }, { "J_LSHIFT", 0x200 }, { "J_RSHIFT", 0x400 },
    { "J_LJOY_UP", 0x20000 }, { "J_LJOY_DOWN", 0x40000 }, { "J_LJOY_RIGHT", 0x80000 }, { "J_LJOY_LEFT", 0x100000 },
    { "J_LJOY", 0x4000 }, { "J_RJOY_UP", 0x200000 }, { "J_RJOY_DOWN", 0x400000 }, { "J_RJOY_RIGHT", 0x800000 },
    { "J_RJOY_LEFT", 0x1000000 }, { "J_RJOY", 0x8000 }, { "J_NONE", 0xFFFFFFFF }, { "VM_AllShift", 0x3600 },
    { "VM_Grab", 0x3600 }, { "VM_None", 0 }, { "ANALOG_NULL", 0 }, { "ANALOG_JOY_L_X", 1 },
    { "ANALOG_JOY_L_POS_X", 2 }, { "ANALOG_JOY_L_NEG_X", 4 }, { "ANALOG_JOY_L_Y", 8 },
    { "ANALOG_JOY_L_POS_Y", 0x10 }, { "ANALOG_JOY_L_NEG_Y", 0x20 }, { "ANALOG_JOY_R_X", 0x40 },
    { "ANALOG_JOY_R_POS_X", 0x80 }, { "ANALOG_JOY_R_NEG_X", 0x100 }, { "ANALOG_JOY_R_Y", 0x200 },
    { "ANALOG_JOY_R_POS_Y", 0x400 }, { "ANALOG_JOY_R_NEG_Y", 0x800 }, { "ANALOG_PAD_X", 0x1000 },
    { "ANALOG_PAD_POS_X", 0x2000 }, { "ANALOG_PAD_NEG_X", 0x4000 }, { "ANALOG_PAD_Y", 0x8000 },
    { "ANALOG_PAD_POS_Y", 0x10000 }, { "ANALOG_PAD_NEG_Y", 0x20000 }, { "true", 1 }, { "false", 0 },
};
#endif
