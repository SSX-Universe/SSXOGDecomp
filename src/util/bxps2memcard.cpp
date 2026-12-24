#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "libmc.h"
#include "realmem.h"
#include "string.h"
#include "util/bxps2memcard.h"

class cUnknownTextTable;

extern "C" {
int func_0025B630(char* out, const char* format, ...); // libc's sprintf
}
int func_0025BCF8(const char* text); // the length of a text
int func_0019A7C0(const unsigned short* text); // the length of a 16-bit text
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src); // copies a 16-bit string, returns dest
unsigned short* func_0019A830(unsigned short* out, const char* text); // widens a string
void func_0019A8F0(unsigned short* out, const char* format, ...); // sprintf into a 16-bit buffer
const unsigned short* func_0019A998(int id, int value); // the text of a string id with a number put in
const unsigned short* func_00234E80(cUnknownTextTable* table, int id); // the text of a string id

// This game's application object, as far as this file reads it: the text table. (bx/appman.h still has Tricky's
// layout, so it is not included here.)
struct tUnknown2852F8 {
    /* 0x000 */ int Unknown000;
    /* 0x004 */ cUnknownTextTable* TextTable;
    /* 0x008 */ char Unknown008[0x780];
};
extern tUnknown2852F8 D_002852F8;

// What the last sceMcGetInfo returned (the card's type, free space and format flag) and the result of the last
// libmc call. Tricky's D_00345F4C, D_00345F50, D_00345F58 and D_00345F54.
extern int D_002C5820;
extern int D_002C5824;
extern int D_002C5828;
extern int D_002C582C;

// Shift-JIS tables: the first code and first character of the digits, capitals and small letters, the codes of the
// punctuation from the space on, and the characters of the 0x81 row from 0x8140 on.
extern const unsigned short D_00298720[3][2];
extern const unsigned short D_00298730[];
extern const char D_00298778[];
// The second byte the digits, capitals and small letters start at in the 0x82 row, each with its first character.
extern const unsigned char D_002C5878[3][2];

short asciiToShiftJIS(unsigned char c);

// Descriptive name; the larger of two ints (an inline function in retail too: its argument is a call).
inline int maxInt(int a, int b)
{
    return a >= b ? a : b;
}
unsigned char shiftJISToAscii(int code);
#endif

