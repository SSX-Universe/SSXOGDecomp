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
extern tPadButtonName D_00285108[49];

// C string functions (unnamed).
int func_0025BCF8(const char* text);
extern "C" int func_0025BF10(const char* a, const char* b, int length);
extern "C" int func_0025B630(char* out, const char* format, ...); // sprintf
extern "C" int func_002368E8(const char* path);                   // whether the file exists

INCLUDE_ASM("input/input", func_001810B0);
#ifdef SKIP_ASM
// Attaches the pad and sets the default buttons and axes.
extern "C" void func_001810B0(cInput* input, cPadDevice* pad)
{
    input->Pad = pad;
    pad->Unknown28 = 0;
    pad->Unknown08 |= pad->Unknown0C;
    input->func_001816F8(0, -1, 0);
    input->func_001816F8(1, -1, 0);
    input->func_001816F8(2, -1, 0);
    input->func_001816F8(3, -1, 0);
    input->func_001816F8(4, -1, 0);
    input->func_001816F8(5, -1, 0);
    input->func_001816F8(6, -1, 0);
    input->func_001816F8(7, -1, 0);
    input->func_001816F8(8, -1, 0);
    input->func_001816F8(9, -1, 0);
    input->func_001816F8(10, -1, 0);
    input->func_001816F8(11, -1, 0);
    input->func_001816F8(12, -1, 0);
    input->func_001816F8(13, -1, 0);
    input->func_001816F8(14, -1, 0);
    input->func_001816F8(15, -1, 0);
    input->func_001816F8(16, -1, 0);
    input->func_001816F8(17, -1, 0);
    input->func_001816F8(18, -1, 0);
    input->func_001816F8(19, -1, 0);
    input->func_001816F8(20, -1, 0);
    input->func_001816F8(21, -1, 0);
    input->func_001816F8(22, -1, 0);
    input->func_001816F8(23, -1, 0);
    input->func_001816F8(24, -1, 0);
    input->func_001816F8(25, -1, 0);
    input->func_001816F8(27, 0x3600, 0);
    input->func_001816F8(28, 0x800, 0);
    input->func_001816F8(29, 0x4000, 0);
    input->func_001816F8(30, -1, 0);
    input->func_001816F8(31, 0x20, 0);
    input->func_001816F8(32, 0x40, 0);
    input->func_001816F8(33, 0x40, 0);
    input->func_001816F8(34, 0x1000, 0);
    input->func_001816F8(35, 0x2000, 0);
    input->func_001816F8(36, 0x10, 0);
    input->func_001816F8(37, 0x10, 0);
    input->func_001816F8(38, 0x10, 0);
    input->func_001816F8(39, 0x10, 0);
    input->func_001816F8(40, -1, 0x3600);
    input->func_001816F8(41, 0x100, 0);
    input->func_001816F8(42, 0x801, 0);
    input->func_001816F8(43, 0x200, 0);
    input->func_001816F8(44, 0x400, 0);
    input->func_001816F8(45, 0x200, 0);
    input->func_001816F8(46, 0x400, 0);
    input->func_001816F8(47, 0x40, 0);
    input->func_00181718(0, 0x20020, 0x1);
    input->func_00181718(1, 0x10010, 0);
    input->func_00181718(2, 0x1001, 0x1);
    input->func_00181718(3, 0x8008, 0x1);
    input->func_00181718(4, 0x1001, 0);
    input->func_00181718(5, 0x40, 0);
    input->func_00181718(6, 0, 0);
    input->func_00181718(7, 0, 0);
    input->func_00181718(8, 0, 0);
    input->func_00181718(9, 0x1001, 0);
    input->func_00181718(10, 0x8008, 0);
    input->func_00181718(11, 0, 0);
    input->func_00181718(12, 0x1001, 0x1);
    input->func_00181718(13, 0x8008, 0x1);
    input->func_00181718(14, 0x8008, 0);
}
#endif

INCLUDE_ASM("input/input", func_00181638);
#ifdef SKIP_ASM
extern "C" int func_00181638(cInput* input, int index)
{
    return input->func_00181730(index);
}
#endif

INCLUDE_ASM("input/input", func_00181660);
#ifdef SKIP_ASM
extern "C" int func_00181660(cInput* input, int index)
{
    return input->func_00181760(index);
}
#endif

INCLUDE_ASM("input/input", func_00181688);
#ifdef SKIP_ASM
extern "C" int func_00181688(cInput* input, int index)
{
    return input->func_00181798(index);
}
#endif

INCLUDE_ASM("input/input", func_001816B0);
#ifdef SKIP_ASM
extern "C" int func_001816B0(cInput* input, int index)
{
    return input->func_001817D0(index);
}
#endif

INCLUDE_ASM("input/input", func_001816D8__6cInputi);
#ifdef SKIP_ASM
float cInput::func_001816D8(int index)
{
    return func_00181810(index);
}
#endif

