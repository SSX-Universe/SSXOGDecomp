// cPS2Device (9-slot vtable 0x2B3358), the PS2 pad: SSX Tricky's _Unknown/tu_0017AD10. A member of cPadDevice
// that SSX Tricky's source has at offset n is at n - 4 here.
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "input/padcache.h"
#include "math/eamath.h"
#include "string.h"

extern int kPadButtonMasks[16];          // the pad's bit for each of cPadDevice's button bits, -1 for none
extern unsigned char D_002C4D88[6]; // the order of the motor bytes

// The pad library (unnamed here; the comments give the names SSX Tricky's calls suggest).
extern "C" {
int func_00246BF0(int port, int slot, void* buffer);    // scePadPortOpen
int func_00246D48(int port, int slot);                  // scePadPortClose
int func_00246E40(int port, int slot, unsigned char* data); // scePadRead
int func_00246ED0(int port, int slot);                  // scePadGetState
int func_00247038(int port, int slot);                  // scePadGetReqState
int func_002470D8(int port, int slot, int act, int term); // scePadInfoAct
int func_002472B0(int port, int slot, int term, int offset); // scePadInfoMode
int func_002473B8(int port, int slot, int mode, int lock); // scePadSetMainMode
int func_00247468(int port, int slot, const unsigned char* data); // scePadSetActDirect
int func_00247500(int port, int slot, const unsigned char* data); // scePadSetActAlign
int func_002476F0(int port, int slot);                  // scePadInfoPressMode
int func_00247720(int port, int slot);                  // scePadEnterPressMode
}
#endif

INCLUDE_ASM("input/ps2pad", __10cPS2Deviceiiii);
#ifdef SKIP_ASM
// 95.7%: the stores of 1 (0x44 and 0x7C) and of the two 32768.0f come out in another order.
cPS2Device::cPS2Device(int port, int slot, int a, int b)
{
    ASSERT((reinterpret_cast<int>(PadDMABuf) & 0x3F) == 0);
    Port = port;
    Slot = slot;
    WantAnalog = a;
    LockMode = b;
    DirectionY = 32768.0f;
    Connected = 0;
    MotorsChanged = 1;
    Reconnecting = 0;
    MotorsOn = 1;
    HasPressure = 0;
    IsDualShock2 = 0;
    MotorsReady = 0;
    State = kPadSetup_Closed;
    ReadsSinceRequest = 0;
    SmallMotorFrames = -1;
    LargeMotorFrames = -1;
    Buttons = 0;
    LastButtons = 0;
    DirectionX = 32768.0f;
    HeldKey = -1;
    Key = 0;
    RepeatCount = 0;
}
#endif

INCLUDE_ASM("input/ps2pad", _$_10cPS2Device);
#ifdef SKIP_ASM
cPS2Device::~cPS2Device()
{
    func_00246D48(Port, Slot);
}
#endif

INCLUDE_ASM("input/ps2pad", GetInputBufferSize__10cPS2Device);
#ifdef SKIP_ASM
int cPS2Device::GetInputBufferSize()
{
    return 0x2C;
}
#endif

