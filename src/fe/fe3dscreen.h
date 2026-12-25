// The front end's shared classes: the screens, their popups and menu items, and the 3D things they show.
// File name, class layouts and member names are this project's; the game's own names come from the allocation
// names passed to REAL__MEM_alloc ("FE3DStartScreen" ... "FE3DLoadScreen" in 0x167648,
// "cFE3DTrackSelectScreen", "AudioPopup", "ControllerPopup", "GamePopup", "CreditsPopup"). SSX Tricky's
// fe/ units (cFE3DState, cFE3DWidget and their subclasses) are a later rewrite with other classes and vtables,
// so only the "cFE3D" prefix is shared with them.
//
// Evidence: sizes are the `new` calls; vtable slots are retail's (scripts/vtable_slots.py on 0x2B0258-0x2B16D8,
// 0x2B2D38); members are those the written functions use. A virtual is named after the address of the base
// class's version, and overrides keep that name.
#ifndef FE_FE3DSCREEN_H
#define FE_FE3DSCREEN_H

#include "math/vector.h"
#include "object/instanceid.h"
#include "main/memcard.h"
#include "render/unknown295e90.h" // tDrawMatrix

class cFont;
class cFE3DWidget;
class cFE3DPopup;
struct tRGB;
struct tARGB;

// A colour as the front end keeps it: alpha first. Descriptive name.
struct tFE3DColour {
    float A, R, G, B;
    void func_00170B68(float r, float g, float b);
    tFE3DColour& func_0016F858(const tFE3DColour& from, const tFE3DColour& to, float t);
    void set(float a, float r, float g, float b) // descriptive name
    {
        A = a;
        R = r;
        G = g;
        B = b;
    }
    void scale(float s) // descriptive name
    {
        A *= s;
        R *= s;
        G *= s;
        B *= s;
    }
//@methods tFE3DColour
};

// The base of the screens and of the list a menu item embeds: one word, then the vtable pointer; the only
// virtual is the destructor (vtable 0x2B05D0, destructor copies 0x170AD8 and 0x177870).
class cFE3DListBase {
public:
    /* 0x00 */ float Unknown0; // a screen keeps its start time here
    virtual ~cFE3DListBase();
//@methods cFE3DListBase
};

// A list with a cursor (the accessors at 0x169C98-0x169D20). The front-end module has one at 0x4C8.
// Descriptive name.
class cFE3DList {
public:
    /* 0x00 */ void* Head;
    /* 0x04 */ void* Tail;
    /* 0x08 */ int Unknown8;
    /* 0x0C */ int UnknownC;
    /* 0x10 */ int* Current; // a node: previous at 4, next at 8
    /* 0x14 */ int* Unknown14[1];
    void func_001697C0();
    void func_001697C8();
    int func_00169738();
    void func_00169C98();
    void func_00169CA8();
    int func_00169CF8();
    int func_00169D10();
    int func_00169B50(int id);
    void func_00169840(struct tInstanceRecord* inst, int value);
    int* func_00169D98();
    void func_00169BE8();
    void func_00169E00(int id, int list);
    void func_00169EF8();
    void func_00169F70();
    void func_00169CB8();
    void func_00169CD8();
    int func_00169D28(int id);
//@methods cFE3DList
};

// The front-end module (the object 0x167648 makes screens for): only the members the screens read.
struct tFE3DModule {
    /* 0x000 */ int Unknown0; // set to 1 when the front end is to be left
    /* 0x004 */ char Unknown4[0x34C];
    /* 0x350 */ char Unknown350;
    /* 0x351 */ char Unknown351;
    /* 0x354 */ int Unknown354;
    /* 0x358 */ char Unknown358[0x8];
    /* 0x360 */ int Unknown360; // a sound handle, -1 for none
    /* 0x364 */ struct tFE3DRider* Unknown364[2];
    /* 0x36C */ char Unknown36C[0x14];
    /* 0x380 */ float Unknown380;
    /* 0x384 */ float Unknown384;
    /* 0x388 */ float Unknown388;
    /* 0x38C */ char Unknown38C[0x74];
    /* 0x400 */ int Unknown400;
    /* 0x404 */ char Unknown404[0x68];
    /* 0x46C */ int Unknown46C;
    /* 0x470 */ int Unknown470;
    /* 0x474 */ char Unknown474[0x8];
    /* 0x47C */ int Unknown47C[2];
    /* 0x484 */ int Unknown484; // whether to draw
    /* 0x488 */ class cFE3DScreen* UnknownScreen488; // the screen being shown
    /* 0x48C */ class cFE3DScreen* UnknownScreen48C; // the next one
    /* 0x490 */ int Unknown490;
    /* 0x494 */ int Unknown494;
    /* 0x498 */ cFE3DList Unknown498;
    /* 0x4B0 */ char Unknown4B0[0x14];
    /* 0x4C4 */ char* Unknown4C4;
    /* 0x4C8 */ cFE3DList Unknown4C8;
    /* 0x4E0 */ char Unknown4E0[0xC];
    /* 0x4EC */ int Unknown4EC;
    /* 0x4F0 */ char Unknown4F0[0x4];
    /* 0x4F4 */ int Unknown4F4;

    void func_00168600();
    void func_00168038();
    void func_00168070(int event);
    void func_00168348(int* a, int* b);
    int func_00168268(int player);
    void func_00168290();
    void func_00168320();
    void func_00168430();
    cFE3DScreen* func_00167648(int screen);
    void func_00168470(int screen, int unknown494);
    void func_001684A8();
    void func_00167B88();
    void func_00168028();
    void func_00168598();
    void func_00168128();
    void func_001682A0();
    void func_00167EF8();
    void func_001684F8(int screen);
    void func_001678E0();
    void func_001681B0();
    void func_00167F88();
    void func_00167FD8();
    void func_001686C0(int arg);
    void func_00168020();
    void func_00168030();
//@methods tFE3DModule
};

// Four words reset together (func_001697D0). Descriptive name.
class cFE3DLink {
public:
    ~cFE3DLink();
    int Unknown0, Unknown4, Unknown8, UnknownC;
    cFE3DLink* func_001697D0();
//@methods cFE3DLink
};

