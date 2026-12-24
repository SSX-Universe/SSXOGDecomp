#ifndef UNKNOWN_TU_00145CC8_H
#define UNKNOWN_TU_00145CC8_H

// The animation playback classes of _Unknown/tu_00145CC8 and _Unknown/tu_001493F0 (the real names aren't known).
// Only what decompiled code uses is declared; the offsets are this game's.

#pragma interface "tu_00145CC8.h"

#include "bxassert.h"
#include "memfill.h"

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
    /* 0x12 */ unsigned char Unknown12;
    /* 0x13 */ char Unknown13[0xD];
    /* 0x20 */ unsigned char Sounds[12]; // one for each of the flags 3 to 14
};

class cUnknownClip {
public:
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ tUnknownClipHeader* Unknown08;
};

// One set of 15 event flags.
struct tUnknownClipEvents {
    unsigned int Bit0 : 1;
    unsigned int Bit1 : 1;
    unsigned int Bit2 : 1;
    unsigned int Bit3 : 1;
    unsigned int Bit4 : 1;
    unsigned int Bit5 : 1;
    unsigned int Bit6 : 1;
    unsigned int Bit7 : 1;
    unsigned int Bit8 : 1;
    unsigned int Bit9 : 1;
    unsigned int Bit10 : 1;
    unsigned int Bit11 : 1;
    unsigned int Bit12 : 1;
    unsigned int Bit13 : 1;
    unsigned int Bit14 : 1;
    unsigned int Bit15 : 17;
};

// The two sets (cleared by 0x149258); bits 3 to 14 of the first play the clip's sounds.
struct tUnknownClipFlags {
    tUnknownClipEvents Set[2];

    void clear()
    {
        Set[0].Bit14 = 0;
        Set[1].Bit14 = 0;
        Set[0].Bit13 = 0;
        Set[1].Bit13 = 0;
        Set[0].Bit12 = 0;
        Set[1].Bit12 = 0;
        Set[0].Bit11 = 0;
        Set[1].Bit11 = 0;
        Set[0].Bit10 = 0;
        Set[1].Bit10 = 0;
        Set[0].Bit9 = 0;
        Set[1].Bit9 = 0;
        Set[0].Bit8 = 0;
        Set[1].Bit8 = 0;
        Set[0].Bit7 = 0;
        Set[1].Bit7 = 0;
        Set[0].Bit6 = 0;
        Set[1].Bit6 = 0;
        Set[0].Bit5 = 0;
        Set[1].Bit5 = 0;
        Set[0].Bit4 = 0;
        Set[1].Bit4 = 0;
        Set[0].Bit3 = 0;
        Set[1].Bit3 = 0;
        Set[0].Bit2 = 0;
        Set[1].Bit2 = 0;
        Set[0].Bit1 = 0;
        Set[1].Bit1 = 0;
        Set[0].Bit0 = 0;
        Set[1].Bit0 = 0;
    }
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

    void func_001479A0(int frames);
    const int* words() const { return reinterpret_cast<const int*>(&Flags); } // the flags as two words

    /* 0x000 */ char Unknown000[8];
    /* 0x008 */ float Unknown08;
    /* 0x00C */ float Unknown0C;
    /* 0x010 */ float Unknown10;
    /* 0x014 */ float Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ char Unknown1C;
    /* 0x020 */ int Unknown20;
    /* 0x024 */ int Unknown24;
    /* 0x028 */ int Unknown28;
    /* 0x02C */ int Unknown2C;
    /* 0x030 */ cUnknown149138* Unknown30;
    /* 0x034 */ cUnknown149138* Next;
    /* 0x038 */ char Unknown038[0x19C];
    /* 0x1D4 */ int Unknown1D4; // the start of the 0x4C bytes a replay keeps
    /* 0x1D8 */ int Unknown1D8;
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
    /* 0x214 */ tUnknownClipFlags Flags; // the events passed in the last step
    /* 0x21C */ int Unknown21C; // which of a state's variants was picked
    /* 0x220 */ cUnknownRider* Unknown220;
    /* 0x224 */ cUnknownClip* Unknown224[3];
    /* 0x230 */ unsigned short Unknown230[4]; // the clip code of each layer
    /* 0x238 */ cUnknownHandler* Unknown238;
    /* 0x23C */ cUnknownHandler* Unknown23C;
};

// The list of the clips a rider is playing: a ring of cUnknown149138 whose head is the node inside the list.
extern "C" void func_001EA570(void* out, const void* next, int count, float amount);

// The part of a state a replay keeps (from 0x1D4).
struct tUnknownClipStateRecord {
    int Size;
    int Marker;
    char Unknown08[0x44];
};

// The base class of the played clips that reads and writes its part of a replay.
class tUnknown1EAB58 {
public:
    void func_001EAB58(cBxReplayFrame* frame);
    void func_001EAB80(cBxReplayFrame* frame);
};

class cUnknown148998 {
public:
    cUnknown149138* func_00148998(int id);
    cUnknown149138* func_001489D8(int id);
    void func_00148760(float amount);
    void func_00148798(int value);
    void func_00148A38();
    void func_00148A70(int value);
    void func_00148AA8();
    void func_00148668(int frames);

    cUnknown149138* end() { return reinterpret_cast<cUnknown149138*>(&Unknown000[0x1D4]); }

    /* 0x000 */ char Unknown000[0x34];
    /* 0x034 */ cUnknown149138* Head;
};

