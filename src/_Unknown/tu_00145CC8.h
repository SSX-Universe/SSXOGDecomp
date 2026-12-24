#ifndef UNKNOWN_TU_00145CC8_H
#define UNKNOWN_TU_00145CC8_H

// The animation playback classes of _Unknown/tu_00145CC8 and _Unknown/tu_001493F0 (the real names aren't known).
// Only what decompiled code uses is declared; the offsets are this game's.

class cUnknownHandler;
class cUnknownRider;
class cBxReplayFrame;

// What a clip's header word holds: bits 7 to 14 are the number of frames.
struct tUnknownClipHeader {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ unsigned int Unknown0C0 : 7;
    /* 0x0D */ unsigned int Count : 8;
    /* 0x0E */ unsigned int Unknown0C15 : 17;
    /* 0x10 */ unsigned char Unknown10;
    /* 0x11 */ unsigned char Unknown11;
};

class cUnknownClip {
public:
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ tUnknownClipHeader* Unknown08;
};

// A clip being played (constructor 0x149138, vtable pointer at 0x1D0). The members up to 0x1D0 are those of the
// unsplit base classes (tUnknown1EAAF0, tUnknown1EAC20).
class cUnknown149138 {
public:
    int func_00148E18();
    int func_00148E28();
    int func_00148E38();
    int func_00148E48();
    int func_00148E58();
    int func_00148E68();
    int func_00148E78();
    int func_00148E88();
    int func_00148E98();
    int func_00148EA8();
    int func_00148EB8();
    int func_00148EC8();
    int func_00148ED8();
    int func_00148EE8();
    int func_00148EF8();
    int func_00148F08();
    int func_00148F18();
    int func_00148F28();
    int func_00148F38();
    int func_00148F48();
    int func_00148F58();
    int func_00148F68();
    int func_00148F78();
    int func_00148F88();
    int func_00148F98();
    int func_00148FA8();
    int func_00148FB8();
    int func_00148FC8();
    int func_00148FD8();
    int func_00148FE8();
    void func_00148DB0(int value);
    void func_00148DB8();
    bool func_00148DC8();
    void func_00148DD8(int value);
    int func_00148DE0();
    int func_00148DE8();
    void func_00148DF0(int value);
    void func_00148DF8();
    void func_00148E00();
    int func_00148E10();
    void func_00148FF8(int value);
    int func_00149000();
    void func_00149008(int index, float value);
    float func_00149018(int index);
    void func_00149028(int index, float value);
    float func_00149058(int index);
    void func_00149068(int value);
    int func_00149070();
    void func_00149078(int value);
    int func_00149080();
    void func_00149088(int value);
    int func_00149090();
    void func_00149098(int index, cUnknownClip* clip);
    cUnknownClip* func_001490B0(int index);
    cUnknownClip* func_001490C0(int index);
    cUnknownRider* func_00149128();
    void func_00149130(cUnknownRider* rider);
    void func_00148D30(cUnknownHandler* handler);
    void func_00148D38(cUnknownHandler* handler);
    bool func_00148D88();
    bool func_00148D40();
    void func_00147CC8();

    /* 0x000 */ char Unknown000[0x10];
    /* 0x010 */ float Unknown10;
    /* 0x014 */ float Unknown14;
    /* 0x018 */ char Unknown018[0x10];
    /* 0x028 */ int Unknown28;
    /* 0x02C */ char Unknown02C[4];
    /* 0x030 */ cUnknown149138* Unknown30;
    /* 0x034 */ cUnknown149138* Next;
    /* 0x038 */ char Unknown038[0x1A4];
    /* 0x1DC */ int Unknown1DC; // the clip's id
    /* 0x1E0 */ int Unknown1E0;
    /* 0x1E4 */ int Unknown1E4;
    /* 0x1E8 */ float Unknown1E8[3];
    /* 0x1F4 */ float Unknown1F4[3];
    /* 0x200 */ int Unknown200;
    /* 0x204 */ int Unknown204;
    /* 0x208 */ int Unknown208;
    /* 0x20C */ int Unknown20C;
    /* 0x210 */ int Unknown210;
    /* 0x214 */ int Unknown214;
    /* 0x218 */ int Unknown218;
    /* 0x21C */ char Unknown21C[4];
    /* 0x220 */ cUnknownRider* Unknown220;
    /* 0x224 */ cUnknownClip* Unknown224[3];
    /* 0x230 */ char Unknown230[8];
    /* 0x238 */ cUnknownHandler* Unknown238;
    /* 0x23C */ cUnknownHandler* Unknown23C;
};

// The list of the clips a rider is playing: a ring of cUnknown149138 whose head is the node inside the list.
class cUnknown148998 {
public:
    cUnknown149138* func_00148998(int id);
    cUnknown149138* func_001489D8(int id);
    void func_00148760(float amount);
    void func_00148798(int value);
    void func_00148A38();
    void func_00148A70(int value);
    void func_00148AA8();

    cUnknown149138* end() { return reinterpret_cast<cUnknown149138*>(&Unknown000[0x1D4]); }

    /* 0x000 */ char Unknown000[0x34];
    /* 0x034 */ cUnknown149138* Head;
};

// A stack of free items (constructors 0x149218 and 0x149238; vtable pointer at 0x8).
class cUnknownPool {
public:
    void* func_00146398();
    void func_001463F8(void* item);
    void* func_00146418();
    void func_00146438(void* item);
    void* func_00146538();
    void func_00146558(void* item);

    /* 0x00 */ void** Items;
    /* 0x04 */ void** Top;
    /* 0x08 */ // vtable pointer
    char Unknown08[8];
};

// The two pools of the object at D_002795B8.
class cUnknownPools {
public:
    void func_001491B8(void* item);
    void func_001491C0(void* item);

    /* 0x000 */ char Unknown000[0x220];
    /* 0x220 */ cUnknownPool Unknown220;
    /* 0x230 */ cUnknownPool Unknown230;
};

class cUnknown147658 {
public:
    void func_00147658(int index, int value);

    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C[8];
};

class cUnknown148BD8 {
public:
    void func_00148BD8(int first, int second);

    /* 0x000 */ char Unknown000[0x3A8];
    /* 0x3A8 */ int Unknown3A8;
    /* 0x3AC */ int Unknown3AC;
};

void func_00147138(void* self, int unknown);

#endif /* UNKNOWN_TU_00145CC8_H */