// A sub-object of cFE3DObject, two elements, with its own destructor (0x1697F0).
class cFE3DObjectUnknown118 {
public:
    ~cFE3DObjectUnknown118();
    int Unknown0[3];
    int UnknownC;
    char Unknown10[0x10];
//@methods cFE3DObjectUnknown118
};

// A 3D thing a screen shows (vtable 0x2B02F0, 10 slots, vtable pointer at 0x284, size 0x290; constructor
// func_00168A98). Descriptive name.
class cFE3DObject {
public:
    // Three callbacks, each a value and a function (set together, called when both are set).
    struct tCallback;
    typedef void (*tCallbackFunc)(cFE3DObject* object, tCallback* callback);
    struct tCallback {
        int Unknown0;
        tCallbackFunc Func;
        void call(cFE3DObject* object) // descriptive name
        {
            if (Unknown0 && Func) {
                Func(object, this);
            }
        }
    };
    /* 0x000 */ tCallback UnknownCallback0;
    /* 0x008 */ tCallback UnknownCallback8;
    /* 0x010 */ tCallback UnknownCallback10;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ char Unknown1C[0x4];
    /* 0x020 */ t4Vector Unknown20; // position
    /* 0x030 */ t4Vector Unknown30; // rotation
    /* 0x040 */ int Unknown40;
    /* 0x044 */ int Unknown44; // nonzero while it is to be drawn
    /* 0x048 */ int Unknown48;
    /* 0x04C */ t4Matrix* Unknown4C; // the matrix it starts from
    /* 0x050 */ tDrawMatrix Unknown50;  // its matrix
    /* 0x090 */ float Unknown90; // added to the posed matrix's place
    /* 0x094 */ float Unknown94;
    /* 0x098 */ int Unknown98; // flags
    /* 0x09C */ float Unknown9C;
    /* 0x0A0 */ tFE3DColour UnknownA0; // times 128; used when UnknownB0 is set
    /* 0x0B0 */ int UnknownB0;
    /* 0x0B4 */ float UnknownB4; // the time it was last added to a list
    /* 0x0B8 */ float UnknownB8;
    // Set together by func_0016A908 (and by the screens' func_0016E9C0).
    /* 0x0BC */ int UnknownBC;
    /* 0x0C0 */ int UnknownC0;
    /* 0x0C4 */ int UnknownC4;
    /* 0x0C8 */ int UnknownC8;
    /* 0x0CC */ int UnknownCC;
    /* 0x0D0 */ int UnknownD0;
    /* 0x0D4 */ int UnknownD4;
    /* 0x0D8 */ int UnknownD8;
    /* 0x0DC */ int UnknownDC;
    /* 0x0E0 */ int UnknownE0;
    /* 0x0E4 */ int UnknownE4;
    /* 0x0E8 */ int UnknownE8;
    /* 0x0EC */ int UnknownEC;
    /* 0x0F0 */ float UnknownF0; // scale
    /* 0x0F4 */ float UnknownF4;
    /* 0x0F8 */ float UnknownF8;
    /* 0x0FC */ char UnknownFC[0xC];
    /* 0x108 */ int Unknown108;
    /* 0x10C */ int Unknown10C;
    /* 0x110 */ float Unknown110;
    /* 0x114 */ class cFE3DList* Unknown114; // the list it was added to
    /* 0x118 */ cFE3DObjectUnknown118 Unknown118;
    /* 0x138 */ char Unknown138[0x4];
    /* 0x13C */ int Unknown13C; // flags
    /* 0x140 */ int Unknown140; // flags
    /* 0x144 */ float Unknown144;
    /* 0x148 */ char Unknown148[0x4];
    /* 0x14C */ float Unknown14C;
    /* 0x150 */ float Unknown150;
    /* 0x154 */ int Unknown154;
    /* 0x158 */ struct tEntry { int Unknown0; int Unknown4; int Unknown8; } Unknown154Entries[20];
    /* 0x248 */ int Unknown248;
    /* 0x24C */ int Unknown24C;
    /* 0x250 */ tInstanceId Unknown250[10];
    /* 0x278 */ int Unknown278;
    /* 0x27C */ int Unknown27C;
    /* 0x280 */ int Unknown280;

    cFE3DObject();
    virtual ~cFE3DObject();
    virtual void func_0016AC58();
    virtual void func_0016AAB0();
    virtual void func_0016AAA8();
    virtual int func_0016AAA0(int buttons);
    virtual int func_0016AA60(int buttons);
    virtual void func_0016A990();
    virtual void func_00168BD8();
    virtual void func_00168E78();
    virtual void func_0016A968();
    void func_0016A5C0(float value);
    float func_0016A5C8();
    float func_0016A5D0();
    float func_0016A5D8();
    int func_0016A5E0();
    void func_0016A5F0();
    void func_0016A600();
    void func_0016A610();
    void func_0016A620();
    void func_0016A630();
    void func_0016A640();
    int func_0016A650();
    int func_0016A660();
    int func_0016A670();
    int func_0016A680();
    int func_0016A690();
    int func_0016A6A0();
    int func_0016A6B0();
    int func_0016A6C0();
    int func_0016A6C8();
    int func_0016A6D0();
    int func_0016A6D8();
    int func_0016A6E0();
    int func_0016A6E8();
    int func_0016A6F0();
    int func_0016A6F8();
    int func_0016A700();
    void func_0016A710();
    void func_0016A728();
    void func_0016A738();
    void func_0016A7A8(float value);
    int func_0016A7B0();
    int func_0016A7E8();
    int func_0016A820();
    void func_0016A7C0();
    void func_0016A7F8();
    void func_0016A830();
    void func_0016A7D8();
    void func_0016A810();
    void func_0016A848();
    int func_0016A858();
    void func_0016A860();
    void func_0016A8E8(int value, int value2, float time);
    void func_0016A8F8(float scale);
    void func_0016A948();
    void func_0016A958();
    int func_0016A960();
    void func_0016A970();
    void func_0016A980();
    int func_0016A988();
    void func_0016A998(const t4vect& value);
    void func_0016A9A8(const t4vect& value);
    void func_0016A9B8(t4vect& value);
    void func_0016A9C8(t4vect& value);
    int func_0016AB78();
    void func_0016AB80();
    void func_0016AB88(int a, int b);
    void func_0016ABD0(int a, int b);
    void func_0016AC18(int a, int b);
    void func_0016A4F8(int layer);
    void func_001694D0();
    void func_0016A9D8(t4vect& out);
    void func_0016AA08(t4vect& out);
    void func_0016A908(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
    int func_00168F18(int id);
    int func_00169740(int id);
    void func_0016AAB8();
    void func_0016AB18();
    void func_001690F8(float value);
    void func_0016A740(const tFE3DColour& colour);
    int func_00168E88(int id, int value);
    void func_00168F68(float a, float b, float c);
    void func_001695F0(int value);
    t3Vector func_0016A868();
    int func_00169718();
    void func_00169790();
    void func_0016AB98();
    void func_0016ABE0();
    void func_0016AC28();
    int func_00169348(int id, int frames, int type);
//@methods cFE3DObject
};

// The model view a screen holds two of (vtable 0x2B0290, size 0x2E0; constructor 0x16A198): a cFE3DObject
// with a list of up to sixteen entries. Descriptive name.
class cFE3DModelView : public cFE3DObject {
public:
    /* 0x290 */ int Unknown290[16];
    /* 0x2D0 */ int Unknown2D0; // the number of entries