INCLUDE_ASM("input/input", func_001816F8__6cInputiUii);
#ifdef SKIP_ASM
void cInput::func_001816F8(int index, unsigned int value, int others)
{
    Values[index] = value;
    Masks[index] = others | value;
}
#endif

INCLUDE_ASM("input/input", func_00181718__6cInputiii);
#ifdef SKIP_ASM
void cInput::func_00181718(int index, int flags, int inverted)
{
    Axes[index].Inverted = inverted;
    Axes[index].Flags = flags;
}
#endif

INCLUDE_ASM("input/input", func_00181730__6cInputi);
#ifdef SKIP_ASM
// Whether the buttons held match the entry exactly.
bool cInput::func_00181730(int index)
{
    return (Pad->Unknown0C & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", func_00181760__6cInputi);
#ifdef SKIP_ASM
// Whether any of the entry's buttons is held.
bool cInput::func_00181760(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Unknown0C & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", func_00181798__6cInputi);
#ifdef SKIP_ASM
// Like func_00181730, for the buttons that went down since last time.
bool cInput::func_00181798(int index)
{
    return (Pad->Unknown0C & ~Pad->Unknown08 & Masks[index]) == Values[index];
}
#endif

INCLUDE_ASM("input/input", func_001817D0__6cInputi);
#ifdef SKIP_ASM
// Like func_00181760, for the buttons that went down since last time.
bool cInput::func_001817D0(int index)
{
    if (Values[index] == -1) {
        return 0;
    }
    return (Pad->Unknown0C & ~Pad->Unknown08 & Values[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", func_00181810__6cInputi);
#ifdef SKIP_ASM
// The value of an axis entry: the first of its pad inputs that is not zero, negated, zeroed when it points the
// wrong way for the entry or is inside the dead zone.
float cInput::func_00181810(int index)
{
    unsigned int flags = Axes[index].Flags;
    float value = 0.0f;

    if (flags & 0x3F000) {
        value = -((flags & 0x71C7) ? Pad->Unknown10 : Pad->Unknown14);
    }
    if (value == 0.0f && (flags & 0x3F)) {
        value = -((flags & 0x71C7) ? Pad->Unknown18 : Pad->Unknown1C);
    }
    if (value == 0.0f && (flags & 0xFC0)) {
        value = -((flags & 0x71C7) ? Pad->Unknown20 : Pad->Unknown24);
    }
    if (((flags & 0x12492) && value < 0.0f) || ((flags & 0x24924) && value > 0.0f)
        || 0.38046828f > EA::Math::fAbs(value)) {
        value = 0.0f;
    } else if (Axes[index].Inverted) {
        value = -value;
    }
    return value;
}
#endif

INCLUDE_ASM("input/input", func_00181950__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_00181950(int index)
{
    char path[0x50];
    func_0025B630(path, "data/config/btnmap%d.dat", index);
    if (!func_002368E8(path)) {
        return 0;
    }
    char* text = static_cast<char*>(REAL__loadfileadr_(path, 0));
    if (!text) {
        return 0;
    }
    int size = func_0023B460(text);
    Text = text;
    Remaining = size;
    func_001819E0();
    delete[] text;
    return 1;
}
#endif

INCLUDE_ASM("input/input", func_001819E0__19cInputParserUnknown);
#ifdef SKIP_ASM
void cInputParserUnknown::func_001819E0()
{
    char first[0x50];
    char second[0x50];
    char format[] = "{%*[ \t]%*[a-zA-Z],%*[ \t](%[0-9a-zA-Z_| \t]),%*[ \t](%[0-9a-zA-Z_| \t])";
    NumA = 0;
    NumB = 0;
    NumC = 0;
    if (func_00181C60("IS_BOOL")) {
        while (!func_001820A0() && func_00182030()) {
            if (sscanf(Text, format, first, second) == 2) {
                func_00181E38(first, second);
            }
            if (!func_00182100()) {
                break;
            }
        }
    }
    if (func_00181C60("IS_BOOLGRAB")) {
        while (!func_001820A0() && func_00182030()) {
            if (sscanf(Text, format, first, second) == 2) {
                func_00181EE0(first, second);
            }
            if (!func_00182100()) {
                break;
            }
        }
    }
    if (func_00181C60("IS_ANALOG")) {
        while (!func_001820A0() && func_00182030()) {
            if (sscanf(Text, format, first, second) == 2) {
                func_00181F58(first, second);
            }
            if (!func_00182100()) {
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("input/input", func_00181C60__19cInputParserUnknownPCc);
#ifdef SKIP_ASM
// Skips ahead to the entry called name and past its '{'; whether it was found.
int cInputParserUnknown::func_00181C60(const char* name)
{
    do {
        if (!func_00182030()) {
            break;
        }
        if (func_0025BF10(Text, name, func_0025BCF8(name)) == 0) {
            if (!func_00182100() || !func_00182030()) {
                break;
            }
            if (func_0025BF10(Text, "{", 1) == 0) {
                if (!func_00182100()) {
                    break;
                }
                return 1;
            }
        }
    } while (func_00182100());
    return 0;
}
#endif

INCLUDE_ASM("input/input", func_00181D28__19cInputParserUnknownPCc);
#ifdef SKIP_ASM
// 73.9%: retail keeps the table address in a saved register set before the outer loop, and rotates the inner
// loop differently.
// Turns a list of button names (separated by blanks, tabs or '|') into the mask of those buttons; stops at the
// first name it doesn't know. A name only has to start the text here (SSX Tricky also checks what follows it).
int cInputParserUnknown::func_00181D28(const char* names)
{
    int mask = 0;
    while (*names != 0) {
        int i = 0;
        tPadButtonName* entry = D_00285108;
        for (; i < 49; i++, entry++) {
            if (func_0025BF10(names, entry->Name, func_0025BCF8(entry->Name)) == 0) {
                mask |= entry->Mask;
                names += func_0025BCF8(entry->Name);
                break;
            }
        }
        if (i >= 49) {
            return mask;
        }
        while (*names != 0 && (*names == ' ' || *names == '|' || *names == '\t')) {
            names++;
        }
    }
    return mask;
}
#endif

INCLUDE_ASM("input/input", func_00181E38__19cInputParserUnknownPCcT1);
#ifdef SKIP_ASM
void cInputParserUnknown::func_00181E38(const char* first, const char* second)
{
    ASSERT(NumA < 21);
    A[NumA].First = func_00181D28(first);
    A[NumA].Second = func_00181D28(second);
    NumA++;
}
#endif

INCLUDE_ASM("input/input", func_00181EB0__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_00181EB0(int index)
{
    ASSERT(index < 21);
    return A[index].First;
}
#endif

INCLUDE_ASM("input/input", func_00181EC8__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_00181EC8(int index)
{
    ASSERT(index < 21);
    return A[index].Second;
}
#endif

INCLUDE_ASM("input/input", func_00181EE0__19cInputParserUnknownPCcT1);
#ifdef SKIP_ASM
void cInputParserUnknown::func_00181EE0(const char* first, const char* second)
{
    ASSERT(NumB < 15);
    B[NumB].First = func_00181D28(first);
    B[NumB].Second = func_00181D28(second);
    NumB++;
}
#endif

INCLUDE_ASM("input/input", func_00181F58__19cInputParserUnknownPCcT1);
#ifdef SKIP_ASM
void cInputParserUnknown::func_00181F58(const char* first, const char* second)
{
    ASSERT(NumC < 15);
    C[NumC].First = func_00181D28(first);
    C[NumC++].Second = func_00181D28(second) != 0;
}
#endif

INCLUDE_ASM("input/input", func_00181FD0__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_00181FD0(int index)
{
    ASSERT(index < 15);
    return C[index].First;
}
#endif

INCLUDE_ASM("input/input", func_00181FE8__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_00181FE8(int index)
{
    ASSERT(index < 15);
    return C[index].Second;
}
#endif

INCLUDE_ASM("input/input", func_00182000__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_00182000(int index)
{
    ASSERT(index < 15);
    return B[index].First;
}
#endif

INCLUDE_ASM("input/input", func_00182018__19cInputParserUnknowni);
#ifdef SKIP_ASM
int cInputParserUnknown::func_00182018(int index)
{
    ASSERT(index < 15);
    return B[index].Second;
}
#endif

INCLUDE_ASM("input/input", func_00182030__19cInputParserUnknown);
#ifdef SKIP_ASM
// Skips the white space at the read position; whether any text is left.
int cInputParserUnknown::func_00182030()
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

INCLUDE_ASM("input/input", func_001820A0__19cInputParserUnknown);
#ifdef SKIP_ASM
// Whether the text is at the end of an entry ("};") or has run out; moves past the "};".
int cInputParserUnknown::func_001820A0()
{
    if (Remaining <= 0) {
        return 0;
    }
    if (func_00182030()) {
        if (func_0025BF10(Text, "};", 2) != 0) {
            return 0;
        }
        func_00182100();
    }
    return 1;
}
#endif

INCLUDE_ASM("input/input", func_00182100__19cInputParserUnknown);
#ifdef SKIP_ASM
// Moves to the start of the next line; whether any text is left.
int cInputParserUnknown::func_00182100()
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
    Pad->Unknown28 = 0;
}
#endif

INCLUDE_ASM("input/input", func_001821A8__6cInput);
#ifdef SKIP_ASM
int cInput::func_001821A8()
{
    return Pad->Unknown28;
}
#endif

INCLUDE_ASM("input/input", func_001821B8__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001821B8(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
