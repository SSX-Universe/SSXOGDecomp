#ifndef UTIL_BXPS2MEMCARD_H
#define UTIL_BXPS2MEMCARD_H

// This game's memory card class, written from its assembly. SSX Tricky's cPS2MemCard (util/bxps2memcard, with a
// cMemCard base in util/bxmemcard) is the same code one year on: the class and method names are Tricky's where a
// method here does the same thing. Here the class has no base and no virtual functions, the save files are named
// by slot number, and the layout is its own.

// The results of a call to a card that this game tests: the library's own and, below -10000, the game's (descriptive
// names, SSX Tricky's).
enum tMemCardResult {
    kMCResult_NoFormat = -2,
    kMCResult_SystemError = -10,       // the library's errors of the card's hardware all become this one
    kMCResult_ReadIncomplete = -10001, // less was read than asked for
    kMCResult_WrongCardType = -10002   // not a PS2 memory card
};

// Descriptive names: tMemCardDevice's CardType, as libmc gives it.
enum tMemCardType { kMemCardType_None = 0, kMemCardType_PS1 = 1, kMemCardType_PS2 = 2, kMemCardType_PocketStation = 3 };

// What is known of one card. Size 0x14. (Tricky's has the same members four bytes lower and a Changed flag.)
struct tMemCardDevice {
    /* 0x00 */ int Type;
    /* 0x04 */ int CardType; // tMemCardType; descriptive name
    /* 0x08 */ int FreeSpace;
    /* 0x0C */ int Result; // the last libmc result for the device
    /* 0x10 */ int Formatted;
};

// One save slot. Size 0x6C.
struct tMemCardFile {
    /* 0x00 */ int Broken;
    /* 0x04 */ int Disabled; // the card has no room to create it
    /* 0x08 */ char Name[0x20];
    /* 0x28 */ unsigned short Title[0x22];
};

// libmc's file time (Sony's names).
struct sceMcStDateTime {
    /* 0x0 */ unsigned char Resv2;
    /* 0x1 */ unsigned char Sec;
    /* 0x2 */ unsigned char Min;
    /* 0x3 */ unsigned char Hour;
    /* 0x4 */ unsigned char Day;
    /* 0x5 */ unsigned char Month;
    /* 0x6 */ unsigned short Year;
};

// A libmc directory entry (Sony's names; EntryName is unsigned char in libmc.h, char here for the string calls).
// Size 0x40.
struct sceMcTblGetDir {
    /* 0x00 */ sceMcStDateTime _Create;
    /* 0x08 */ sceMcStDateTime _Modify;
    /* 0x10 */ unsigned int FileSizeByte;
    /* 0x14 */ unsigned short AttrFile;
    /* 0x16 */ unsigned short Reserve1;
    /* 0x18 */ unsigned int Reserve2;
    /* 0x1C */ unsigned int PdaAplNo;
    /* 0x20 */ char EntryName[0x20];
};

// What Update is doing. SSX Tricky's names (descriptive there too) by what each state does here: its numbers are others.
// In retail State has a type of its own, as stores to the ints beside it do not make Update read it again.
enum tMemCardState {
    kMC_Idle = 0, // nothing to do
    kMC_Error = 1, // a call failed: closes the file
    kMC_CloseAfterError = 2,
    kMC_GetInfo = 3,
    kMC_StartGetDir = 4, // lists the saves on the card, 5 to 13
    kMC_WaitForDir = 5,
    kMC_CheckFiles = 6, // looks at each save: is it whole?
    kMC_OpenIconSys = 7,
    kMC_CloseIconSys = 8,
    kMC_ReadIconSys = 9,
    kMC_FindSaveData = 10, // and has it the right size?
    kMC_FindListIcon = 11,
    kMC_CloseBadIconSys = 12, // it could not be read
    kMC_NextFile = 13,
    kMC_StartFormat = 14, // formats the card
    kMC_WaitForFormat = 15,
    kMC_StartDelete = 16, // deletes a save, 41 to 44
    kMC_StartCreate = 17, // makes a save's folder and its icons, 29 to 37
    kMC_Write = 18, // writes a save, 18 to 20 and 38
    kMC_CloseWrite = 19,
    kMC_WriteDone = 20,
    kMC_StartRead = 22, // reads a save, 23 to 25, 39 and 40
    kMC_Read = 23,
    kMC_CloseRead = 24,
    kMC_ReadDone = 25,
    kMC_StartFindSlot = 27, // looks a save up, for its size
    kMC_WaitForFindSlot = 28,
    kMC_MakeDir = 29,
    kMC_CreateIconSys = 30,
    kMC_WriteIconSys = 31,
    kMC_CloseNewIconSys = 32,
    kMC_LoadIcon = 33, // 33 to 36: three times, for the three icons
    kMC_CreateIcon = 34,
    kMC_WriteIcon = 35,
    kMC_CloseIcon = 36,
    kMC_CreateSaveData = 37,
    kMC_WriteWaiting = 38, // open, for more data or the end
    kMC_OpenForRead = 39,
    kMC_ReadWaiting = 40, // the same for reading
    kMC_DeleteSaveData = 41,
    kMC_DeleteIcon = 42,
    kMC_DeleteIconSys = 43,
    kMC_DeleteDir = 44,
};