    cFE3DModelView();
    virtual ~cFE3DModelView();
    virtual void func_0016AC58();
    virtual int func_0016AA60(int buttons);
    virtual void func_0016A990();
    virtual void func_00168BD8();
    virtual void func_00168E78();
    virtual void func_0016A578(); // slot 11, not in the base
    void func_0016A270();
    void func_0016A1F0(int value);
    int func_0016A580();
    int func_0016A588(int index);
    void func_0016A238(int value);
    cFE3DObject* func_0016A2E8();
    int func_0016A328();
    int func_0016A368(int buttons);
//@methods cFE3DModelView
};

// The board the character screens show (vtable 0x2B1670, a cFE3DObject). Descriptive name.
class cFE3DBoardObject : public cFE3DObject {
public:
    /* 0x290 */ int Unknown290; // which of three clips
    /* 0x294 */ int Unknown294; // the parts' flags
    /* 0x298 */ char Unknown298; // the player
    /* 0x299 */ char Unknown299[0x3];
    /* 0x29C */ int Unknown29C;
    /* 0x2A0 */ int Unknown2A0;
    /* 0x2A4 */ char Unknown2A4[0xC];
    /* 0x2B0 */ t4Vector Unknown2B0;
    /* 0x2C0 */ int Unknown2C0;
    /* 0x2C4 */ float Unknown2C4;
    /* 0x2C8 */ int Unknown2C8;
    /* 0x2CC */ char Unknown2CC[0x4];
    /* 0x2D0 */ t4Vector Unknown2D0;
    /* 0x2E0 */ float Unknown2E0;
    /* 0x2E4 */ int Unknown2E4;
    /* 0x2E8 */ int Unknown2E8; // the frame a turn started
    /* 0x2EC */ float Unknown2EC;
    /* 0x2F0 */ int Unknown2F0;
    /* 0x2F4 */ int Unknown2F4;
    /* 0x2F8 */ int Unknown2F8;
    /* 0x2FC */ float Unknown2FC;
    /* 0x300 */ t4Vector Unknown300;
    /* 0x310 */ float Unknown310;
    /* 0x314 */ char Unknown314[0xC];
    /* 0x320 */ t4Vector Unknown320;
    /* 0x330 */ float Unknown330;
    /* 0x334 */ class cFE3DScreen* Unknown334;
    /* 0x338 */ int Unknown338;
    /* 0x33C */ int Unknown33C;
    /* 0x340 */ int Unknown340;
    cFE3DBoardObject(class cFE3DScreen* screen, char player);
    cFE3DBoardObject() {}
    int func_0017E920();
    void func_0017E928();
    void func_0017E938();
    void func_0017E940(int value);
    void func_0017E948(int value);
    int func_0017E950();
    int func_0017E958();
    void func_0017E960();
    void func_0017E970();
    int func_0017E978();
    void func_0017BE90();
    void func_0017AF68();
    virtual ~cFE3DBoardObject();
    void func_0017B100();
    int func_0017ABA8();
    int func_0017AB70();
    void func_0017BE40();
    void func_0017BD48();
    void func_0017ABC8();
    void func_0017ADA8();
    virtual void func_00168BD8();
//@methods cFE3DBoardObject
};

// The memory card screen's overlay ("FEMCOverlay", vtable 0x2B0358; _Unknown/tu_0016AD28).
class cFE3DMCOverlay : public cMCOverlayManager {
public:
    /* 0x174 */ struct tFE3DModule* Unknown174;
    /* 0x178 */ class cFE3DScreen* Unknown178;
    /* 0x17C */ int* Unknown17C; // the module's font
    /* 0x180 */ int Unknown180;
    /* 0x184 */ int Unknown184;
    /* 0x188 */ int Unknown188;
    /* 0x18C */ int Unknown18C;
    /* 0x190 */ int Unknown190; // what is saved or loaded
    /* 0x194 */ int Unknown194; // a text id
    // The block read or written at a time.
    /* 0x198 */ int Unknown198; // its checksum
    /* 0x19C */ int Unknown19C; // its size
    /* 0x1A0 */ char Unknown1A0[0x3FF8];
    /* 0x4198 */ char* Unknown4198; // where the next block goes
    /* 0x419C */ char Unknown419C[0x126C];
    /* 0x5408 */ int Unknown5408;
    /* 0x540C */ unsigned int Unknown540C;

    cFE3DMCOverlay(struct tFE3DModule* module, class cFE3DScreen* screen, int mode, int saving);
    void func_0016AF18();

