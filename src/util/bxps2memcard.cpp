#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "libmc.h"
#include "realmem.h"
#include "string.h"
#include "util/bxps2memcard.h"

class cUnknownTextTable;

extern "C" {
int sprintf(char* out, const char* format, ...); // libc
}
int libc__strlen(const char* text); // the length of a text
int textLength(const unsigned short* text); // the length of a 16-bit text
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src); // copies a 16-bit string, returns dest
unsigned short* widenText(unsigned short* out, const char* text); // widens a string
void func_0019A8F0(unsigned short* out, const char* format, ...); // sprintf into a 16-bit buffer
const unsigned short* func_0019A998(int id); // the text of a string id without its quotes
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
extern int gMcInfoType;
extern int gMcInfoFree;
extern int gLastMcSyncResult;
extern int gMcInfoFormat;

// Shift-JIS tables: the first code and first character of the digits, capitals and small letters, the codes of the
// punctuation from the space on, and the characters of the 0x81 row from 0x8140 on.
extern const unsigned short kSjisAsciiRanges[3][2];
extern const unsigned short kSjisPunctuation[];
extern const char kSJISPunctuationToAscii[];
// The second byte the digits, capitals and small letters start at in the 0x82 row, each with its first character.
extern const unsigned char kSjisTrailRanges[3][2];