INCLUDE_ASM("input/ps2pad", PadReadImpl__10cPS2DevicePv);
#ifdef SKIP_ASM
// 93.5%: retail loads the read bytes and stores them in another order (and the jump table is not paired).
// Steps the pad's set-up once and, when it is ready, reads the pad (if a buffer is given) and runs the motors.
void cPS2Device::PadReadImpl(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    unsigned char data[32];
    int read = 0;
    if (State == kPadSetup_Closed) {
        int result = func_00246BF0(Port, Slot, PadDMABuf);
        if (result == 1) {
            State = result;
            Reconnecting = 0;
        }
    }
    int state = func_00246ED0(Port, Slot);
    if (state == 0) {
        Reconnecting = 0;
        State = kPadSetup_FindMode;
    }
    switch (State) {
    case kPadSetup_FindMode:
        if (state == 6) {
            HasPressure = 0;
            IsDualShock2 = 0;
            MotorsReady = 0;
            int id = func_002472B0(Port, Slot, 1, 0);
            if (id != 0) {
                switch (func_002472B0(Port, Slot, 2, 0)) {
                case 0:
                    if (id == 4) {
                        State = kPadSetup_Ready;
                    }
                    break;
                case 4:
                    State = kPadSetup_SetMode;
                    break;
                case 7:
                    IsDualShock2 = 1;
                    State = kPadSetup_SetMode;
                    break;
                }
            }
        }
        break;
    case kPadSetup_SetMode:
        if (IsDualShock2 != WantAnalog && (LockMode || !Reconnecting)) {
            int lock = 2;
            if (LockMode) {
                lock = 3;
            }
            int mode = 0;
            if (WantAnalog) {
                mode = 1;
            }
            if (func_002473B8(Port, Slot, mode, lock) == 1) {
                State = kPadSetup_WaitMode;
            }
        } else if (IsDualShock2) {
            State = kPadSetup_CheckPressure;
        } else {
            State = kPadSetup_CheckMotors;
        }
        break;
    case kPadSetup_WaitMode:
        if (func_00246ED0(Port, Slot) != 5) {
            State = kPadSetup_FindMode;
        }
        break;
    case kPadSetup_CheckPressure:
        if (func_002476F0(Port, Slot) == 1) {
            State = kPadSetup_SetPressure;
        } else {
            State = 10;
        }
        break;
    case kPadSetup_SetPressure:
        if (func_00247720(Port, Slot) == 1) {
            ReadsSinceRequest = 0;
            State = kPadSetup_WaitPressure;
        }
        break;
    case kPadSetup_WaitPressure: {
        int result = func_00247038(Port, Slot);
        if (result == 1) {
            State = kPadSetup_SetPressure;
        } else if (result == 0) {
            if (++ReadsSinceRequest >= 5) {
                HasPressure = 1;
                State = kPadSetup_CheckMotors;
            }
        } else {
            ReadsSinceRequest = 0;
        }
        break;
    }
    case kPadSetup_CheckMotors:
        if (func_002470D8(Port, Slot, -1, 0) != 0) {
            State = kPadSetup_SetMotors;
        } else {
            State = kPadSetup_Ready;
        }
        break;
    case kPadSetup_SetMotors:
        if (func_00247500(Port, Slot, D_002C4D88) == 1) {
            ReadsSinceRequest = 0;
            State = kPadSetup_WaitMotors;
        }
        break;
    case kPadSetup_WaitMotors: {
        int result = func_00247038(Port, Slot);
        if (result == 1) {
            State = kPadSetup_SetMotors;
        } else if (result == 0) {
            if (++ReadsSinceRequest >= 5) {
                MotorsReady = 1;
                State = kPadSetup_Ready;
            }
        } else {
            ReadsSinceRequest = 0;
        }
        break;
    }
    case kPadSetup_Ready:
        if (func_00246E40(Port, Slot, data) == 0 || data[0] != 0) {
            State = kPadSetup_FindMode;
            Reconnecting = 1;
        } else {
            Reconnecting = 0;
            read = 1;
        }
        break;
    }

    if (input) {
        if (read) {
            input->Connected = 1;
            input->Buttons = ~((data[2] << 8) | data[3]);
            input->RightX = data[4];
            input->RightY = data[5];
            input->LeftX = data[6];
            input->LeftY = data[7];
            input->HasSticks = IsDualShock2;
            if (HasPressure) {
                input->Pressures[0] = data[10];
                input->Pressures[1] = data[11];
                input->Pressures[2] = data[8];
                input->Pressures[3] = data[9];
                input->Pressures[4] = data[15];
                input->Pressures[5] = data[12];
                input->Pressures[6] = data[13];
                input->Pressures[9] = data[16];
                input->Pressures[10] = data[17];
                input->Pressures[11] = data[14];
                input->Pressures[12] = data[18];
                input->Pressures[13] = data[19];
                input->Pressures[7] = 0;
                input->Pressures[8] = 0;
                input->Pressures[14] = 0;
                input->Pressures[15] = 0;
            } else {
                MEM_fill(input->Pressures, 0, sizeof(input->Pressures));
            }
        } else {
            MEM_fill(input, 0, sizeof(tPS2PadInput));
            if (Reconnecting) {
                input->Connected = 1;
            }
        }
    }

    if (State == kPadSetup_Ready) {
        if (SmallMotorFrames > 0) {
            SmallMotorFrames--;
        } else if (SmallMotorFrames == 0) {
            SmallMotorFrames = -1;
            MotorsChanged = 1;
            SmallMotor = 0;
        }
        if (LargeMotorFrames > 0) {
            LargeMotorFrames--;
        } else if (LargeMotorFrames == 0) {
            LargeMotorFrames = -1;
            MotorsChanged = 1;
            LargeMotor = 0;
        }
    } else {
        LargeMotor = 0;
        SmallMotor = 0;
        LargeMotorFrames = -1;
        SmallMotorFrames = -1;
    }
    if (MotorsChanged) {
        func_00247468(Port, Slot, &SmallMotor);
        MotorsChanged = 0;
    }
}
#endif

