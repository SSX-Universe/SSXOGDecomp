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
extern "C" int libc__strncmp(const char* a, const char* b, int length);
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
    input->setButtons(kIS_CanadianBacon, PAD_NONE, 0);
    input->setButtons(kIS_ChickenSalad, PAD_NONE, 0);
    input->setButtons(kIS_Crail, PAD_NONE, 0);
    input->setButtons(kIS_Cross, PAD_NONE, 0);
    input->setButtons(kIS_Experimental, PAD_NONE, 0);
    input->setButtons(kIS_FlyingSquirrel, PAD_NONE, 0);
    input->setButtons(kIS_Iguana, PAD_NONE, 0);
    input->setButtons(kIS_Indy, PAD_NONE, 0);
    input->setButtons(kIS_Japan, PAD_NONE, 0);
    input->setButtons(kIS_Lein, PAD_NONE, 0);
    input->setButtons(kIS_Melancholy, PAD_NONE, 0);
    input->setButtons(kIS_Method, PAD_NONE, 0);
    input->setButtons(kIS_Mute, PAD_NONE, 0);
    input->setButtons(kIS_Nosegrab, PAD_NONE, 0);
    input->setButtons(kIS_Nuclear, PAD_NONE, 0);
    input->setButtons(kIS_RoastBeef, PAD_NONE, 0);
    input->setButtons(kIS_Rocket, PAD_NONE, 0);
    input->setButtons(kIS_Seatbelt, PAD_NONE, 0);
    input->setButtons(kIS_Skunk, PAD_NONE, 0);
    input->setButtons(kIS_Slob, PAD_NONE, 0);
    input->setButtons(kIS_Spaghetti, PAD_NONE, 0);
    input->setButtons(kIS_Stiffy, PAD_NONE, 0);
    input->setButtons(kIS_Stalefish, PAD_NONE, 0);
    input->setButtons(kIS_Stalemaskey, PAD_NONE, 0);
    input->setButtons(kIS_SwissCheese, PAD_NONE, 0);
    input->setButtons(kIS_Tailgrab, PAD_NONE, 0);
    input->setButtons(kIS_AllShift, PAD_SHOULDERS, 0);
    input->setButtons(kIS_Antic, PAD_X, 0);
    input->setButtons(kIS_AnticAbort, PAD_LJOY, 0);
    input->setButtons(kIS_AutoPop, PAD_NONE, 0);
    input->setButtons(kIS_Boost, PAD_TRIANGLE, 0);
    input->setButtons(kIS_CameraToggle, PAD_CIRCLE, 0);
    input->setButtons(kIS_CameraReverse, PAD_CIRCLE, 0);
    input->setButtons(kIS_DismissLeft, PAD_LSHIFT2, 0);
    input->setButtons(kIS_DismissRight, PAD_RSHIFT2, 0);
    input->setButtons(kIS_Modifier, PAD_SQUARE, 0);
    input->setButtons(kIS_Tweak, PAD_SQUARE, 0);
    input->setButtons(kIS_LateSpinMode, PAD_SQUARE, 0);
    input->setButtons(kIS_RailSpinMode, PAD_SQUARE, 0);
    input->setButtons(kIS_RandomGrab, PAD_NONE, PAD_SHOULDERS);
    input->setButtons(kIS_Reset, PAD_SELECT, 0);
    input->setButtons(kIS_StartRace, PAD_X | PAD_DPAD_UP, 0);
    input->setButtons(kIS_TauntLeft, PAD_LSHIFT, 0);
    input->setButtons(kIS_TauntRight, PAD_RSHIFT, 0);
    input->setButtons(kIS_ShoveLeft, PAD_LSHIFT, 0);
    input->setButtons(kIS_ShoveRight, PAD_RSHIFT, 0);
    input->setButtons(kIS_LessonWait, PAD_CIRCLE, 0);
    input->setAxis(kISAxis_Brake, ANALOG_PAD_NEG_Y | ANALOG_JOY_L_NEG_Y, 1);
    input->setAxis(kISAxis_Crouch, ANALOG_PAD_POS_Y | ANALOG_JOY_L_POS_Y, 0);
    input->setAxis(kISAxis_Spin, ANALOG_PAD_X | ANALOG_JOY_L_X, 1);
    input->setAxis(kISAxis_Flip, ANALOG_PAD_Y | ANALOG_JOY_L_Y, 1);
    input->setAxis(kISAxis_Turn, ANALOG_PAD_X | ANALOG_JOY_L_X, 0);
    input->setAxis(kISAxis_Shove, ANALOG_JOY_R_X, 0);
    input->setAxis(kISAxis_RailSpin, ANALOG_NULL, 0);
    input->setAxis(kISAxis_LateSpin, ANALOG_NULL, 0);
    input->setAxis(kISAxis_LateFlip, ANALOG_NULL, 0);
    input->setAxis(kISAxis_AirTurn, ANALOG_PAD_X | ANALOG_JOY_L_X, 0);
    input->setAxis(kISAxis_AirTilt, ANALOG_PAD_Y | ANALOG_JOY_L_Y, 0);
    input->setAxis(kISAxis_PrewindTurn, ANALOG_NULL, 0);
    input->setAxis(kISAxis_PrewindSpin, ANALOG_PAD_X | ANALOG_JOY_L_X, 1);
    input->setAxis(kISAxis_PrewindFlip, ANALOG_PAD_Y | ANALOG_JOY_L_Y, 1);
    input->setAxis(kISAxis_GateRock, ANALOG_PAD_Y | ANALOG_JOY_L_Y, 0);
}
#endif

