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

extern const tPadKey D_002B3230[14];

// Frees a block from the memory pool (unnamed).

INCLUDE_ASM("_Unknown/tu_00182220", init__9cPadCache);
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

INCLUDE_ASM("_Unknown/tu_00182220", purge__9cPadCache);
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

INCLUDE_ASM("_Unknown/tu_00182220", ReadPads__9cPadCachei);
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

INCLUDE_ASM("_Unknown/tu_00182220", GetInputs__9cPadCache);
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

INCLUDE_ASM("_Unknown/tu_00182220", GetPad__9cPadCachei);
#ifdef SKIP_ASM
cPadDevice* cPadCache::GetPad(int pad)
{
    ASSERT(pad >= 0 && pad < NumPads);
    return Pads[pad];
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182690__9cPadCachePi);
#ifdef SKIP_ASM
int cPadCache::func_00182690(int* pad)
{
    for (int i = 0; i < NumPads; i++) {
        int key = Pads[i]->Unknown28;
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

INCLUDE_ASM("_Unknown/tu_00182220", func_001826E0__9cPadCachei);
#ifdef SKIP_ASM
int cPadCache::func_001826E0(int pad)
{
    return Pads[pad]->Unknown28;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001826F8__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::func_001826F8()
{
    for (int i = 0; i < NumPads; i++) {
        Pads[i]->func_0017AA58(0, -1);
        Pads[i]->func_0017AA60(-1, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182798__10cPadDevice);
#ifdef SKIP_ASM
// Turns the pressed buttons into a key, with auto-repeat while it is held.
void cPadDevice::func_00182798()
{
    int buttons = Unknown0C;
    int key = 0;

    int i = 0;
    do {
        if (buttons & D_002B3230[i].Mask) {
            key = (buttons & 0x3600) ? D_002B3230[i].ShiftKey : D_002B3230[i].Key;
            break;
        }
        i++;
    } while (i < 14);

    Unknown28 = 0;
    if (key && Unknown2C == key) {
        Unknown30++;
        if (Unknown30 >= 11) {
            Unknown28 = key;
            Unknown30 = 0;
        }
        return;
    }
    Unknown2C = key;
    Unknown30 = -28;
    Unknown28 = key;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", __10cPadDevice);
#ifdef SKIP_ASM
cPadDevice::cPadDevice()
{
    Unknown18 = 0.0f;
    Unknown1C = 0.0f;
    Unknown20 = 0.0f;
    Unknown24 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182868__10cPadDeviceii);
#ifdef SKIP_ASM
void cPadDevice::func_00182868(int on, int frames)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182870__10cPadDeviceif);
#ifdef SKIP_ASM
void cPadDevice::func_00182870(int frames, float strength)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182878__10cPadDevicei);
#ifdef SKIP_ASM
int cPadDevice::func_00182878(int button)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182880__10cPadDevicei);
#ifdef SKIP_ASM
float cPadDevice::func_00182880(int button)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182890__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::func_00182890(int on)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182898__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::func_00182898()
{
    Unknown28 = 0;
    Unknown08 |= Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828B0__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::func_001828B0(int mask)
{
    Unknown08 |= Unknown0C & mask;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828C8__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::func_001828C8()
{
    Unknown28 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828D0__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_001828D0()
{
    return Unknown28;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828D8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828D8()
{
    return Unknown24;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828E0__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828E0()
{
    return Unknown20;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828E8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828E8()
{
    return Unknown1C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828F0__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828F0()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_001828F8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_001828F8()
{
    return Unknown14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182900__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_00182900()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182908__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182908()
{
    return ~Unknown0C & Unknown08;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182920__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182920()
{
    return Unknown0C & ~Unknown08;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182938__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182938()
{
    return Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182940__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182940()
{
    return Unknown04;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", func_00182948__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_00182948()
{
    return Unknown00;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182220", _$_10cPadDevice);
#ifdef SKIP_ASM
cPadDevice::~cPadDevice()
{
}
#endif


INCLUDE_ASM("_Unknown/tu_00182220", func_00182978__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_00182978(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif


INCLUDE_ASM("_Unknown/tu_00182220", func_001829E0__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void func_001829E0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
