// cPS2Device (9-slot vtable 0x2B3358), the PS2 pad: SSX Tricky's _Unknown/tu_0017AD10. A member of cPadDevice
// that SSX Tricky's source has at offset n is at n - 4 here.
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "input/padcache.h"
#include "math/eamath.h"
#include "string.h"

extern int kPadButtonMasks[16];          // the pad's bit for each of cPadDevice's button bits, -1 for none
extern unsigned char kPadMotorOrder[6]; // the order of the motor bytes

// The pad library (unnamed here; the comments give the names SSX Tricky's calls suggest).
extern "C" {
int scePadPortOpen(int port, int slot, void* buffer);
int scePadPortClose(int port, int slot);
int scePadRead(int port, int slot, unsigned char* data);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoAct(int port, int slot, int act, int term);
int scePadInfoMode(int port, int slot, int term, int offset);
int scePadSetMainMode(int port, int slot, int mode, int lock);
int scePadSetActDirect(int port, int slot, const unsigned char* data);
int scePadSetActAlign(int port, int slot, const unsigned char* data);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
}
#endif

INCLUDE_ASM("input/ps2pad", __10cPS2Deviceiiii);
#ifdef SKIP_ASM
cPS2Device::cPS2Device(int port, int slot, int wantAnalog, int lockMode)
{
    ASSERT((reinterpret_cast<int>(PadDMABuf) & 0x3F) == 0);
    Port = port;
    Slot = slot;
    WantAnalog = wantAnalog;
    LockMode = lockMode;
    Connected = 0;
    Reconnecting = 0;
    MotorsOn = 1;
    MotorsChanged = 1;
    HasPressure = kFalse;
    IsDualShock2 = kFalse;
    MotorsReady = 0;
    State = kPadSetup_Closed;
    ReadsSinceRequest = 0;
    SmallMotorFrames = -1;
    LargeMotorFrames = -1;
    Buttons = 0;
    LastButtons = 0;
    DirectionX = 32768.0f;
    DirectionY = 32768.0f;
    HeldKey = -1;
    Key = 0;
    RepeatCount = 0;
}
#endif

INCLUDE_ASM("input/ps2pad", _$_10cPS2Device);
#ifdef SKIP_ASM
cPS2Device::~cPS2Device()
{
    scePadPortClose(Port, Slot);
}
#endif

INCLUDE_ASM("input/ps2pad", GetInputBufferSize__10cPS2Device);
#ifdef SKIP_ASM
int cPS2Device::GetInputBufferSize()
{
    return sizeof(tPS2PadInput);
}
#endif