INCLUDE_ASM("util/bxps2memcard", __11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::cPS2MemCard()
{
    Init();
}
#endif

INCLUDE_ASM("util/bxps2memcard", _$_11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::~cPS2MemCard()
{
    ASSERT(Unknown4C == 0);
    CleanUp();
    if (LoadBuffer) {
        REAL__MEM_free(LoadBuffer);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Init__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Init()
{
    State = 0;
    func_00210ED8(1);
    Unknown08 = 0;
    Device = 0;
    Unknown5C = 0;
    Unknown60 = 0;
    Unknown64 = 0;
    Unknown14 = 0;
    D_002C5820 = 0;
    D_002C5824 = 0;
    D_002C5828 = 0;
    Unknown58 = 0;
    Unknown4C = 0;
    Unknown68 = 0;
    TransferSize = 0;
    SaveDataSize = 0;
    Unknown28 = 0;
    Unknown2C = 0;
    Unknown30 = 0;
    TransferData = 0;
    Unknown18 = -1;
    DeleteSlot = -1;
    memset(UnknownAE, 0, sizeof(UnknownAE));
    memset(FileName, 0, sizeof(FileName));
    memset(FilePath, 0, sizeof(FilePath));
    memset(Unknown116, 0, sizeof(Unknown116));
    LoadBuffer = 0;
    Unknown40 = 1;
    Unknown44 = 0;
    ReadFailed = 0;
    WriteFailed = 0;
    for (int i = 0; i < 2; i++) {
        Devices[Device].Unknown04 = 0;
        Devices[Device].FreeSpace = 0;
        Devices[Device].Result = 0;
        Devices[Device].Formatted = 0;
    }
    MEM_fill(&Unknown840, 0, sizeof(Unknown840));
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_00210ED8__11cPS2MemCardi);
#ifdef SKIP_ASM
// Chooses between one save named "SET" and four named "REP".
void cPS2MemCard::func_00210ED8(int mode)
{
    ASSERT(mode >= 0 && mode < 2);
    Unknown04 = mode;
    if (mode == 1) {
        Unknown08 = 0;
        strcpy(UnknownAE, "SET");
        MaxFiles = 1;
    } else {
        Unknown08 = 0x16;
        strcpy(UnknownAE, "REP");
        MaxFiles = 4;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_00210F40__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::func_00210F40(int device)
{
    ASSERT(Unknown58 != 0);
    Device = device;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDir__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir()
{
    ASSERT(!IsBusy());
    SetState(4);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetSaveDir__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartGetSaveDir()
{
    func_0025B630(FileName, "%s-%s*", "BASLUS-20095", UnknownAE);
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    D_002C5828 = func_002518C8(Device, 0, FileName, 0, 0x10, DirEntries);
    if (D_002C5828 < 0) {
        SetState(1);
    } else {
        SetState(5);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetNumFiles__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetNumFiles()
{
    int count = 0;
    for (int i = 0; i < MaxFiles; i++) {
        if (func_0025BCF8(Files[i].Name)) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("util/bxps2memcard", RequestDeleteSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::RequestDeleteSlot(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    DeleteSlot = slot;
    ASSERT(!IsBusy());
    SetState(0x1B);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDeleteLookup__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartDeleteLookup()
{
    func_0025B630(FilePath, "%s/%s", Files[DeleteSlot].Name, Files[DeleteSlot].Name);
    D_002C5828 = func_002518C8(Device, 0, FilePath, 0, 1, &Unknown840);
    if (D_002C5828 < 0) {
        SetState(1);
    } else {
        SetState(0x1C);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Format__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Format()
{
    ASSERT(!IsBusy());
    SetState(0xE);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFormat__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartFormat()
{
    D_002C5828 = func_00251B20(Device, 0);
    if (D_002C5828 < 0) {
        SetState(1);
    } else {
        SetState(0xF);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DeleteFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::DeleteFileSlot(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    DeleteSlot = slot;
    ASSERT(!IsBusy());
    SetState(0x10);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDataSize__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetDataSize()
{
    return Unknown840.FileSize;
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDeleteIcon__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartDeleteIcon()
{
    ASSERT(DeleteSlot != -1);
    MEM_fill(FileName, 0, sizeof(FileName));
    libc__strcpy_newlib_(FileName, Files[DeleteSlot].Name);
    SetState(0x29);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CheckDevice__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::CheckDevice()
{
    SetState(3);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearCardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearCardChanged()
{
    if (Devices[Device].Result == -1) {
        Devices[Device].Result = 0;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", CreateFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::CreateFileSlot(int slot)
{
    ASSERT(!IsBusy());
    MEM_fill(FileName, 0, sizeof(FileName));
    func_0025B630(FileName, "%s-%s%04d", "BASLUS-20095", UnknownAE, slot + 1);
    SetState(0x11);
}
#endif

INCLUDE_ASM("util/bxps2memcard", WriteData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::WriteData(char* data, int size)
{
    ASSERT(State == 0x26);
    TransferData = data;
    TransferSize = size;
    SetState(0x12);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsWriteWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsWriteWaiting()
{
    return State == 0x26;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetWriteFailed__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetWriteFailed()
{
    WriteFailed = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetWriteClose__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetWriteClose()
{
    SetState(0x13);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotRead__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotRead(int slot)
{
    ASSERT(!IsBusy());
    MEM_fill(FileName, 0, sizeof(FileName));
    libc__strcpy_newlib_(FileName, Files[slot].Name);
    SetState(0x16);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ReadData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::ReadData(char* data, int size)
{
    ASSERT(State == 0x28);
    TransferData = data;
    TransferSize = size;
    SetState(0x17);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsReadWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsReadWaiting()
{
    return State == 0x28;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetReadFailed__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetReadFailed()
{
    ReadFailed = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetReadClose__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetReadClose()
{
    SetState(0x18);
}
#endif

// The entry actions of the state machine (0x7B4 bytes, a jump table over the states): not written yet.
INCLUDE_ASM("util/bxps2memcard", SetState__11cPS2MemCardi);

INCLUDE_ASM("util/bxps2memcard", StartGetInfo__11cPS2MemCardi);
#ifdef SKIP_ASM
// 92.5%: retail loads the 5 for Unknown60 after the store to Unknown4C; here it is loaded before it.
bool cPS2MemCard::StartGetInfo(int device)
{
    ASSERT(Unknown58 != 0);
    ASSERT(Unknown4C == 0);
    D_002C5820 = 0;
    TransferSize = 0;
    Unknown5C = device;
    D_002C582C = 0;
    D_002C5824 = 0;
    Unknown4C = func_00251780(device, 0, &D_002C5820, &D_002C5824, &D_002C582C) == 0;
    Unknown60 = 5;
    return Unknown4C != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsBusy__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsBusy()
{
    return State != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetResult__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetResult(int device)
{
    ASSERT(Unknown58 != 0);
    switch (Devices[device].Result) {
    case -7 ... 0:
    case -10002:
    case -10001:
        return Devices[device].Result;
    case -10 ... -8:
    default:
        return -10;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDeviceInfo__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDeviceInfo()
{
    Devices[Device].Unknown04 = 0;
    Devices[Device].FreeSpace = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearFiles__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearFiles()
{
    Unknown68 = 0;
    MEM_fill(&Unknown840, 0, sizeof(Unknown840));
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    ClearDirEntry();
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDirEntry__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDirEntry()
{
    MEM_fill(&Unknown840, 0, sizeof(Unknown840));
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_00211DA0__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::func_00211DA0()
{
    ASSERT(Unknown58 != 0);
    return Devices[Device].Unknown04;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsInvalid__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid(int device)
{
    ASSERT(Unknown58 != 0);
    return GetResult(device) == -10002;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeSpace__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeSpace(int device)
{
    ASSERT(Unknown58 != 0);
    return Devices[device].FreeSpace - 2;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsAvailable__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsAvailable(int device)
{
    if (device == 1 && Unknown58 == 0) {
        return false;
    }
    switch (Devices[device].Result) {
    case -10001:
    case -7:
    case -5 ... 0:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_00211E80__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::func_00211E80(int device)
{
    ASSERT(Unknown58 != 0);
    switch (Devices[device].Result) {
    case -5 ... -3:
    case -1:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFormatted__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFormatted(int device)
{
    ASSERT(Unknown58 != 0);
    return Devices[device].Formatted != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", CardChanged__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::CardChanged(int device)
{
    ASSERT(Unknown58 != 0);
    return Devices[device].Result == -1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetStatus__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
// 95.5%: before the last call, the move of the format's address and the conditional move swap places.
// The card's state as a text: nothing while it is being checked, the free space when all is well.
void cPS2MemCard::GetStatus(int device, unsigned short* text)
{
    ASSERT(Unknown58 != 0);
    ASSERT(device >= 0 && device < 2);
    if (!Devices[device].Formatted) {
        if (!IsAvailable(device) || State == 3) {
            func_0019A830(text, "");
        } else {
            func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x8C));
        }
        return;
    }
    switch (Devices[device].Result) {
    case -10001:
    case -7:
    case -5 ... -3:
    case -1:
        func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x8E));
        break;
    case -2:
        func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x8C));
        break;
    case 0: {
        func_0019A8F0(text, "(%d KB Free)", maxInt(GetFreeSpace(device), 0));
        break;
    }
    default:
        func_0019A830(text, "--");
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_00212088__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::func_00212088()
{
    int count = 0;
    if (IsAvailable(0)) {
        count++;
    }
    if (Unknown58 != 0) {
        if (IsAvailable(1)) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFileSlotName__11cPS2MemCardiPc);
#ifdef SKIP_ASM
void cPS2MemCard::GetFileSlotName(int slot, char* name)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    libc__strcpy_newlib_(name, Files[slot].Name);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetTitleString__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
// 82.0%: retail has the broken slot's copy on the fall-through path and one shared copy of text 0x7E; here the
// branch is the other way round and the text is fetched in two places.
void cPS2MemCard::GetTitleString(int slot, unsigned short* title)
{
    unsigned short text[0x40];

    ASSERT(slot >= 0 && slot < MaxFiles);
    if (State == 3 || isReadingDir()) {
        func_0019A830(text, "");
    } else if (IsAvailable(Device)) {
        if (!IsFormatted(Device)) {
            func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x91));
        } else if (Files[slot].Broken) {
            func_0019A7F8(text, Files[slot].Title);
        } else if (Files[slot].Disabled) {
            func_0019A7F8(text, func_0019A998(0xB7, slot));
        } else if (!HasFileName(slot)) {
            func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x7E));
        } else {
            func_0019A7F8(text, Files[slot].Title);
        }
    } else {
        func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x7E));
    }
    ASSERT(func_0019A7C0(text) <= 0x20);
    text[0x20] = 0;
    func_0019A7F8(title, text);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetTitleString__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::SetTitleString(const char* title)
{
    ASSERT(func_0025BCF8(title) <= 0x20);
    func_0019A830(TitleString, title);
}
#endif

INCLUDE_ASM("util/bxps2memcard", HasFileName__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::HasFileName(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    return func_0025BCF8(Files[slot].Name) != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetBrokenFile__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetBrokenFile(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    func_0019A7F8(Files[slot].Title, func_00234E80(D_002852F8.TextTable, 0xC9));
    Files[slot].Broken = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFileSlotBroken__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFileSlotBroken(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    return Files[slot].Broken != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFileSlotDisabled__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFileSlotDisabled(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    return Files[slot].Disabled != 0;
}
#endif

// The step of the state machine, run every frame (0xBA0 bytes): not written yet.
INCLUDE_ASM("util/bxps2memcard", Update__11cPS2MemCard);

INCLUDE_ASM("util/bxps2memcard", DisableFullSlots__11cPS2MemCard);
#ifdef SKIP_ASM
// Marks the empty slots the card has no room for.
void cPS2MemCard::DisableFullSlots()
{
    int freeSpace = GetFreeSpace(Device);
    int needed = SpaceRequired(SaveDataSize);
    for (int i = 0; i < MaxFiles; i++) {
        Files[i].Disabled = 0;
        if (!HasFileName(i)) {
            if (freeSpace >= needed) {
                freeSpace -= needed;
            } else {
                Files[i].Disabled = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_00213018__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::func_00213018(int slot)
{
    Files[slot].Broken = 0;
    Files[slot].Disabled = 0;
    libc__strcpy_newlib_(Files[slot].Name, FileName);
    func_0019A7F8(Files[slot].Title, TitleString);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CleanUp__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::CleanUp()
{
    if (Unknown4C) {
        func_00251638(0, 0, &D_002C5828);
    }
    Unknown4C = 0;
    Device = 0;
    for (int i = 0; i < 2; i++) {
        Devices[Device].Unknown04 = 0;
        Devices[Device].FreeSpace = 0;
        Devices[Device].Result = 0;
        Devices[Device].Formatted = 0;
    }
    ClearFiles();
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsSystemError__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsSystemError(int result)
{
    return result >= -9999 && result <= -10;
}
#endif

INCLUDE_ASM("util/bxps2memcard", AsciiToShiftJIS__FPvPUsPCUs);
#ifdef SKIP_ASM
void AsciiToShiftJIS(void*, unsigned short* dest, const unsigned short* src)
{
    ASSERT(func_0025BCF8(reinterpret_cast<const char*>(src)) <= 0x20);
    while (*src != 0) {
        *dest++ = asciiToShiftJIS(*src++);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", ShiftJISToAscii__FPvPUsPCs);
#ifdef SKIP_ASM
void ShiftJISToAscii(void*, unsigned short* dest, const short* src)
{
    ASSERT(func_0019A7C0(reinterpret_cast<const unsigned short*>(src)) <= 0x20);
    while (*src != 0) {
        *dest++ = shiftJISToAscii(*src++);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", asciiToShiftJIS__FUc);
#ifdef SKIP_ASM
// 94.8%: offset and range are in each other's registers.
// The Shift-JIS code of a character, low byte first; 0 for one that has none.
short asciiToShiftJIS(unsigned char c)
{
    int offset = 0;
    int range = 0;
    unsigned short code;

    if (c >= 0x20 && c < 0x30) {
        offset = 1;
    } else if (c >= 0x30 && c < 0x3A) {
        range = 0;
    } else if (c >= 0x3A && c < 0x41) {
        offset = 0xB;
    } else if (c >= 0x41 && c < 0x5B) {
        range = 1;
    } else if (c >= 0x5B && c < 0x61) {
        offset = 0x25;
    } else if (c >= 0x61 && c < 0x7B) {
        range = 2;
    } else if (c >= 0x7B && c < 0x7F) {
        offset = 0x3F;
    } else {
        return 0;
    }
    if (offset != 0) {
        code = D_00298730[c - (offset + 0x1F)];
    } else {
        code = D_00298720[range][0] + c - D_00298720[range][1];
    }
    return (code << 8) | (code >> 8);
}
#endif

INCLUDE_ASM("util/bxps2memcard", shiftJISToAscii__Fi);
#ifdef SKIP_ASM
// 88.1%: retail takes the second byte before the first.
// The character of a Shift-JIS code (low byte first); 0 for one outside the 0x81 and 0x82 rows.
unsigned char shiftJISToAscii(int code)
{
    unsigned char second = static_cast<unsigned int>(code) >> 8;
    unsigned char first = code;
    int range = 0;

    if (first == 0x81) {
        return D_00298778[second - 0x40];
    }
    if (first == 0x82) {
        if (second >= 0x4F && second < 0x59) {
            range = 0;
        } else if (second >= 0x60 && second < 0x7A) {
            range = 1;
        } else if (second >= 0x81 && second < 0x9B) {
            range = 2;
        }
        return second - D_002C5878[range][0] + D_002C5878[range][1];
    }
    return 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_00213398__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool it came from, otherwise to REAL. A copy of an inline function of a header
// (other units end with the same code); nothing in this file calls it.
void func_00213398(void* block)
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
