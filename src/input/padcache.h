// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

struct tPadDeviceState;

// A pad as the menu system reads it. The vtable pointer sits at 0x38 (GCC 2.x layout). Virtuals are in the order
// of the retail vtable; slots 8-10 are pure here and filled in by cPS2Device (cPS2Device::GetInputBufferSize,
// ::Read, ::ConvertToBxFormat in the upstream names). Only the members used by decompiled code are declared.
class cPadDevice {
public:
    cPadDevice();
    virtual ~cPadDevice();
    virtual int func_0017AA68(int button); // whether a button reports pressure
    int func_00182878(int button); // this game
    virtual float func_0017AA70(int button); // how hard a button is pressed (0 to 1)
    float func_00182880(int button); // this game
    virtual void func_0017AA58(int on, int frames); // runs the small motor
    void func_00182868(int on, int frames); // this game
    virtual void func_0017AA60(int frames, float strength); // runs the large motor
    void func_00182870(int frames, float strength); // this game
    virtual void func_0017AA90(int on); // turns the motors on or off
    void func_00182890(int on); // this game
    // This game has no slots for SSX Tricky's func_0017AA88 and func_0017AA80 (save and load the state).
    virtual int GetInputBufferSize() = 0;
    virtual void Read(void* buffer) = 0;
    virtual void ConvertToBxFormat(void* buffer) = 0;

    void func_0017A958();
    void func_00182798(); // this game
    void func_0017AA98(int value);
    void func_0017AAA0();
    void func_00182898(); // this game
    void func_0017AAB8(int mask);
    void func_001828B0(int mask); // this game
    void func_0017AAD0();
    void func_001828C8(); // this game
    int func_0017AAD8();
    int func_001828D0(); // this game
    float func_0017AAE0();
    float func_001828D8(); // this game
    float func_0017AAE8();
    float func_001828E0(); // this game
    float func_0017AAF0();
    float func_001828E8(); // this game
    float func_0017AAF8();
    float func_001828F0(); // this game
    float func_0017AB00();
    float func_001828F8(); // this game
    float func_0017AB08();
    float func_00182900(); // this game
    int func_0017AB10();
    int func_00182908(); // this game
    int func_0017AB28();
    int func_00182920(); // this game
    int func_0017AB40();
    int func_00182938(); // this game
    int func_0017AB48();
    int func_00182940(); // this game
    int func_0017AB50();
    int func_00182948(); // this game

    // This game (checked by cMenuSys::func_0018E9A0 and func_0018E9E0 only): the button mask is at 0x0C and the
    // key at 0x28, four bytes lower than in Tricky (0x10, 0x2C). Which of Tricky's first four members this game
    // lacks is not known; Tricky's Unknown0C is the one left out here, and the rest is Tricky's order, unchecked.
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C; // the buttons held (Tricky: Unknown10)
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ int Unknown28; // the key (Tricky: Unknown2C)
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ // vtable pointer
};

// The pad state that cPS2Device's slots 6 and 7 save to and load from a buffer (members 0x0C-0x28 of cPadDevice).
struct tPadDeviceState {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
};

// Descriptive name: one frame of a PS2 pad's input as the pad cache stores it. Size 0x2C (GetInputBufferSize).
struct tPS2PadInput {
    /* 0x00 */ unsigned char Pressures[0x10]; // one byte per button, in the order of cPadDevice's button bits
    /* 0x10 */ int Connected;
    /* 0x14 */ int HasSticks;
    /* 0x18 */ unsigned short Buttons; // the pad's own button bits, set when pressed
    /* 0x1C */ int LeftX;
    /* 0x20 */ int LeftY;
    /* 0x24 */ int RightX;
    /* 0x28 */ int RightY;
};

// The PS2 pad (size 0x1C0). Declared for the pad cache's constructor and the slots decompiled so far.
class cPS2Device : public cPadDevice {
public:
    cPS2Device(int port, int slot, int a, int b);
    virtual ~cPS2Device();
    virtual int func_0017AA68(int button);
    virtual float func_0017AA70(int button);
    virtual void func_0017AA58(int on, int frames);
    virtual void func_0017AA60(int frames, float strength);
    virtual void func_0017AA90(int on);
    void func_0017AA88(tPadDeviceState* out);
    void func_0017AA80(tPadDeviceState* in);
    virtual int GetInputBufferSize();
    virtual void Read(void* buffer);
    virtual void ConvertToBxFormat(void* buffer);

    void PadReadImpl(void* buffer);

    /* 0x3C */ int Port;
    /* 0x40 */ int Slot;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48; // 1 after construction; the motor setters do nothing while it is 0
    /* 0x4C */ int Unknown4C; // the buttons report pressure
    /* 0x50 */ int Unknown50; // a DualShock 2
    /* 0x54 */ int Unknown54; // the motors are set up
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int State; // descriptive name: the setup state machine's state (0 = port closed)
    /* 0x64 */ int Unknown64; // reads since the last request was done
    /* 0x68 */ unsigned char Buttons[0x10]; // descriptive name: one byte per button
    /* 0x78 */ unsigned char SmallMotor; // descriptive name
    /* 0x79 */ unsigned char LargeMotor; // descriptive name
    /* 0x7A */ char Unknown7A[6];
    /* 0x80 */ int MotorsChanged; // descriptive name: the motor bytes need sending to the pad
    /* 0x84 */ int SmallMotorFrames; // descriptive name: frames the small motor runs for (-1 forever)
    /* 0x88 */ int LargeMotorFrames; // descriptive name
    /* 0x8C */ char Unknown8C[0xC0 - 0x8C];
    /* 0xC0 */ char PadDMABuf[0x100]; // SSX 3 name: libpad's buffer for the port
    char Unknown1BC[4]; // this game: the object is 0x1C0 bytes
};

// Buffers pad input between frames. Only the members used by decompiled code are declared.
class cPadCache {
public:
    void init(); // SSX 3 name
    void purge();
    void func_0017A658();
    void ReadPads();
    void ReadPads(int read); // this game
    int GetInputs();
    cPadDevice* GetPad(int pad);
    int func_00182690(int* pad);
    int func_0017A898(int pad);
    int func_001826E0(int pad); // this game
    void func_0017A8B0();
    void func_001826F8(); // this game

    /* 0x00 */ char* Buffer;
    /* 0x04 */ int InputSize; // bytes of one frame, summed over the pads
    /* 0x08 */ unsigned int NumFrames;
    /* 0x0C */ int CacheReadPos; // SSX 3 names; frame numbers in Buffer
    // volatile as in SSX 3: ReadPads advances it in the timer thread (the vblank interrupt signals
    // cPS2ExecutionMan::_timerThreadFunc, which runs cAppMan::OnVBlankEnd, ReadPads' only caller) while the main
    // thread compares it with CacheReadPos.
    /* 0x10 */ volatile int CacheWritePos;
    /* 0x14 */ int NumPads;
    /* 0x18 */ cPadDevice* Pads[4];
};

#endif /* INPUT_PADCACHE_H */