INCLUDE_ASM("input/ps2pad", PadReadImpl__10cPS2DevicePv);
#ifdef SKIP_ASM
// Steps the pad's set-up once and, when it is ready, reads the pad (if a buffer is given) and runs the motors.
void cPS2Device::PadReadImpl(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    unsigned char data[32];
    int read = 0;
    if (State == kPadSetup_Closed) {
        int result = scePadPortOpen(Port, Slot, PadDMABuf);
        if (result == 1) {
            State = result;
            Reconnecting = 0;
        }
    }
    int state = scePadGetState(Port, Slot);
    if (state == 0) {
        Reconnecting = 0;
        State = kPadSetup_FindMode;
    }
    switch (State) {
    case kPadSetup_FindMode:
        if (state == 6) {
            HasPressure = kFalse;
            IsDualShock2 = kFalse;
            MotorsReady = 0;
            int id = scePadInfoMode(Port, Slot, 1, 0);
            if (id != 0) {
                switch (scePadInfoMode(Port, Slot, 2, 0)) {
                case 0:
                    if (id == 4) {
                        State = kPadSetup_Ready;
                    }
                    break;
                case 4:
                    State = kPadSetup_SetMode;
                    break;
                case 7:
                    IsDualShock2 = kTrue;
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
            if (scePadSetMainMode(Port, Slot, mode, lock) == 1) {
                State = kPadSetup_WaitMode;
            }
        } else if (IsDualShock2) {
            State = kPadSetup_CheckPressure;
        } else {
            State = kPadSetup_CheckMotors;
        }
        break;
    case kPadSetup_WaitMode:
        if (scePadGetState(Port, Slot) != 5) {
            State = kPadSetup_FindMode;
        }
        break;
    case kPadSetup_CheckPressure:
        if (scePadInfoPressMode(Port, Slot) == 1) {
            State = kPadSetup_SetPressure;
        } else {
            State = kPadSetup_Ready;
        }
        break;
    case kPadSetup_SetPressure:
        if (scePadEnterPressMode(Port, Slot) == 1) {
            ReadsSinceRequest = 0;
            State = kPadSetup_WaitPressure;
        }
        break;
    case kPadSetup_WaitPressure: {
        int result = scePadGetReqState(Port, Slot);
        if (result == 1) {
            State = kPadSetup_SetPressure;
        } else if (result == 0) {
            if (++ReadsSinceRequest >= 5) {
                HasPressure = kTrue;
                State = kPadSetup_CheckMotors;
            }
        } else {
            ReadsSinceRequest = 0;
        }
        break;
    }
    case kPadSetup_CheckMotors:
        if (scePadInfoAct(Port, Slot, -1, 0) != 0) {
            State = kPadSetup_SetMotors;
        } else {
            State = kPadSetup_Ready;
        }
        break;
    case kPadSetup_SetMotors:
        if (scePadSetActAlign(Port, Slot, kPadMotorOrder) == 1) {
            ReadsSinceRequest = 0;
            State = kPadSetup_WaitMotors;
        }
        break;
    case kPadSetup_WaitMotors: {
        int result = scePadGetReqState(Port, Slot);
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
        if (scePadRead(Port, Slot, data) == 0 || data[0] != 0) {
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
            input->Connected = kTrue;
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
                input->Connected = kTrue;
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
        scePadSetActDirect(Port, Slot, &SmallMotor);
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
            DirectionX = (Buttons & PAD_DPAD_LEFT) ? -1.0f : (Buttons & PAD_DPAD_RIGHT) ? 1.0f : 0.0f;
            DirectionY = (Buttons & PAD_DPAD_UP) ? -1.0f : (Buttons & PAD_DPAD_DOWN) ? 1.0f : 0.0f;
            if (LeftStickX < -0.5f) {
                Buttons |= PAD_LJOY_LEFT;
            }
            if (LeftStickX > 0.5f) {
                Buttons |= PAD_LJOY_RIGHT;
            }
            if (LeftStickY < -0.5f) {
                Buttons |= PAD_LJOY_UP;
            }
            if (LeftStickY > 0.5f) {
                Buttons |= PAD_LJOY_DOWN;
            }
            if (RightStickX < -0.5f) {
                Buttons |= PAD_RJOY_LEFT;
            }
            if (RightStickX > 0.5f) {
                Buttons |= PAD_RJOY_RIGHT;
            }
            if (RightStickY < -0.5f) {
                Buttons |= PAD_RJOY_UP;
            }
            if (RightStickY > 0.5f) {
                Buttons |= PAD_RJOY_DOWN;
            }
        } else {
            LeftStickX = 0.0f;
            LeftStickY = 0.0f;
            RightStickX = 0.0f;
            RightStickY = 0.0f;
            DirectionX = (Buttons & PAD_DPAD_LEFT) ? -1.0f : (Buttons & PAD_DPAD_RIGHT) ? 1.0f : 0.0f;
            DirectionY = (Buttons & PAD_DPAD_UP) ? -1.0f : (Buttons & PAD_DPAD_DOWN) ? 1.0f : 0.0f;
        }
        updateKey();
    }
}
#endif

INCLUDE_ASM("input/ps2pad", setSmallMotor__10cPS2Deviceii);
#ifdef SKIP_ASM
// Runs the small motor for some frames, or for ever (-1).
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
// Runs the large motor for some frames, or for ever (-1), at a strength from 0 to 1.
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
// Allows the motors to run or not; stops them when that changes.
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
// Whether the pad says how hard this button is pressed: every one but start and select.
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
// How hard a button is pressed, from 0 to 1.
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
unsigned char kPadMotorOrder[6] = {0, 1, 0xFF, 0xFF, 0xFF, 0xFF};
#endif
