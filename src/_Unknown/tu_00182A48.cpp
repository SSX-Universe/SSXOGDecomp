// cPS2Device (9-slot vtable 0x2B3358), the PS2 pad: SSX Tricky's _Unknown/tu_0017AD10. A member of cPadDevice
// that SSX Tricky's source has at offset n is at n - 4 here.
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "input/padcache.h"
#include "math/eamath.h"
#include "string.h"

extern int D_002852B8[16];          // the pad's bit for each of cPadDevice's button bits, -1 for none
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

INCLUDE_ASM("_Unknown/tu_00182A48", __10cPS2Deviceiiii);
#ifdef SKIP_ASM
// 95.7%: the stores of 1 (0x44 and 0x7C) and of the two 32768.0f come out in another order.
cPS2Device::cPS2Device(int port, int slot, int a, int b)
{
    ASSERT((reinterpret_cast<int>(PadDMABuf) & 0x3F) == 0);
    Port = port;
    Slot = slot;
    Unknown54 = a;
    Unknown58 = b;
    Unknown14 = 32768.0f;
    Unknown04 = 0;
    MotorsChanged = 1;
    Unknown40 = 0;
    Unknown44 = 1;
    Unknown48 = 0;
    Unknown4C = 0;
    Unknown50 = 0;
    State = 0;
    Unknown60 = 0;
    SmallMotorFrames = -1;
    LargeMotorFrames = -1;
    Unknown0C = 0;
    Unknown08 = 0;
    Unknown10 = 32768.0f;
    Unknown2C = -1;
    Unknown28 = 0;
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", _$_10cPS2Device);
#ifdef SKIP_ASM
cPS2Device::~cPS2Device()
{
    func_00246D48(Port, Slot);
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", GetInputBufferSize__10cPS2Device);
#ifdef SKIP_ASM
int cPS2Device::GetInputBufferSize()
{
    return 0x2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", PadReadImpl__10cPS2DevicePv);
#ifdef SKIP_ASM
// 93.5%: retail loads the read bytes and stores them in another order (and the jump table is not paired).
// Steps the pad's set-up once and, when it is ready, reads the pad (if a buffer is given) and runs the motors.
void cPS2Device::PadReadImpl(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    unsigned char data[32];
    int read = 0;
    if (State == 0) {
        int result = func_00246BF0(Port, Slot, PadDMABuf);
        if (result == 1) {
            State = result;
            Unknown40 = 0;
        }
    }
    int state = func_00246ED0(Port, Slot);
    if (state == 0) {
        Unknown40 = 0;
        State = 1;
    }
    switch (State) {
    case 1:
        if (state == 6) {
            Unknown48 = 0;
            Unknown4C = 0;
            Unknown50 = 0;
            int id = func_002472B0(Port, Slot, 1, 0);
            if (id != 0) {
                switch (func_002472B0(Port, Slot, 2, 0)) {
                case 0:
                    if (id == 4) {
                        State = 10;
                    }
                    break;
                case 4:
                    State = 2;
                    break;
                case 7:
                    Unknown4C = 1;
                    State = 2;
                    break;
                }
            }
        }
        break;
    case 2:
        if (Unknown4C != Unknown54 && (Unknown58 || !Unknown40)) {
            int lock = 2;
            if (Unknown58) {
                lock = 3;
            }
            int mode = 0;
            if (Unknown54) {
                mode = 1;
            }
            if (func_002473B8(Port, Slot, mode, lock) == 1) {
                State = 3;
            }
        } else if (Unknown4C) {
            State = 4;
        } else {
            State = 7;
        }
        break;
    case 3:
        if (func_00246ED0(Port, Slot) != 5) {
            State = 1;
        }
        break;
    case 4:
        if (func_002476F0(Port, Slot) == 1) {
            State = 5;
        } else {
            State = 10;
        }
        break;
    case 5:
        if (func_00247720(Port, Slot) == 1) {
            Unknown60 = 0;
            State = 6;
        }
        break;
    case 6: {
        int result = func_00247038(Port, Slot);
        if (result == 1) {
            State = 5;
        } else if (result == 0) {
            if (++Unknown60 >= 5) {
                Unknown48 = 1;
                State = 7;
            }
        } else {
            Unknown60 = 0;
        }
        break;
    }
    case 7:
        if (func_002470D8(Port, Slot, -1, 0) != 0) {
            State = 8;
        } else {
            State = 10;
        }
        break;
    case 8:
        if (func_00247500(Port, Slot, D_002C4D88) == 1) {
            Unknown60 = 0;
            State = 9;
        }
        break;
    case 9: {
        int result = func_00247038(Port, Slot);
        if (result == 1) {
            State = 8;
        } else if (result == 0) {
            if (++Unknown60 >= 5) {
                Unknown50 = 1;
                State = 10;
            }
        } else {
            Unknown60 = 0;
        }
        break;
    }
    case 10:
        if (func_00246E40(Port, Slot, data) == 0 || data[0] != 0) {
            State = 1;
            Unknown40 = 1;
        } else {
            Unknown40 = 0;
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
            input->HasSticks = Unknown4C;
            if (Unknown48) {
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
            if (Unknown40) {
                input->Connected = 1;
            }
        }
    }

    if (State == 10) {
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

INCLUDE_ASM("_Unknown/tu_00182A48", Read__10cPS2DevicePv);
#ifdef SKIP_ASM
void cPS2Device::Read(void* buffer)
{
    PadReadImpl(buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", ConvertToBxFormat__10cPS2DevicePv);
#ifdef SKIP_ASM
// Turns a frame of input into cPadDevice's button bits and stick positions.
void cPS2Device::ConvertToBxFormat(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    Unknown04 = input->Connected;
    if (Unknown04) {
        Unknown08 = Unknown0C;
        Unknown0C = 0;
        for (int i = 0; i < 16; i++) {
            if (D_002852B8[i] >= 0 && (input->Buttons & D_002852B8[i])) {
                Unknown0C |= 1 << i;
            }
        }
        MEM_copy(Buttons, input->Pressures, sizeof(Buttons));
        if (input->HasSticks) {
            Unknown18 = (input->LeftX - 127.5f) / 127.5f;
            Unknown1C = (input->LeftY - 127.5f) / 127.5f;
            Unknown20 = (input->RightX - 127.5f) / 127.5f;
            Unknown24 = (input->RightY - 127.5f) / 127.5f;
            Unknown10 = (Unknown0C & 8) ? -1.0f : (Unknown0C & 4) ? 1.0f : 0.0f;
            Unknown14 = (Unknown0C & 1) ? -1.0f : (Unknown0C & 2) ? 1.0f : 0.0f;
            if (Unknown18 < -0.5f) {
                Unknown0C |= 0x100000;
            }
            if (Unknown18 > 0.5f) {
                Unknown0C |= 0x80000;
            }
            if (Unknown1C < -0.5f) {
                Unknown0C |= 0x20000;
            }
            if (Unknown1C > 0.5f) {
                Unknown0C |= 0x40000;
            }
            if (Unknown20 < -0.5f) {
                Unknown0C |= 0x1000000;
            }
            if (Unknown20 > 0.5f) {
                Unknown0C |= 0x800000;
            }
            if (Unknown24 < -0.5f) {
                Unknown0C |= 0x200000;
            }
            if (Unknown24 > 0.5f) {
                Unknown0C |= 0x400000;
            }
        } else {
            Unknown18 = 0.0f;
            Unknown1C = 0.0f;
            Unknown20 = 0.0f;
            Unknown24 = 0.0f;
            Unknown10 = (Unknown0C & 8) ? -1.0f : (Unknown0C & 4) ? 1.0f : 0.0f;
            Unknown14 = (Unknown0C & 1) ? -1.0f : (Unknown0C & 2) ? 1.0f : 0.0f;
        }
        func_00182798();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182868__10cPS2Deviceii);
#ifdef SKIP_ASM
void cPS2Device::func_00182868(int on, int frames)
{
    if (Unknown44) {
        MotorsChanged = 1;
        SmallMotorFrames = frames;
        SmallMotor = on;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182870__10cPS2Deviceif);
#ifdef SKIP_ASM
void cPS2Device::func_00182870(int frames, float strength)
{
    if (Unknown44) {
        ASSERT(strength >= 0.0f && strength <= 1.0f);
        MotorsChanged = 1;
        LargeMotorFrames = frames;
        LargeMotor = (int)(strength * 255.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182890__10cPS2Devicei);
#ifdef SKIP_ASM
void cPS2Device::func_00182890(int on)
{
    if (Unknown44 != on) {
        Unknown44 = on;
        MotorsChanged = 1;
        LargeMotor = 0;
        SmallMotor = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182878__10cPS2Devicei);
#ifdef SKIP_ASM
int cPS2Device::func_00182878(int button)
{
    int ok = 0;
    if (Unknown48 && (unsigned int)button < 14 && button != 7) {
        ok = button != 8;
    }
    return ok;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182880__10cPS2Devicei);
#ifdef SKIP_ASM
float cPS2Device::func_00182880(int button)
{
    ASSERT(func_00182878(button));
    return Buttons[button] / 255.0f;
}
#endif