    virtual ~cFE3DMCOverlay();
    virtual void func_001DC4C0();
    virtual int callbackWriteUpdate(int);
    virtual void callbackWriteEnd();
    virtual void func_001DC4A8();
    virtual void func_001DC4A0();
    virtual void func_001DC498();
    virtual int func_001DC490(int size);
    virtual int func_001DC488();
    virtual void func_001DC480();
    virtual void func_001DC478(const unsigned short* a, const unsigned short* b, const unsigned short* c, int d);
    virtual void func_001DC470(const unsigned short* text);
    virtual void func_001DC468();
    virtual void func_001D9078();
    virtual int func_001DC460();
    virtual void func_001DC458();
    virtual void func_001DC450();
    virtual void func_001DC448();
    virtual void func_001DC440();
    virtual void func_001DC418();
    virtual void func_001DC3F0();
    virtual void func_001DC3E8();
    virtual void func_001DC3E0();
    virtual void func_001DC3D8();
    virtual void func_001D9230();
    virtual void func_001DB610();
    void func_0016AF90();
    void func_0016AF98(int arg);
//@methods cFE3DMCOverlay
};

// What func_0016E9C0 fills in of a list node. Descriptive name.
struct tFE3DNode {
    char Unknown0[0xBC];
    int UnknownBC;
    char UnknownC0[4];
    int UnknownC4, UnknownC8, UnknownCC, UnknownD0, UnknownD4, UnknownD8, UnknownDC, UnknownE0, UnknownE4, UnknownE8;
};

// The base of the menu screens (vtable 0x2B0528, 20 slots, vtable pointer at 0x4, size 0xB50; constructor
// 0x16C3D0, which every screen's constructor calls). The argument it keeps at 0xB3C is the front-end
// module (the object 0x167648 makes screens for). Descriptive name, after the screens' allocation names.
class cFE3DScreen : public cFE3DListBase {
public:
    /* 0x008 */ float Unknown8;
    /* 0x00C */ float UnknownC;
    /* 0x010 */ int Unknown10;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ char Unknown18[0x500];
    /* 0x518 */ int Unknown518;
    /* 0x51C */ int Unknown51C;
    /* 0x520 */ int Unknown520[3][3];
    /* 0x544 */ int Unknown544;
    /* 0x548 */ char Unknown548[0x8];
    /* 0x550 */ cFE3DModelView Unknown550[2];
    /* 0xB10 */ int UnknownB10;
    /* 0xB14 */ int* UnknownB14[2]; // lists of object ids: groups ending in -1
    /* 0xB1C */ int UnknownB1C;
    /* 0xB20 */ int UnknownB20; // a bit for each of D_00280EC8's entries
    /* 0xB24 */ int UnknownB24; // frames since the last input
    /* 0xB28 */ int UnknownB28;
    /* 0xB2C */ int UnknownB2C;
    /* 0xB30 */ int UnknownB30;
    /* 0xB34 */ int UnknownB34;
    /* 0xB38 */ int UnknownB38;
    /* 0xB3C */ struct tFE3DModule* UnknownB3C;
    /* 0xB40 */ char UnknownB40[0x8];
    /* 0xB48 */ float UnknownB48;
    /* 0xB4C */ char UnknownB4C[0x4];

    cFE3DScreen() {}
    cFE3DScreen(struct tFE3DModule* module);
    virtual ~cFE3DScreen();
    virtual int func_00170AD0();
    virtual int func_00170AC8();
    virtual int func_00170AB8();
    virtual int func_00170AB0();
    virtual int func_0016DC60();
    virtual void func_0016CF38(); // update
    virtual void func_0016CF98(int arg); // draw
    virtual void func_0016DC58();
    virtual void func_00170AA0();
    virtual void func_0016DE18();
    virtual void func_0016F8F8();
    virtual void func_00170A90();
    virtual int func_001703D0(int buttons); // input
    virtual void func_00170A08();
    virtual void func_00170A00();
    virtual int func_001709F8(int arg);
    virtual int func_001709B8(int arg);
    virtual int func_0016F2D8(int value, int list);
    virtual void func_0016FEB8(int id, int list);
    void func_0016FD88();
    void func_0016DD50();
    int func_0016DDF0();
    class cFE3DObject* func_0016DE00(int index);
    int func_001703B8(int index);
    void func_00170900();
    void func_00170908(int frames);
    void func_00170918(int a, int b);
    void func_00170970();
    void func_00170980();
    int func_00170A80();
    void func_00170A88();
    float func_00170AA8();
    void func_00170AC0(int value);
    void func_00170030(int a, int b);
    void func_00170590(int buttons, int player, int c);
    void func_0016DEA0(int frames);
    void func_00165A10(float now);
    int func_0016C598(int value);
    void func_0016C6F0(struct cFont* font, const unsigned short* a, const unsigned short* b, const unsigned short* c, int d);
    void func_0016CB78();
    cFE3DObject* func_0016DD88(int id);
    void func_0016CC80();
    int func_0016DD60(int id);
    int func_0016DDD0(int id);
    void func_0016E990(int id, int value);
    void func_0016EA88(int id);
    void func_0016EAB8(int id);
    void func_0016EAE0(int id);
    void func_0016EB08(int id);
    void func_0016EB88(int id);
    void func_0016EBB8(int id);
    int func_0016EB38(int id);
    int func_0016F2A8(int index, int list);
    int* func_0016F1C8(int index, int list);
    int func_0016F348(int index);
    void func_0016F770(int id, float value);
    void func_0016F830(int id);
    void func_001707A8(int screen, int value);
    void func_00170990();
    void func_00170A10();
    void func_00170A48();
    void func_0016E858(int id, int value);
    void func_0016ECA0(int* list, int a, int b);
    void func_00170480(int character);
    int func_0016FF18(int number, int bits);
    int func_00170138(int bits);
    void func_0016CDA0(int list);
    void func_0016CE58(int list);
    void func_0016CCC0();
    void func_0016CD30();
    void func_0016CC30(int a, int value);
    void func_0016E9C0(int id, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
    void func_0016FF58();
    void func_0016FE18(int id, int list);
    void func_0016E340(int id, float scale);
    void func_0016E1D0(int id, float a, float b, float c);
    void func_0016E420(int id, float angle, const t4vect& axis);
    void func_0016F368(int id, float angle);
    void func_0016F448(int id, float from, float to);
    void func_0016F538(int id, const t4Vector& delta);
    void func_0016F5D8(int id, const t4Vector& delta);
    void func_0016F668(int id, const float* offset, int in);
    void func_0016F7A0(int id, const tFE3DColour& colour);
    void func_0016CF10(int index, int value);
    void func_0016E5B0(int id, int value);
    void func_0016DF00(int id, int* x, int* y);
    void func_0016DF48(int id, int* x, int* y, int* z);
    void func_0016DFA8(int id, t4vect& out);
    void func_0016DFF8(int id, int x, int y);
    void func_0016E048(int id, int x, int y, int z);
    void func_0016E0B8(int id, const t4vect& v);
    void func_0016E2F8(int id, const t4vect& v);
    void func_0016E100(int id);
    void func_0016E168(int id);
    void func_00170928();
    void func_0016EBE0(int* ids);
    void func_0016EC40(int* ids);
    int func_0016F0F8(int list);
    int* func_0016F230(int id, int list);
    unsigned short* func_001707C8(int id);
    void func_0016E7E0(float* x, float* y, float angle);
    void func_0016FD90(int id, int list);
    void func_0016F018(int value, int list);
    void func_0016EEC0(int value, int list);
    int func_00170168(int buttons, int held);
    void func_0016E8B0(int id, int value);
    void func_0016E920(int id, int value);
    int func_0016F160();
    void func_0016D5D0(const int* list, int x, int y, int width, int height, int dim, float scale, float lineHeight);
    void func_0016D9A8();
    void func_0016E5E0(int id, const t4Vector& position);
    void func_001701F0(int player);
};

// A menu item (vtable 0x2B1028, 6 slots, vtable pointer at 0x24, size 0x28; constructor 0x177810). The
// items with a value add members from 0x28 and are 0x38 bytes. Descriptive name.
class cFE3DWidget {
public:
    /* 0x00 */ const char* Unknown0; // the label
    /* 0x04 */ int Unknown4;
    /* 0x08 */ int Unknown8; // whether it can be selected
    /* 0x0C */ int UnknownC; // whether it is selected
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ cFE3DWidget* Unknown20; // the next item

