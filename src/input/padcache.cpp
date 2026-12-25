#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "input/padcache.h"
#include "realmem.h"
#endif

// Pad button masks to the key they type, plain and with a shoulder button held (0x3600).
struct tPadKey {
    int Mask;
    int Key;
    int ShiftKey;
};

extern const tPadKey kPadKeys[14];

// Frees a block from the memory pool (unnamed).

INCLUDE_ASM("input/padcache", init__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::init()
{
    NumPads = 0;
    Pads[NumPads] = new ("PS2joypad0", 0x40) cPS2Device(0, 0, 1, 1);
    NumPads++;
    Pads[NumPads] = new ("PS2joypad1", 0x40) cPS2Device(1, 0, 1, 1);
    NumPads++;
    NumFrames = 8;
    InputSize = 0;
    for (int i = 0; i < NumPads; i++) {
        InputSize += Pads[i]->GetInputBufferSize();
    }
    Buffer = new ("InputCache", 0) char[InputSize * NumFrames];
    CacheReadPos = 0;
    CacheWritePos = 0;
}
#endif

INCLUDE_ASM("input/padcache", purge__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::purge()
{
    for (int i = 0; i < NumPads; i++) {
        delete Pads[i];
    }
    NumPads = 0;
    if (Buffer) {
        delete[] Buffer;
    }
    Buffer = 0;
}
#endif

INCLUDE_ASM("input/padcache", ReadPads__9cPadCachei);
#ifdef SKIP_ASM
// read: whether to store the pads' state (this game only).
void cPadCache::ReadPads(int read)
{
    if (read) {
        int i = 0;
        char* buffer = Buffer + CacheWritePos * InputSize;
        for (; i < NumPads; i++) {
            Pads[i]->Read(buffer);
            buffer += Pads[i]->GetInputBufferSize();
        }
        ASSERT(buffer - Buffer - CacheWritePos * InputSize == InputSize);
        CacheWritePos = (CacheWritePos + 1) % NumFrames;
    } else {
        for (int i = 0; i < NumPads; i++) {
            Pads[i]->Read(0);
        }
    }
}
#endif

INCLUDE_ASM("input/padcache", GetInputs__9cPadCache);
#ifdef SKIP_ASM
int cPadCache::GetInputs()
{
    if (CacheReadPos == CacheWritePos) {
        return 0;
    }
    int i = 0;
    char* buffer = Buffer + CacheReadPos * InputSize;
    for (; i < NumPads; i++) {
        Pads[i]->ConvertToBxFormat(buffer);
        buffer += Pads[i]->GetInputBufferSize();
    }
    ASSERT(buffer - Buffer - CacheReadPos * InputSize == InputSize);
    CacheReadPos = (CacheReadPos + 1) % NumFrames;
    return 1;
}
#endif

INCLUDE_ASM("input/padcache", GetPad__9cPadCachei);
#ifdef SKIP_ASM
cPadDevice* cPadCache::GetPad(int pad)
{
    ASSERT(pad >= 0 && pad < NumPads);
    return Pads[pad];
}
#endif

INCLUDE_ASM("input/padcache", func_00182690__9cPadCachePi);
#ifdef SKIP_ASM
int cPadCache::func_00182690(int* pad)
{
    for (int i = 0; i < NumPads; i++) {
        int key = Pads[i]->Key;
        if (key) {
            if (pad) {
                *pad = i;
            }
            return key;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("input/padcache", getKey__9cPadCachei);
#ifdef SKIP_ASM
int cPadCache::getKey(int pad)
{
    return Pads[pad]->Key;
}
#endif

INCLUDE_ASM("input/padcache", clearAllVibrations__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::clearAllVibrations()
{
    for (int i = 0; i < NumPads; i++) {
        Pads[i]->func_0017AA58(0, -1);
        Pads[i]->func_0017AA60(-1, 0.0f);
    }
}
#endif

INCLUDE_ASM("input/padcache", updateKey__10cPadDevice);
#ifdef SKIP_ASM
// Turns the pressed buttons into a key, with auto-repeat while it is held.
void cPadDevice::updateKey()
{
    int buttons = Buttons;
    int key = 0;

    int i = 0;
    do {
        if (buttons & kPadKeys[i].Mask) {
            key = (buttons & 0x3600) ? kPadKeys[i].ShiftKey : kPadKeys[i].Key;
            break;
        }
        i++;
    } while (i < 14);

    Key = 0;
    if (key && HeldKey == key) {
        RepeatCount++;
        if (RepeatCount >= 11) {
            Key = key;
            RepeatCount = 0;
        }
        return;
    }
    HeldKey = key;
    RepeatCount = -28;
    Key = key;
}
#endif

INCLUDE_ASM("input/padcache", __10cPadDevice);
#ifdef SKIP_ASM
cPadDevice::cPadDevice()
{
    LeftStickX = 0.0f;
    LeftStickY = 0.0f;
    RightStickX = 0.0f;
    RightStickY = 0.0f;
}
#endif

INCLUDE_ASM("input/padcache", setSmallMotor__10cPadDeviceii);
#ifdef SKIP_ASM
void cPadDevice::setSmallMotor(int on, int frames)
{
}
#endif

INCLUDE_ASM("input/padcache", setLargeMotor__10cPadDeviceif);
#ifdef SKIP_ASM
void cPadDevice::setLargeMotor(int frames, float strength)
{
}
#endif

INCLUDE_ASM("input/padcache", hasPressure__10cPadDevicei);
#ifdef SKIP_ASM
int cPadDevice::hasPressure(int button)
{
    return 0;
}
#endif

INCLUDE_ASM("input/padcache", getPressure__10cPadDevicei);
#ifdef SKIP_ASM
float cPadDevice::getPressure(int button)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("input/padcache", setMotorsOn__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::setMotorsOn(int on)
{
}
#endif

INCLUDE_ASM("input/padcache", func_00182898__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::func_00182898()
{
    Key = 0;
    LastButtons |= Buttons;
}
#endif

INCLUDE_ASM("input/padcache", func_001828B0__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::func_001828B0(int mask)
{
    LastButtons |= Buttons & mask;
}
#endif

INCLUDE_ASM("input/padcache", func_001828C8__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::func_001828C8()
{
    Key = 0;
}
#endif

INCLUDE_ASM("input/padcache", func_001828D0__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_001828D0()
{
    return Key;
}
#endif

INCLUDE_ASM("input/padcache", func_001828D8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828D8()
{
    return RightStickY;
}
#endif

INCLUDE_ASM("input/padcache", func_001828E0__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828E0()
{
    return RightStickX;
}
#endif

INCLUDE_ASM("input/padcache", func_001828E8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828E8()
{
    return LeftStickY;
}
#endif

INCLUDE_ASM("input/padcache", func_001828F0__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828F0()
{
    return LeftStickX;
}
#endif

INCLUDE_ASM("input/padcache", func_001828F8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828F8()
{
    return DirectionY;
}
#endif

INCLUDE_ASM("input/padcache", func_00182900__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_00182900()
{
    return DirectionX;
}
#endif

INCLUDE_ASM("input/padcache", func_00182908__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182908()
{
    return ~Buttons & LastButtons;
}
#endif

INCLUDE_ASM("input/padcache", func_00182920__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182920()
{
    return Buttons & ~LastButtons;
}
#endif

INCLUDE_ASM("input/padcache", func_00182938__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182938()
{
    return Buttons;
}
#endif

INCLUDE_ASM("input/padcache", func_00182940__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182940()
{
    return Connected;
}
#endif

INCLUDE_ASM("input/padcache", func_00182948__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182948()
{
    return Unknown00;
}
#endif

INCLUDE_ASM("input/padcache", _$_10cPadDevice);
#ifdef SKIP_ASM
cPadDevice::~cPadDevice()
{
}
#endif


INCLUDE_ASM("input/padcache", func_00182978__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00182978(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif


INCLUDE_ASM("input/padcache", func_001829E0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001829E0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
const tPadKey kPadKeys[14] = {
    { 0x100, 27, 27 }, { 0x80, 13, 13 }, { 0x10, 97, 65 }, { 0x20, 98, 66 }, { 0x40, 99, 67 }, { 0x800, 100, 68 },
    { 0x100008, 19200, 18176 }, { 0x80004, 19712, 20224 }, { 0x40002, 20480, 20736 }, { 0x20001, 18432, 18688 },
    { 0x400, 114, 114 }, { 0x2000, 82, 82 }, { 0x200, 108, 108 }, { 0x1000, 76, 76 },
};

cPadCache D_00285290 = { 0 };
#endif