// Size 0xC80.
class cPS2MemCard {
public:
    cPS2MemCard();
    ~cPS2MemCard();
    void Init();
    void setFileType(int mode);
    void SetDevice(int device);
    // Descriptive name; an inline of the original, inferred from cMemCardBootScreen::update
    int getDevice() const { return Device; }
    void GetDir();
    void StartGetSaveDir();
    int GetNumFiles();
    void RequestSlotInfo(int slot); // looks the save in the slot up on the card, for GetDataSize; descriptive name
    void StartSlotInfo(); // descriptive name
    void Format();
    void StartFormat();
    void DeleteFileSlot(int slot);
    int GetDataSize();
    void StartDeleteIcon();
    void CheckDevice();
    void ClearCardChanged();
    void CreateFileSlot(int slot);
    void WriteData(char* data, int size);
    bool IsWriteWaiting();
    void SetWriteFailed();
    void SetWriteClose();
    void StartFileSlotRead(int slot);
    void ReadData(char* data, int size);
    bool IsReadWaiting();
    void SetReadFailed();
    void SetReadClose();
    void SetState(int state);
    bool StartGetInfo(int device);
    bool IsBusy();
    int GetResult(int device);
    void ClearDeviceInfo();
    void ClearFiles();
    void ClearDirEntry();
    int GetCardType(int device); // device: unused, but every caller passes its Device
    bool IsInvalid(int device);
    int GetFreeSpace(int device);
    bool IsAvailable(int device);
    bool hasDeviceError(int device);
    bool IsFormatted(int device);
    bool CardChanged(int device);
    void GetStatus(int device, unsigned short* text);
    int countAvailableDevices(); // how many cards are available
    void GetFileSlotName(int slot, char* name);
    void GetTitleString(int slot, unsigned short* title);
    void SetTitleString(const char* title);
    bool HasFileName(int slot);
    void SetBrokenFile(int slot);
    bool IsFileSlotBroken(int slot);
    bool IsFileSlotDisabled(int slot);
    void Update();
    void DisableFullSlots();
    void initFileEntry(int slot); // fills the slot in from the file name and title in use
    void CleanUp();
    bool IsSystemError(int result);

    // Whether the card's directory is being read (states 4 to 13). Descriptive name; an inline function in retail,
    // which tests it apart from the state before it.
    bool isReadingDir() { return State >= 4 && State < 14; }

    // The card blocks a save of size bytes takes, with its icons and directory.
    static int SpaceRequired(int size) { return (size + 0x3FF) / 1024 + 0x8A; }

    /* 0x000 */ tMemCardState State;
    /* 0x004 */ int FileType; // setFileType's argument, a tMCFileType; descriptive name
    /* 0x008 */ int TitleLineFeed; // where the second line of the save's title starts (Tricky's name)
    /* 0x00C */ int Device; // the current device
    /* 0x010 */ int MaxFiles;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int FileHandle;
    /* 0x01C */ int DeleteSlot; // the slot that DeleteFileSlot deletes, or that RequestSlotInfo looks up
    /* 0x020 */ int TransferSize;
    /* 0x024 */ int SaveDataSize;
    /* 0x028 */ int BytesWritten; // descriptive names, these three
    /* 0x02C */ int WriteSize; // the write under way
    /* 0x030 */ int BytesRead;
    /* 0x034 */ int FileSlot;
    /* 0x038 */ char* TransferData;
    /* 0x03C */ void* LoadBuffer;
    /* 0x040 */ int IconNumber; // the next of the three icon files; descriptive name
    /* 0x044 */ int LoadSize;
    /* 0x048 */ int LoadHandle;
    /* 0x04C */ tBool InfoPending; // a libmc call is under way (Tricky's Unknown3C)
    /* 0x050 */ int ReadFailed;
    /* 0x054 */ int WriteFailed;
    /* 0x058 */ int HasSecondSlot; // whether both slots are used; descriptive name
    /* 0x05C */ int InfoDevice; // the device of the last StartGetInfo
    /* 0x060 */ int InfoWait; // updates until the next StartGetInfo; descriptive name
    /* 0x064 */ int CheckStep; // which slot CheckDevice asks next; descriptive name
    /* 0x068 */ int NumDirEntries;
    /* 0x06C */ unsigned short TitleString[0x21];
    /* 0x0AE */ char FileTypeName[0x8]; // "SET" or "REP", in the save's name; descriptive name
    /* 0x0B6 */ char FilePath[0x40];
    /* 0x0F6 */ char FileName[0x20];
    /* 0x116 */ char IconPath[0x30];
    /* 0x148 */ tMemCardDevice Devices[2];
    /* 0x170 */ tMemCardFile Files[16];
    // libmc fills its entries by DMA: on 64-byte boundaries.
    /* 0x840 */ sceMcTblGetDir SaveEntry __attribute__((aligned(64))); // the entry StartSlotInfo reads
    /* 0x880 */ sceMcTblGetDir DirEntries[16];
};

// The second argument of both is 16-bit text; nothing uses the first.
void AsciiToShiftJIS(void*, unsigned short* dest, const unsigned short* src);
void ShiftJISToAscii(void*, unsigned short* dest, const short* src);

#endif /* UTIL_BXPS2MEMCARD_H */