    cFE3DWidget() {}
    cFE3DWidget(const char* label);
    cFE3DWidget(int id);
    virtual ~cFE3DWidget();
    virtual void func_00173140(int buttons); // input
    virtual void func_00173278(cFont* font, int x, int y, float scale); // draw
    virtual void func_00177720();            // update
    virtual void func_00177718();
    virtual void func_00177710();
    static void func_00173148(int x, int y, int width, int height); // no this: x is in a0
    void func_00177698(int value);
    int func_001776A0();
    void func_001776A8(int value);
    int func_001776B0();
    void func_001776B8(int value);
    int func_001776C0();
    int func_001776C8();
    void func_001776D0();
    void func_001776E0();
    void func_001776E8(int value);
    void func_001776F8(const char* value);
    void func_00177708(int value);
    void func_001730E0(int index);
    void func_00172DD0(cFont* font, int x, int y, const char* text, int align, float scale);
    void func_00172E10(cFont* font, int x, int y, const tARGB& colour, const char* text, int align, float scale);
    void func_00172EF0(cFont* font, int x, int y, const unsigned short* text, int align, float scale);
    void func_00172F30(cFont* font, int x, int y, const tARGB& colour, const unsigned short* text, int align,
                       float scale);
//@methods cFE3DWidget
};

// The other kinds of menu item: names describe what the members show (vtables 0x2B0F10, 0x2B0F48, 0x2B0F80,
// 0x2B0FB8 and 0x2B0FF0).
// (also a cFE3DListBase at 0x28: its secondary vtable is D_002B0F00)
class cFE3DListWidget : public cFE3DWidget, public cFE3DListBase {
public:
    /* 0x30 */ int Unknown30; // the number of line breaks in the text
    /* 0x34 */ int Unknown34;
    /* 0x38 */ const char* Unknown38; // the text shown
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    cFE3DListWidget() {}
    cFE3DListWidget(const char* label, const char* text, float a, float b);
    void func_001743E0();
    virtual ~cFE3DListWidget();
    virtual void func_00173140(int buttons);
    virtual void func_00173278(cFont* font, int x, int y, float scale);
//@methods cFE3DListWidget
};
class cFE3DNumberWidget : public cFE3DWidget {
public:
    /* 0x28 */ int Unknown28; // the number, as an int or a float
    /* 0x2C */ int* Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    virtual void func_00177720();
    virtual void func_00173140(int buttons);
    virtual void func_00173278(cFont* font, int x, int y, float scale);
    cFE3DNumberWidget(const char* label, int* value, int min, int* table);
    void func_00177280(int value);
    int func_00177288();
    void func_00177298(int value);
//@methods cFE3DNumberWidget
};
class cFE3DSliderWidget : public cFE3DWidget {
public:
    /* 0x28 */ int Unknown28; // the number, as an int or a float
    /* 0x2C */ int* Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ tFE3DColour Unknown48[4];
    /* 0x88 */ int Unknown88;
    cFE3DSliderWidget(const char* label, float* value, int a, int b, int c);

