// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum tPadSetup {
    kPadSetup_Closed = 0,
    kPadSetup_FindMode = 1,
    kPadSetup_SetMode = 2,
    kPadSetup_WaitMode = 3,
    kPadSetup_CheckPressure = 4,
    kPadSetup_SetPressure = 5,
    kPadSetup_WaitPressure = 6,
    kPadSetup_CheckMotors = 7,
    kPadSetup_SetMotors = 8,
    kPadSetup_WaitMotors = 9,
    kPadSetup_Ready = 10,
};

struct tPadDeviceState;

// A pad as the menu system reads it. The vtable pointer sits at 0x38 (GCC 2.x layout). Virtuals are in the order
// of the retail vtable; slots 8-10 are pure here and filled in by cPS2Device (cPS2Device::GetInputBufferSize,
// ::Read, ::ConvertToBxFormat in the upstream names). Only the members used by decompiled code are declared.
class cPadDevice {
public:
    cPadDevice();
    virtual ~cPadDevice();
    virtual int hasPressure(int button); // whether a button reports pressure
    virtual float getPressure(int button); // how hard a button is pressed (0 to 1)
    virtual void func_0017AA58(int on, int frames); // runs the small motor
    void setSmallMotor(int on, int frames); // this game
    virtual void func_0017AA60(int frames, float strength); // runs the large motor
    void setLargeMotor(int frames, float strength); // this game
    virtual void setMotorsOn(int on); // turns the motors on or off
    // This game has no slots for SSX Tricky's func_0017AA88 and func_0017AA80 (save and load the state).
    virtual int GetInputBufferSize() = 0;
    virtual void Read(void* buffer) = 0;
    virtual void ConvertToBxFormat(void* buffer) = 0;

    void func_0017A958();
    void updateKey(); // this game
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

    // This game (checked by cMenuSys::isKey and func_0018E9E0 only): the button mask is at 0x0C and the
    // key at 0x28, four bytes lower than in Tricky (0x10, 0x2C). Which of Tricky's first four members this game
    // lacks is not known; Tricky's Buttons is the one left out here, and the rest is Tricky's order, unchecked.
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Connected; // descriptive name
    /* 0x08 */ int LastButtons; // descriptive name
    /* 0x0C */ int Buttons; // the buttons held (Tricky: DirectionX)
    /* 0x10 */ float DirectionX;
    /* 0x14 */ float DirectionY;
    /* 0x18 */ float LeftStickX;
    /* 0x1C */ float LeftStickY;
    /* 0x20 */ float RightStickX;
    /* 0x24 */ float RightStickY;
    /* 0x28 */ int Key; // the key (Tricky: HeldKey)
    /* 0x2C */ int HeldKey;
    /* 0x30 */ int RepeatCount;
    /* 0x34 */ // vtable pointer
};

// The pad state that cPS2Device's slots 6 and 7 save to and load from a buffer (members 0x0C-0x28 of cPadDevice).
struct tPadDeviceState {
    /* 0x00 */ int LastButtons;
    /* 0x04 */ int Buttons;
    /* 0x08 */ float DirectionX;
    /* 0x0C */ float DirectionY;
    /* 0x10 */ float LeftStickX;
    /* 0x14 */ float LeftStickY;
    /* 0x18 */ float RightStickX;
    /* 0x1C */ float RightStickY;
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
    virtual int hasPressure(int button);
    virtual float getPressure(int button);
    virtual void func_0017AA58(int on, int frames);
    void setSmallMotor(int on, int frames); // this game's body of the override above
    virtual void func_0017AA60(int frames, float strength);
    void setLargeMotor(int frames, float strength); // this game's body of the override above
    virtual void setMotorsOn(int on);
    virtual int GetInputBufferSize();
    virtual void Read(void* buffer);
    virtual void ConvertToBxFormat(void* buffer);

    void PadReadImpl(void* buffer);

    /* 0x38 */ int Port;
    /* 0x3C */ int Slot;
    /* 0x40 */ int Reconnecting; // descriptive name
    /* 0x44 */ int MotorsOn; // 1 after construction; the motor setters do nothing while it is 0
    /* 0x48 */ int HasPressure; // the buttons report pressure
    /* 0x4C */ int IsDualShock2; // a DualShock 2
    /* 0x50 */ int MotorsReady; // the motors are set up
    /* 0x54 */ int WantAnalog;
    /* 0x58 */ int LockMode;
    /* 0x5C */ int State; // descriptive name: the setup state machine's state (0 = port closed)
    /* 0x60 */ int ReadsSinceRequest; // reads since the last request was done
    /* 0x64 */ unsigned char Pressures[0x10]; // descriptive name: one byte per button
    /* 0x74 */ unsigned char SmallMotor; // descriptive name
    /* 0x75 */ unsigned char LargeMotor; // descriptive name
    /* 0x76 */ char Unknown76[6];
    /* 0x7C */ int MotorsChanged; // descriptive name: the motor bytes need sending to the pad
    /* 0x80 */ int SmallMotorFrames; // descriptive name: frames the small motor runs for (-1 forever)
    /* 0x84 */ int LargeMotorFrames; // descriptive name
    /* 0x88 */ char Unknown88[0xC0 - 0x88];
    /* 0xC0 */ char PadDMABuf[0x100]; // SSX 3 name: libpad's buffer for the port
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
    int getKey(int pad); // this game
    void func_0017A8B0();
    void clearAllVibrations(); // this game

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
