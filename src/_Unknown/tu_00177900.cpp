// The start, track select (cFE3DTrackSelectScreen) and character screens ("RANKING", "BOARDNAME", "CharCust").
// SSX Tricky's fe3dstates_title and fe3dstates_character by role.
#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
#include "render/unknown337fe8.h"
#include "bx/appman.h"
#include "bxassert.h"
#include "_Unknown/tu_0019AA08.h"
#include "_Unknown/tu_00145CC8.h"
extern int D_002C4A00;
void func_001783C8(class cFE3DScreen* screen, int mode);
extern char D_002C4B00[];
extern unsigned short D_002C4A28[];
inline cFE3DWidget::cFE3DWidget(const char* label)
{
    Unknown0 = label;
    Unknown4 = 0;
    Unknown8 = 1;
    UnknownC = 0;
    Unknown10 = 1;
    Unknown14 = 0;
    Unknown18 = 1;
    Unknown1C = 1;
    Unknown20 = 0;
    func_00177718();
}
inline cFE3DTextWidget::cFE3DTextWidget(const char* label, const unsigned short* text, int* value)
    : cFE3DWidget(label)
{
    Unknown30 = reinterpret_cast<int>(text);
    Unknown28 = 0;
    Unknown2C = value;
    Unknown34 = 0;
}
#include "realmem.h"
#include "main/gametable.h"
#include "main/memcard.h"
#include "sound/bxaudio.h"
extern cGameData gGameData;
extern tRaceRoster D_0027B810; // gGameData.Roster by its own symbol
extern cBXAudio* gpBXAudio;
#include "input/padcache.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h"
extern cPadCache gPadCache;
extern int D_002837B0[9];  // the objects of the eight courses' modes
extern int D_002837D8[];
extern int D_002838A0[];
extern int D_00283AB8[];
struct tFE3DCourse { // descriptive name
    int Course;
    int Id;
};
extern tFE3DCourse kTrackSelectCourses[8];
float func_00165B00();
bool func_00165A30(float x, float length, float rate);
void func_00165A98(float* value, float* period);
void func_00165AB0(float value, float period);
void func_00165AC0(float delta, float period);
float func_00165B08(float a, float b);
float fSin(float angle);
float fCos(float angle);
extern "C" float fabsf(float value);
unsigned short* func_0019A998(int id);
struct tUnknown283E00 {
    float X, Y, Z;
};
extern tUnknown283E00 D_00283E00[];
extern char D_002C4B10[];
extern char D_002C4B18[];
extern char D_002C4A10[];
extern t4Vector D_002C8010;
extern t4Vector D_002C8020;
extern t4Vector D_002C8030;
extern t4Vector D_002C8040;
extern t4Vector D_002C8050;
extern tRGB D_002C8060;
extern tRGB D_002C8070;
extern tRGB D_002C8080;
extern "C" void updateBoarderAnim(void* player, float value);
extern "C" void func_0014C0F0(void* player);
extern cUnknown146910 D_002795B8;
class tUnknown1EE3E8 {
public:
    void func_001EED60(int pass);
    void func_001EEE30();
    void func_001EF088(int matrix);
    void func_001EF098(int matrix);
    void func_001EF0B0(int value);
};
void clearLightMats(tLightMats* lights);
void setLightMats(tLightMats* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
extern int D_00283778[];
extern int D_00283790[];
extern int D_002837A0[];
extern int D_00283C30[];
extern int D_00283C40[];
extern int D_00283C60[];
extern "C" int sprintf(char* buffer, const char* format, ...);
void playBoarderClip(int player, int clip, int a, int b);
unsigned int BXrand();
int func_0016AEF0(const int* object);
// The parts' flags (_Unknown/tu_001E8970), passed to the loader by value.
class tPartFlags {
public:
    void func_001E93B8();
    void func_001E9480();
    int Unknown0;
};
extern "C" int func_001E9718(void* loader, cBoarder* rider, int flag, tPartFlags flags);
extern tRiderDef gRiderRecords[];
extern tRiderCourseDefs gBoardInfo[];
extern int D_002C4910;
extern int D_00283E88[];
extern int D_00283EC0[];
// A colour set up at its first use; descriptive name.
struct tFE3DColourInit : tFE3DColour {
    tFE3DColourInit(float a, float r, float g, float b) { set(a, r, g, b); }
};
// An item's text by number or as it is, in line (retail has copies of these setters in another file).
static inline void setTextId(cFE3DWidget* item, int text)
{
    item->Unknown0 = 0;
    item->Unknown4 = text;
}
static inline void setLabel(cFE3DWidget* item, const char* label)
{
    item->Unknown0 = label;
    item->Unknown4 = 0;
}
extern int D_00283768[];
extern int D_00283E60[];
void func_001EF940(int unused, int channel);
void func_001EF950(int unused, int channel);
class cUnknown151980 {
public:
    int isClipFinished();
};
struct tFE3DRider { // only what the board object reads; descriptive name
    char Unknown0[0x6C4C];
    int Unknown6C4C;
    char Unknown6C50[0xA4];
    cUnknown151980* Unknown6CF4;
};
class tUnknown1E8970 {
public:
    int func_001E95F8(int request);
    void func_001E9AE8(int request);
    void func_001E9528(int first, int second);
    void func_001E9538(int index);
};
class tRosterEntry;
class cBoarder { // ai/boarder.h
public:
    void func_00104FA8();
    void func_00105050(int index, tRosterEntry* entry);
};
struct tUnknown17E980 {
    char Unknown0[0x8];
    char Unknown8[0x84];
    char Unknown8C[0x1A4];
    char Unknown230[0xC];
};
inline cFE3DTextWidget::cFE3DTextWidget(const char* label, const unsigned short* unknown30)
    : cFE3DWidget(label)
{
    Unknown30 = reinterpret_cast<int>(unknown30);
    Unknown28 = 0;
    Unknown2C = 0;
    Unknown34 = 0;
}
inline cFE3DPopup::cFE3DPopup(class cFE3DScreen* screen, int unknown18)
{
    Unknown8 = 1;
    Unknown10 = screen;
    Unknown18 = unknown18;
    Unknown2C = 0xF;
    Unknown0 = 0;
    Unknown4 = 0;
    UnknownC = 0;
    Unknown14 = 0;
    Unknown1C = 0;
    Unknown20 = 0;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown38 = 0;
}
void func_0017C248(cFE3DRiderScreen* screen);
void func_0017C2A8(cFE3DRiderScreen* screen);
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00177900__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::func_00177900(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DStartScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DStartScreen::cFE3DStartScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB3C = module;
    UnknownB38 = 0;
    UnknownB50 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DStartScreen);
#ifdef SKIP_ASM
cFE3DStartScreen::~cFE3DStartScreen()
{
    delete UnknownB50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170A90__16cFE3DStartScreen);
#ifdef SKIP_ASM
// 95.45%: checked against the assembly; the behaviour is the same; registers and order (retail also passes 1 to
// func_0016FF58, which ignores it)
void cFE3DStartScreen::func_00170A90()
{
    func_0016FF58();
    func_0016EB08(0x35A);
    func_0016EB08(0x35B);
    func_0016EB08(0x358);
    func_0016EB08(0x359);
    func_0016E858(0x103, 4);
    func_0016E858(0x102, 4);
    func_0016E858(0x346, 4);
    func_0016E858(0x347, 4);
    func_0016ECA0(D_00283768, 0, -1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016F8F8__16cFE3DStartScreen);
#ifdef SKIP_ASM
// 95.55%: checked against the assembly; the behaviour is the same; how the vectors are built and which saved float
// registers hold the constants
// The start screen's update: two of its objects slide in during the first second, and a six second cycle runs.
void cFE3DStartScreen::func_0016F8F8()
{
    cFE3DScreen::func_0016F8F8();
    if (func_00165A30(0.0f, 1.0f, 1.0f)) {
        float value;
        float period;
        func_00165A98(&value, &period);
        func_00165AC0(0.0f, 1.0f);
        func_0016F538(0x103, t4Vector(func_00165B08(800.0f, 0.0f), 0.0f, 0.0f, 0.0f));
        func_0016F538(0x102, t4Vector(func_00165B08(800.0f, 0.0f), 0.0f, 0.0f, 0.0f));
        func_00165AB0(value, period);
    } else {
        func_0016F538(0x103, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        func_0016F538(0x102, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    }
    if (func_00165A30(1.0f, 6.0f, 0.0f)) {
        float value;
        float period;
        func_00165A98(&value, &period);
        func_00165AC0(1.0f, 6.0f);
        if (func_00165A30(0.0f, 3.0f, 1.0f)) {
            float value;
            float period;
            func_00165A98(&value, &period);
            func_00165AC0(0.0f, 3.0f);
            fSin(func_00165B08(0.0f, 6.2831855f) * 0.25f);
            func_00165AB0(value, period);
        }
        if (func_00165A30(3.0f, 3.0f, 1.0f)) {
            float value;
            float period;
            func_00165A98(&value, &period);
            func_00165AC0(3.0f, 3.0f);
            fSin(func_00165B08(0.0f, 6.2831855f) * 0.25f);
            func_00165AB0(value, period);
        }
        func_00165AB0(value, period);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016DC60__16cFE3DStartScreen);
#ifdef SKIP_ASM
int cFE3DStartScreen::func_0016DC60()
{
    cFE3DScreen::func_0016DC60();
    if (UnknownB50) {
        UnknownB50->func_0016AF18();
        if (func_0016AEF0(reinterpret_cast<const int*>(UnknownB50))) {
            UnknownB50->func_001DC310();
            delete UnknownB50;
            UnknownB50 = 0;
            UnknownB3C->func_00168290();
            func_001707A8(0, -1);
            return 4;
        }
        if (UnknownB50->Unknown180) {
            UnknownB50->func_001DC310();
            delete UnknownB50;
            UnknownB50 = 0;
        }
        return 0;
    }
    if (func_001703D0(-1) & 0x880) {
        gpBXAudio->func_001FAEA0();
        func_00170480(UnknownB3C->Unknown46C);
        if (func_0016F348(0) == 0x31A) {
            func_001707A8(2, -1);
            UnknownB3C->Unknown4F4 = 1;
            return 4;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00177E20__16cFE3DStartScreen);
#ifdef SKIP_ASM
void cFE3DStartScreen::func_00177E20()
{
    if (UnknownB50) {
        UnknownB50->func_0016AF90();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016CF98__16cFE3DStartScreeni);
#ifdef SKIP_ASM
void cFE3DStartScreen::func_0016CF98(int arg)
{
    cFE3DScreen::func_0016CF98(arg);
    if (UnknownB50) {
        UnknownB50->func_0016AF98(arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __22cFE3DTrackSelectScreenP11tFE3DModule);
#ifdef SKIP_ASM
// 88.64%: checked against the assembly; the behaviour is the same; registers, the order of the member stores and
// how the modes are counted
// The track select screen: four text items and the list of this game's modes.
cFE3DTrackSelectScreen::cFE3DTrackSelectScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB64 = -1;
    UnknownB38 = 3;
    UnknownB50 = module;
    UnknownB5C = 0;
    UnknownB60 = 0;
    for (int i = 0; i < 4; i++) {
        UnknownB78[i] = new ("cFE3DTrackSelectScreen", 0x10)
            cFE3DTextWidget("Init", reinterpret_cast<const unsigned short*>(D_002C4A10));
        UnknownB78[i]->Unknown18 = 2;
    }
    UnknownB54 = 0;
    switch (gGameData.Unknown166C) {
    case 0:
        UnknownB70 = UnknownB50->Unknown470 ? D_00283790 : D_00283778;
        break;
    case 1:
        UnknownB70 = D_002837A0;
        break;
    default:
        UnknownB70 = 0;
        break;
    }
    UnknownB6C = 0;
    UnknownB68 = -1;
    for (int j = 0; UnknownB70[UnknownB6C] != -1; j++) {
        if (UnknownB70[UnknownB6C] == D_0027B810.Mode) {
            UnknownB68 = j;
        }
        UnknownB6C++;
    }
    if (UnknownB68 < 0 && UnknownB6C) {
        UnknownB68 = 0;
        gGameData.Roster.Mode = UnknownB70[0];
    }
    ASSERT(UnknownB6C < 5);
    if (UnknownB6C == 0) {
        UnknownB74 = -10;
        func_001783C8(this, 2);
    } else {
        UnknownB74 = -10 - (UnknownB6C * 18 >> 1);
        func_001783C8(this, D_002C4A00);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
cFE3DTrackSelectScreen::~cFE3DTrackSelectScreen()
{
    for (int i = 0; i < 4; i++) {
        delete UnknownB78[i];
        UnknownB78[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00178190__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::func_00178190()
{
    for (unsigned int i = 0; i < 8; i++) {
        int shown = -1;
        switch (kTrackSelectCourses[i].Id) {
        case 0x195:
            shown = 0x194;
            break;
        case 0x193:
            shown = 0x192;
            break;
        case 0x190:
            shown = 0x18F;
            break;
        case 0x191:
            shown = 0x186;
            break;
        case 0x18D:
            shown = 0x188;
            break;
        case 0x18E:
            shown = 0x187;
            break;
        case 0x18C:
            shown = 0x189;
            break;
        case 0x18B:
            shown = 0x18A;
            break;
        }
        int object = func_0016FF18(func_0016F2D8(kTrackSelectCourses[i].Id, UnknownB50->Unknown46C) + 1, 0xFF);
        if (gGameData.func_00154598(kTrackSelectCourses[i].Course) || kTrackSelectCourses[i].Course == 0xA) {
            func_0016EBB8(kTrackSelectCourses[i].Id);
            func_0016EAB8(kTrackSelectCourses[i].Id);
            func_0016EB08(object);
            func_0016EB08(kTrackSelectCourses[i].Id);
            if (shown >= 0) {
                func_0016EB08(shown);
            }
        } else if (!gGameData.func_00154610(kTrackSelectCourses[i].Course)) {
            func_0016EBB8(kTrackSelectCourses[i].Id);
            func_0016EA88(kTrackSelectCourses[i].Id);
            func_0016EAE0(object);
            if (shown >= 0) {
                func_0016EAE0(shown);
                func_0016EB08(kTrackSelectCourses[i].Id);
            }
        } else {
            func_0016EB88(kTrackSelectCourses[i].Id);
            func_0016EA88(kTrackSelectCourses[i].Id);
            func_0016EAE0(object);
            func_0016EAE0(kTrackSelectCourses[i].Id);
            if (shown >= 0) {
                func_0016EB08(shown);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_001783C8__FP11cFE3DScreeni);
#ifdef SKIP_ASM
void func_001783C8(cFE3DScreen* screen, int mode)
{
    D_002C4A00 = mode;
    switch (mode) {
    case 0:
        func_001EF950(reinterpret_cast<int>(gpBXAudio), 0);
        break;
    case 1:
        func_001EF940(reinterpret_cast<int>(gpBXAudio), 0);
        break;
    case 2:
        gpBXAudio->func_001EF8F0(screen->func_0016F160(), 0);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00178458__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// 98.15%: checked against the assembly; the behaviour is the same; retail counts its loops down
void cFE3DTrackSelectScreen::func_00178458()
{
    switch (D_002C4A00) {
    case 0:
        for (int i = 0; i < UnknownB6C; i++) {
            switch (UnknownB70[i]) {
            case 2:
            case 4:
                setTextId(UnknownB78[i], reinterpret_cast<int>(func_001707C8(0x114)));
                break;
            case 3:
            case 5:
                setTextId(UnknownB78[i], reinterpret_cast<int>(func_001707C8(0x116)));
                break;
            case 1:
                setTextId(UnknownB78[i], reinterpret_cast<int>(func_001707C8(0x117)));
                break;
            case 6:
                setTextId(UnknownB78[i], reinterpret_cast<int>(func_001707C8(0x115)));
                break;
            }
        }
        func_0016EAE0(0x130);
        func_0016EB08(0x132);
        func_0016EB08(0x19A);
        func_0016EB08(0x198);
        break;
    case 1:
        setTextId(UnknownB78[0], reinterpret_cast<int>(func_001707C8(0x1DB)));
        setTextId(UnknownB78[1], reinterpret_cast<int>(func_001707C8(0x1DC)));
        setTextId(UnknownB78[2], reinterpret_cast<int>(func_001707C8(0x1DD)));
        func_0016EB08(0x130);
        func_0016EAE0(0x132);
        func_0016EB08(0x19A);
        func_0016EB08(0x198);
        break;
    case 2:
        int count = UnknownB6C;
        for (int i = 0; i < count; i++) {
            setLabel(UnknownB78[i], "Unknown");
        }
        func_0016EB08(0x130);
        func_0016EB08(0x132);
        func_0016EAE0(0x19A);
        func_0016EAE0(0x198);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_001786E8__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// 82.0%: checked against the assembly; the same calls; the two calls of each case are laid out differently
void cFE3DTrackSelectScreen::func_001786E8()
{
    for (int i = 0; i < 4; i++) {
        switch (D_002C4A00) {
        case 0:
            if (i < UnknownB6C && UnknownB70[i] == D_0027B810.Mode) {
                UnknownB78[i]->func_001730E0(0);
            } else {
                UnknownB78[i]->func_001730E0(1);
            }
            break;
        case 1:
            if (i < 3 && i == D_0027B810.Unknown28C) {
                UnknownB78[i]->func_001730E0(0);
            } else {
                UnknownB78[i]->func_001730E0(1);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_001787F0__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// In the two race modes, moves the three rank objects out of the way of the item under the cursor.
void cFE3DTrackSelectScreen::func_001787F0()
{
    if (D_0027B810.Mode == 3 || D_0027B810.Mode == 5) {
        int id = func_0016F348(0);
        if (id == 0x18C) {
            func_0016F5D8(0x1A8, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            func_0016F5D8(0x18C, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            func_0016F5D8(0x189, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
        } else {
            func_0016F538(0x1A8, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            func_0016F538(0x18C, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
            func_0016F538(0x189, t4Vector(0.0f, -33.0f, 92.0f, 0.0f));
        }
        UnknownB64 = id;
        UnknownB60 = 1;
    } else if (UnknownB60) {
        func_0016F538(0x1A8, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        func_0016F538(0x18C, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        func_0016F538(0x189, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        UnknownB60 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170A90__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// 96.05%: checked against the assembly; the behaviour is the same; a few instructions in another order
void cFE3DTrackSelectScreen::func_00170A90()
{
    func_00170030(1, 0xFF);
    func_0016ECA0(D_002837D8, 0, -1);
    func_0016E990(0x19A, 8);
    func_0016E990(0x198, 8);
    func_0016E990(0x130, 8);
    func_0016E990(0x132, 8);
    func_0016E990(0x183, 9);
    func_0016E990(0x184, 9);
    func_0016E990(0x185, 9);
    func_0016E990(0x194, 0xC);
    func_0016E990(0x192, 0xC);
    func_0016E990(0x18F, 0xC);
    func_0016E990(0x186, 0xC);
    func_0016E990(0x188, 0xC);
    func_0016E990(0x187, 0xC);
    func_0016E990(0x18A, 0xC);
    func_0016E990(0x189, 0xC);
    for (int i = 0; i < 9; i++) {
        if (D_002837B0[i] != -1) {
            func_0016E990(D_002837B0[i], 9);
        }
    }
    func_00178190();
    UnknownB28 = reinterpret_cast<int>(D_002838A0);
    UnknownB2C = reinterpret_cast<int>(D_00283AB8);
    for (int j = 0; j < 4; j++) {
        UnknownB78[j]->Unknown10 = 1;
    }
    func_00178458();
    func_001786E8();
    if (D_002C4A00 != 2) {
        UnknownB34 = 0;
        UnknownB30 = 1;
        UnknownB5C = 1;
    } else {
        func_00178D10(0);
    }
    UnknownB64 = func_0016F348(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00178BD0__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::func_00178BD0(int buttons)
{
    int choice = gGameData.Roster.Unknown28C;
    int changed = 0;
    if (buttons & 0x60003) {
        gpBXAudio->func_001FB018();
        if (buttons & 0x20001) {
            if (--choice < 0) {
                choice = 2;
            }
        } else {
            if (++choice >= 3) {
                choice = 0;
            }
        }
        gGameData.Roster.Unknown28C = choice;
        changed = 1;
    }
    for (int i = 0; i < 9; i++) {
        if (D_002837B0[i] != -1) {
            func_0016EB08(D_002837B0[i]);
        }
    }
    if (D_002C4A00 != 2) {
        func_0016EB88(D_002837B0[gGameData.getRoster()->Mode]);
        func_0016EAE0(D_002837B0[gGameData.getRoster()->Mode]);
    }
    return changed;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00178D10__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
// 88.44%: checked against the assembly; the behaviour is the same; registers, and retail loads the count in a delay
// slot
int cFE3DTrackSelectScreen::func_00178D10(int buttons)
{
    int changed = 0;
    if (buttons & 0x60003) {
        gpBXAudio->func_001FB018();
        if (buttons & 0x20001) {
            if (--UnknownB68 < 0) {
                UnknownB68 = UnknownB6C - 1;
            }
        } else {
            if (++UnknownB68 >= UnknownB6C) {
                UnknownB68 = 0;
            }
        }
        D_0027B810.Mode = UnknownB70[UnknownB68];
        func_00178190();
        changed = 1;
    }
    for (int i = 0; i < 9; i++) {
        if (D_002837B0[i] != -1) {
            func_0016EB08(D_002837B0[i]);
        }
    }
    if (D_002C4A00 != 2) {
        func_0016EB88(D_002837B0[gGameData.getRoster()->Mode]);
        func_0016EAE0(D_002837B0[gGameData.getRoster()->Mode]);
    }
    return changed;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016DC60__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// 87.28%: checked against the assembly; the behaviour is the same; retail merges the four func_001EF950 calls into
// one; registers follow
int cFE3DTrackSelectScreen::func_0016DC60()
{
    func_0016EB08(0x183);
    func_0016EB08(0x184);
    func_0016EB08(0x185);
    if (UnknownB5C) {
        func_0016F018(func_0016F348(0), 0);
        UnknownB5C = 0;
    }
    int level = D_002C4A00;
    if (level == 0) {
        int buttons = func_001703B8(-1);
        func_00178D10(buttons);
        func_001786E8();
        if (buttons & 0x880) {
            gpBXAudio->func_001FAEA0();
            gpBXAudio->func_00209730(0);
            switch (gGameData.Roster.Mode) {
            case 2:
            case 4:
                func_001EF950(reinterpret_cast<int>(gpBXAudio), 1);
                break;
            case 3:
            case 5:
                func_001EF950(reinterpret_cast<int>(gpBXAudio), 2);
                break;
            case 1:
                func_001EF950(reinterpret_cast<int>(gpBXAudio), 3);
                break;
            case 6:
                func_001EF950(reinterpret_cast<int>(gpBXAudio), 4);
                break;
            }
            UnknownB58 = D_002C4A00;
            tRaceRoster* roster = gGameData.getRoster();
            if (roster->Mode == 6) {
                gGameData.Roster.Track = 0xA;
                gGameData.Roster.NumPlayers = 1;
                gGameData.func_001543F0();
                gpBXAudio->fadeOutMusic();
                gpBXAudio->func_001FD340();
                func_001707A8(8, -1);
                UnknownB58 = D_002C4A00;
                func_001783C8(this, 0);
                UnknownB54 = 1;
                UnknownB50->Unknown4F4 = 1;
                return 4;
            }
            func_0016EB08(D_002837B0[roster->Mode]);
            if (roster->Mode != 2) {
                func_001783C8(this, 2);
                func_0016EEC0(func_0016F348(0), 0);
                if (UnknownB30) {
                    UnknownB30 = 0;
                    Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0 - 0.25f;
                }
            } else {
                func_001783C8(this, 1);
            }
            cFE3DScreen* screen = UnknownB50->UnknownScreen488;
            UnknownB50->Unknown4EC = 3;
            screen->UnknownB48 = func_00165B00();
            func_00178458();
            UnknownB28 = reinterpret_cast<int>(D_002838A0);
            UnknownB2C = reinterpret_cast<int>(D_00283AB8);
            return 0;
        } else if (buttons & 0x120) {
            gpBXAudio->func_001FAEA0();
            UnknownB58 = D_002C4A00;
            D_002C4A00 = 0;
            return 3;
        } else if (buttons & 0x10) {
            gpBXAudio->func_001FAEA0();
            func_001707A8(7, -1);
            UnknownB50->Unknown4F4 = 1;
            return 4;
        }
        return 0;
    } else if (level == 1) {
        int buttons = func_001703B8(-1);
        func_00178BD0(buttons);
        func_001786E8();
        if (buttons & 0x880) {
            gpBXAudio->func_001FAEA0();
            gpBXAudio->func_00209730(0);
            tRaceRoster* roster = gGameData.getRoster();
            func_001EF940(reinterpret_cast<int>(gpBXAudio), roster->Unknown28C + 1);
            UnknownB58 = D_002C4A00;
            func_001783C8(this, 2);
            func_0016EEC0(func_0016F348(0), 0);
            cFE3DScreen* screen = UnknownB50->UnknownScreen488;
            UnknownB50->Unknown4EC = 3;
            screen->UnknownB48 = func_00165B00();
            func_0016EB08(D_002837B0[roster->Mode]);
            func_00178458();
            UnknownB28 = reinterpret_cast<int>(D_002838A0);
            UnknownB2C = reinterpret_cast<int>(D_00283AB8);
            if (UnknownB30) {
                UnknownB30 = 0;
                Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0 - 0.25f;
            }
            return 0;
        } else if (buttons & 0x120) {
            gpBXAudio->func_001FAEA0();
            UnknownB58 = D_002C4A00;
            func_001783C8(this, 0);
            func_00178458();
            return 0;
        } else if (buttons & 0x10) {
            gpBXAudio->func_001FAEA0();
            func_001707A8(7, -1);
            UnknownB50->Unknown4F4 = level;
            return 4;
        }
        return 0;
    }
    cFE3DScreen::func_0016DC60();
    int course = 0;
    int buttons = func_001703D0(-1);
    switch (func_0016F348(0)) {
    case 0x195:
        course = 0;
        break;
    case 0x193:
        course = 5;
        break;
    case 0x190:
        course = 1;
        break;
    case 0x18D:
        course = 8;
        break;
    case 0x191:
        course = 4;
        break;
    case 0x18C:
        course = 3;
        break;
    case 0x18E:
        course = 6;
        break;
    case 0x18B:
        course = 9;
        break;
    }
    switch (gGameData.func_00154948(course)) {
    case 0:
        func_0016EAE0(0x183);
        break;
    case 1:
        func_0016EAE0(0x184);
        break;
    case 2:
        func_0016EAE0(0x185);
        break;
    }
    if (buttons & 0x880) {
        for (unsigned int i = 0; i < 8; i++) {
            if (func_0016F348(0) == kTrackSelectCourses[i].Id) {
                if (gGameData.func_00154610(kTrackSelectCourses[i].Course)) {
                    gpBXAudio->func_001FAEA0();
                    func_00170480(UnknownB50->Unknown46C);
                    if (course == 0xA) {
                        gGameData.Roster.Mode = 6;
                    }
                    gGameData.Roster.Track = course;
                    if (D_0027B810.Mode == 1) {
                        gGameData.Roster.NumPlayers = UnknownB50->Unknown470 ? 2 : 1;
                    } else {
                        gGameData.Roster.NumPlayers = gGameData.Unknown0768;
                    }
                    gGameData.func_001543F0();
                    gpBXAudio->fadeOutMusic();
                    gpBXAudio->func_001FD340();
                    func_001707A8(8, -1);
                    UnknownB58 = D_002C4A00;
                    func_001783C8(this, 0);
                    UnknownB54 = 1;
                    return 4;
                }
                gpBXAudio->func_001FAFA8();
            }
        }
        return 0;
    } else if (buttons & 0x120) {
        gpBXAudio->func_001FAEA0();
        UnknownB58 = D_002C4A00;
        if (D_002C4A00 == 0) {
            func_001783C8(this, 0);
            func_0016EEC0(func_0016F348(0), 0);
            return 3;
        }
        cFE3DScreen* screen = UnknownB50->UnknownScreen488;
        UnknownB50->Unknown4EC = 3;
        screen->UnknownB48 = func_00165B00();
        func_0016F018(func_0016F348(0), 0);
        UnknownB34 = 0;
        UnknownB30 = 1;
        UnknownB5C = 1;
        if (gGameData.Roster.Mode != 2) {
            func_001783C8(this, 0);
        } else {
            func_001783C8(this, 1);
        }
        func_00178458();
        return 0;
    } else if (buttons & 0x10) {
        gpBXAudio->func_001FAEA0();
        func_001707A8(7, -1);
        UnknownB50->Unknown4F4 = 1;
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00179618__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::func_00179618()
{
    cFE3DScreen::func_0016F8F8();
    func_001787F0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016CF98__22cFE3DTrackSelectScreeni);
#ifdef SKIP_ASM
// 98.71%: checked against the assembly; the behaviour is the same; two instructions swapped before the notice loop
// Draws the track screen: the list's items, or the notice for a course that is still locked.
void cFE3DTrackSelectScreen::func_0016CF98(int arg)
{
    cFE3DScreen::func_0016CF98(arg);
    if (D_002C4A00 != 2) {
        if (D_002C4A00 == 0 && (UnknownB50->Unknown4EC != 1 || UnknownB58 == 0)) {
            for (int i = 0; i < UnknownB6C; i++) {
                UnknownB78[i]->func_00173278(reinterpret_cast<cFont*>(reinterpret_cast<char*>(UnknownB50) + 0x400),
                                             -0x2F, UnknownB74 + i * 0x12, 1.0f);
            }
            return;
        }
        if (D_002C4A00 == 1 && (UnknownB50->Unknown4EC != 1 || UnknownB58 == 1)) {
            for (int i = 0; i < 3; i++) {
                UnknownB78[i]->func_00173278(reinterpret_cast<cFont*>(reinterpret_cast<char*>(UnknownB50) + 0x400),
                                             -0x2F, UnknownB74 + i * 0x12, 1.0f);
            }
            return;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (func_0016F348(0) == kTrackSelectCourses[i].Id) {
            if (!gGameData.func_00154610(kTrackSelectCourses[i].Course)) {
                cUnknown19AA08 box;
                box.func_0019AE30();
                box.func_0019AF18(reinterpret_cast<cFont*>(reinterpret_cast<char*>(UnknownB50) + 0x400));
                box.func_0019AF40(-95.0f, -50.0f, 90.0f, 76.0f);
                box.func_0019B0B8(1.25f, 1.25f);
                box.Unknown1420 = 1;
                box.Unknown1424 = 0;
                box.func_0019AF58(func_001707C8(0x1E2));
                box.func_0019B0E0();
                box.func_0019AC28();
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170AB8__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
// The override of func_00170AB8: which of the screen's choices the cursor is on, -1 for none.
int cFE3DTrackSelectScreen::func_00170AB8()
{
    if (!UnknownB54) {
        if (D_002C4A00 == 0) {
            switch (D_0027B810.Mode) {
            case 2:
            case 4:
                return 0;
            case 3:
            case 5:
                return 1;
            case 1:
                return 2;
            case 6:
                return 3;
            }
        } else if (D_002C4A00 == 1) {
            switch (D_0027B810.Unknown28C) {
            case 0:
                return 4;
            case 1:
                return 5;
            case 2:
                return 6;
            }
        }
    } else if (D_0027B810.Mode == 6) {
        return 3;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00179998__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
int cFE3DTrackSelectScreen::func_00179998()
{
    if (D_002C4A00 == 2 && (func_0016DE00(UnknownB50->Unknown46C)->Unknown98 & 8)) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170AA0__22cFE3DTrackSelectScreen);
#ifdef SKIP_ASM
void cFE3DTrackSelectScreen::func_00170AA0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DPopup1799E0P11tFE3DModuleP11cFE3DScreen);
#ifdef SKIP_ASM
// 85.2%: checked against the assembly; the order of the inlined constructors' stores and their registers
// The rider's details: four lines of a label and a text.
cFE3DPopup1799E0::cFE3DPopup1799E0(tFE3DModule* module, cFE3DScreen* screen)
    : cFE3DPopup(screen, reinterpret_cast<int>(D_002C4A28)), Unknown44(module), Unknown48("NAME:", D_002C4A28),
      Unknown80("RANKING:", D_002C4A28), UnknownB8("BLOODTYPE:", D_002C4A28), UnknownF0("RIDING STYLE:", D_002C4A28)
{
    func_00179C30();
    cFE3DTextWidget* ranking = &Unknown80;
    ranking->Unknown2C = reinterpret_cast<int*>(reinterpret_cast<char*>(Unknown44) + 0x400);
    func_00174C68(&Unknown48);
    func_00174C68(ranking);
    func_00174C68(&UnknownB8);
    func_00174C68(&UnknownF0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00179C30__16cFE3DPopup1799E0);
#ifdef SKIP_ASM
// 67.1%: checked against the assembly; code layout and register choice
// Fills the rider's details for the module's player.
void cFE3DPopup1799E0::func_00179C30()
{
    int player = Unknown44->Unknown46C;
    Unknown48.Unknown30 = D_00283C60[gGameData.func_00154C60(player)];
    Unknown80.Unknown34 = reinterpret_cast<int>(gGameData.func_00155178(player));
    UnknownB8.Unknown30 = D_00283C40[gGameData.func_00155BB0(player)];
    UnknownF0.Unknown30 = D_00283C30[gBoardInfo[gGameData.func_00154C60(player)]
                                         .Courses[gGameData.func_00155B30(player)].Unknown00[2]];
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DPopup17E6A8P11tFE3DModuleP11cFE3DScreen);
#ifdef SKIP_ASM
// 78.46%: checked against the assembly; the behaviour is the same; retail keeps the loop over the items differently
// and the order of the items' stores
// The rider's details with how many of the 50 tricks are done, for the character customise screen.
cFE3DPopup17E6A8::cFE3DPopup17E6A8(tFE3DModule* module, cFE3DScreen* screen)
    : cFE3DPopup(screen, reinterpret_cast<int>(D_002C4A28)), Unknown44(module), Unknown48("NAME:", D_002C4A28),
      Unknown80("RANKING:", D_002C4A28), UnknownB8("BLOODTYPE:", D_002C4A28), UnknownF0("RIDING STYLE:", D_002C4A28),
      Unknown128("TRICK STATUS:", reinterpret_cast<const unsigned short*>("Unfinished"))
{
    func_0017A0A0();
    cFE3DTextWidget* ranking = &Unknown80;
    ranking->Unknown2C = reinterpret_cast<int*>(reinterpret_cast<char*>(Unknown44) + 0x400);
    func_00174C68(&Unknown48);
    func_00174C68(ranking);
    func_00174C68(&UnknownB8);
    func_00174C68(&UnknownF0);
    func_00174C68(&Unknown128);
    tFE3DTrickBits* bits = reinterpret_cast<tFE3DTrickBits*>(
        gGameData.func_00154A38(reinterpret_cast<cFE3DCharCustScreen*>(screen)->UnknownBA0));
    int count = 0;
    for (int i = 0; i < 50; i++) {
        if (bits->isDone(i) || bits->isNew(i)) {
            count++;
        }
    }
    sprintf(Unknown160, "%d/%d", count, 50);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A0A0__16cFE3DPopup17E6A8);
#ifdef SKIP_ASM
// 64.5%: checked against the assembly; code layout and register choice
// Fills the details for the module's player.
void cFE3DPopup17E6A8::func_0017A0A0()
{
    int player = Unknown44->Unknown46C;
    Unknown48.Unknown30 = D_00283C60[gGameData.func_00154C60(player)];
    Unknown80.Unknown34 = reinterpret_cast<int>(gGameData.func_00155178(player));
    UnknownB8.Unknown30 = D_00283C40[gGameData.func_00155BB0(player)];
    UnknownF0.Unknown30 = D_00283C30[gBoardInfo[gGameData.func_00154C60(player)]
                                         .Courses[gGameData.func_00155B30(player)].Unknown00[2]];
    Unknown128.Unknown30 = reinterpret_cast<int>(Unknown160);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DPopup17A710P11tFE3DModuleP11cFE3DScreeniiiii);
#ifdef SKIP_ASM
// 86.20%: checked against the assembly; the behaviour is the same; registers and order
// The rider's stats as four bars and the points to spend.
cFE3DPopup17A710::cFE3DPopup17A710(tFE3DModule* module, cFE3DScreen* screen, int a, int b, int c, int d, int e)
    : cFE3DPopup(screen, reinterpret_cast<int>(D_002C4A28))
{
    tFE3DColourInit back(1.0f, 88.0f / 255.0f, 106.0f / 255.0f, 158.0f / 255.0f);
    tFE3DColourInit dark(1.0f, 44.0f / 255.0f, 52.0f / 255.0f, 79.0f / 255.0f);
    tFE3DColourInit orange(0.66f, 1.0f, 60.0f / 255.0f, 0.0f);
    tFE3DColourInit yellow(0.66f, 1.0f, 1.0f, 0.0f);
    Unknown7C = module;
    Unknown80 = b;
    Unknown84 = c;
    Unknown88 = d;
    Unknown64 = 0;
    tAIUnknownStat stats[4];
    gGameData.func_00154F60(module->Unknown46C, stats);
    Unknown44[0] = stats[0].Unknown04 + stats[0].Unknown08;
    Unknown54[0] = stats[0].Unknown0C;
    cFE3DSliderWidget* bar = new ("EDGINGBar", 0) cFE3DSliderWidget("EDGING", &Unknown54[0], 0, 0, 1);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[0]);
    bar->Unknown40 = stats[0].Unknown10;
    Unknown68[0] = bar;
    bar->Unknown3C = 35.0f;
    tFE3DColour* last = a ? &orange : &yellow;
    bar->func_00173B30(&back, &dark, &orange, last);
    static_cast<cFE3DSliderWidget*>(Unknown68[0])->Unknown44 = 4.0f;
    Unknown44[1] = stats[1].Unknown04 + stats[1].Unknown08;
    Unknown54[1] = stats[1].Unknown0C;
    bar = new ("SPEEDBar", 0) cFE3DSliderWidget("SPEED", &Unknown54[1], 0, 0, 1);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[1]);
    bar->Unknown40 = stats[1].Unknown10;
    Unknown68[1] = bar;
    bar->Unknown3C = 35.0f;
    bar->func_00173B30(&back, &dark, &orange, last);
    static_cast<cFE3DSliderWidget*>(Unknown68[1])->Unknown44 = 4.0f;
    Unknown44[2] = stats[2].Unknown04 + stats[2].Unknown08;
    Unknown54[2] = stats[2].Unknown0C;
    bar = new ("STABILITYBar", 0) cFE3DSliderWidget("STABILITY", &Unknown54[2], 0, 0, 1);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[2]);
    bar->Unknown40 = stats[2].Unknown10;
    Unknown68[2] = bar;
    bar->Unknown3C = 35.0f;
    bar->func_00173B30(&back, &dark, &orange, last);
    static_cast<cFE3DSliderWidget*>(Unknown68[2])->Unknown44 = 4.0f;
    Unknown44[3] = stats[3].Unknown04 + stats[3].Unknown08;
    Unknown54[3] = stats[3].Unknown0C;
    bar = new ("TRICKSBar", 0) cFE3DSliderWidget("TRICKS", &Unknown54[3], 0, 0, 1);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[3]);
    bar->Unknown40 = stats[3].Unknown10;
    Unknown68[3] = bar;
    bar->Unknown3C = 35.0f;
    bar->func_00173B30(&back, &dark, &orange, last);
    static_cast<cFE3DSliderWidget*>(Unknown68[3])->Unknown44 = 4.0f;
    Unknown78 = new ("PointsBar", 0) cFE3DSliderWidget("POINTS", &Unknown64, 0, 0, 0);
    Unknown64 = gGameData.func_00154C98(Unknown7C->Unknown46C);
    Unknown78->Unknown3C = 35.0f;
    Unknown78->Unknown40 = Unknown64;
    if (!Unknown80) {
        Unknown78->func_00177718();
    } else {
        Unknown78->func_00177710();
    }
    Unknown24 = c;
    Unknown28 = d + e;
    Unknown2C = e;
    for (int i = 0; i < 4; i++) {
        func_00174C68(Unknown68[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DPopup17A710);
#ifdef SKIP_ASM
cFE3DPopup17A710::~cFE3DPopup17A710()
{
    for (int i = 0; i < 4; i++) {
        if (Unknown68[i]) {
            delete Unknown68[i];
            Unknown68[i] = 0;
        }
    }
    if (Unknown78) {
        delete Unknown78;
        Unknown78 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_001748C8__16cFE3DPopup17A710i);
#ifdef SKIP_ASM
// 74.8%: checked against the assembly; where the bar is loaded and the order of its stores
// Draws the popup: its four stat bars are refreshed for the player, then the points slider.
void cFE3DPopup17A710::func_001748C8(int arg)
{
    int player = Unknown7C->Unknown46C;
    tAIUnknownStat stats[4];
    cFE3DSliderWidget* bar;
    gGameData.func_00154F60(player, stats);
    Unknown44[0] = stats[0].Unknown04 + stats[0].Unknown08;
    Unknown54[0] = stats[0].Unknown0C;
    bar = static_cast<cFE3DSliderWidget*>(Unknown68[0]);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[0]);
    bar->Unknown40 = stats[0].Unknown10;
    bar->func_00177718();
    Unknown44[1] = stats[1].Unknown04 + stats[1].Unknown08;
    Unknown54[1] = stats[1].Unknown0C;
    bar = static_cast<cFE3DSliderWidget*>(Unknown68[1]);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[1]);
    bar->Unknown40 = stats[1].Unknown10;
    bar->func_00177718();
    Unknown44[2] = stats[2].Unknown04 + stats[2].Unknown08;
    Unknown54[2] = stats[2].Unknown0C;
    bar = static_cast<cFE3DSliderWidget*>(Unknown68[2]);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[2]);
    bar->Unknown40 = stats[2].Unknown10;
    bar->func_00177718();
    Unknown44[3] = stats[3].Unknown04 + stats[3].Unknown08;
    Unknown54[3] = stats[3].Unknown0C;
    bar = static_cast<cFE3DSliderWidget*>(Unknown68[3]);
    bar->Unknown30 = reinterpret_cast<int>(&Unknown44[3]);
    bar->Unknown40 = stats[3].Unknown10;
    bar->func_00177718();
    cFE3DPopup::func_001748C8(arg);
    if (!Unknown80) {
        Unknown64 = gGameData.func_00154C98(player);
        Unknown78->func_00173278(reinterpret_cast<cFont*>(arg), Unknown84, Unknown88, 0.8f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017A9D0__16cFE3DPopup17A710);
#ifdef SKIP_ASM
void cFE3DPopup17A710::func_0017A9D0()
{
    float value = gGameData.func_00154C98(Unknown7C->Unknown46C);
    Unknown64 = value;
    Unknown78->Unknown40 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DBoardObjectP11cFE3DScreenc);
#ifdef SKIP_ASM
// 86.84%: checked against the assembly; the behaviour is the same; register choice around the three vector copies
// and two stores
// The board shown beside the rider of one player.
cFE3DBoardObject::cFE3DBoardObject(cFE3DScreen* screen, char player)
{
    Unknown298 = player;
    Unknown334 = screen;
    Unknown29C = 0;
    Unknown290 = 0;
    Unknown2C8 = 0;
    Unknown2A0 = -1;
    func_0017BE90();
    Unknown340 = 0;
    reinterpret_cast<tPartFlags*>(&Unknown294)->func_001E93B8();
    func_0017AF68();
    if (screen->UnknownB38 == 5) {
        Unknown2B0 = D_002C8050;
    } else {
        Unknown2B0 = D_002C8010;
    }
    Unknown300 = Unknown2B0;
    Unknown2E4 = 0;
    Unknown310 = 1.5707964f;
    Unknown2C4 = 1.5707964f;
    Unknown2C0 = 0;
    Unknown2F0 = 0;
    Unknown2F4 = 0;
    Unknown2D0 = D_002C8030;
    Unknown320 = Unknown2D0;
    Unknown330 = 3.1415927f;
    Unknown2E0 = 3.1415927f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DBoardObject);
#ifdef SKIP_ASM
cFE3DBoardObject::~cFE3DBoardObject()
{
    func_0017B100();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AB70__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017AB70()
{
    return Unknown334->UnknownB3C->Unknown364[Unknown298]->Unknown6CF4->isClipFinished();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ABA8__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017ABA8()
{
    return Unknown334->UnknownB3C->Unknown364[Unknown298]->Unknown6C4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ABC8__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Plays the rider's clip for the board object's state, by the module's choice for the player.
void cFE3DBoardObject::func_0017ABC8()
{
    tFE3DRider* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (!rider->Unknown6CF4 && !rider->Unknown6C4C) {
        return;
    }
    int state = Unknown290;
    int clip;
    switch (Unknown334->UnknownB3C->func_00168268(Unknown298)) {
    case 6:
        switch (state) {
        case 0:
            clip = 0x135;
            break;
        case 1:
            clip = 0x136;
            break;
        default:
            clip = 0x137;
            break;
        }
        break;
    case 7:
        switch (state) {
        case 0:
            clip = 0x115;
            break;
        case 1:
            clip = 0x116;
            break;
        default:
            clip = 0x117;
            break;
        }
        break;
    case 0:
        switch (state) {
        case 0:
            clip = 0x125;
            break;
        case 1:
            clip = 0x126;
            break;
        default:
            clip = 0x127;
            break;
        }
        break;
    case 2:
        switch (state) {
        case 0:
            clip = 0x145;
            break;
        case 1:
            clip = 0x146;
            break;
        default:
            clip = 0x147;
            break;
        }
        break;
    case 1:
        switch (state) {
        case 0:
            clip = 0x153;
            break;
        case 1:
            clip = 0x154;
            break;
        default:
            clip = 0x155;
            break;
        }
        break;
    case 3:
        switch (state) {
        case 0:
            clip = 0x165;
            break;
        case 1:
            clip = 0x164;
            break;
        default:
            clip = 0x163;
            break;
        }
        break;
    case 4:
        switch (state) {
        case 0:
            clip = 0x172;
            break;
        case 1:
            clip = 0x171;
            break;
        default:
            clip = 0x173;
            break;
        }
        break;
    default:
        switch (state) {
        case 0:
            clip = 0x182;
            break;
        case 1:
            clip = 0x183;
            break;
        default:
            clip = 0x181;
            break;
        }
        break;
    }
    playBoarderClip(reinterpret_cast<int>(rider->Unknown6CF4), clip, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017ADA8__16cFE3DBoardObject);
#ifdef SKIP_ASM
// The same with one of three clips picked at random (the first one unless the screen's state is 5).
void cFE3DBoardObject::func_0017ADA8()
{
    tFE3DRider* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (!rider->Unknown6CF4 && !rider->Unknown6C4C) {
        return;
    }
    int state = 0;
    unsigned int random = BXrand() % 3;
    if (Unknown334->UnknownB38 != 5) {
        state = random;
    }
    Unknown290 = state;
    int clip;
    switch (Unknown334->UnknownB3C->func_00168268(Unknown298)) {
    case 6:
        switch (state) {
        case 0:
            clip = 0x138;
            break;
        case 1:
            clip = 0x139;
            break;
        default:
            clip = 0x13A;
            break;
        }
        break;
    case 7:
        switch (state) {
        case 0:
            clip = 0x118;
            break;
        case 1:
            clip = 0x119;
            break;
        default:
            clip = 0x11A;
            break;
        }
        break;
    case 0:
        switch (state) {
        case 0:
            clip = 0x128;
            break;
        case 1:
            clip = 0x129;
            break;
        default:
            clip = 0x12A;
            break;
        }
        break;
    case 2:
        clip = 0x148;
        break;
    case 1:
        clip = 0x156;
        break;
    case 3:
        clip = 0x166;
        break;
    case 4:
        switch (state) {
        case 0:
            clip = 0x175;
            break;
        case 1:
            clip = 0x174;
            break;
        default:
            clip = 0x176;
            break;
        }
        break;
    default:
        switch (state) {
        case 0:
            clip = 0x185;
            break;
        case 1:
            clip = 0x186;
            break;
        default:
            clip = 0x184;
            break;
        }
        break;
    }
    playBoarderClip(reinterpret_cast<int>(rider->Unknown6CF4), clip, 0, 5);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017AF68__16cFE3DBoardObject);
#ifdef SKIP_ASM
// 85.0%: checked against the assembly; the same calls and stores; registers
void cFE3DBoardObject::func_0017AF68()
{
    Unknown334->UnknownB3C->func_00168030();
    tRaceRoster* roster = gGameData.getRoster();
    int* entry = reinterpret_cast<int*>(reinterpret_cast<char*>(roster) + 4);
    entry[0x50 / 4] = 8;
    int player = static_cast<signed char>(Unknown298);
    int rider = gGameData.func_00154C60(player);
    entry[0x28 / 4] = 0;
    entry[0x2C / 4] = gBoardInfo[rider].Courses[Unknown338].Unknown00[2];
    entry[0x30 / 4] = gGameData.func_00155558(player, Unknown338);
    entry[0x38 / 4] = gGameData.func_00155718(player);
    entry[0x34 / 4] = gGameData.func_00155660(player, Unknown33C);
    entry[0x40 / 4] = gGameData.func_00155928(player);
    entry[0x3C / 4] = gGameData.func_00155820(player);
    rider = gGameData.func_00154C60(player);
    reinterpret_cast<float*>(entry)[0x48 / 4] = *reinterpret_cast<float*>(&gRiderRecords[rider].Unknown20);
    cBoarder* boarder = reinterpret_cast<cBoarder*>(Unknown334->UnknownB3C->Unknown364[static_cast<signed char>(Unknown298)]);
    if (Unknown340) {
        Unknown340 = 0;
        reinterpret_cast<tPartFlags*>(&Unknown294)->func_001E9480();
        *reinterpret_cast<int*>(reinterpret_cast<char*>(boarder) + 0x6C4C) = 0;
    } else {
        reinterpret_cast<tPartFlags*>(&Unknown294)->func_001E93B8();
        func_0017B100();
    }
    boarder->func_00105050(0, reinterpret_cast<tRosterEntry*>(entry));
    Unknown2A0 = func_001E9718(reinterpret_cast<char*>(Unknown334->UnknownB3C) + 0x40, boarder, 1,
                               *reinterpret_cast<tPartFlags*>(&Unknown294));
    Unknown29C = D_002C4910;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017B100__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017B100()
{
    tFE3DRider* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (rider) {
        reinterpret_cast<cBoarder*>(rider)->func_00104FA8();
    }
    if (Unknown2A0 >= 0) {
        reinterpret_cast<tUnknown1E8970*>(reinterpret_cast<char*>(Unknown334->UnknownB3C) + 0x40)
            ->func_001E9538(Unknown2A0);
        Unknown2A0 = -1;
    }
}
#endif

#ifdef SKIP_ASM
struct tBoardCamera {
    float X, Y, Z, Yaw, Pitch;
};
extern tBoardCamera D_00283CC0[];
extern tBoardCamera D_00283D60[];
void func_001BD328(cUnknown295E90* graphics, const t4Vector* position, float pitch, float yaw, float roll);
float func_0015BEC0(float angle, float centre);
void func_0017E980(struct tUnknown17E980* object);
extern "C" void func_00131838(cUnknown295E90* graphics);
extern "C" void func_00131958(cUnknown295E90* graphics, float fov, float zNear, float zFar);
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017B170);
#ifdef SKIP_ASM
// 59.90%: checked against the assembly; the behaviour is the same; retail has the identity and rotations in line,
// with another frame and other registers
// Draws the board screen's rider and board: a camera of the board's own, the two turns moving on, and both models.
extern "C" void func_0017B170(cFE3DBoardObject* board)
{
    cFE3DRiderScreen* screen = reinterpret_cast<cFE3DRiderScreen*>(board->Unknown334);
    char* module = *reinterpret_cast<char**>(reinterpret_cast<char*>(screen) + 0xB3C);
    char* rider = *reinterpret_cast<char**>(module + 0x364 + board->Unknown298 * 4);
    if (!*reinterpret_cast<int*>(rider + 0x6C4C)) {
        return;
    }
    ASSERT(D_00295E90.Unknown3D0 < 12);
    D_00295E90.Unknown3D4[1] = D_00295E90.Unknown3D4[0];
    D_00295E90.Unknown3D4++;
    D_00295E90.Unknown3D0++;
    func_00131958(&D_00295E90, 0.3926991f, 10.0f, 5000.0f);
    const tBoardCamera* cameras = *reinterpret_cast<int*>(reinterpret_cast<char*>(screen) + 0xB38) == 5
                                      ? D_00283D60
                                      : D_00283CC0;
    const tBoardCamera* camera = &cameras[board->Unknown29C];
    t4Vector position(camera->X, camera->Y, camera->Z, 1.0f);
    func_001BD328(&D_00295E90, &position, camera->Pitch, camera->Yaw, 0.0f);
    if (!board->Unknown2C0) {
        if (board->Unknown2E4) {
            int elapsed = (D_002852F8.Unknown6DC - board->Unknown2E8) % 120;
            board->Unknown2C4 = board->Unknown2EC + board->Unknown2E4 * elapsed * 2 * 3.1415927f / 120.0f;
        }
        if (board->Unknown300.Vector.X != board->Unknown2B0.Vector.X ||
            board->Unknown300.Vector.Y != board->Unknown2B0.Vector.Y ||
            board->Unknown300.Vector.Z != board->Unknown2B0.Vector.Z ||
            board->Unknown300.Vector.W != board->Unknown2B0.Vector.W) {
            board->Unknown300 = board->Unknown300 + (board->Unknown2B0 - board->Unknown300) / 20.0f;
        }
        if (board->Unknown310 != board->Unknown2C4) {
            board->Unknown310 += func_0015BEC0(board->Unknown2C4, board->Unknown310) / 10.0f;
        }
    }
    float turn = func_0015BEC0(board->Unknown310, 0.0f);
    board->Unknown310 = turn;
    t4Matrix matrix;
    for (int i = 0; i < 4; i++) {
        matrix.Rows[i] = t4Vector(i == 0 ? 1.0f : 0.0f, i == 1 ? 1.0f : 0.0f, i == 2 ? 1.0f : 0.0f,
                                  i == 3 ? 1.0f : 0.0f);
    }
    matrix.translate(board->Unknown300);
    matrix.rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), turn);
    tUnknown1EE3E8* model = reinterpret_cast<tUnknown1EE3E8*>(rider + 0x6CC);
    const float* offset = reinterpret_cast<const float*>(rider + 0x472C);
    float scale = *reinterpret_cast<float*>(rider + 0x473C);
    t4Vector scaled(offset[0] * scale, offset[1] * scale, offset[2] * scale, 1.0f);
    matrix.translate(scaled);
    model->func_001EF098(reinterpret_cast<int>(&matrix));
    if (!board->Unknown2C0) {
        if (board->Unknown2F0) {
            int elapsed = (D_002852F8.Unknown6DC - board->Unknown2F8) % 120;
            board->Unknown2E0 = board->Unknown2FC + board->Unknown2F0 * elapsed * 2 * 3.1415927f / 120.0f;
        }
        if (board->Unknown320.Vector.X != board->Unknown2D0.Vector.X ||
            board->Unknown320.Vector.Y != board->Unknown2D0.Vector.Y ||
            board->Unknown320.Vector.Z != board->Unknown2D0.Vector.Z ||
            board->Unknown320.Vector.W != board->Unknown2D0.Vector.W) {
            board->Unknown320 = board->Unknown320 + (board->Unknown2D0 - board->Unknown320) / 20.0f;
        }
        if (board->Unknown330 != board->Unknown2E0) {
            board->Unknown330 += func_0015BEC0(board->Unknown2E0, board->Unknown330) / 10.0f;
        }
    }
    board->Unknown330 = func_0015BEC0(board->Unknown330, 0.0f);
    t4Matrix boardMatrix;
    for (int j = 0; j < 4; j++) {
        boardMatrix.Rows[j] = t4Vector(j == 0 ? 1.0f : 0.0f, j == 1 ? 1.0f : 0.0f, j == 2 ? 1.0f : 0.0f,
                                       j == 3 ? 1.0f : 0.0f);
    }
    func_0017E980(reinterpret_cast<tUnknown17E980*>(rider + 0x474C));
    t4Vector stand(D_00283E00[board->Unknown29C].X, 0.0f, D_00283E00[board->Unknown29C].Y, 0.0f);
    t4Vector place = board->Unknown320 + stand;
    boardMatrix.translate(place);
    boardMatrix.rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), 1.5707964f);
    boardMatrix.rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), board->Unknown330);
    model->func_001EF088(reinterpret_cast<int>(&boardMatrix));
    model->func_001EF0B0(2);
    func_00131838(&D_00295E90);
    screen->func_0017C4B8(reinterpret_cast<int>(rider), board->Unknown2C0, 0);
    screen->func_0017E8C0(reinterpret_cast<int>(rider), board->Unknown2C0);
    D_00295E90.Unknown3D0--;
    D_00295E90.Unknown3D4--;
    D_002913B0.setView(*D_00295E90.Unknown3D4);
    D_002913B0.func_001CB238(0, 0);
    func_00131838(&D_00295E90);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BD48__16cFE3DBoardObject);
#ifdef SKIP_ASM
// Ends the player's board clip: stops the part while it is shown, else loads the requested one once it is ready.
void cFE3DBoardObject::func_0017BD48()
{
    tFE3DRider* rider = Unknown334->UnknownB3C->Unknown364[Unknown298];
    if (rider->Unknown6C4C) {
        if (rider->Unknown6CF4) {
            updateBoarderAnim(rider->Unknown6CF4, 1.0f);
            func_0014C0F0(rider->Unknown6CF4);
        }
        return;
    }
    if (Unknown2A0 >= 0) {
        tUnknown1E8970* loader = reinterpret_cast<tUnknown1E8970*>(reinterpret_cast<char*>(Unknown334->UnknownB3C) + 0x40);
        if (loader->func_001E95F8(Unknown2A0)) {
            reinterpret_cast<tUnknown1E8970*>(reinterpret_cast<char*>(Unknown334->UnknownB3C) + 0x40)
                ->func_001E9AE8(Unknown2A0);
            reinterpret_cast<tUnknown1E8970*>(reinterpret_cast<char*>(Unknown334->UnknownB3C) + 0x40)
                ->func_001E9538(Unknown2A0);
            Unknown2A0 = -1;
            func_0017ADA8();
            float from = Unknown2C4;
            Unknown2FC = Unknown2E0;
            Unknown2E8 = D_002852F8.Unknown6DC;
            Unknown2EC = from;
            Unknown2F8 = D_002852F8.Unknown6DC;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BE40__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017BE40()
{
    gGameData.func_00155B68(Unknown298, Unknown338);
    gGameData.func_00155AE8(Unknown298, Unknown33C);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017BE90__16cFE3DBoardObject);
#ifdef SKIP_ASM
// 76.0%: checked against the assembly; the same calls and tests; the loops are laid out another way
void cFE3DBoardObject::func_0017BE90()
{
    Unknown338 = gGameData.func_00155B30(static_cast<signed char>(Unknown298));
    Unknown33C = gGameData.func_00155AB0(static_cast<signed char>(Unknown298));
    if (!gGameData.func_00154788(static_cast<signed char>(Unknown298), Unknown338)) {
        int i = 0;
        while (i < 0xB && !gGameData.func_00154788(static_cast<signed char>(Unknown298), i)) {
            i++;
        }
        Unknown338 = i < 0xB ? i : 0;
    }
    if (!gGameData.func_00154808(static_cast<signed char>(Unknown298), Unknown33C)) {
        int i = 0;
        while (i < 4 && !gGameData.func_00154808(static_cast<signed char>(Unknown298), i)) {
            i++;
        }
        Unknown33C = i < 4 ? i : 0;
    }
    if (static_cast<signed char>(Unknown298) == 1) {
        int chosen = Unknown33C;
        if (gGameData.func_00154C60(0) == gGameData.func_00154C60(1) && chosen == gGameData.func_00155AB0(0)) {
            for (int i = 0; gGameData.func_00154808(static_cast<signed char>(Unknown298), i); i++) {
                if (i != gGameData.func_00155AB0(0)) {
                    Unknown33C = i;
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __16cFE3DRiderScreenP11tFE3DModule);
#ifdef SKIP_ASM
// 58.2%: checked against the assembly; the text widget's members are stored in another order
cFE3DRiderScreen::cFE3DRiderScreen(tFE3DModule* module)
    : cFE3DScreen(module),
      UnknownB54(D_002C4B00, D_002C4A28, &module->Unknown400)
{
    UnknownB50 = 1;
    UnknownB8C = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C0E0__16cFE3DRiderScreen);
#ifdef SKIP_ASM
// 99%: the same instructions; check_func pairs one data reference differently.
void cFE3DRiderScreen::func_0017C0E0()
{
    for (int i = 0; i < 10; i++) {
        func_0016E858(D_00283E60[i], 9);
    }
    func_0017C308();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C140__16cFE3DRiderScreeni);
#ifdef SKIP_ASM
// The rider screen's draw: the heading and a marker under it.
void cFE3DRiderScreen::func_0017C140(int arg)
{
    cFE3DScreen::func_0016CF98(arg);
    if (!UnknownB50) {
        UnknownB54.func_00173278(reinterpret_cast<cFont*>(arg), 0x2D, -0x3A, 0.8f);
        float x = UnknownB8C * 8.8f + -17.0f;
        D_00295E90.func_0011ED18(0xC);
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ECD8(-1, 1);
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        gShapeRenderer.setColour(colour);
        gShapeRenderer.func_001A0230(x - 3.5f, -83.0f, x, -79.0f, x + 3.5f, -83.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C248__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void func_0017C248(cFE3DRiderScreen* screen)
{
    screen->UnknownB50 = 1;
    for (int i = 0; i < 10; i++) {
        screen->func_0016EB08(D_00283E60[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C2A8__FP16cFE3DRiderScreen);
#ifdef SKIP_ASM
void func_0017C2A8(cFE3DRiderScreen* screen)
{
    screen->UnknownB50 = 0;
    for (int i = 0; i < 10; i++) {
        screen->func_0016EAE0(D_00283E60[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C308__16cFE3DRiderScreen);
#ifdef SKIP_ASM
void cFE3DRiderScreen::func_0017C308()
{
    static tFE3DColourInit normal(1.0f, 2.0f, 0.0f, 0.0f);
    static tFE3DColourInit chosen(1.0f, 2.0f, 2.0f, 0.0f);
    UnknownB8C = 9 - gGameData.func_00155290(UnknownB3C->Unknown46C);
    ASSERT(static_cast<unsigned int>(UnknownB8C) < 10);
    int i = 0;
    cFE3DTextWidget& title = UnknownB54;
    for (; i < 10; i++) {
        int id = D_00283E60[i];
        if (i != UnknownB8C) {
            func_0016E100(id);
            func_0016E340(id, 1.0f);
            func_0016F7A0(id, normal);
        } else {
            func_0016E100(id);
            func_0016E340(id, 1.5f);
            func_0016F7A0(id, chosen);
        }
    }
    title.Unknown34 = reinterpret_cast<int>(gGameData.func_00155178(UnknownB3C->Unknown46C));
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017C4B8__16cFE3DRiderScreeniii);
#ifdef SKIP_ASM
// 64.12%: checked against the assembly; the behaviour is the same; how the light matrices are copied and their
// address kept
// Draws the rider (or with `board` its board) lit by one light: dimmed when what is chosen is locked, and not at
// all then in the pass that `shadow` asks for.
void cFE3DRiderScreen::func_0017C4B8(int model, int shadow, int board)
{
    int locked;
    float brightness = 1.0f;
    if (board) {
        locked = !gGameData.func_00154788(UnknownB3C->Unknown46C, UnknownB90->Unknown338);
    } else if (UnknownB38 == 4) {
        int player = UnknownB3C->Unknown46C;
        locked = !gGameData.func_00154578(gGameData.func_00154C60(player));
    } else {
        locked = !gGameData.func_00154808(UnknownB3C->Unknown46C, UnknownB90->Unknown33C);
        if (UnknownB3C->Unknown46C == 1) {
            int chosen = UnknownB90->Unknown33C;
            if (gGameData.func_00154C60(0) == gGameData.func_00154C60(1)) {
                if (chosen == gGameData.func_00155AB0(0)) {
                    locked = 1;
                }
            }
        }
    }
    if (!locked && shadow) {
        return;
    }
    int layer = D_002913B0.Unknown14;
    float ambient;
    if (!shadow) {
        if (locked) {
            ambient = 0.0f;
            D_00295E90.func_0011ED48(1);
            D_00295E90.func_0011ED18(0xC);
        } else {
            ambient = 1.0f;
            D_00295E90.func_0011ED48(0);
            D_00295E90.func_0011ED18(0xD);
        }
    } else {
        ambient = 0.3f;
        D_00295E90.func_0011ED48(3);
        D_00295E90.func_0011ED18(0xD);
    }
    float level = brightness * 0.4f;
    tLightMats lights;
    t4Vector ambientColour(ambient, level, level, level);
    t4Vector direction0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction1(0.707f, -0.707f, 0.0f, 0.0f);
    t4Vector colour1(0.0f, brightness, brightness, brightness);
    t4Vector direction2(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour2(0.0f, 0.0f, 0.0f, 0.0f);
    setLightMats(&lights, &ambientColour, &direction0, &colour0, &direction1, &colour1, &direction2, &colour2);
    D_002913B0.LightMats = *reinterpret_cast<const tDrawLightMats*>(&lights);
    D_00295E90.func_0011ED28(1, 0, 0.08f);
    D_00295E90.func_0011ED38(0);
    tUnknown1EE3E8* mesh = reinterpret_cast<tUnknown1EE3E8*>(reinterpret_cast<char*>(model) + 0x6CC);
    mesh->func_001EED60(board);
    if (!board) {
        mesh->func_001EEE30();
    }
    D_00295E90.func_0011ED38(1);
    D_00295E90.func_0011ED28(2, 0, 0.08f);
    D_00295E90.func_0011ED18(layer);
    clearLightMats(&lights);
    D_002913B0.LightMats = *reinterpret_cast<const tDrawLightMats*>(&lights);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", __19cFE3DCharCustScreenP11tFE3DModulei);
#ifdef SKIP_ASM
// 66.0%: checked against the assembly; the order of the text widget's inline constructor
cFE3DCharCustScreen::cFE3DCharCustScreen(tFE3DModule* module, int player)
    : cFE3DRiderScreen(module), UnknownBD4("BOARDNAME", D_002C4A28)
{
    UnknownBB0 = 0;
    UnknownBC4 = 0;
    UnknownBA0 = player;
    UnknownBB4 = 0;
    UnknownBB8 = 0;
    UnknownBC8 = 0;
    char* loader = reinterpret_cast<char*>(UnknownB3C);
    reinterpret_cast<tUnknown1E8970*>(loader + 0x40)
        ->func_001E9528(reinterpret_cast<int>(loader + 0x10), reinterpret_cast<int>(loader + 0x28));
    UnknownBD4.Unknown18 = 0;
    UnknownB38 = 5;
    UnknownB90 = 0;
    UnknownBBC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_19cFE3DCharCustScreen);
#ifdef SKIP_ASM
cFE3DCharCustScreen::~cFE3DCharCustScreen()
{
    delete UnknownB90;
    delete UnknownBCC;
    delete UnknownBC8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170A90__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// 86.2%: checked against the assembly; the same calls and stores; the order of some and the registers
void cFE3DCharCustScreen::func_00170A90()
{
    func_00170030(1, 0x1D);
    func_0016ECA0(D_00283E88, UnknownB3C->Unknown46C, -1);
    UnknownB28 = 0;
    UnknownB2C = reinterpret_cast<int>(D_00283EC0);
    func_0016E990(0x13E, 8);
    func_0016E858(0x141, 8);
    func_0016E990(0x325, 9);
    if (UnknownB3C->Unknown46C == 0) {
        func_0016E858(0x12D, 8);
        func_0016E990(0x140, 8);
    } else {
        func_0016E858(0x12C, 8);
        func_0016E990(0x13F, 8);
    }
    func_0017C0E0();
    cFE3DBoardObject* board = new ("3DCharObj", 0x10) cFE3DBoardObject(this, static_cast<char>(UnknownB3C->Unknown46C));
    board->Unknown2C8 = 1;
    UnknownB90 = board;
    int rider = gGameData.func_00154C60(UnknownB3C->Unknown46C);
    UnknownBD4.Unknown4 = 0;
    UnknownBC0 = 0;
    UnknownBD4.Unknown0 = reinterpret_cast<const char*>(gBoardInfo[rider].Courses[UnknownB90->Unknown338].Unknown00[0]);
    if (gGameData.func_00154C98(0)) {
        UnknownB34 = 1;
        UnknownBC4 = 1;
        UnknownBC0 = 1;
        UnknownB30 = 1;
        UnknownBAC = 0;
    } else {
        UnknownBC4 = 0;
    }
    UnknownBD0 = 0;
    UnknownBCC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_001709F8__19cFE3DCharCustScreeni);
#ifdef SKIP_ASM
// 80.3%: checked against the assembly; retail shares more of the tails between cases; registers
// The customising screen's input while the preview is used: turning and zooming the rider, and on the three lists
// choosing a rider's part.
int cFE3DCharCustScreen::func_001709F8(int arg)
{
    if (UnknownBC4) {
        return 0;
    }
    if (UnknownBBC) {
        return 0;
    }
    int player = UnknownB3C->Unknown46C;
    int buttons = func_001703B8(player);
    cFE3DBoardObject* board = UnknownB90;
    if (board) {
        if (UnknownBB0) {
            int held = gPadCache.GetPad(player)->Buttons;
            switch (func_0016F348(player)) {
            case 0x175: {
                if (held & 0x2000) {
                    if (UnknownB90->Unknown2E4 != 1) {
                        UnknownB90->Unknown2EC = UnknownB90->Unknown2C4;
                        UnknownB90->Unknown2E8 = D_002852F8.Unknown6DC;
                        UnknownB90->Unknown2E4 = 1;
                    }
                } else if (held & 0x1000) {
                    if (UnknownB90->Unknown2E4 != -1) {
                        UnknownB90->Unknown2EC = UnknownB90->Unknown2C4;
                        UnknownB90->Unknown2E8 = D_002852F8.Unknown6DC;
                        UnknownB90->Unknown2E4 = -1;
                    }
                } else {
                    UnknownB90->Unknown2E4 = 0;
                }
                UnknownB90->Unknown2F0 = 0;
                UnknownB90->Unknown2E0 = 3.1415927f;
                UnknownB90->Unknown2B0 = D_002C8040;
                UnknownB90->Unknown2D0 = D_002C8030;
                break;
            }
            case 0x174: {
                if (held & 0x2000) {
                    UnknownB90->Unknown2F4 = 0;
                    if (UnknownB90->Unknown2F0 != 1) {
                        UnknownB90->Unknown2FC = UnknownB90->Unknown2E0;
                        UnknownB90->Unknown2F8 = D_002852F8.Unknown6DC;
                        UnknownB90->Unknown2F0 = 1;
                    }
                } else if (held & 0x1000) {
                    UnknownB90->Unknown2F4 = 0;
                    if (UnknownB90->Unknown2F0 != -1) {
                        UnknownB90->Unknown2FC = UnknownB90->Unknown2E0;
                        UnknownB90->Unknown2F8 = D_002852F8.Unknown6DC;
                        UnknownB90->Unknown2F0 = -1;
                    }
                } else if (!UnknownB90->Unknown2F4) {
                    UnknownB90->Unknown2F0 = 0;
                }
                UnknownB90->Unknown2E4 = 0;
                UnknownB90->Unknown2C4 = 1.5707964f;
                UnknownB90->Unknown2B0 = D_002C8050;
                UnknownB90->Unknown2D0 = D_002C8020;
                break;
            }
            default:
                UnknownB90->Unknown2C4 = 1.5707964f;
                UnknownB90->Unknown2E0 = 3.1415927f;
                UnknownB90->Unknown2E4 = 0;
                UnknownB90->Unknown2F0 = 0;
                UnknownB90->Unknown2B0 = D_002C8050;
                UnknownB90->Unknown2D0 = D_002C8030;
                break;
            }
        } else {
            board->Unknown2C4 = 1.5707964f;
            board->Unknown2E0 = 3.1415927f;
            board->Unknown2E4 = 0;
            board->Unknown2F0 = 0;
            board->Unknown2F4 = 0;
            board->Unknown2B0 = D_002C8050;
            board->Unknown2D0 = D_002C8030;
        }
    }
    if (!buttons) {
        return 0;
    }
    if (!UnknownBB0) {
        if (buttons & 0x880) {
            func_00170480(UnknownB3C->Unknown46C);
        } else if (buttons & 0x120) {
            gpBXAudio->func_001FAEA0();
            UnknownB3C->func_00168030();
            return 3;
        } else if (buttons & 0x10) {
            gpBXAudio->func_001FAEA0();
            UnknownB3C->func_00168030();
            func_001707A8(7, -1);
            UnknownB3C->Unknown4F4 = 1;
            return 4;
        }
    }
    switch (func_0016F348(player)) {
    case 0x172:
        if (buttons & 0x880) {
            func_00170480(UnknownB3C->Unknown46C);
            func_001707A8(6, 0);
            UnknownB3C->Unknown4F4 = 1;
            return 4;
        }
        break;
    case 0x173:
        if (buttons & 0x880) {
            gpBXAudio->func_001FAEA0();
            UnknownB3C->func_00168030();
            UnknownB90->func_0017BE40();
            int screen;
            int value;
            UnknownB3C->func_00168348(&screen, &value);
            func_001707A8(screen, value);
            if (screen == 3) {
                gGameData.func_00154260();
                gGameData.func_00152FC8();
            }
            UnknownB3C->Unknown4F4 = 1;
            return 4;
        }
        break;
    case 0x175:
        if (buttons & 0x880) {
            if (!func_00170AB0()) {
                func_00170480(UnknownB3C->Unknown46C);
                gpBXAudio->func_001FAEA0();
                if (!UnknownBB0) {
                    UnknownBA4 = UnknownB90->Unknown33C;
                }
                UnknownBB0 = (UnknownBB0 ^ 1) != 0;
            } else {
                gpBXAudio->func_001FAFA8();
            }
        } else if (buttons & 0x120) {
            gpBXAudio->func_001FAEA0();
            if (!gGameData.func_00154808(UnknownB3C->Unknown46C, UnknownBA4)) {
                for (UnknownBA4 = 0; UnknownBA4 < 4; UnknownBA4++) {
                    if (gGameData.func_00154808(UnknownB3C->Unknown46C, UnknownBA4)) {
                        break;
                    }
                }
            }
            if (UnknownBA4 >= 4) {
                UnknownBA4 = 0;
            }
            UnknownB90->Unknown33C = UnknownBA4;
            UnknownB90->func_0017BE40();
            UnknownB90->Unknown340 = 1;
            UnknownB90->func_0017AF68();
            UnknownBB0 = 0;
        } else if (UnknownBB0 == 1) {
            int index = UnknownB90->Unknown33C;
            if (buttons & 0x18000C) {
                gpBXAudio->func_001FAFE0();
            }
            if (buttons & 0x80004) {
                UnknownBB8 = 0;
                index++;
                UnknownBB4 = D_002852F8.Unknown6DC + 0x18;
            } else if (buttons & 0x100008) {
                UnknownBB4 = 0;
                index--;
                UnknownBB8 = D_002852F8.Unknown6DC + 0x18;
            }
            if (index >= 4) {
                index = 0;
            } else if (index < 0) {
                index = 3;
            }
            if (UnknownB90->Unknown33C != index && UnknownB90) {
                UnknownB90->Unknown33C = index;
                UnknownB90->func_0017BE40();
                UnknownB90->Unknown340 = 1;
                UnknownB90->func_0017AF68();
            }
        }
        break;
    case 0x174:
        if (buttons & 0x880) {
            if (!func_00170AB0()) {
                gpBXAudio->func_001FAEA0();
                func_00170480(UnknownB3C->Unknown46C);
                if (!UnknownBB0) {
                    UnknownBA8 = UnknownB90->Unknown338;
                }
                UnknownBB0 = (UnknownBB0 ^ 1) != 0;
                UnknownB90->Unknown2F0 = 1;
                UnknownB90->Unknown2F8 = D_002852F8.Unknown6DC;
                UnknownB90->Unknown2FC = UnknownB90->Unknown2E0;
                UnknownB90->Unknown2F4 = 1;
            } else {
                gpBXAudio->func_001FAFA8();
            }
        } else if (buttons & 0x120) {
            gpBXAudio->func_001FAEA0();
            if (!gGameData.func_00154788(UnknownB3C->Unknown46C, UnknownBA8)) {
                for (UnknownBA8 = 0; UnknownBA8 < 11; UnknownBA8++) {
                    if (gGameData.func_00154788(UnknownB3C->Unknown46C, UnknownBA8)) {
                        break;
                    }
                }
            }
            if (UnknownBA8 >= 11) {
                UnknownBA8 = 0;
            }
            UnknownB90->Unknown338 = UnknownBA8;
            UnknownB90->func_0017BE40();
            UnknownB90->func_0017AF68();
            int rider = gGameData.func_00154C60(UnknownB3C->Unknown46C);
            UnknownBD4.Unknown4 = 0;
            UnknownBB0 = 0;
            UnknownBD4.Unknown0 =
                reinterpret_cast<const char*>(gBoardInfo[rider].Courses[UnknownB90->Unknown338].Unknown00[0]);
        } else if (UnknownBB0 == 1) {
            int index = UnknownB90->Unknown338;
            if (buttons & 0x18000C) {
                gpBXAudio->func_001FAFE0();
            }
            if (buttons & 0x80004) {
                UnknownBB8 = 0;
                index++;
                UnknownBB4 = D_002852F8.Unknown6DC + 0x18;
            } else if (buttons & 0x100008) {
                UnknownBB4 = 0;
                index--;
                UnknownBB8 = D_002852F8.Unknown6DC + 0x18;
            }
            if (index >= 11) {
                index = 0;
            } else if (index < 0) {
                index = 10;
            }
            if (UnknownB90) {
                if (UnknownB90->Unknown338 != index) {
                    UnknownB90->Unknown338 = index;
                    UnknownB90->func_0017AF68();
                }
                UnknownB90->func_0017BE40();
                int rider = gGameData.func_00154C60(UnknownB3C->Unknown46C);
                UnknownBD4.Unknown4 = 0;
                UnknownBD4.Unknown0 =
                    reinterpret_cast<const char*>(gBoardInfo[rider].Courses[UnknownB90->Unknown338].Unknown00[0]);
            }
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017D480__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// Descriptive name (an inline of the original, inferred from the order of the loads and stores).
static inline void placePopup(cFE3DPopup* popup, int x, int y)
{
    popup->Unknown2C = 0xF;
    popup->Unknown24 = x;
    popup->Unknown28 = y;
}
// Opens the popup for the item under the cursor.
void cFE3DCharCustScreen::func_0017D480()
{
    ASSERT(UnknownBC8 == 0);
    func_0017C308();
    if (UnknownBC4) {
        cFE3DPopup17A710* popup = new ("CharCust", 0x80000010) cFE3DPopup17A710(UnknownB3C, this, 0, 0, 0, -0x28, 0xF);
        UnknownBC8 = popup;
        popup->Unknown8 = 0;
        func_0017C2A8(this);
        return;
    }
    switch (func_0016F348(UnknownB3C->Unknown46C)) {
    case 0x173:
    case 0x174:
        UnknownBC8 = new ("CharCust", 0x80000010) cFE3DPopup17A710(UnknownB3C, this, 0, 1, 0, -0x28, 0xF);
        func_0017C2A8(this);
        break;
    case 0x175: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DPopup1799E0(UnknownB3C, this);
        placePopup(popup, 0x32, -0x32);
        UnknownBC8 = popup;
        func_0017C248(this);
        break;
    }
    case 0x172: {
        cFE3DPopup* popup = new ("CharCust", 0x80000010) cFE3DPopup17E6A8(UnknownB3C, this);
        placePopup(popup, 0x32, -0x32);
        UnknownBC8 = popup;
        func_0017C248(this);
        break;
    }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016DC60__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// 97.72%: checked against the assembly; the behaviour is the same; registers and two reloads of the popup and
// overlay
// The customising screen's input, by its state: the lists and the points popup, the save question, the save itself
// and the return from it.
int cFE3DCharCustScreen::func_0016DC60()
{
    switch (UnknownBD0) {
    case 0: {
        if (UnknownBC0) {
            func_0016CDA0(UnknownB3C->Unknown46C);
            func_0016F018(func_0016F348(UnknownB3C->Unknown46C), UnknownB3C->Unknown46C);
            func_0016EAE0(0x13E);
            func_0016EB08(0x141);
            if (UnknownB3C->Unknown46C == 0) {
                func_0016EB08(0x12D);
                func_0016EAE0(0x140);
            } else {
                func_0016EB08(0x12C);
                func_0016EAE0(0x13F);
            }
            func_0016EAE0(0x325);
            UnknownBC0 = 0;
        }
        if (!UnknownBC8) {
            func_0017D480();
        }
        int player = UnknownB3C->Unknown46C;
        if (UnknownB90) {
            UnknownB90->func_0017BD48();
        }
        if (UnknownBB0) {
            UnknownB34 = 1;
            UnknownB30 = 1;
            return func_001709F8(0);
        }
        if (UnknownBC4) {
            int buttons = func_001703B8(player);
            UnknownBC8->func_001746E0(buttons);
            if (buttons & 0x80004) {
                if (gGameData.func_00154CC8(player, UnknownBAC)) {
                    gpBXAudio->func_001FAFE0();
                } else {
                    gpBXAudio->func_001FAFA8();
                }
            } else if (buttons & 0x100008) {
                if (gGameData.func_00154E18(player, UnknownBAC)) {
                    gpBXAudio->func_001FAFE0();
                } else {
                    gpBXAudio->func_001FAFA8();
                }
            } else if (buttons & 0x40002) {
                if (++UnknownBAC >= 4) {
                    UnknownBAC = 0;
                }
            } else if (buttons & 0x20001) {
                if (--UnknownBAC < 0) {
                    UnknownBAC = 3;
                }
            } else if (buttons & 0x880) {
                if (!gGameData.func_00154C98(UnknownB3C->Unknown46C)) {
                    gpBXAudio->func_001FAEA0();
                    gGameData.func_00152F20();
                    UnknownBD0 = 1;
                    *reinterpret_cast<int*>(reinterpret_cast<char*>(&gGameData) + 0x1664) = 1;
                } else {
                    gpBXAudio->func_001FAFA8();
                }
            }
            return 0;
        }
        if (UnknownBBC) {
            int buttons = func_001703B8(player);
            if (buttons & 0x880) {
                gGameData.func_00154998(player);
                UnknownB90->func_0017BE90();
                UnknownB90->func_0017AF68();
            }
            if (buttons & 0x9A0) {
                gpBXAudio->func_001FAEA0();
                func_0016CB78();
                if (UnknownB30) {
                    UnknownB30 = 0;
                    Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0 - 0.25f;
                }
                UnknownBBC = 0;
            }
            return 0;
        }
        if (UnknownB30) {
            UnknownB30 = 0;
            Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0 - 0.25f;
        }
        int before = func_0016F348(player);
        func_001703D0(player);
        int result = cFE3DScreen::func_0016DC60();
        if (func_0016F348(player) != before) {
            delete UnknownBC8;
            UnknownBC8 = 0;
            func_0017D480();
        }
        if (result == 4) {
            UnknownB3C->Unknown4F4 = 1;
        }
        return result;
    }
    case 1:
        func_0016EB08(0x325);
        func_0017C248(this);
        UnknownBD0 = 2;
        break;
    case 2: {
        int buttons = func_001703B8(UnknownB3C->Unknown46C);
        if (buttons & 0x880) {
            func_0016CB78();
            UnknownBCC = new ("FEMCOverlay", 0x10) cFE3DMCOverlay(UnknownB3C, this, 1, 1);
            Unknown14 = 1;
            func_0016EB08(0x35B);
            func_0016EB08(0x358);
            func_0016EB08(0x359);
            UnknownBD0 = 3;
        } else if (buttons & 0x120) {
            UnknownBD0 = 4;
        }
        break;
    }
    case 3:
        UnknownBCC->func_0016AF18();
        if (UnknownBCC->Unknown180) {
            UnknownBCC->func_001DC310();
            int failed = *reinterpret_cast<int*>(reinterpret_cast<char*>(UnknownBCC) + 0x1C);
            delete UnknownBCC;
            UnknownBCC = 0;
            func_0016E100(0x35A);
            func_0016EB08(0x35A);
            func_0016E100(0x359);
            func_0016E100(0x358);
            func_0016E100(0x35B);
            func_0016EAE0(0x35B);
            Unknown14 = 0;
            if (failed) {
                UnknownBD0 = 4;
            } else {
                func_0017C2A8(this);
                func_0016EAE0(0x325);
                UnknownBD0 = 0;
            }
        }
        break;
    case 4:
        UnknownBC4 = 0;
        gGameData.func_00152FC8();
        func_0016CE58(UnknownB3C->Unknown46C);
        func_0016EEC0(func_0016F348(UnknownB3C->Unknown46C), UnknownB3C->Unknown46C);
        func_0016EB08(0x13E);
        func_0016EAE0(0x141);
        if (UnknownB3C->Unknown46C == 0) {
            func_0016EAE0(0x12D);
            func_0016EB08(0x140);
        } else {
            func_0016EAE0(0x12C);
            func_0016EB08(0x13F);
        }
        func_0016EB08(0x325);
        if (UnknownB30) {
            UnknownB30 = 0;
            Unknown8 = D_002852F8.Unknown6DC / 60.0f - Unknown0 - 0.25f;
        }
        delete UnknownBC8;
        UnknownBC8 = 0;
        func_0017D480();
        UnknownBD0 = 0;
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8C0__16cFE3DRiderScreenii);
#ifdef SKIP_ASM
void cFE3DRiderScreen::func_0017E8C0(int a, int b)
{
    func_0017C4B8(a, b, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016CF38__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// 75.9%: checked against the assembly; retail switches through a jump table
void cFE3DCharCustScreen::func_0016CF38()
{
    cFE3DScreen::func_0016CF38();
    switch (UnknownBD0) {
    case 0:
    case 1:
    case 4:
        if (UnknownBC8) {
            UnknownBC8->func_001748C0();
        }
        if (D_002795B8.updateStreaming()) {
            cFE3DBoardObject* board = UnknownB90;
            if (board) {
                for (int i = 1; i <= 2; i++) {
                    if (i == 2) {
                        board->Unknown2C0 = 1;
                    } else {
                        board->Unknown2C0 = 0;
                    }
                    board->func_00168BD8();
                    board->Unknown2C0 = 0;
                }
            }
        }
        break;
    case 3:
        if (UnknownBCC) {
            UnknownBCC->func_0016AF90();
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017DEE0__19cFE3DCharCustScreenPCciiffff);
#ifdef SKIP_ASM
// 96.9%: checked against the assembly; the text and flag registers are swapped, the two constants are loaded later, an alignment nop.
// Draws a wrapped text in a box: right aligned if asked, red until the given frame, else pulsing.
void cFE3DCharCustScreen::func_0017DEE0(const char* text, int right, int until, float x, float y, float width,
                                        float height)
{
    cUnknown19AA08 box;
    box.func_0019AE30();
    box.func_0019AF18(reinterpret_cast<cFont*>(reinterpret_cast<char*>(UnknownB3C) + 0x434));
    box.func_0019AF40(x, y, width, height);
    box.func_0019B0B8(1.5f, 1.0f);
    box.func_0019B000(text);
    if (right) {
        box.Unknown1420 = 0;
        box.Unknown1424 = 1;
    }
    if (D_002852F8.Unknown6DC < until) {
        box.Unknown1430 = tARGB(1.0f, 1.0f, 0.0f, 0.0f);
    } else {
        float pulse = fCos((D_002852F8.Unknown6DC % 180) / 60.0f * 3.14159274f);
        box.Unknown1430 = tARGB(fabsf(pulse) * 0.4f + 0.6f, 1.0f, 1.0f, 1.0f);
    }
    box.func_0019AA58();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0016CF98__19cFE3DCharCustScreeni);
#ifdef SKIP_ASM
// 94.12%: checked against the assembly; the behaviour is the same; the flag argument of the box draws is set up
// later; D_00283E5C is named as an offset
// Draws the character screen: the two hints over the board or item, the title, the buttons and the popup.
void cFE3DCharCustScreen::func_0016CF98(int arg)
{
    func_0017C140(arg);
    switch (UnknownBD0) {
    case 0:
    case 1:
    case 2:
    case 4: {
        int player = UnknownB3C->Unknown46C;
        if (UnknownBC8) {
            UnknownBC8->func_001748C8(arg);
        }
        UnknownB3C->func_001686C0(arg);
        D_00295E90.func_0011ED18(0xE);
        switch (func_0016F348(player)) {
        case 0x175:
            if (UnknownBB0) {
                float shift =
                    (UnknownB90 ? D_00283E00[UnknownB90->Unknown29C].Z : D_00283E00[7].Z) * 0.5f;
                func_0017DEE0(D_002C4B10, 1, UnknownBB8, -188.0f - shift, 0.0f, 14.0f, 30.0f);
                func_0017DEE0(D_002C4B18, 0, UnknownBB4, shift + -188.0f, 0.0f, 14.0f, 30.0f);
            }
            break;
        case 0x174:
            if (UnknownBB0) {
                func_0017DEE0(D_002C4B10, 1, UnknownBB8, -146.0f, -45.0f, 14.0f, 30.0f);
                func_0017DEE0(D_002C4B18, 0, UnknownBB4, -55.0f, -45.0f, 14.0f, 30.0f);
            }
            break;
        }
        D_00295E90.func_0011ED18(0xC);
        UnknownBD4.func_00173278(reinterpret_cast<cFont*>(arg), -0x2D, 0x76, 0.8f);
        if (UnknownBD0 == 2) {
            const unsigned short* a = func_0019A998(0x177);
            const unsigned short* b = func_0019A998(0x77);
            const unsigned short* c = func_0019A998(0x78);
            func_0016C6F0(reinterpret_cast<cFont*>(arg), a, b, c, 1);
        }
        if (UnknownBD0 == 4) {
            func_0016CB78();
        }
        break;
    }
    case 3:
        if (UnknownBCC) {
            UnknownBCC->func_0016AF98(arg);
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170AB8__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// 92.58%: checked against the assembly; the behaviour is the same; the layout of the returns
int cFE3DCharCustScreen::func_00170AB8()
{
    if (UnknownBD0 == 3) {
        return 0x63;
    } else if (UnknownBC4) {
        return UnknownBAC;
    } else if (UnknownBB0) {
        switch (func_0016F348(UnknownB3C->Unknown46C)) {
        case 0x174:
            return UnknownB90->Unknown338;
        case 0x175:
            return UnknownB90->Unknown33C;
        }
        return -1;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170AB0__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
// Whether what the screen shows cannot be taken (the start menu, or an item not owned or worn by the other player).
int cFE3DCharCustScreen::func_00170AB0()
{
    if (UnknownBC4) {
        return gGameData.func_00154C98(UnknownB3C->Unknown46C) != 0;
    } else if (UnknownBB0) {
        switch (func_0016F348(UnknownB3C->Unknown46C)) {
        case 0x175:
            if (UnknownB3C->Unknown46C == 1) {
                int item = UnknownB90->Unknown33C;
                if (gGameData.func_00154C60(0) == gGameData.func_00154C60(1)
                    && item == gGameData.func_00155AB0(0)) {
                    return 1;
                }
            }
            return gGameData.func_00154808(UnknownB3C->Unknown46C, UnknownB90->Unknown33C) ^ 1;
        case 0x174:
            return gGameData.func_00154788(UnknownB3C->Unknown46C, UnknownB90->Unknown338) ^ 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E590__Fv);
#ifdef SKIP_ASM
// 28.7%: checked against the assembly; the same values; retail stores the vectors float by float, ours copies them
// whole
// Sets up the board object's three start positions and the three colours it is lit with.
void func_0017E590()
{
    D_002C8010 = t4Vector(-100.0f, 135.0f, -100.0f, 1.0f);
    D_002C8020 = t4Vector(-30.0f, 200.0f, -100.0f, 1.0f);
    D_002C8030 = t4Vector(-30.0f, 250.0f, -100.0f, 1.0f);
    D_002C8040 = t4Vector(-100.0f, 200.0f, -100.0f, 1.0f);
    D_002C8050 = t4Vector(-100.0f, 250.0f, -100.0f, 1.0f);
    D_002C8060.R = 1.0f;
    D_002C8060.G = 0.9645f;
    D_002C8060.B = 0.0f;
    D_002C8070.R = 1.0f;
    D_002C8070.G = 0.4746f;
    D_002C8070.B = 0.0f;
    D_002C8080.R = 1.0f;
    D_002C8080.G = 0.0758f;
    D_002C8080.B = 0.002f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DPopup17E6A8);
#ifdef SKIP_ASM
cFE3DPopup17E6A8::~cFE3DPopup17E6A8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DPopup17E728);
#ifdef SKIP_ASM
cFE3DPopup17E728::~cFE3DPopup17E728()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E798__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_0017E798(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7B8__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017E7B8(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7C8__FP14cUnknown295E90iif);
#ifdef SKIP_ASM
void func_0017E7C8(cUnknown295E90* graphics, int value, int value2, float f)
{
    D_002913B0.func_001C5238(value, value2, f, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7D8__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017E7D8(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C51E8(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7E8__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0017E7E8(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E7F8__FP14cUnknown295E90);
#ifdef SKIP_ASM
void func_0017E7F8(cUnknown295E90* graphics)
{
    D_002913B0.func_001C5918();
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E808__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::func_0017E808(float fov, float zNear, float zFar)
{
    tView& view = Views[View];
    view.Unknown00 = 0;
    view.Unknown14 = zNear;
    view.Unknown18 = zFar;
    view.Unknown1C = fov;
    D_002913B0.func_001C5358(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E860__9c2DRenderRC5tARGB);
#ifdef SKIP_ASM
void c2DRender::func_0017E860(const tARGB& colour)
{
    func_00177900(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E878__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::func_0017E878()
{
    UnknownBB4 = 0;
    UnknownBB8 = D_002852F8.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E890__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
void cFE3DCharCustScreen::func_0017E890()
{
    UnknownBB8 = 0;
    UnknownBB4 = D_002852F8.Unknown6DC + 0x18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_00170AC8__19cFE3DCharCustScreen);
#ifdef SKIP_ASM
int cFE3DCharCustScreen::func_00170AC8()
{
    return UnknownBC4 ^ 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8B8__16cFE3DRiderScreen);
#ifdef SKIP_ASM
int cFE3DRiderScreen::func_0017E8B8()
{
    return UnknownB50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8C0);
#ifdef SKIP_ASM
// Empty; a vtable slot's function, not the override of that name above.
extern "C" void func_0017E8C0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E8C8__16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DBoardObject* cFE3DRiderScreen::func_0017E8C8()
{
    return UnknownB90;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", _$_16cFE3DRiderScreen);
#ifdef SKIP_ASM
cFE3DRiderScreen::~cFE3DRiderScreen()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E920__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E920()
{
    return Unknown340;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E928__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E928()
{
    Unknown340 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E938__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E938()
{
    Unknown340 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E940__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E940(int value)
{
    Unknown33C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E948__16cFE3DBoardObjecti);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E948(int value)
{
    Unknown338 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E950__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E950()
{
    return Unknown33C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E958__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E958()
{
    return Unknown338;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E960__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E960()
{
    Unknown2C8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E970__16cFE3DBoardObject);
#ifdef SKIP_ASM
void cFE3DBoardObject::func_0017E970()
{
    Unknown2C8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E978__16cFE3DBoardObject);
#ifdef SKIP_ASM
int cFE3DBoardObject::func_0017E978()
{
    return Unknown2C8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E980__FP14tUnknown17E980);
#ifdef SKIP_ASM
void func_0017E980(tUnknown17E980* object)
{
    MEM_fill(object->Unknown8, 0, sizeof(object->Unknown8));
    MEM_fill(object->Unknown230, 0, sizeof(object->Unknown230));
}
#endif

INCLUDE_ASM("_Unknown/tu_00177900", func_0017E9C0__9c2DRenderffff);
#ifdef SKIP_ASM
void c2DRender::func_0017E9C0(float a, float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int D_00283768[3] = { 794, -1, -1 };

int D_00283778[5] = { 6, 2, 3, 1, -1 };

int D_00283790[4] = { 2, 3, 1, -1 };

int D_002837A0[4] = { 6, 4, 5, -1 };

int D_002837B0[9] = { -1, 772, 773, 774, 773, 774, 780, -1, -1 };

int D_002837D8[33] = {
    405, 824, 785, -1, 403, 823, 787, -1, 397, 855, 781, -1, 400, 822, 784, -1, 401, 832, 786, -1, 398, 821, 783,
    -1, 396, 837, 782, -1, 395, 836, 788, -1, -1,
};

// Each course and its object on the screen.
tFE3DCourse kTrackSelectCourses[8] = {
    { 0, 405 }, { 5, 403 }, { 1, 400 }, { 8, 397 }, { 4, 401 }, { 3, 396 }, { 6, 398 }, { 9, 395 },
};

int D_00283AB8[94] = {
    -11, 0, 273, -999, -11, 1, 272, -999, -11, 2, 274, -999, -11, 3, 478, -999, -11, 4, 479, -999, -11, 5, 480,
    -999, -11, 6, 481, -999, -4, 405, 324, -999, -6, 405, 323, -999, -4, 403, 330, -999, -6, 403, 329, -999, -4,
    397, 342, -999, -6, 397, 341, -999, -4, 400, 336, -999, -6, 400, 335, -999, -4, 401, 348, -999, -6, 401, 347,
    -999, -4, 398, 354, -999, -6, 398, 353, -999, -4, 396, 360, -999, -6, 396, 359, -999, -4, 395, 366, -999, -6,
    395, 365, -999, -999, 0,
};

int D_002838A0[134] = {
    -11, 0, -999, -11, 1, -999, -11, 2, -999, -11, 3, -999, -11, 4, -999, -11, 5, -999, -11, 6, -999, -7, 405, 368,
    320, 303, 367, 319, 303, 369, 321, 303, 370, 322, -999, -7, 403, 368, 326, 303, 367, 325, 303, 369, 327, 303,
    370, 328, -999, -7, 400, 368, 332, 303, 367, 331, 303, 369, 333, 303, 370, 334, -999, -7, 397, 368, 338, 303,
    367, 337, 303, 369, 339, 303, 370, 340, -999, -7, 401, 368, 344, 303, 367, 343, 303, 369, 345, 303, 370, 346,
    -999, -7, 398, 368, 350, 303, 367, 349, 303, 369, 351, 303, 370, 352, -999, -7, 395, 368, 362, 303, 367, 361,
    303, 369, 363, 303, 370, 364, -999, -7, 396, 368, 356, 303, 367, 355, 303, 369, 357, 303, 370, 358, -999, -999,
};

int D_00283C60[24] = {
    reinterpret_cast<int>("HIRO"), reinterpret_cast<int>("KAORI"), reinterpret_cast<int>("JURGEN"),
    reinterpret_cast<int>("MAC"), reinterpret_cast<int>("MOBY"), reinterpret_cast<int>("ZOE"),
    reinterpret_cast<int>("JP"), reinterpret_cast<int>("ELISE"), reinterpret_cast<int>("UNKNOWN"),
    reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"),
    reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"),
    reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"),
    reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"),
    reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"), reinterpret_cast<int>("UNKNOWN"),
};

tBoardCamera D_00283CC0[8] = {
    { -1e+02f, -2.7e+02f, 28.8f, 0.229283f, 0.099831f }, { -1e+02f, -2.4e+02f, 86.4f, 0.219908f, 0.235965f },
    { -1e+02f, -3e+02f, 28.8f, 0.240283f, 0.06318f }, { -1e+02f, -1.7e+02f, 28.8f, 0.213974f, 0.155334f },
    { -1e+02f, -3e+02f, 28.8f, 0.211886f, 0.027223f }, { -1e+02f, -2.8e+02f, 28.8f, 0.201407f, 0.070858f },
    { -1e+02f, -2.4e+02f, 28.8f, 0.218161f, 0.072953f }, { -1.5e+02f, -2.1e+02f, 28.8f, 0.383615f, 0.115888f },
};

tBoardCamera D_00283D60[8] = {
    { -1e+02f, -3.4e+02f, 28.8f, 0.284135f, 0.065624f }, { -1e+02f, -3.4e+02f, 28.8f, 0.285881f, 0.066323f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.061434f }, { -1e+02f, -3.4e+02f, 28.8f, 0.28169f, 0.091454f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.27868f, 0.033157f }, { -1e+02f, -3.4e+02f, 28.8f, 0.271919f, 0.055151f },
    { -1e+02f, -3.4e+02f, 28.8f, 0.284831f, 0.050264f }, { -1e+02f, -3.4e+02f, 28.8f, 0.283086f, 0.078888f },
};

tUnknown283E00 D_00283E00[8] = {
    { 2.0f, 65.0f, 8e+01f }, { 2.0f, 75.0f, 1.1e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 2.0f, 7e+01f, 1.1e+02f },
    { 0.0f, 95.0f, 1.2e+02f }, { 0.0f, 8e+01f, 1.1e+02f }, { 3.0f, 9e+01f, 1.1e+02f }, { 4.0f, 7e+01f, 1.1e+02f },
};

int D_00283E60[10] = { 332, 333, 331, 329, 330, 328, 326, 327, 325, 323 };

int D_00283E88[13] = { 371, 825, -1, 372, 817, -1, 373, 818, -1, 370, 819, -1, -1 };

int D_00283EC0[150] = {
    -3, 371, -11, 0, 418, 447, -999, -3, 371, -11, 1, 416, 447, -999, -3, 371, -11, 2, 419, 447, -999, -3, 371,
    -11, 3, 417, 447, -999, -3, 371, -11, -1, 399, -999, -4, 373, -11, 0, 401, -999, -4, 373, -11, 1, 402, -999,
    -4, 373, -11, 2, 403, -999, -4, 373, -11, 3, 404, -999, -3, 373, -11, -1, 400, -999, -3, 373, 406, -999, -4,
    372, -11, 0, 408, -999, -4, 372, -11, 1, 409, -999, -4, 372, -11, 2, 410, -999, -4, 372, -11, 3, 411, -999, -4,
    372, -11, 4, 412, -999, -4, 372, -11, 5, 413, -999, -4, 372, -11, 6, 414, -999, -4, 372, -11, 7, 415, -999, -4,
    372, -11, 8, 443, -999, -4, 372, -11, 9, 444, -999, -4, 372, -11, 10, 449, -999, -3, 372, -11, -1, 405, -999,
    -3, 372, 407, -999, -3, 370, 450, -999, -999, 0,
};

int D_00283C40[8] = {
    reinterpret_cast<int>("A+"), reinterpret_cast<int>("B+"), reinterpret_cast<int>("AB+"),
    reinterpret_cast<int>("O+"), reinterpret_cast<int>("A-"), reinterpret_cast<int>("B-"),
    reinterpret_cast<int>("AB-"), reinterpret_cast<int>("O-"),
};

int D_00283C30[4] = {
    reinterpret_cast<int>("BX"), reinterpret_cast<int>("FREESTYLE"), reinterpret_cast<int>("ALPINE"), 0,
};
#endif