    virtual ~cFE3DSliderWidget();
    virtual void func_00173140(int buttons);
    virtual void func_00173278(cFont* font, int x, int y, float scale);
    virtual void func_00177720();
    void func_00173B30(const tFE3DColour* a, const tFE3DColour* b, const tFE3DColour* c, const tFE3DColour* d);
    virtual void func_00177718();
    virtual void func_00177710();
    float func_00177390();
    void func_001773A0(float value);
    void func_001773A8(int value);
    void func_001773B0(float value);
    void func_001773B8(float value);
//@methods cFE3DSliderWidget
};
class cFE3DTextWidget : public cFE3DWidget {
public:
    /* 0x28 */ int Unknown28; // the number, as an int or a float
    /* 0x2C */ int* Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    void func_00177458(int value);
    void func_00177460(int value);
    void func_00177468(int value);
    void func_00177470(int value);
    cFE3DTextWidget() {}
    cFE3DTextWidget(const char* label, int unknown34);
    virtual void func_00173278(cFont* font, int x, int y, float scale);
    cFE3DTextWidget(const char* label, const unsigned short* unknown30);
    cFE3DTextWidget(const char* label, const unsigned short* text, int* value);
//@methods cFE3DTextWidget
};
class cFE3DToggleWidget : public cFE3DWidget {
public:
    /* 0x28 */ int Unknown28; // the number, as an int or a float
    /* 0x2C */ int* Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    virtual void func_00173140(int buttons);
    virtual void func_00173278(cFont* font, int x, int y, float scale);
    virtual void func_00177720();
    cFE3DToggleWidget(const char* label, int* value, int min, int max);
    int func_00177590();
    void func_001775A0(int value);
//@methods cFE3DToggleWidget
};

// The screen with the rider beside the menu ("RANKING", vtable 0x2B15B0, 23 slots): the base of the character
// select, character customise and flipbook screens. Descriptive name.
class cFE3DRiderScreen : public cFE3DScreen {
public:
    /* 0xB50 */ int UnknownB50;
    /* 0xB54 */ cFE3DTextWidget UnknownB54;
    /* 0xB8C */ int UnknownB8C;
    /* 0xB90 */ cFE3DBoardObject* UnknownB90;
    cFE3DRiderScreen() {}
    cFE3DRiderScreen(struct tFE3DModule* module);
    void func_0017C308();
    virtual ~cFE3DRiderScreen();
    virtual void func_0017C4B8(int a, int b, int c);
    virtual void func_0017E8C0(int a, int b);
    virtual void func_0017C0E0();
    int func_0017E8B8();
    cFE3DBoardObject* func_0017E8C8();
    virtual void func_0016CF98(int arg);
//@methods cFE3DRiderScreen
};


// "FE3DStartScreen" (vtable 0x2B1080, size 0xB60; constructor 0x177940).
class cFE3DStartScreen : public cFE3DScreen {
public:
    /* 0xB50 */ cFE3DMCOverlay* UnknownB50;
    cFE3DStartScreen(struct tFE3DModule* module);
    virtual int func_0016DC60();
    virtual ~cFE3DStartScreen();
    virtual void func_0016CF98(int arg);
    virtual void func_00170A90();
    virtual void func_0016F8F8();
    virtual void func_0016CF38();
//@methods cFE3DStartScreen
};

// "FE3DModeScreen" (vtable 0x2B0980, size 0xB60; constructor 0x1720C0).
class cFE3DModeScreen : public cFE3DScreen {
public:
    virtual int func_0016DC60();
    /* 0xB50 */ tFE3DModule* UnknownB50;
    virtual void func_00170A90();
    virtual void func_00170AA0();
    cFE3DModeScreen(struct tFE3DModule* module);
    virtual ~cFE3DModeScreen();
//@methods cFE3DModeScreen
};

// "FE3DOptionScreen" (vtable 0x2B0D08, size 0xB70; constructor 0x172380).
class cFE3DOptionScreen : public cFE3DScreen {
public:
    virtual int func_0016DC60();
    virtual int func_00170AB8();
    int func_00172D48();
    virtual void func_0016CF38();
    virtual void func_0016CF98(int arg);
    virtual void func_00170A90();
    void func_00172550();
    void func_00172810();
    /* 0xB50 */ struct tFE3DModule* UnknownB50;
    /* 0xB54 */ int UnknownB54;
    /* 0xB58 */ int UnknownB58;
    /* 0xB5C */ int UnknownB5C;
    /* 0xB60 */ cFE3DPopup* UnknownB60; // the popup that is open
    /* 0xB64 */ char UnknownB64[0xC];

    cFE3DOptionScreen(struct tFE3DModule* module);
    virtual ~cFE3DOptionScreen();
    virtual int func_00170AD0();
    virtual void func_00170AA0();
//@methods cFE3DOptionScreen
};

// "cFE3DTrackSelectScreen" (vtable 0x2B1218, size 0xB90; constructor 0x177E90).
class cFE3DTrackSelectScreen : public cFE3DScreen {
public:
    /* 0xB50 */ tFE3DModule* UnknownB50;
    /* 0xB54 */ int UnknownB54; // set once the choice is made
    /* 0xB58 */ int UnknownB58; // the menu level before
    /* 0xB5C */ int UnknownB5C;
    /* 0xB60 */ int UnknownB60; // the rank objects are moved
    /* 0xB64 */ int UnknownB64;
    /* 0xB68 */ int UnknownB68; // the cursor in the list
    /* 0xB6C */ int UnknownB6C; // its length
    /* 0xB70 */ int* UnknownB70; // the list
    /* 0xB74 */ int UnknownB74; // where the list is drawn
    /* 0xB78 */ cFE3DWidget* UnknownB78[4];
    cFE3DTrackSelectScreen(struct tFE3DModule* module);
    virtual int func_00170AB8();
    virtual void func_00170AA0();
    virtual void func_00170A90();
    virtual int func_0016DC60();
    virtual void func_0016CF98(int arg);
    void func_00178190();
    void func_00178458();
    void func_001786E8();
    int func_00178BD0(int buttons);
    int func_00178D10(int buttons);
    virtual ~cFE3DTrackSelectScreen();
    void func_001787F0();
    virtual int func_00170AB0();
    virtual void func_0016F8F8();
//@methods cFE3DTrackSelectScreen
};

// "FE3DCharSelScreen" (vtable 0x2B08B0, size 0xBB0; constructor 0x171540).
class cFE3DCharSelScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int UnknownBA0;
    /* 0xBA4 */ cFE3DPopup* UnknownBA4;
    /* 0xBA8 */ int UnknownBA8;
    /* 0xBAC */ int UnknownBAC;

    cFE3DCharSelScreen(struct tFE3DModule* module);
    virtual int func_0016DC60();
    virtual void func_00170A90();
    virtual void func_0016F8F8();
    virtual void func_0016CF38();
    virtual void func_0016CF98(int arg);
    int func_00171770(int id);
    void func_00171688(int player, cFE3DBoardObject* board);
    virtual int func_00170AB0();
    virtual ~cFE3DCharSelScreen();
    virtual int func_00170AC8();
//@methods cFE3DCharSelScreen
};

// "FE3DCharCustScreen" (vtable 0x2B14B8, size 0xC10; constructor 0x17C8E0).
class cFE3DCharCustScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int UnknownBA0; // the player
    /* 0xBA4 */ int UnknownBA4;
    /* 0xBA8 */ int UnknownBA8;
    /* 0xBAC */ int UnknownBAC;
    /* 0xBB0 */ int UnknownBB0;
    /* 0xBB4 */ int UnknownBB4; // frame numbers, 0x18 after the current one
    /* 0xBB8 */ int UnknownBB8;
    /* 0xBBC */ int UnknownBBC;
    /* 0xBC0 */ int UnknownBC0;
    /* 0xBC4 */ int UnknownBC4;
    /* 0xBC8 */ cFE3DPopup* UnknownBC8;
    /* 0xBCC */ cFE3DMCOverlay* UnknownBCC;
    /* 0xBD0 */ int UnknownBD0;
    /* 0xBD4 */ cFE3DTextWidget UnknownBD4;

