#include "common.h"
#include "asyncfile.h"

#ifdef SKIP_ASM
#include "bx/appman.h"
#include "bxassert.h"
#include "libmc.h"
#include "realmem.h"
#include "string.h"
#include "util/bxps2memcard.h"
#include "render/font.h"
#include "stdio.h"
#include "ustr.h"
#include "util/bxustr.h"

class cTextTable;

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
    /* 0x004 */ short Reserv1; // the three reserved members have the names of Sony's libmc.h
    /* 0x006 */ unsigned short LineBreak; // where the title's second line starts
    /* 0x008 */ int Reserv2;
    /* 0x00C */ int Transparency;
    /* 0x010 */ char BackColour[0x40];
    /* 0x050 */ char LightDirection[0x30];
    /* 0x080 */ char LightColour[0x30];
    /* 0x0B0 */ char Ambient[0x10];
    /* 0x0C0 */ unsigned short Title[0x22];
    /* 0x104 */ char ListIcon[0x40];
    /* 0x144 */ char CopyIcon[0x40];
    /* 0x184 */ char DeleteIcon[0x40];
    /* 0x1C4 */ char Reserve3[0x200];
};
extern tMemCardIconSys gMemCardIconSys;
// The colours and lights the icon.sys is given.
extern const int kMemCardIconBgColour[4][4];
extern const float kMemCardIconLightDir[3][4];
extern const float kMemCardIconLightColour[3][4];
extern const float kMemCardIconAmbient[4];

short asciiToShiftJIS(unsigned char c);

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
    State = kMC_Idle;
    setFileType(1);
    TitleLineFeed = 0;
    Device = 0;
    InfoDevice = 0;
    InfoWait = 0;
    CheckStep = 0;
    Unknown14 = 0;
    gMcInfoType = 0;
    gMcInfoFree = 0;
    gLastMcSyncResult = 0;
    HasSecondSlot = 0;
    InfoPending = tBool(0);
    NumDirEntries = 0;
    TransferSize = 0;
    SaveDataSize = 0;
    BytesWritten = 0;
    WriteSize = 0;
    BytesRead = 0;
    TransferData = 0;
    FileHandle = -1;
    DeleteSlot = -1;
    memset(FileTypeName, 0, sizeof(FileTypeName));
    memset(FileName, 0, sizeof(FileName));
    memset(FilePath, 0, sizeof(FilePath));
    memset(IconPath, 0, sizeof(IconPath));
    LoadBuffer = 0;
    IconNumber = 1;
    LoadSize = 0;
    ReadFailed = 0;
    WriteFailed = 0;
    for (int i = 0; i < 2; i++) {
        Devices[Device].CardType = 0;
        Devices[Device].FreeSpace = 0;
        Devices[Device].Result = 0;
        Devices[Device].Formatted = 0;
    }
    MEM_fill(&SaveEntry, 0, sizeof(SaveEntry));
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
}
#endif