// The icon.sys file of a save (Sony's sceMcIconSys). Size 0x3C4.
struct tMemCardIconSys {
    /* 0x000 */ char Head[4]; // "PS2D"
    /* 0x004 */ short Type;
    /* 0x006 */ unsigned short LineBreak; // where the title's second line starts
    /* 0x008 */ int Unknown008;
    /* 0x00C */ int Transparency;
    /* 0x010 */ char BackColour[0x40];
    /* 0x050 */ char LightDirection[0x30];
    /* 0x080 */ char LightColour[0x30];
    /* 0x0B0 */ char Ambient[0x10];
    /* 0x0C0 */ unsigned short Title[0x22];
    /* 0x104 */ char ListIcon[0x40];
    /* 0x144 */ char CopyIcon[0x40];
    /* 0x184 */ char DeleteIcon[0x40];
    /* 0x1C4 */ char Unknown1C4[0x200];
};
extern tMemCardIconSys gMemCardIconSys;
// The colours and lights the icon.sys is given.
extern const int kMemCardIconBgColour[4][4];
extern const float kMemCardIconLightDir[3][4];
extern const float kMemCardIconLightColour[3][4];
extern const float kMemCardIconAmbient[4];
int ASYNCFILE_load(const char* name, int flags);
int ASYNCFILE_release(int handle, void** data, int* size);
int ASYNCFILE_getstatus(int handle);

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
    ASSERT(InfoPending == 0);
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
    gMcInfoType = 0;
    gMcInfoFree = 0;
    gLastMcSyncResult = 0;
    Unknown58 = 0;
    InfoPending = 0;
    NumDirEntries = 0;
    TransferSize = 0;
    SaveDataSize = 0;
    Unknown28 = 0;
    Unknown2C = 0;
    Unknown30 = 0;
    TransferData = 0;
    FileHandle = -1;
    DeleteSlot = -1;
    memset(UnknownAE, 0, sizeof(UnknownAE));
    memset(FileName, 0, sizeof(FileName));
    memset(FilePath, 0, sizeof(FilePath));
    memset(IconPath, 0, sizeof(IconPath));
    LoadBuffer = 0;
    Unknown40 = 1;
    LoadSize = 0;
    ReadFailed = 0;
    WriteFailed = 0;
    for (int i = 0; i < 2; i++) {
        Devices[Device].Unknown04 = 0;
        Devices[Device].FreeSpace = 0;
        Devices[Device].Result = 0;
        Devices[Device].Formatted = 0;
    }
    MEM_fill(&SaveEntry, 0, sizeof(SaveEntry));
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
    sprintf(FileName, "%s-%s*", "BASLUS-20095", UnknownAE);
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    gLastMcSyncResult = func_002518C8(Device, 0, FileName, 0, 0x10, DirEntries);
    if (gLastMcSyncResult < 0) {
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
        if (libc__strlen(Files[i].Name)) {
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
    sprintf(FilePath, "%s/%s", Files[DeleteSlot].Name, Files[DeleteSlot].Name);
    gLastMcSyncResult = func_002518C8(Device, 0, FilePath, 0, 1, &SaveEntry);
    if (gLastMcSyncResult < 0) {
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
    gLastMcSyncResult = func_00251B20(Device, 0);
    if (gLastMcSyncResult < 0) {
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
    return SaveEntry.FileSize;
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
    sprintf(FileName, "%s-%s%04d", "BASLUS-20095", UnknownAE, slot + 1);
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

// The entry actions of the state machine.
INCLUDE_ASM("util/bxps2memcard", SetState__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetState(int state)
{
    State = state;
    switch (state) {
    case 1:
        Devices[Device].Result = gLastMcSyncResult;
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        if (FileHandle >= 0) {
            gLastMcSyncResult = func_00251278(FileHandle);
            if (gLastMcSyncResult >= 0) {
                SetState(2);
            }
            FileHandle = -1;
        }
        TransferSize = 0;
        TransferData = 0;
        DeleteSlot = -1;
        break;
    case 3:
        Unknown64 = 0;
        break;
    case 29:
        WriteFailed = 0;
        Unknown28 = 0;
        Unknown2C = 0;
        sprintf(FilePath, "/%s", FileName);
        gLastMcSyncResult = func_00251240(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 30:
        sprintf(IconPath, "/%s/icon.sys", FileName);
        gLastMcSyncResult = func_00251158(Device, 0, IconPath, 0x203);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    case 31:
        Unknown40 = 1;
        MEM_fill(&gMemCardIconSys, 0, sizeof(gMemCardIconSys));
        strcpy(gMemCardIconSys.Head, "PS2D");
        AsciiToShiftJIS(this, gMemCardIconSys.Title, TitleString);
        gMemCardIconSys.LineBreak = Unknown08;
        gMemCardIconSys.Transparency = 0x60;
        MEM_copy(gMemCardIconSys.BackColour, kMemCardIconBgColour, sizeof(gMemCardIconSys.BackColour));
        MEM_copy(gMemCardIconSys.LightDirection, kMemCardIconLightDir, sizeof(gMemCardIconSys.LightDirection));
        MEM_copy(gMemCardIconSys.LightColour, kMemCardIconLightColour, sizeof(gMemCardIconSys.LightColour));
        MEM_copy(gMemCardIconSys.Ambient, kMemCardIconAmbient, sizeof(gMemCardIconSys.Ambient));
        strcpy(gMemCardIconSys.ListIcon, "ssx1.ico");
        strcpy(gMemCardIconSys.CopyIcon, "ssx2.ico");
        strcpy(gMemCardIconSys.DeleteIcon, "ssx3.ico");
        gLastMcSyncResult = func_00251500(FileHandle, &gMemCardIconSys, sizeof(gMemCardIconSys));
        Unknown2C = sizeof(gMemCardIconSys);
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 32:
        gLastMcSyncResult = func_00251278(FileHandle);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    case 33: {
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        char path[0x20];
        sprintf(path, "data/icon/ssx%d.ico", Unknown40);
        LoadHandle = ASYNCFILE_load(path, 0x10);
        break;
    }
    case 34:
        sprintf(IconPath, "/%s/ssx%d.ico", FileName, Unknown40);
        gLastMcSyncResult = func_00251158(0, 0, IconPath, 0x203);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    case 35:
        gLastMcSyncResult = func_00251500(FileHandle, LoadBuffer, LoadSize);
        Unknown2C = LoadSize;
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 36:
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        Unknown40++;
        gLastMcSyncResult = func_00251278(FileHandle);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    case 37:
        sprintf(FilePath, "/%s/%s", FileName, FileName);
        gLastMcSyncResult = func_00251158(Device, 0, FilePath, 0x203);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    case 18:
        ASSERT(TransferData);
        gLastMcSyncResult = func_00251500(FileHandle, TransferData, TransferSize);
        Unknown2C = TransferSize;
        TransferData = 0;
        TransferSize = 0;
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 19:
        if (FileHandle >= 0) {
            gLastMcSyncResult = func_00251278(FileHandle);
            if (gLastMcSyncResult < 0) {
                FileHandle = -1;
                SetState(1);
            } else {
                FileHandle = -1;
            }
        } else {
            SetState(0x14);
        }
        break;
    case 39:
        ReadFailed = 0;
        sprintf(FilePath, "/%s/%s", FileName, FileName);
        gLastMcSyncResult = func_00251158(Device, 0, FilePath, 1);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    case 23:
        ASSERT(TransferData);
        gLastMcSyncResult = func_00251428(FileHandle, TransferData, TransferSize);
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 24:
        if (FileHandle >= 0) {
            gLastMcSyncResult = func_00251278(FileHandle);
            if (gLastMcSyncResult < 0) {
                FileHandle = -1;
                SetState(1);
            } else {
                FileHandle = -1;
            }
        } else {
            SetState(0x19);
        }
        break;
    case 41:
        Devices[Device].Result = 0;
        sprintf(FilePath, "/%s/%s", FileName, FileName);
        gLastMcSyncResult = func_00251BB0(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 42:
        sprintf(FilePath, "/%s/%s", FileName, "ssx1.ico");
        gLastMcSyncResult = func_00251BB0(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 43:
        sprintf(FilePath, "/%s/%s", FileName, "icon.sys");
        gLastMcSyncResult = func_00251BB0(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 44:
        sprintf(FilePath, "/%s", FileName);
        gLastMcSyncResult = func_00251BB0(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    case 6:
        for (FileSlot = 0; FileSlot < MaxFiles; FileSlot++) {
            if (HasFileName(FileSlot)) {
                sprintf(FilePath, "/%s/%s", Files[FileSlot].Name, "icon.sys");
                SetState(7);
                break;
            }
        }
        break;
    case 7:
        gLastMcSyncResult = func_00251158(Device, 0, FilePath, 1);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetBrokenFile(FileSlot);
            SetState(0xD);
        } else {
            FileHandle = -1;
        }
        break;
    case 9:
        gLastMcSyncResult = func_00251428(FileHandle, &gMemCardIconSys, sizeof(gMemCardIconSys));
        if (gLastMcSyncResult < 0) {
            SetBrokenFile(FileSlot);
            SetState(0xC);
        }
        break;
    case 8:
        gLastMcSyncResult = func_00251278(FileHandle);
        if (gLastMcSyncResult < 0) {
            SetState(0xD);
        } else {
            FileHandle = -1;
        }
        break;
    case 10:
        sprintf(FilePath, "%s/%s", Files[FileSlot].Name, Files[FileSlot].Name);
        gLastMcSyncResult = func_002518C8(Device, 0, FilePath, 0, 1, &SaveEntry);
        if (gLastMcSyncResult < 0) {
            SetState(0xD);
        }
        break;
    case 11:
        sprintf(FilePath, "%s/%s", Files[FileSlot].Name, "ssx1.ico");
        gLastMcSyncResult = func_002518C8(Device, 0, FilePath, 0, 1, &SaveEntry);
        if (gLastMcSyncResult < 0) {
            SetState(0xD);
        }
        break;
    case 12:
        gLastMcSyncResult = func_00251278(FileHandle);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(0xD);
        } else {
            FileHandle = -1;
        }
        break;
    case 2:
    case 5:
    case 13:
    case 15:
    case 20:
    case 25:
    case 28:
    case 38:
    case 40:
        break;
    default:
        if (!InfoPending) {
            StartGetInfo(Device);
        }
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetInfo__11cPS2MemCardi);
#ifdef SKIP_ASM
// 92.5%: checked against the assembly; the behaviour is the same; retail loads the 5 for Unknown60 after the store
// to InfoPending; here it is loaded before it.
bool cPS2MemCard::StartGetInfo(int device)
{
    ASSERT(Unknown58 != 0);
    ASSERT(InfoPending == 0);
    gMcInfoType = 0;
    TransferSize = 0;
    Unknown5C = device;
    gMcInfoFormat = 0;
    gMcInfoFree = 0;
    InfoPending = func_00251780(device, 0, &gMcInfoType, &gMcInfoFree, &gMcInfoFormat) == 0;
    Unknown60 = 5;
    return InfoPending != 0;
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
    NumDirEntries = 0;
    MEM_fill(&SaveEntry, 0, sizeof(SaveEntry));
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    ClearDirEntry();
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDirEntry__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDirEntry()
{
    MEM_fill(&SaveEntry, 0, sizeof(SaveEntry));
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
// 95.5%: checked against the assembly; the behaviour is the same; before the last call, the move of the format's
// address and the conditional move swap places.
// The card's state as a text: nothing while it is being checked, the free space when all is well.
void cPS2MemCard::GetStatus(int device, unsigned short* text)
{
    ASSERT(Unknown58 != 0);
    ASSERT(device >= 0 && device < 2);
    if (!Devices[device].Formatted) {
        if (!IsAvailable(device) || State == 3) {
            widenText(text, "");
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
        widenText(text, "--");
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
// 82.7%: checked against the assembly; the behaviour is the same; retail has the broken slot's copy on the
// fall-through path and one shared fetch of text 0x7E; here the branch is the other way round and the text is
// fetched in two places (behaviour_diff counts that second call).
void cPS2MemCard::GetTitleString(int slot, unsigned short* title)
{
    unsigned short text[0x40];

    ASSERT(slot >= 0 && slot < MaxFiles);
    if (State == 3 || isReadingDir()) {
        widenText(text, "");
    } else if (IsAvailable(Device)) {
        if (!IsFormatted(Device)) {
            func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x91));
        } else if (Files[slot].Broken) {
            func_0019A7F8(text, Files[slot].Title);
        } else if (Files[slot].Disabled) {
            func_0019A7F8(text, func_0019A998(0xB7));
        } else if (!HasFileName(slot)) {
            func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x7E));
        } else {
            func_0019A7F8(text, Files[slot].Title);
        }
    } else {
        func_0019A7F8(text, func_00234E80(D_002852F8.TextTable, 0x7E));
    }
    ASSERT(textLength(text) <= 0x20);
    text[0x20] = 0;
    func_0019A7F8(title, text);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetTitleString__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::SetTitleString(const char* title)
{
    ASSERT(libc__strlen(title) <= 0x20);
    widenText(TitleString, title);
}
#endif

INCLUDE_ASM("util/bxps2memcard", HasFileName__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::HasFileName(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    return libc__strlen(Files[slot].Name) != 0;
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

// The step of the state machine, run every frame: waits for the call under way, deals with its failure and then
// goes on from the state it was made in.
INCLUDE_ASM("util/bxps2memcard", Update__11cPS2MemCard);
#ifdef SKIP_ASM
// 99.2%: differing rows checked against the assembly; a branch without its delay load at the first test, the order
// of two zero stores, the switch value's register, and retail forms the result globals' addresses without
// relocations; agrees with retail when run (1500 trials, 42% covered).
void cPS2MemCard::Update()
{
    if (!Devices[Device].Formatted) {
        NumDirEntries = 0;
        MEM_fill(Files, 0, sizeof(Files));
    }
    if (InfoPending) {
        // The card information asked for by StartGetInfo.
        if (!func_00251638(1, 0, &gLastMcSyncResult)) {
            return;
        }
        if (!IsSystemError(gLastMcSyncResult)) {
            if (gMcInfoType != 2) {
                gLastMcSyncResult = -10002;
            } else if (gMcInfoFormat == 0) {
                gLastMcSyncResult = -2;
            }
        }
        InfoPending = 0;
        Devices[Unknown5C].Result = gLastMcSyncResult;
        Devices[Unknown5C].Unknown04 = gMcInfoType;
        Devices[Unknown5C].FreeSpace = gMcInfoFree;
        Devices[Unknown5C].Formatted = gMcInfoFormat;
    }
    int state = State;
    switch (state) {
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 15:
    case 18:
    case 19:
    case 23:
    case 24:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 34:
    case 35:
    case 36:
    case 37:
    case 39:
    case 41:
    case 42:
    case 43:
    case 44:
        if (!func_00251638(1, 0, &gLastMcSyncResult)) {
            return;
        }
        if (Unknown2C > 0) {
            Unknown28 += Unknown2C;
            Unknown2C = 0;
        }
        if (gLastMcSyncResult < 0) {
            if (State == 0x1D || static_cast<unsigned int>(State - 0x29) < 4) {
                if (gLastMcSyncResult == -4) {
                    gLastMcSyncResult = 0;
                }
            } else if (static_cast<unsigned int>(State - 7) < 6) {
                if (gLastMcSyncResult != -1 && !IsSystemError(gLastMcSyncResult)) {
                    SetBrokenFile(FileSlot);
                    SetState(0xD);
                    return;
                }
            }
            if (gLastMcSyncResult < 0) {
                if (State == 0x1C || State == 6) {
                    ClearDirEntry();
                }
                if (State == 5) {
                    ClearFiles();
                }
                if (State == 0x10) {
                    DeleteSlot = -1;
                }
                SetState(1);
                return;
            }
        }
        state = State;
        Devices[Device].Result = 0;
        break;
    }
    if (ReadFailed) {
        ReadFailed = 0;
        SetState(0x18);
        return;
    }
    if (WriteFailed) {
        WriteFailed = 0;
        SetState(0x13);
        return;
    }
    switch (state) {
    case 1:
    case 15:
    case 19:
    case 20:
    case 21:
    case 24:
    case 25:
    case 26:
    case 44:
        break;
    case 38:
    case 40:
        return;
    case 2:
        if (!func_00251638(1, 0, &gLastMcSyncResult)) {
            return;
        }
        break;
    case 0:
        if (Unknown60 > 0) {
            Unknown60--;
            if (Unknown60 > 0) {
                break;
            }
        }
        if (Unknown58) {
            StartGetInfo((Unknown5C + 1) % 2);
        } else {
            StartGetInfo(0);
        }
        break;
    case 3:
        switch (Unknown64) {
        case 0:
            StartGetInfo(0);
            Unknown64++;
            return;
        case 1:
            if (Unknown58) {
                StartGetInfo(1);
                Unknown64++;
                return;
            }
            break;
        }
        break;
    case 4:
        if (!GetResult(Device)) {
            StartGetSaveDir();
            return;
        }
        break;
    case 27:
        if (!GetResult(Device)) {
            StartDeleteLookup();
            return;
        }
        break;
    case 5:
        NumDirEntries = gLastMcSyncResult;
        if (NumDirEntries > MaxFiles) {
            NumDirEntries = MaxFiles;
        }
        MEM_fill(Files, 0, sizeof(Files));
        for (int i = 0; i < MaxFiles; i++) {
            unsigned char last = i + '1';
            for (int j = 0; j < NumDirEntries; j++) {
                int length = libc__strlen(DirEntries[j].Name);
                if (length && static_cast<unsigned char>(DirEntries[j].Name[length - 1]) == last) {
                    libc__strcpy_newlib_(Files[i].Name, DirEntries[j].Name);
                    break;
                }
            }
        }
        gLastMcSyncResult = 0;
        SetState(6);
        return;
    case 7:
        FileHandle = gLastMcSyncResult;
        SetState(9);
        return;
    case 9:
        ShiftJISToAscii(this, Files[FileSlot].Title, reinterpret_cast<const short*>(gMemCardIconSys.Title));
        SetState(8);
        return;
    case 8:
        SetState(0xA);
        return;
    case 10:
        if (SaveEntry.FileSize != SaveDataSize) {
            SetBrokenFile(FileSlot);
            SetState(0xD);
        }
        SetState(0xB);
        return;
    case 11:
        if (SaveEntry.FileSize != 0x1F788) {
            SetBrokenFile(FileSlot);
            SetState(0xD);
            return;
        }
    case 12:
    case 13:
        for (FileSlot++; FileSlot < MaxFiles; FileSlot++) {
            if (HasFileName(FileSlot)) {
                sprintf(FilePath, "/%s/%s", Files[FileSlot].Name, "icon.sys");
                SetState(7);
                return;
            }
        }
    case 6:
        DisableFullSlots();
        break;
    case 28:
        if (gLastMcSyncResult != 1) {
            ClearDirEntry();
        }
        gLastMcSyncResult = 0;
        break;
    case 14:
        if (!Devices[Unknown5C].Formatted) {
            StartFormat();
            return;
        }
        break;
    case 16:
        if (!GetResult(Device)) {
            StartDeleteIcon();
            return;
        }
        break;
    case 17:
        if (!GetResult(Device)) {
            Unknown28 = 0;
            Unknown2C = 0;
            SetState(0x1D);
            return;
        }
        break;
    case 33: {
        int result = ASYNCFILE_getstatus(LoadHandle);
        ASSERT(result != -1);
        if (result != 1) {
            return;
        }
        LoadBuffer = 0;
        LoadSize = 0;
        ASYNCFILE_release(LoadHandle, &LoadBuffer, &LoadSize);
        ASSERT(LoadBuffer);
        SetState(State + 1);
        return;
    }
    case 30:
    case 34:
    case 37:
    case 39:
        FileHandle = gLastMcSyncResult;
        SetState(State + 1);
        return;
    case 29:
    case 31:
    case 32:
    case 35:
    case 36:
        SetState(State + 1);
        return;
    case 22:
        if (!GetResult(Device)) {
            Unknown30 = 0;
            SetState(0x27);
            return;
        }
        break;
    case 41:
    case 42:
    case 43:
        SetState(State + 1);
        return;
    case 18:
        SetState(0x26);
        return;
    case 23:
        if (gLastMcSyncResult != TransferSize) {
            gLastMcSyncResult = -10001;
            SetState(1);
            return;
        }
        SetState(0x28);
        return;
    }
    if (GetResult(Device) == -10 || GetResult(Device) == -1) {
        ClearDeviceInfo();
    }
    if (GetResult(Device) == -10 || GetResult(Device) == -2) {
        ClearFiles();
    }
    State = 0;
}
#endif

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
    if (InfoPending) {
        func_00251638(0, 0, &gLastMcSyncResult);
    }
    InfoPending = 0;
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
    ASSERT(libc__strlen(reinterpret_cast<const char*>(src)) <= 0x20);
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
    ASSERT(textLength(reinterpret_cast<const unsigned short*>(src)) <= 0x20);
    while (*src != 0) {
        *dest++ = shiftJISToAscii(*src++);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", asciiToShiftJIS__FUc);
#ifdef SKIP_ASM
// 94.8%: checked against the assembly; the behaviour is the same; offset and range are in each other's registers.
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
        code = kSjisPunctuation[c - (offset + 0x1F)];
    } else {
        code = kSjisAsciiRanges[range][0] + c - kSjisAsciiRanges[range][1];
    }
    return (code << 8) | (code >> 8);
}
#endif

INCLUDE_ASM("util/bxps2memcard", shiftJISToAscii__Fi);
#ifdef SKIP_ASM
// 88.1%: checked against the assembly; the behaviour is the same; retail takes the second byte before the first.
// The character of a Shift-JIS code (low byte first); 0 for one outside the 0x81 and 0x82 rows.
unsigned char shiftJISToAscii(int code)
{
    unsigned char second = static_cast<unsigned int>(code) >> 8;
    unsigned char first = code;
    int range = 0;

    if (first == 0x81) {
        return kSJISPunctuationToAscii[second - 0x40];
    }
    if (first == 0x82) {
        if (second >= 0x4F && second < 0x59) {
            range = 0;
        } else if (second >= 0x60 && second < 0x7A) {
            range = 1;
        } else if (second >= 0x81 && second < 0x9B) {
            range = 2;
        }
        return second - kSjisTrailRanges[range][0] + kSjisTrailRanges[range][1];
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
const int kMemCardIconBgColour[4][4] = { { 128, 0, 0, 0 }, { 0, 128, 0, 0 }, { 0, 0, 128, 0 }, { 128, 128, 128, 0 } };

const float kMemCardIconLightDir[3][4] = {
    { 0.5f, 0.5f, 0.5f, 0.0f }, { 0.0f, -0.4f, -0.1f, 0.0f }, { -0.5f, -0.5f, 0.5f, 0.0f },
};

const float kMemCardIconLightColour[3][4] = {
    { 0.48f, 0.48f, 0.03f, 0.0f }, { 0.5f, 0.33f, 0.2f, 0.0f }, { 0.14f, 0.14f, 0.38f, 0.0f },
};

const float kMemCardIconAmbient[4] = { 0.5f, 0.5f, 0.5f, 0.0f };

const unsigned short kSjisAsciiRanges[3][2] = { { 0x824F, 0x30 }, { 0x8260, 0x41 }, { 0x8281, 0x61 } };

const unsigned short kSjisPunctuation[36] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166, 0x8169, 0x816A, 0x8196, 0x817B, 0x8143, 0x817C,
    0x8144, 0x815E, 0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197, 0x816D, 0x818F, 0x816E, 0x814F, 0x8151,
    0x8165, 0x816F, 0x8162, 0x8170, 0x8150, 0, 0, 0,
};

const char kSJISPunctuationToAscii[88] = {
    32, 0, 0, 44, 46, 0, 58, 59, 63, 33, 0, 0, 0, 0, 0, 94, 126, 95, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 47, 0, 0,
    0, 124, 0, 0, 96, 39, 0, 34, 40, 41, 0, 0, 91, 93, 123, 125, 60, 62, 0, 0, 0, 0, 0, 0, 0, 0, 43, 45, 0, 0, 0,
    0, 61, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 92, 36, 0, 0, 37, 35, 38, 42, 64,
};

tMemCardIconSys gMemCardIconSys = { 0 };

int gMcInfoType = 0;

int gMcInfoFree = 0;

int gLastMcSyncResult = 0;

int gMcInfoFormat = 0;
#endif

#ifdef SKIP_ASM
extern const unsigned char kSjisTrailRanges[3][2] = { { 0x4F, 0x30 }, { 0x60, 0x41 }, { 0x81, 0x61 } };
#endif