INCLUDE_ASM("input/ps2pad", Read__10cPS2DevicePv);
#ifdef SKIP_ASM
void cPS2Device::Read(void* buffer)
{
    PadReadImpl(buffer);
}
#endif

INCLUDE_ASM("input/ps2pad", ConvertToBxFormat__10cPS2DevicePv);
#ifdef SKIP_ASM
// Turns a frame of input into cPadDevice's button bits and stick positions.
void cPS2Device::ConvertToBxFormat(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    Connected = input->Connected;
    if (Connected) {
        LastButtons = Buttons;
        Buttons = 0;
        for (int i = 0; i < 16; i++) {
            if (kPadButtonMasks[i] >= 0 && (input->Buttons & kPadButtonMasks[i])) {
                Buttons |= 1 << i;
            }
        }
        MEM_copy(Pressures, input->Pressures, sizeof(Pressures));
        if (input->HasSticks) {
            LeftStickX = (input->LeftX - 127.5f) / 127.5f;
            LeftStickY = (input->LeftY - 127.5f) / 127.5f;
            RightStickX = (input->RightX - 127.5f) / 127.5f;
            RightStickY = (input->RightY - 127.5f) / 127.5f;
            DirectionX = (Buttons & 8) ? -1.0f : (Buttons & 4) ? 1.0f : 0.0f;
            DirectionY = (Buttons & 1) ? -1.0f : (Buttons & 2) ? 1.0f : 0.0f;
            if (LeftStickX < -0.5f) {
                Buttons |= 0x100000;
            }
            if (LeftStickX > 0.5f) {
                Buttons |= 0x80000;
            }
            if (LeftStickY < -0.5f) {
                Buttons |= 0x20000;
            }
            if (LeftStickY > 0.5f) {
                Buttons |= 0x40000;
            }
            if (RightStickX < -0.5f) {
                Buttons |= 0x1000000;
            }
            if (RightStickX > 0.5f) {
                Buttons |= 0x800000;
            }
            if (RightStickY < -0.5f) {
                Buttons |= 0x200000;
            }
            if (RightStickY > 0.5f) {
                Buttons |= 0x400000;
            }
        } else {
            LeftStickX = 0.0f;
            LeftStickY = 0.0f;
            RightStickX = 0.0f;
            RightStickY = 0.0f;
            DirectionX = (Buttons & 8) ? -1.0f : (Buttons & 4) ? 1.0f : 0.0f;
            DirectionY = (Buttons & 1) ? -1.0f : (Buttons & 2) ? 1.0f : 0.0f;
        }
        updateKey();
    }
}
#endif

INCLUDE_ASM("input/ps2pad", setSmallMotor__10cPS2Deviceii);
#ifdef SKIP_ASM
void cPS2Device::setSmallMotor(int on, int frames)
{
    if (MotorsOn) {
        MotorsChanged = 1;
        SmallMotorFrames = frames;
        SmallMotor = on;
    }
}
#endif

INCLUDE_ASM("input/ps2pad", setLargeMotor__10cPS2Deviceif);
#ifdef SKIP_ASM
void cPS2Device::setLargeMotor(int frames, float strength)
{
    if (MotorsOn) {
        ASSERT(strength >= 0.0f && strength <= 1.0f);
        MotorsChanged = 1;
        LargeMotorFrames = frames;
        LargeMotor = (int)(strength * 255.0f);
    }
}
#endif

INCLUDE_ASM("input/ps2pad", setMotorsOn__10cPS2Devicei);
#ifdef SKIP_ASM
void cPS2Device::setMotorsOn(int on)
{
    if (MotorsOn != on) {
        MotorsOn = on;
        MotorsChanged = 1;
        LargeMotor = 0;
        SmallMotor = 0;
    }
}
#endif

INCLUDE_ASM("input/ps2pad", hasPressure__10cPS2Devicei);
#ifdef SKIP_ASM
int cPS2Device::hasPressure(int button)
{
    int ok = 0;
    if (HasPressure && (unsigned int)button < 14 && button != 7) {
        ok = button != 8;
    }
    return ok;
}
#endif

INCLUDE_ASM("input/ps2pad", getPressure__10cPS2Devicei);
#ifdef SKIP_ASM
float cPS2Device::getPressure(int button)
{
    ASSERT(hasPressure(button));
    return Pressures[button] / 255.0f;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int kPadButtonMasks[16] = {
    0x1000, 0x4000, 0x2000, 0x8000, 0x80, 0x10, 0x20, 0x800, 0x100, 4, 8, 0x40, 1, 2, 0x200, 0x400,
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
unsigned char D_002C4D88[6] = {0, 1, 0xFF, 0xFF, 0xFF, 0xFF};
#endif