INCLUDE_ASM("util/bxps2memcard", setFileType__11cPS2MemCardi);
#ifdef SKIP_ASM
// Chooses between one save named "SET" and four named "REP".
void cPS2MemCard::setFileType(int mode)
{
    ASSERT(mode >= 0 && mode < 2);
    FileType = mode;
    if (mode == 1) {
        TitleLineFeed = 0;
        strcpy(FileTypeName, "SET");
        MaxFiles = 1;
    } else {
        TitleLineFeed = 0x16;
        strcpy(FileTypeName, "REP");
        MaxFiles = 4;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetDevice__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetDevice(int device)
{
    ASSERT(HasSecondSlot != 0);
    Device = device;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDir__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir()
{
    ASSERT(!IsBusy());
    SetState(kMC_StartGetDir);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetSaveDir__11cPS2MemCard);
#ifdef SKIP_ASM
// Asks the library for the directories of this game's saves.
void cPS2MemCard::StartGetSaveDir()
{
    sprintf(FileName, "%s-%s*", "BASLUS-20095", FileTypeName);
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    gLastMcSyncResult = sceMcGetDir(Device, 0, FileName, 0, 0x10, DirEntries);
    if (gLastMcSyncResult < 0) {
        SetState(kMC_Error);
    } else {
        SetState(kMC_WaitForDir);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetNumFiles__11cPS2MemCard);
#ifdef SKIP_ASM
// How many saves are on the card.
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

INCLUDE_ASM("util/bxps2memcard", RequestSlotInfo__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::RequestSlotInfo(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    DeleteSlot = slot;
    ASSERT(!IsBusy());
    SetState(kMC_StartFindSlot);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartSlotInfo__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartSlotInfo()
{
    sprintf(FilePath, "%s/%s", Files[DeleteSlot].Name, Files[DeleteSlot].Name);
    gLastMcSyncResult = sceMcGetDir(Device, 0, FilePath, 0, 1, &SaveEntry);
    if (gLastMcSyncResult < 0) {
        SetState(kMC_Error);
    } else {
        SetState(kMC_WaitForFindSlot);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Format__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Format()
{
    ASSERT(!IsBusy());
    SetState(kMC_StartFormat);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFormat__11cPS2MemCard);
#ifdef SKIP_ASM
// Asks the library to format the card.
void cPS2MemCard::StartFormat()
{
    gLastMcSyncResult = sceMcFormat(Device, 0);
    if (gLastMcSyncResult < 0) {
        SetState(kMC_Error);
    } else {
        SetState(kMC_WaitForFormat);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DeleteFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
// Starts to delete a save: its data, icons and directory.
void cPS2MemCard::DeleteFileSlot(int slot)
{
    ASSERT(slot >= 0 && slot < MaxFiles);
    DeleteSlot = slot;
    ASSERT(!IsBusy());
    SetState(kMC_StartDelete);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDataSize__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetDataSize()
{
    return SaveEntry.FileSizeByte;
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDeleteIcon__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartDeleteIcon()
{
    ASSERT(DeleteSlot != -1);
    MEM_fill(FileName, 0, sizeof(FileName));
    libc__strcpy_newlib_(FileName, Files[DeleteSlot].Name);
    SetState(kMC_DeleteSaveData);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CheckDevice__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::CheckDevice()
{
    SetState(kMC_GetInfo);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearCardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearCardChanged()
{
    if (Devices[Device].Result == sceMcResChangedCard) {
        Devices[Device].Result = 0;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", CreateFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
// Starts to make a save's directory with its icons; when IsWriteWaiting() says so, WriteData can follow.
void cPS2MemCard::CreateFileSlot(int slot)
{
    ASSERT(!IsBusy());
    MEM_fill(FileName, 0, sizeof(FileName));
    sprintf(FileName, "%s-%s%04d", "BASLUS-20095", FileTypeName, slot + 1);
    SetState(kMC_StartCreate);
}
#endif

INCLUDE_ASM("util/bxps2memcard", WriteData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::WriteData(char* data, int size)
{
    ASSERT(State == kMC_WriteWaiting);
    TransferData = data;
    TransferSize = size;
    SetState(kMC_Write);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsWriteWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsWriteWaiting()
{
    return State == kMC_WriteWaiting;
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
    SetState(kMC_CloseWrite);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotRead__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotRead(int slot)
{
    ASSERT(!IsBusy());
    MEM_fill(FileName, 0, sizeof(FileName));
    libc__strcpy_newlib_(FileName, Files[slot].Name);
    SetState(kMC_StartRead);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ReadData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::ReadData(char* data, int size)
{
    ASSERT(State == kMC_ReadWaiting);
    TransferData = data;
    TransferSize = size;
    SetState(kMC_Read);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsReadWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsReadWaiting()
{
    return State == kMC_ReadWaiting;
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
    SetState(kMC_CloseRead);
}
#endif

// The entry actions of the state machine.
INCLUDE_ASM("util/bxps2memcard", SetState__11cPS2MemCardi);
#ifdef SKIP_ASM
// Starts what the state is for. If the library refuses at once, the next state is kMC_Error, or kMC_NextFile while
// the saves are looked at.
void cPS2MemCard::SetState(int state)
{
    State = static_cast<tMemCardState>(state);
    switch (state) {
    case kMC_Error:
        Devices[Device].Result = gLastMcSyncResult;
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        if (FileHandle >= 0) {
            gLastMcSyncResult = sceMcClose(FileHandle);
            if (gLastMcSyncResult >= 0) {
                SetState(kMC_CloseAfterError);
            }
            FileHandle = -1;
        }
        TransferSize = 0;
        TransferData = 0;
        DeleteSlot = -1;
        break;
    case kMC_GetInfo:
        CheckStep = 0;
        break;
    case kMC_MakeDir:
        WriteFailed = 0;
        BytesWritten = 0;
        WriteSize = 0;
        sprintf(FilePath, "/%s", FileName);
        gLastMcSyncResult = sceMcMkdir(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_CreateIconSys:
        sprintf(IconPath, "/%s/icon.sys", FileName);
        gLastMcSyncResult = sceMcOpen(Device, 0, IconPath, SCE_RDWR | SCE_CREAT);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(kMC_Error);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_WriteIconSys:
        IconNumber = 1;
        MEM_fill(&gMemCardIconSys, 0, sizeof(gMemCardIconSys));
        strcpy(gMemCardIconSys.Head, "PS2D");
        AsciiToShiftJIS(this, gMemCardIconSys.Title, TitleString);
        gMemCardIconSys.LineBreak = TitleLineFeed;
        gMemCardIconSys.Transparency = 0x60;
        MEM_copy(gMemCardIconSys.BackColour, kMemCardIconBgColour, sizeof(gMemCardIconSys.BackColour));
        MEM_copy(gMemCardIconSys.LightDirection, kMemCardIconLightDir, sizeof(gMemCardIconSys.LightDirection));
        MEM_copy(gMemCardIconSys.LightColour, kMemCardIconLightColour, sizeof(gMemCardIconSys.LightColour));
        MEM_copy(gMemCardIconSys.Ambient, kMemCardIconAmbient, sizeof(gMemCardIconSys.Ambient));
        strcpy(gMemCardIconSys.ListIcon, "ssx1.ico");
        strcpy(gMemCardIconSys.CopyIcon, "ssx2.ico");
        strcpy(gMemCardIconSys.DeleteIcon, "ssx3.ico");
        gLastMcSyncResult = sceMcWrite(FileHandle, &gMemCardIconSys, sizeof(gMemCardIconSys));
        WriteSize = sizeof(gMemCardIconSys);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_CloseNewIconSys:
        gLastMcSyncResult = sceMcClose(FileHandle);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(kMC_Error);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_LoadIcon: {
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        char path[0x20];
        sprintf(path, "data/icon/ssx%d.ico", IconNumber);
        LoadHandle = ASYNCFILE_load(path, MEMF_FROMTOP);
        break;
    }
    case kMC_CreateIcon:
        sprintf(IconPath, "/%s/ssx%d.ico", FileName, IconNumber);
        gLastMcSyncResult = sceMcOpen(0, 0, IconPath, SCE_RDWR | SCE_CREAT);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(kMC_Error);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_WriteIcon:
        gLastMcSyncResult = sceMcWrite(FileHandle, LoadBuffer, LoadSize);
        WriteSize = LoadSize;
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_CloseIcon:
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        IconNumber++;
        gLastMcSyncResult = sceMcClose(FileHandle);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(kMC_Error);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_CreateSaveData:
        sprintf(FilePath, "/%s/%s", FileName, FileName);
        gLastMcSyncResult = sceMcOpen(Device, 0, FilePath, SCE_RDWR | SCE_CREAT);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(kMC_Error);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_Write:
        ASSERT(TransferData);
        gLastMcSyncResult = sceMcWrite(FileHandle, TransferData, TransferSize);
        WriteSize = TransferSize;
        TransferData = 0;
        TransferSize = 0;
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_CloseWrite:
        if (FileHandle >= 0) {
            gLastMcSyncResult = sceMcClose(FileHandle);
            if (gLastMcSyncResult < 0) {
                FileHandle = -1;
                SetState(kMC_Error);
            } else {
                FileHandle = -1;
            }
        } else {
            SetState(kMC_WriteDone);
        }
        break;
    case kMC_OpenForRead:
        ReadFailed = 0;
        sprintf(FilePath, "/%s/%s", FileName, FileName);
        gLastMcSyncResult = sceMcOpen(Device, 0, FilePath, SCE_RDONLY);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(kMC_Error);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_Read:
        ASSERT(TransferData);
        gLastMcSyncResult = sceMcRead(FileHandle, TransferData, TransferSize);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_CloseRead:
        if (FileHandle >= 0) {
            gLastMcSyncResult = sceMcClose(FileHandle);
            if (gLastMcSyncResult < 0) {
                FileHandle = -1;
                SetState(kMC_Error);
            } else {
                FileHandle = -1;
            }
        } else {
            SetState(kMC_ReadDone);
        }
        break;
    case kMC_DeleteSaveData:
        Devices[Device].Result = 0;
        sprintf(FilePath, "/%s/%s", FileName, FileName);
        gLastMcSyncResult = sceMcDelete(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_DeleteIcon:
        sprintf(FilePath, "/%s/%s", FileName, "ssx1.ico");
        gLastMcSyncResult = sceMcDelete(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_DeleteIconSys:
        sprintf(FilePath, "/%s/%s", FileName, "icon.sys");
        gLastMcSyncResult = sceMcDelete(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_DeleteDir:
        sprintf(FilePath, "/%s", FileName);
        gLastMcSyncResult = sceMcDelete(Device, 0, FilePath);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    case kMC_CheckFiles:
        for (FileSlot = 0; FileSlot < MaxFiles; FileSlot++) {
            if (HasFileName(FileSlot)) {
                sprintf(FilePath, "/%s/%s", Files[FileSlot].Name, "icon.sys");
                SetState(kMC_OpenIconSys);
                break;
            }
        }
        break;
    case kMC_OpenIconSys:
        gLastMcSyncResult = sceMcOpen(Device, 0, FilePath, SCE_RDONLY);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetBrokenFile(FileSlot);
            SetState(kMC_NextFile);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_ReadIconSys:
        gLastMcSyncResult = sceMcRead(FileHandle, &gMemCardIconSys, sizeof(gMemCardIconSys));
        if (gLastMcSyncResult < 0) {
            SetBrokenFile(FileSlot);
            SetState(kMC_CloseBadIconSys);
        }
        break;
    case kMC_CloseIconSys:
        gLastMcSyncResult = sceMcClose(FileHandle);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_NextFile);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_FindSaveData:
        sprintf(FilePath, "%s/%s", Files[FileSlot].Name, Files[FileSlot].Name);
        gLastMcSyncResult = sceMcGetDir(Device, 0, FilePath, 0, 1, &SaveEntry);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_NextFile);
        }
        break;
    case kMC_FindListIcon:
        sprintf(FilePath, "%s/%s", Files[FileSlot].Name, "ssx1.ico");
        gLastMcSyncResult = sceMcGetDir(Device, 0, FilePath, 0, 1, &SaveEntry);
        if (gLastMcSyncResult < 0) {
            SetState(kMC_NextFile);
        }
        break;
    case kMC_CloseBadIconSys:
        gLastMcSyncResult = sceMcClose(FileHandle);
        if (gLastMcSyncResult < 0) {
            FileHandle = -1;
            SetState(kMC_NextFile);
        } else {
            FileHandle = -1;
        }
        break;
    case kMC_CloseAfterError:
    case kMC_WaitForDir:
    case kMC_NextFile:
    case kMC_WaitForFormat:
    case kMC_WriteDone:
    case kMC_ReadDone:
    case kMC_WaitForFindSlot:
    case kMC_WriteWaiting:
    case kMC_ReadWaiting:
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
// Descriptive name: whether a libmc call is under way, read from memory again.
static inline bool isInfoPending(cPS2MemCard* card)
{
    ASSERT(card);
    return static_cast<volatile tBool&>(card->InfoPending) != 0;
}

bool cPS2MemCard::StartGetInfo(int device)
{
    ASSERT(HasSecondSlot != 0);
    ASSERT(InfoPending == 0);
    gMcInfoType = 0;
    TransferSize = 0;
    InfoDevice = device;
    gMcInfoFormat = 0;
    gMcInfoFree = 0;
    InfoPending = tBool(sceMcGetInfo(device, 0, &gMcInfoType, &gMcInfoFree, &gMcInfoFormat) == 0);
    ASSERT(this);
    InfoWait = 5;
    return isInfoPending(this);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsBusy__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsBusy()
{
    return State != kMC_Idle;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetResult__11cPS2MemCardi);
#ifdef SKIP_ASM
// What the library last answered for a card, with kMCResult_SystemError for everything the game doesn't tell
// apart.
int cPS2MemCard::GetResult(int device)
{
    ASSERT(HasSecondSlot != 0);
    switch (Devices[device].Result) {
    case -7 ... 0:
    case kMCResult_WrongCardType:
    case kMCResult_ReadIncomplete:
        return Devices[device].Result;
    case -10 ... -8:
    default:
        return kMCResult_SystemError;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDeviceInfo__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDeviceInfo()
{
    Devices[Device].CardType = 0;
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

INCLUDE_ASM("util/bxps2memcard", GetCardType__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetCardType(int device)
{
    ASSERT(HasSecondSlot != 0);
    return Devices[Device].CardType;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsInvalid__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid(int device)
{
    ASSERT(HasSecondSlot != 0);
    return GetResult(device) == kMCResult_WrongCardType;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeSpace__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeSpace(int device)
{
    ASSERT(HasSecondSlot != 0);
    return Devices[device].FreeSpace - 2;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsAvailable__11cPS2MemCardi);
#ifdef SKIP_ASM
// Whether the game can go on after what the library last answered for the card.
bool cPS2MemCard::IsAvailable(int device)
{
    if (device == 1 && HasSecondSlot == 0) {
        return false;
    }
    switch (Devices[device].Result) {
    case kMCResult_ReadIncomplete:
    case -7:
    case -5 ... 0:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", hasDeviceError__11cPS2MemCardi);
#ifdef SKIP_ASM
// Whether the library's last answer for the card was one that the game can't go on after.
bool cPS2MemCard::hasDeviceError(int device)
{
    ASSERT(HasSecondSlot != 0);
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
    ASSERT(HasSecondSlot != 0);
    return Devices[device].Formatted != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", CardChanged__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::CardChanged(int device)
{
    ASSERT(HasSecondSlot != 0);
    return Devices[device].Result == -1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetStatus__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
// The card's state as a text: nothing while it is being checked, the free space when all is well.
void cPS2MemCard::GetStatus(int device, unsigned short* text)
{
    ASSERT(HasSecondSlot != 0);
    ASSERT(device >= 0 && device < 2);
    if (!Devices[device].Formatted) {
        if (!IsAvailable(device) || State == kMC_GetInfo) {
            widenText(text, "");
        } else {
            copyText(text, LOCALE_getstr(gApplication.TextTable, 0x8C));
        }
        return;
    }
    switch (Devices[device].Result) {
    case kMCResult_ReadIncomplete:
    case -7:
    case -5 ... -3:
    case -1:
        copyText(text, LOCALE_getstr(gApplication.TextTable, 0x8E));
        break;
    case -2:
        copyText(text, LOCALE_getstr(gApplication.TextTable, 0x8C));
        break;
    case 0: {
        USTR_asciisprintf(text, "(%d KB Free)", GetFreeSpace(device) >? 0); // the maximum (a g++ operator)
        break;
    }
    default:
        widenText(text, "--");
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", countAvailableDevices__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::countAvailableDevices()
{
    int count = 0;
    if (IsAvailable(0)) {
        count++;
    }
    if (HasSecondSlot != 0) {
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
// The title to show for a save slot: the save's own, or a message about the card or the slot.
void cPS2MemCard::GetTitleString(int slot, unsigned short* title)
{
    unsigned short text[0x40];

    ASSERT(slot >= 0 && slot < MaxFiles);
    if (State == kMC_GetInfo || isReadingDir()) {
        widenText(text, "");
    } else if (!IsAvailable(Device)) {
        copyText(text, LOCALE_getstr(gApplication.TextTable, 0x7E));
    } else if (!IsFormatted(Device)) {
        copyText(text, LOCALE_getstr(gApplication.TextTable, 0x91));
    } else if (Files[slot].Broken) {
        copyText(text, Files[slot].Title);
    } else if (Files[slot].Disabled) {
        copyText(text, getUnquotedString(0xB7));
    } else if (!HasFileName(slot)) {
        copyText(text, LOCALE_getstr(gApplication.TextTable, 0x7E));
    } else {
        copyText(text, Files[slot].Title);
    }
    ASSERT(textLength(text) <= 0x20);
    text[0x20] = 0;
    copyText(title, text);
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
    copyText(Files[slot].Title, LOCALE_getstr(gApplication.TextTable, 0xC9));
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
// Waits for the library to finish what the state started, then goes to the next one.
void cPS2MemCard::Update()
{
    if (!Devices[Device].Formatted) {
        NumDirEntries = 0;
        MEM_fill(Files, 0, sizeof(Files));
    }
    if (InfoPending) {
        // The card information asked for by StartGetInfo.
        if (!sceMcSync(1, 0, &gLastMcSyncResult)) {
            return;
        }
        if (!IsSystemError(gLastMcSyncResult)) {
            if (gMcInfoType != 2) {
                gLastMcSyncResult = kMCResult_WrongCardType;
            } else if (gMcInfoFormat == 0) {
                gLastMcSyncResult = -2;
            }
        }
        InfoPending = tBool(0);
        Devices[InfoDevice].Result = gLastMcSyncResult;
        Devices[InfoDevice].CardType = gMcInfoType;
        Devices[InfoDevice].FreeSpace = gMcInfoFree;
        Devices[InfoDevice].Formatted = gMcInfoFormat;
    }
    switch (State) {
    case kMC_WaitForDir:
    case kMC_OpenIconSys:
    case kMC_CloseIconSys:
    case kMC_ReadIconSys:
    case kMC_FindSaveData:
    case kMC_FindListIcon:
    case kMC_CloseBadIconSys:
    case kMC_WaitForFormat:
    case kMC_Write:
    case kMC_CloseWrite:
    case kMC_Read:
    case kMC_CloseRead:
    case kMC_WaitForFindSlot:
    case kMC_MakeDir:
    case kMC_CreateIconSys:
    case kMC_WriteIconSys:
    case kMC_CloseNewIconSys:
    case kMC_CreateIcon:
    case kMC_WriteIcon:
    case kMC_CloseIcon:
    case kMC_CreateSaveData:
    case kMC_OpenForRead:
    case kMC_DeleteSaveData:
    case kMC_DeleteIcon:
    case kMC_DeleteIconSys:
    case kMC_DeleteDir:
        if (!sceMcSync(1, 0, &gLastMcSyncResult)) {
            return;
        }
        if (WriteSize > 0) {
            BytesWritten += WriteSize;
            WriteSize = 0;
        }
        if (gLastMcSyncResult < 0) {
            if (State == kMC_MakeDir || static_cast<unsigned int>(State - kMC_DeleteSaveData) < 4) {
                if (gLastMcSyncResult == sceMcResNoEntry) {
                    gLastMcSyncResult = 0;
                }
            } else if (static_cast<unsigned int>(State - kMC_OpenIconSys) < 6) {
                if (gLastMcSyncResult != sceMcResChangedCard && !IsSystemError(gLastMcSyncResult)) {
                    SetBrokenFile(FileSlot);
                    SetState(kMC_NextFile);
                    return;
                }
            }
            if (gLastMcSyncResult < 0) {
                if (State == kMC_WaitForFindSlot || State == kMC_CheckFiles) {
                    ClearDirEntry();
                }
                if (State == kMC_WaitForDir) {
                    ClearFiles();
                }
                if (State == kMC_StartDelete) {
                    DeleteSlot = -1;
                }
                SetState(kMC_Error);
                return;
            }
        }
        Devices[Device].Result = 0;
        break;
    }
    tMemCardState state = State;
    if (ReadFailed) {
        ReadFailed = 0;
        SetState(kMC_CloseRead);
        return;
    }
    if (WriteFailed) {
        WriteFailed = 0;
        SetState(kMC_CloseWrite);
        return;
    }
    switch (state) {
    case kMC_Error:
    case kMC_WaitForFormat:
    case kMC_CloseWrite:
    case kMC_WriteDone:
    case 21:
    case kMC_CloseRead:
    case kMC_ReadDone:
    case 26:
    case kMC_DeleteDir:
        break;
    case kMC_WriteWaiting:
    case kMC_ReadWaiting:
        return;
    case kMC_CloseAfterError:
        if (!sceMcSync(1, 0, &gLastMcSyncResult)) {
            return;
        }
        break;
    case kMC_Idle:
        if (InfoWait > 0) {
            InfoWait--;
            if (InfoWait > 0) {
                break;
            }
        }
        if (HasSecondSlot) {
            StartGetInfo((InfoDevice + 1) % 2);
        } else {
            StartGetInfo(0);
        }
        break;
    case kMC_GetInfo:
        switch (CheckStep) {
        case 0:
            StartGetInfo(0);
            CheckStep++;
            return;
        case 1:
            if (HasSecondSlot) {
                StartGetInfo(1);
                CheckStep++;
                return;
            }
            break;
        }
        break;
    case kMC_StartGetDir:
        if (!GetResult(Device)) {
            StartGetSaveDir();
            return;
        }
        break;
    case kMC_StartFindSlot:
        if (!GetResult(Device)) {
            StartSlotInfo();
            return;
        }
        break;
    case kMC_WaitForDir:
        NumDirEntries = gLastMcSyncResult;
        if (NumDirEntries > MaxFiles) {
            NumDirEntries = MaxFiles;
        }
        MEM_fill(Files, 0, sizeof(Files));
        for (int i = 0; i < MaxFiles; i++) {
            unsigned char last = i + '1';
            for (int j = 0; j < NumDirEntries; j++) {
                int length = libc__strlen(DirEntries[j].EntryName);
                if (length && static_cast<unsigned char>(DirEntries[j].EntryName[length - 1]) == last) {
                    libc__strcpy_newlib_(Files[i].Name, DirEntries[j].EntryName);
                    break;
                }
            }
        }
        gLastMcSyncResult = 0;
        SetState(kMC_CheckFiles);
        return;
    case kMC_OpenIconSys:
        FileHandle = gLastMcSyncResult;
        SetState(kMC_ReadIconSys);
        return;
    case kMC_ReadIconSys:
        ShiftJISToAscii(this, Files[FileSlot].Title, reinterpret_cast<const short*>(gMemCardIconSys.Title));
        SetState(kMC_CloseIconSys);
        return;
    case kMC_CloseIconSys:
        SetState(kMC_FindSaveData);
        return;
    case kMC_FindSaveData:
        if (SaveEntry.FileSizeByte != SaveDataSize) {
            SetBrokenFile(FileSlot);
            SetState(kMC_NextFile);
        }
        SetState(kMC_FindListIcon);
        return;
    case kMC_FindListIcon:
        if (SaveEntry.FileSizeByte != 0x1F788) {
            SetBrokenFile(FileSlot);
            SetState(kMC_NextFile);
            return;
        }
    case kMC_CloseBadIconSys:
    case kMC_NextFile:
        for (FileSlot++; FileSlot < MaxFiles; FileSlot++) {
            if (HasFileName(FileSlot)) {
                sprintf(FilePath, "/%s/%s", Files[FileSlot].Name, "icon.sys");
                SetState(kMC_OpenIconSys);
                return;
            }
        }
    case kMC_CheckFiles:
        DisableFullSlots();
        break;
    case kMC_WaitForFindSlot:
        if (gLastMcSyncResult != 1) {
            ClearDirEntry();
        }
        gLastMcSyncResult = 0;
        break;
    case kMC_StartFormat:
        if (!Devices[InfoDevice].Formatted) {
            StartFormat();
            return;
        }
        break;
    case kMC_StartDelete:
        if (!GetResult(Device)) {
            StartDeleteIcon();
            return;
        }
        break;
    case kMC_StartCreate:
        if (!GetResult(Device)) {
            BytesWritten = 0;
            WriteSize = 0;
            SetState(kMC_MakeDir);
            return;
        }
        break;
    case kMC_LoadIcon: {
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
    case kMC_CreateIconSys:
    case kMC_CreateIcon:
    case kMC_CreateSaveData:
    case kMC_OpenForRead:
        FileHandle = gLastMcSyncResult;
        SetState(State + 1);
        return;
    case kMC_MakeDir:
    case kMC_WriteIconSys:
    case kMC_CloseNewIconSys:
    case kMC_WriteIcon:
    case kMC_CloseIcon:
        SetState(State + 1);
        return;
    case kMC_StartRead:
        if (!GetResult(Device)) {
            BytesRead = 0;
            SetState(kMC_OpenForRead);
            return;
        }
        break;
    case kMC_DeleteSaveData:
    case kMC_DeleteIcon:
    case kMC_DeleteIconSys:
        SetState(State + 1);
        return;
    case kMC_Write:
        SetState(kMC_WriteWaiting);
        return;
    case kMC_Read:
        if (gLastMcSyncResult != TransferSize) {
            gLastMcSyncResult = kMCResult_ReadIncomplete;
            SetState(kMC_Error);
            return;
        }
        SetState(kMC_ReadWaiting);
        return;
    }
    if (GetResult(Device) == kMCResult_SystemError || GetResult(Device) == sceMcResChangedCard) {
        ClearDeviceInfo();
    }
    if (GetResult(Device) == kMCResult_SystemError || GetResult(Device) == kMCResult_NoFormat) {
        ClearFiles();
    }
    State = kMC_Idle;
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

INCLUDE_ASM("util/bxps2memcard", initFileEntry__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::initFileEntry(int slot)
{
    Files[slot].Broken = 0;
    Files[slot].Disabled = 0;
    libc__strcpy_newlib_(Files[slot].Name, FileName);
    copyText(Files[slot].Title, TitleString);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CleanUp__11cPS2MemCard);
#ifdef SKIP_ASM
// Waits for a call that is under way, then forgets the files and the card. The loop clears the first card twice:
// it uses Device, not i.
void cPS2MemCard::CleanUp()
{
    if (InfoPending) {
        sceMcSync(0, 0, &gLastMcSyncResult);
    }
    InfoPending = tBool(0);
    Device = 0;
    for (int i = 0; i < 2; i++) {
        Devices[Device].CardType = 0;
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
        code = kSjisPunctuation[c - ' ' + 1 - offset];
    } else {
        code = kSjisAsciiRanges[range][0] + c - kSjisAsciiRanges[range][1];
    }
    return (code << 8) | (code >> 8);
}
#endif

INCLUDE_ASM("util/bxps2memcard", shiftJISToAscii__Fi);
#ifdef SKIP_ASM
// The character of a Shift-JIS code (low byte first); 0 for one outside the 0x81 and 0x82 rows.
unsigned char shiftJISToAscii(int code)
{
    ASSERT(code >= 0);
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

INCLUDE_ASM("util/bxps2memcard", memCardFreeBlock__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool it came from, otherwise to REAL. A copy of an inline function of a header
// (other units end with the same code); nothing in this file calls it.
void memCardFreeBlock(void* block)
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