struct tUnknownClipInfo {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ unsigned int Unknown0C;
    /* 0x10 */ char Unknown10[0x1C];
};

// An entry of the pool of 150 clip states (constructor 0x147610).
class cUnknown147658 {
public:
    cUnknown147658();
    void func_00147658(int index, int value);

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ tUnknownClipInfo* Unknown08;
    /* 0x0C */ int Unknown0C[8];
    /* 0x2C */ char Unknown2C[0x84]; // a frame's blended joints
    /* 0xB0 */ char UnknownB0[0xC]; // a frame's blended position
    /* 0xBC */ char* UnknownBC;
};

// A clip object of the other pool: only its second virtual is used (vtable pointer at 0x1D0).
class cUnknownClipObject {
public:
    char Unknown000[0x1D0];
    virtual void func_00();
    virtual void func_01();
};

// A stack of 150 free objects (vtable pointer at 0x8; the objects themselves at 0xC, in the derived classes).
class cUnknownPool {
public:
    cUnknownPool()
    {
        Items = 0;
        Top = 0;
    }

    void func_00146290();
    void func_00146348();
    void* func_00146398();
    void func_001463F8(void* item);
    void* func_00146418();
    void func_00146438(void* item);
    void* func_00146538();
    void func_00146558(void* item);

    /* 0x00 */ void** Items;
    /* 0x04 */ void** Top;
    virtual void init() = 0;
    virtual void* getItem(int index) = 0;
    virtual void purge() = 0;
    virtual void reset(void* item) = 0;
};

// The pool of clip states ("SkAnmPool").
class cUnknown149238 : public cUnknownPool {
public:
    cUnknown149238() { Objects = 0; }
    virtual void init();
    virtual void* getItem(int index);
    virtual void purge();
    virtual void reset(void* item);

    /* 0x0C */ cUnknown147658* Objects;
};

// The pool of the clips that are played ("BdrSeqPool"; 0x240 bytes each).
class cUnknown149218 : public cUnknownPool {
public:
    cUnknown149218() { Objects = 0; }
    virtual void init();
    virtual void* getItem(int index);
    virtual void purge();
    virtual void reset(void* item);

    /* 0x0C */ char* Objects;
};

// The big file the anim banks are loaded from: only what is used (vtable pointer at 0x10).
class cAsyncBigFile {
public:
    cAsyncBigFile();
    ~cAsyncBigFile();
    int func_002196A0(const char* name, int priority, int unknown, int flags);
    void func_002193F0(const char* path, int flags);
    void func_002193F8();
    void* func_00219AC0(int handle, int flags, const char* name);

    /* 0x00 */ int Unknown00;
    /* 0x04 */ char Unknown04[0xC];
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void release(int handle);
    virtual int isDone(int handle);
};

struct tUnknownAnimFile {
    /* 0x0 */ int Type;
    /* 0x4 */ int ClipOffset;
    /* 0x8 */ int DataOffset;
    /* 0xC */ unsigned short ClipCount;
};

// One of the 34 anim banks.
class tUnknownAnimEntry {
public:
    tUnknownAnimEntry()
    {
        File = 0;
        Clips = 0;
        Data = 0;
        Handle = -1;
    }
    ~tUnknownAnimEntry();
    char* func_001466F8(int index);
    void func_00146718(int index, cUnknown147658* state);
    void func_00146760(const char* name, int flags);
    void func_001467B0(tUnknownAnimFile* file);
    void func_001467E0();
    int func_00146828(cAsyncBigFile* archive);
    void func_001468D0(cAsyncBigFile* archive, const char* name, int priority);

    /* 0x0 */ tUnknownAnimFile* File;
    /* 0x4 */ tUnknownClipInfo* Clips;
    /* 0x8 */ char* Data;
    /* 0xC */ int Handle;
};

// The anim banks and the two pools (the object D_002795B8).
class cUnknown146910 {
public:
    cUnknown146910();
    ~cUnknown146910();
    int func_00146AC8(int index);
    int func_00146AF0(int index);
    void func_00146B60(int unused);
    void func_00146D08();
    void func_00146BF0();
    void func_00146C20();
    int func_00146C50();
    int func_00146D10();
    int func_00146DF0();
    int func_00146EC8();
    int func_00146FB0();
    void func_00147088();
    class cUnknown147658* func_001469B8(int bank, int clip);
    void func_001491B8(void* item);
    void func_001491C0(void* item);

    /* 0x000 */ tUnknownAnimEntry Entries[34];
    /* 0x220 */ cUnknown149238 PoolA;
    /* 0x230 */ cUnknown149218 PoolB;
    /* 0x240 */ int State;
    /* 0x244 */ cAsyncBigFile Archive;
    /* 0x258 */ int Loaded[34];
};

extern cUnknown146910 D_002795B8;
extern unsigned short D_00279920[][3]; // clip codes (by stance) for each of the player's clips
extern const char* D_00279898[];
extern "C" void* func_00237128(const char* name, int flags);

class cUnknown148BD8 {
public:
    void func_00148BD8(int first, int second);

    /* 0x000 */ char Unknown000[0x3A8];
    /* 0x3A8 */ int Unknown3A8;
    /* 0x3AC */ int Unknown3AC;
};

void func_00147138(void* self, int unknown);
float func_00147CE8(cUnknown149138* state);

#endif /* UNKNOWN_TU_00145CC8_H */