    virtual int func_00170AC8();
    virtual int func_00170AB8();
    virtual void func_00170A90();
    virtual int func_00170AB0();
    virtual void func_0016CF98(int arg);
    virtual void func_0016CF38();
    cFE3DCharCustScreen(struct tFE3DModule* module, int player);
    virtual int func_0016DC60();
    virtual int func_001709F8(int arg);
    virtual ~cFE3DCharCustScreen();
    void func_0017DEE0(const char* text, int right, int until, float x, float y, float width, float height);
    void func_0017E878();
    void func_0017E890();
    void func_0017D480();
    virtual void func_0017E8C0(int a, int b);
//@methods cFE3DCharCustScreen
};

// A player's tricks as bits, 31 to a word (descriptive names).
struct tFE3DTrickBits {
    char Unknown0[4];
    int Unknown4[2];
    int UnknownC[2];
    int isNew(int trick) const { return Unknown4[trick >= 31] >> (trick >= 31 ? trick - 30 : trick) & 1; }
    int isDone(int trick) const { return UnknownC[trick >= 31] >> (trick >= 31 ? trick - 30 : trick) & 1; }
};

// "FE3DCharFlipbookScreen" (vtable 0x2B2D38, size 0xCA0; constructor 0x17EC88).
class cFE3DCharFlipbookScreen : public cFE3DRiderScreen {
public:
    /* 0xBA0 */ int UnknownBA0;
    /* 0xBA4 */ int UnknownBA4;
    /* 0xBA8 */ int UnknownBA8;
    /* 0xBAC */ int UnknownBAC; // the first trick shown
    /* 0xBB0 */ int UnknownBB0;
    /* 0xBB4 */ int UnknownBB4; // how many tricks are completed
    /* 0xBB8 */ char UnknownBB8[0xC8];
    /* 0xC80 */ struct tFE3DTrickBits* UnknownC80;
    /* 0xC84 */ struct SHAPE* UnknownC84;
    /* 0xC88 */ int UnknownC88;
    /* 0xC8C */ int UnknownC8C;
    /* 0xC90 */ int UnknownC90; // a file being read
    /* 0xC94 */ int UnknownC94; // nonzero while it is
    /* 0xC98 */ char UnknownC98[0x8];

    cFE3DCharFlipbookScreen(struct tFE3DModule* module, int player);
    virtual int func_0016DC60();
    virtual void func_0016CF98(int arg);
    virtual int func_001709F8(int arg);
    virtual ~cFE3DCharFlipbookScreen();
    virtual void func_00170A90();
    void func_0017EF40();
    void func_0017F0F0();
    void func_0017EFC8();
    void func_0017F748();
    virtual int func_00170AB8();
    virtual int func_00170AB0();
    virtual void func_0016CF38();
    virtual void func_0017E8C0(int a, int b);
//@methods cFE3DCharFlipbookScreen
};

// "FE3DLoadScreen" (vtable 0x2B16D8, size 0xB50; constructor 0x17EA00).
class cFE3DLoadScreen : public cFE3DScreen {
public:
    virtual void func_0016CF98(int arg);
    virtual void func_00170A90();
    virtual int func_0016DC60();
    virtual void func_0016CF38();
    cFE3DLoadScreen(struct tFE3DModule* module);
    virtual ~cFE3DLoadScreen();
//@methods cFE3DLoadScreen
};

// The player screen (vtable D_002B2E08; constructor 0x180DF0, _Unknown/tu_00180DF0). Its name is one of the
// allocation names, FE3DPlayerScreen.
class cFE3DPlayerScreen : public cFE3DScreen {
public:
    /* 0xB50 */ tFE3DModule* UnknownB50;

    virtual int func_0016DC60();
    virtual void func_00170AA0() {}
    virtual void func_00170A90();
    cFE3DPlayerScreen(struct tFE3DModule* module);
    virtual ~cFE3DPlayerScreen();
//@methods cFE3DPlayerScreen
};

// A popup of menu items (vtable 0x2B0EC8, 6 slots, vtable pointer at 0x40; constructor 0x177108).
// Descriptive name.
class cFE3DPopup {
public:
    /* 0x00 */ int Unknown0; // the number of items
    /* 0x04 */ int Unknown4;
    /* 0x08 */ int Unknown8;
    /* 0x0C */ cFE3DWidget* UnknownC; // the first item
    /* 0x10 */ class cFE3DScreen* Unknown10; // the screen it is on
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ const char* Unknown38; // a text
    /* 0x3C */ int Unknown3C;

    cFE3DPopup() {}
    cFE3DPopup(class cFE3DScreen* screen, int unknown18);
    virtual ~cFE3DPopup();
    virtual int func_001746E0(int buttons); // input
    virtual void func_001748C0();            // update
    virtual void func_001748C8(int arg);     // draw
    virtual void func_001770A0();
    virtual int func_001746B0();             // the selected item's number
    void func_00177098(int value);
    void func_00177090(int value);
    void func_00177088(int value);
    void func_00177080(int value);
    void func_00177068(int a, int b, int c, int d);
    void func_00177050();
    void func_00177058();
    void func_00174C68(cFE3DWidget* item);
    void func_001743E0();
//@methods cFE3DPopup
};