INCLUDE_ASM("input/input", inputCheckExact);
#ifdef SKIP_ASM
// The four checks as plain functions, for ai/ai.
extern "C" int inputCheckExact(cInput* input, int index)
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

INCLUDE_ASM("input/input", inputCheckExactPressed);
#ifdef SKIP_ASM
extern "C" int inputCheckExactPressed(cInput* input, int index)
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
// Gives a control its buttons, and the others that have to be up for checkExact.
void cInput::setButtons(int index, unsigned int buttons, int others)
{
    Buttons[index] = buttons;
    Masks[index] = others | buttons;
}
#endif

INCLUDE_ASM("input/input", setAxis__6cInputiii);
#ifdef SKIP_ASM
// Gives an axis the sticks it is read from (ePadAnalog).
void cInput::setAxis(int index, int inputs, int inverted)
{
    Axes[index].Inverted = inverted;
    Axes[index].Inputs = inputs;
}
#endif

INCLUDE_ASM("input/input", checkExact__6cInputi);
#ifdef SKIP_ASM
// Whether the buttons held match the entry exactly.
bool cInput::checkExact(int index)
{
    return (Pad->Buttons & Masks[index]) == Buttons[index];
}
#endif

INCLUDE_ASM("input/input", checkAny__6cInputi);
#ifdef SKIP_ASM
// Whether any of the entry's buttons is held.
bool cInput::checkAny(int index)
{
    if (Buttons[index] == -1) {
        return 0;
    }
    return (Pad->Buttons & Buttons[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", checkExactPressed__6cInputi);
#ifdef SKIP_ASM
// Like checkExact, for the buttons that went down since last time.
bool cInput::checkExactPressed(int index)
{
    return (Pad->Buttons & ~Pad->LastButtons & Masks[index]) == Buttons[index];
}
#endif

INCLUDE_ASM("input/input", checkAnyPressed__6cInputi);
#ifdef SKIP_ASM
// Like checkAny, for the buttons that went down since last time.
bool cInput::checkAnyPressed(int index)
{
    if (Buttons[index] == -1) {
        return 0;
    }
    return (Pad->Buttons & ~Pad->LastButtons & Buttons[index]) != 0;
}
#endif

INCLUDE_ASM("input/input", readAxis__6cInputi);
#ifdef SKIP_ASM
// The value of an axis entry: the first of its pad inputs that is not zero, negated, zeroed when it points the
// wrong way for the entry or is inside the dead zone.
float cInput::readAxis(int index)
{
    unsigned int inputs = Axes[index].Inputs;
    float value = 0.0f;
    const float kDeadZone = 0.38046828f; // descriptive name
    if (inputs & ANALOG_PAD_ALL) {
        value = -((inputs & ANALOG_ALL_X) ? Pad->DirectionX : Pad->DirectionY);
    }
    if (value == 0.0f && (inputs & ANALOG_JOY_L_ALL)) {
        value = -((inputs & ANALOG_ALL_X) ? Pad->LeftStickX : Pad->LeftStickY);
    }
    if (value == 0.0f && (inputs & ANALOG_JOY_R_ALL)) {
        value = -((inputs & ANALOG_ALL_X) ? Pad->RightStickX : Pad->RightStickY);
    }
    if (((inputs & ANALOG_ALL_POS) && value < 0.0f) || ((inputs & ANALOG_ALL_NEG) && value > 0.0f)
        || kDeadZone > EA::Math::fAbs(value)) {
        value = 0.0f;
    } else if (Axes[index].Inverted) {
        value = -value;
    }
    return value;
}
#endif

INCLUDE_ASM("input/input", loadFile__16cPadConfigParseri);
#ifdef SKIP_ASM
// Reads data/config/btnmap<index>.dat; 0 if there is no such file.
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
// Reads the three lists of the file. A line of one is {name, (buttons), (others)}, with the button names separated by
// |.
void cPadConfigParser::parse()
{
    char first[0x50];
    char second[0x50];
    char format[] = "{%*[ \t]%*[a-zA-Z],%*[ \t](%[0-9a-zA-Z_| \t]),%*[ \t](%[0-9a-zA-Z_| \t])";
    NumBools = 0;
    NumBoolGrabs = 0;
    NumAnalogs = 0;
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
        if (libc__strncmp(Text, name, libc__strlen(name)) == 0) {
            if (!nextLine() || !skipSpace()) {
                break;
            }
            if (libc__strncmp(Text, "{", 1) == 0) {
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
            if (libc__strncmp(names, kPadButtonNames[i].Name, libc__strlen(kPadButtonNames[i].Name)) == 0) {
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
// Adds a control to the list: its buttons, and the others that have to be up.
void cPadConfigParser::addBool(const char* buttons, const char* others)
{
    ASSERT(NumBools < 21);
    Bools[NumBools].Buttons = parseButtons(buttons);
    Bools[NumBools].Others = parseButtons(others);
    NumBools++;
}
#endif

INCLUDE_ASM("input/input", getBoolButtons__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolButtons(int index)
{
    ASSERT(index < 21);
    return Bools[index].Buttons;
}
#endif

INCLUDE_ASM("input/input", getBoolOthers__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolOthers(int index)
{
    ASSERT(index < 21);
    return Bools[index].Others;
}
#endif

INCLUDE_ASM("input/input", addBoolGrab__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
// Adds the buttons of a grab: one row of kTrickInputs.
void cPadConfigParser::addBoolGrab(const char* buttons, const char* others)
{
    ASSERT(NumBoolGrabs < 15);
    BoolGrabs[NumBoolGrabs].Buttons = parseButtons(buttons);
    BoolGrabs[NumBoolGrabs].Others = parseButtons(others);
    NumBoolGrabs++;
}
#endif

INCLUDE_ASM("input/input", addAnalog__16cPadConfigParserPCcT1);
#ifdef SKIP_ASM
// Adds an axis: what it is read from, and whether it is turned round.
void cPadConfigParser::addAnalog(const char* inputs, const char* inverted)
{
    ASSERT(NumAnalogs < 15);
    Analogs[NumAnalogs].Inputs = parseButtons(inputs);
    Analogs[NumAnalogs++].Inverted = parseButtons(inverted) != 0;
}
#endif

INCLUDE_ASM("input/input", getAnalogInputs__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogInputs(int index)
{
    ASSERT(index < 15);
    return Analogs[index].Inputs;
}
#endif

INCLUDE_ASM("input/input", getAnalogInverted__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getAnalogInverted(int index)
{
    ASSERT(index < 15);
    return Analogs[index].Inverted;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabButtons__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabButtons(int index)
{
    ASSERT(index < 15);
    return BoolGrabs[index].Buttons;
}
#endif

INCLUDE_ASM("input/input", getBoolGrabOthers__16cPadConfigParseri);
#ifdef SKIP_ASM
int cPadConfigParser::getBoolGrabOthers(int index)
{
    ASSERT(index < 15);
    return BoolGrabs[index].Others;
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
        if (libc__strncmp(Text, "};", 2) != 0) {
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

INCLUDE_ASM("input/input", getPad__6cInput);
#ifdef SKIP_ASM
cPadDevice* cInput::getPad()
{
    return Pad;
}
#endif

INCLUDE_ASM("input/input", clearKey__6cInput);
#ifdef SKIP_ASM
// Forgets the key the pad typed.
void cInput::clearKey()
{
    Pad->Key = 0;
}
#endif

INCLUDE_ASM("input/input", getKey__6cInput);
#ifdef SKIP_ASM
int cInput::getKey()
{
    return Pad->Key;
}
#endif

INCLUDE_ASM("input/input", inputFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void inputFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The names a pad config file gives the buttons (ePadButton) and the inputs of an axis (ePadAnalog).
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
