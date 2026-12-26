#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "input/padcache.h"
#include "realmem.h"
#endif

// Pad button masks to the key they type, plain and with a shoulder button held.
struct tPadKey {
    int Mask;
    int Key;
    int ShiftKey;
};

extern const tPadKey kPadKeys[14];

// Frees a block from the memory pool (unnamed).

INCLUDE_ASM("input/padcache", init__9cPadCache);
#ifdef SKIP_ASM
// Makes the two pads and a ring of eight frames of their input.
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
// Frees the pads and the ring.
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
// Takes the oldest frame of input from the ring into the pads; 0 if none is waiting.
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

INCLUDE_ASM("input/padcache", findKey__9cPadCachePi);
#ifdef SKIP_ASM
// The first key that any pad typed, or 0; pad gets which one it was.
int cPadCache::findKey(int* pad)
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
// Stops the motors of every pad.
void cPadCache::clearAllVibrations()
{
    for (int i = 0; i < NumPads; i++) {
        Pads[i]->setSmallMotor(0, -1);
        Pads[i]->setLargeMotor(-1, 0.0f);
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
            key = (buttons & PAD_SHOULDERS) ? kPadKeys[i].ShiftKey : kPadKeys[i].Key;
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

INCLUDE_ASM("input/padcache", clearPressed__10cPadDevice);
#ifdef SKIP_ASM
// Forgets the key, and counts every button that is down as already seen.
void cPadDevice::clearPressed()
{
    Key = 0;
    LastButtons |= Buttons;
}
#endif

INCLUDE_ASM("input/padcache", clearPressedButtons__10cPadDevicei);
#ifdef SKIP_ASM
// Counts those of the buttons in mask that are down as already seen.
void cPadDevice::clearPressedButtons(int mask)
{
    LastButtons |= Buttons & mask;
}
#endif

INCLUDE_ASM("input/padcache", clearKey__10cPadDevice);
#ifdef SKIP_ASM
// Forgets the key.
void cPadDevice::clearKey()
{
    Key = 0;
}
#endif

INCLUDE_ASM("input/padcache", getKey__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getKey()
{
    return Key;
}
#endif

INCLUDE_ASM("input/padcache", getRightStickY__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getRightStickY()
{
    return RightStickY;
}
#endif

INCLUDE_ASM("input/padcache", getRightStickX__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getRightStickX()
{
    return RightStickX;
}
#endif

INCLUDE_ASM("input/padcache", getLeftStickY__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getLeftStickY()
{
    return LeftStickY;
}
#endif

INCLUDE_ASM("input/padcache", getLeftStickX__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getLeftStickX()
{
    return LeftStickX;
}
#endif

INCLUDE_ASM("input/padcache", getDirectionY__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getDirectionY()
{
    return DirectionY;
}
#endif

INCLUDE_ASM("input/padcache", getDirectionX__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getDirectionX()
{
    return DirectionX;
}
#endif

INCLUDE_ASM("input/padcache", getReleased__10cPadDevice);
#ifdef SKIP_ASM
// The buttons let go since the last frame.
int cPadDevice::getReleased()
{
    return ~Buttons & LastButtons;
}
#endif

INCLUDE_ASM("input/padcache", getPressed__10cPadDevice);
#ifdef SKIP_ASM
// The buttons that went down since the last frame.
int cPadDevice::getPressed()
{
    return Buttons & ~LastButtons;
}
#endif

INCLUDE_ASM("input/padcache", getHeld__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getHeld()
{
    return Buttons;
}
#endif

INCLUDE_ASM("input/padcache", isConnected__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::isConnected()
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


INCLUDE_ASM("input/padcache", padCacheFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void padCacheFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif


INCLUDE_ASM("input/padcache", padCacheFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void padCacheFreeArray(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The keys are a PC keyboard's: letters, and the codes of its arrow keys; with a shoulder button they are the capitals, and
// Home, End, Page Down and Page Up (tMenuKeys in util/menu.h names those that the menus use).
const tPadKey kPadKeys[14] = {
    { PAD_SELECT, 0x1B, 0x1B },
    { PAD_START, 0x0D, 0x0D },
    { PAD_SQUARE, 'a', 'A' },
    { PAD_TRIANGLE, 'b', 'B' },
    { PAD_CIRCLE, 'c', 'C' },
    { PAD_X, 'd', 'D' },
    { PAD_LEFT, 0x4B00, 0x4700 },
    { PAD_RIGHT, 0x4D00, 0x4F00 },
    { PAD_DOWN, 0x5000, 0x5100 },
    { PAD_UP, 0x4800, 0x4900 },
    { PAD_RSHIFT, 'r', 'r' },
    { PAD_RSHIFT2, 'R', 'R' },
    { PAD_LSHIFT, 'l', 'l' },
    { PAD_LSHIFT2, 'L', 'L' },
};

cPadCache gPadCache = { 0 };
#endif