// The options screen's popups (their allocation names, 0x172550; the save popup's name is descriptive).
class cFE3DAudioPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Unknown44;
    /* 0x07C */ cFE3DSliderWidget Unknown7C;
    /* 0x108 */ cFE3DSliderWidget Unknown108;
    /* 0x194 */ cFE3DSliderWidget Unknown194;
    /* 0x220 */ cFE3DSliderWidget Unknown220;
    /* 0x2AC */ cFE3DNumberWidget Unknown2AC;
    cFE3DAudioPopup(class cFE3DScreen* screen, const char* title);
    virtual ~cFE3DAudioPopup();
    virtual void func_001748C0();
    virtual void func_001748C8(int arg);
//@methods cFE3DAudioPopup
    virtual int func_001746E0(int buttons);
};
class cFE3DControllerPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Unknown44;
    /* 0x07C */ cFE3DToggleWidget Unknown7C;
    /* 0x0B4 */ cFE3DNumberWidget UnknownB4;
    /* 0x0EC */ cFE3DNumberWidget UnknownEC;
    cFE3DControllerPopup(class cFE3DScreen* screen, const unsigned short* title);
    virtual void func_001748C0();
    virtual int func_001746E0(int buttons);
    virtual void func_001748C8(int arg);
    virtual void func_001770A0();
//@methods cFE3DControllerPopup
    virtual ~cFE3DControllerPopup();
};
class cFE3DGamePopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DToggleWidget Unknown44;
    /* 0x07C */ cFE3DToggleWidget Unknown7C;
    /* 0x0B4 */ cFE3DToggleWidget UnknownB4;
    /* 0x0EC */ cFE3DToggleWidget UnknownEC;
    /* 0x124 */ cFE3DToggleWidget Unknown124;
    /* 0x15C */ cFE3DNumberWidget Unknown15C;
    /* 0x194 */ cFE3DSliderWidget Unknown194;
    cFE3DGamePopup(class cFE3DScreen* screen, const unsigned short* title);
    virtual ~cFE3DGamePopup();
    virtual void func_001748C0();
    virtual void func_001748C8(int arg);
    virtual int func_001746E0(int buttons);
//@methods cFE3DGamePopup
};
class cFE3DCreditsPopup : public cFE3DPopup {
public:
    /* 0x044 */ cFE3DListWidget Unknown44;
    cFE3DCreditsPopup(class cFE3DScreen* screen, const unsigned short* title, float a, float b);
    virtual int func_001746E0(int buttons);
    virtual void func_001748C0();
    virtual void func_001748C8(int arg);
    virtual void func_001770A0();
//@methods cFE3DCreditsPopup
    virtual ~cFE3DCreditsPopup();
};
// Popups whose real names aren't known.
class cFE3DPopup17A710 : public cFE3DPopup {
public:
    cFE3DPopup17A710(struct tFE3DModule* module, class cFE3DScreen* screen, int a, int b, int c, int d, int e);
    /* 0x44 */ float Unknown44[4]; // the four stats shown
    /* 0x54 */ float Unknown54[4];
    /* 0x64 */ float Unknown64;
    /* 0x68 */ cFE3DWidget* Unknown68[4];
    /* 0x78 */ cFE3DSliderWidget* Unknown78;
    /* 0x7C */ tFE3DModule* Unknown7C;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ int Unknown84; // where the slider is drawn
    /* 0x88 */ int Unknown88;
    virtual ~cFE3DPopup17A710();
    virtual void func_001748C8(int arg);
    void func_0017A9D0();
//@methods cFE3DPopup17A710
};
// The rider's details and the other popup of the character screen (named after their constructors).
class cFE3DPopup1799E0 : public cFE3DPopup {
public:
    /* 0x44 */ struct tFE3DModule* Unknown44;
    /* 0x48 */ cFE3DTextWidget Unknown48;
    /* 0x80 */ cFE3DTextWidget Unknown80;
    /* 0xB8 */ cFE3DTextWidget UnknownB8;
    /* 0xF0 */ cFE3DTextWidget UnknownF0;
    cFE3DPopup1799E0(struct tFE3DModule* module, class cFE3DScreen* screen);
    virtual ~cFE3DPopup1799E0();
    void func_00179C30();
//@methods cFE3DPopup1799E0
};
class cFE3DPopup17E728 : public cFE3DPopup {
public:
    /* 0x44 */ int Unknown44;
    /* 0x48 */ cFE3DTextWidget Unknown48;
    /* 0x80 */ cFE3DTextWidget Unknown80;
    /* 0xB8 */ cFE3DTextWidget UnknownB8;
    /* 0xF0 */ cFE3DTextWidget UnknownF0;
    virtual ~cFE3DPopup17E728();
//@methods cFE3DPopup17E728
};
class cFE3DPopup17E6A8 : public cFE3DPopup {
public:
    /* 0x044 */ struct tFE3DModule* Unknown44;
    /* 0x048 */ cFE3DTextWidget Unknown48;
    /* 0x080 */ cFE3DTextWidget Unknown80;
    /* 0x0B8 */ cFE3DTextWidget UnknownB8;
    /* 0x0F0 */ cFE3DTextWidget UnknownF0;
    /* 0x128 */ cFE3DTextWidget Unknown128;
    /* 0x160 */ char Unknown160[0x14];
    cFE3DPopup17E6A8(struct tFE3DModule* module, class cFE3DScreen* screen);
    virtual ~cFE3DPopup17E6A8();
    void func_0017A0A0();
//@methods cFE3DPopup17E6A8
};
class cFE3DSavePopup : public cFE3DPopup {
public:
    /* 0x44 */ struct tFE3DModule* Unknown44;
    /* 0x48 */ int* Unknown48; // set to 1 when something has been loaded
    /* 0x4C */ cFE3DTextWidget Unknown4C;
    /* 0x84 */ cFE3DTextWidget Unknown84;
    /* 0xBC */ cFE3DTextWidget UnknownBC;
    /* 0xF4 */ class cFE3DMCOverlay* UnknownF4; // the memory card screen while one is open

    cFE3DSavePopup(struct tFE3DModule* module, class cFE3DScreen* screen, const unsigned short* title, int* loaded);
    virtual int func_001746E0(int buttons);
    virtual void func_001748C0();
    virtual void func_001748C8(int arg);
    virtual int func_001746B0();
    virtual ~cFE3DSavePopup();
//@methods cFE3DSavePopup
};

#endif /* FE_FE3DSCREEN_H */
