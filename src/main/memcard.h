// The memory card overlay manager (SSX Tricky's cMCOverlayManager, src/main/memcard.cpp there, is the same class one
// year on). This game's layout and virtual functions are written from its assembly; the class name is Tricky's.
#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

#include "bxassert.h"
#include "common.h"
#include "util/bxps2memcard.h"

// What is saved or loaded (SSX Tricky's names, the same values).
enum tMCFileType {
    kMCFileType_Replay = 0,
    kMCFileType_Settings = 1
};

// Descriptive names: how many bytes each writes, and what the save's icon files count for in the progress.
enum { kSettingsSaveSize = 0x1274, kReplaySaveSize = 0x110000, kSaveIconsSize = 0x1FB88 };

// What the overlay is doing. SSX Tricky's names (SSX 3's), by the functions that each state updates and draws; this
// game's numbers. An enum: retail stores it past loads of ints.
enum tMCOverlayManagerState {
    kMCOverlay_Idle = 0,
    kMCOverlay_Done = 1,
    kMCOverlay_CheckCardsWait = 2,
    kMCOverlay_CheckCards = 3,
    kMCOverlay_NoCardsError = 4,
    kMCOverlay_CardInvalid = 5,
    kMCOverlay_DeviceWait = 6, // descriptive: on the way to the other slot
    kMCOverlay_ReadingCard = 7,
    kMCOverlay_Save = 8,
    // 9
    kMCOverlay_OverwriteConfirm = 10,
    kMCOverlay_FormatConfirm = 11,
    kMCOverlay_FormatProgress = 12,
    kMCOverlay_FormatFailed = 13,
    kMCOverlay_CreateFile = 14,
    kMCOverlay_SaveProgress = 15,
    kMCOverlay_SaveClosing = 16,
    kMCOverlay_SaveDone = 17,
    kMCOverlay_SaveFailed = 18,
    kMCOverlay_SaveTooBig = 19,
    kMCOverlay_NoFreeBlocks = 20,
    kMCOverlay_DeleteConfirm = 21,
    kMCOverlay_DeleteStartWait = 22, // descriptive
    kMCOverlay_DeleteProgress = 23,
    kMCOverlay_DeleteDone = 24,
    kMCOverlay_DeleteFailed = 25,
    kMCOverlay_Load = 26,
    kMCOverlay_LoadStart = 27,
    kMCOverlay_LoadProgress = 28,
    kMCOverlay_LoadClosing = 29,
    kMCOverlay_LoadDoneWait = 30,
    kMCOverlay_LoadDone = 31,
    kMCOverlay_LoadFailed = 32
};

// Size 0x174. The virtual functions are declared in the order of the retail vtable (0x002B7A00); their names are
// Tricky's, or this game's addresses.
class cMCOverlayManager {
public:
    cMCOverlayManager();

    void writeSetFileType(int mode);
    void setTitleString(int slot);
    void drawCheckCards();
    void drawCheckCardsWait();
    void drawDeleteConfirm();
    void drawDeleteStartWait();
    void drawDeleteProgress();
    void drawDeleteDone();
    void drawDeleteFailed();
    void drawOverwriteConfirm();
    void drawNoCardsError();
    void drawCardInvalid();
    void drawDeviceWait();
    void drawReadingCard();
    void drawFormatConfirm();
    void drawFormatProgress();
    void drawFormatFailed();
    void drawSaveFailed();
    void drawSaveDone();
    void drawLoadFailed();
    void drawLoadDone();
    void drawSaveTooBig();
    void drawNoFreeBlocks();
    void clearSlotName(int index);
    void getSlotText(int slot, unsigned short* title); // the text of a save slot
    void ManagerGainState();
    void ManagerLoseState();
    void drawFileScreen();
    void drawManagerState(); // does what the current state asks for
    void UpdateCheckCardsWait();
    void UpdateDeviceWait();
    void UpdateFormatProgress();
    void UpdateFormatFailed();
    void UpdateCreateFile();
    void UpdateSaveClosing();
    void UpdateCheckCards();
    void UpdateCardInvalid();
    void UpdateReadingCard();
    void UpdateNoCardsError();
    void CheckForCard(int readFormatted);
    void UpdateFormatConfirm();
    void UpdateSaveFailed();
    void UpdateSaveTooBig();
    void UpdateNoFreeBlocks();
    void UpdateSaveDone();
    void UpdateSaveProgress();
    void update(); // the update
    void UpdateSave();
    void UpdateLoad();
    void UpdateLoadFailed();
    void UpdateLoadStart();
    void UpdateLoadProgress();
    void UpdateDeleteConfirm();
    void UpdateDeleteFailed();
    void UpdateDeleteDone();
    void UpdateOverwriteConfirm();
    void UpdateLoadDoneWait();
    void UpdateLoadClosing();
    void UpdateDeleteStartWait();
    void UpdateDeleteProgress();
    void SetState(int state);
    void WriteData(char* data, int size);
    void WriteFailed();
    void ReadData(char* data, int size);
    void ReadFailed();
    void SettingsWriteStart();
    void popState();
    void pushState();
    void cleanUp();
    void readSetSize(int size);
    void readClose();
    void readSetFileType(int mode);
    void writeSetSize(int size);
    // Descriptive name: what writeSetSize does, inlined in the other units.
    void setSaveSize(int size)
    {
        ASSERT(mpMemCard != 0);
        mpMemCard->SaveDataSize = size;
        mSize = size + kSaveIconsSize;
    }
    // Descriptive name: what readSetFileType does, inlined in the other units.
    void setLoadFileType(int mode)
    {
        ASSERT(mpMemCard != 0);
        mFileType = mode;
        mpMemCard->setFileType(mode);
        mSave = 0;
    }
    // Descriptive name (an inline of the original, inferred from the xori test).
    bool isDone() const { return mState == kMCOverlay_Done; }
    void writeClose();
    int isManagerSaved();
    bool isManagerLoaded();
    bool isManagerDone();
    void ManagerStart();

    virtual ~cMCOverlayManager();
    virtual void callbackWriteStart();
    virtual int callbackWriteUpdate(int remaining); // writes the next part
    virtual void callbackWriteEnd();
    virtual void callbackWriteFailed(); // the write failed
    virtual void callbackLoadStart();
    virtual void callbackReadStart();
    virtual int callbackReadUpdate(int remaining); // reads the next part
    virtual int callbackReadEnd();
    virtual void callbackReadFailed(); // the read failed
    // Shows a question with up to two answers: the first of them on X and the second on triangle, or the reverse.
    virtual void drawQuestion(const unsigned short* text, const unsigned short* first, const unsigned short* second,
                               int firstOnX);
    virtual void drawMessage(const unsigned short* text); // shows a message
    virtual void drawSaveScreen();
    virtual void drawSaving();
    virtual int getInput();
    virtual void drawCardWarning();
    virtual void onAccept();
    virtual void onCancel();
    virtual void onCursorMove();
    virtual void onDeviceMove();
    virtual void onCursorBlocked();
    virtual void onCardIdle();
    virtual void closeMessageBox();
    virtual void drawLoadScreen();
    virtual void drawLoading();
    virtual void UpdateLoadDone();

    /* 0x000 */ int mFileType; // tMCFileType
    /* 0x004 */ int mSave; // to save, not to load
    /* 0x008 */ int mCardChanged; // the card has to be read again
    /* 0x00C */ int mCanSaveTo; // what the selected slot can be used for
    /* 0x010 */ int mCanLoadFrom;
    /* 0x014 */ int mCanDelete;
    /* 0x018 */ tBool mCanCancel; // descriptive name: whether triangle leaves
    /* 0x01C */ int mSaved; // the last save got through
    /* 0x020 */ int mSavedSize; // bytes given to the card so far
    /* 0x024 */ int mLoadedSize; // and asked from it
    /* 0x028 */ int mSize; // of the whole save, kSaveIconsSize among it
    /* 0x02C */ int mFileCursor; // the slot chosen
    /* 0x030 */ int mStackDepth; // the depth of the state stack
    /* 0x034 */ int mDisplayWaitTicks; // how many updates the state still waits
    /* 0x038 */ float mProgress; // the transfer's progress
    /* 0x03C */ float mFlash; // the alpha the warning is drawn with
    /* 0x040 */ float mFlashStep; // and how it changes in an update
    /* 0x044 */ tMCOverlayManagerState mState;
    /* 0x048 */ char mSlotNames[4][0x20]; // descriptive name; only ever cleared (clearSlotName)
    /* 0x0C8 */ char Unknown0C8[0x20]; // nothing uses it: as long as a fifth name
    /* 0x0E8 */ unsigned short mActiveTitleString[0x21]; // the title of the save in hand
    /* 0x12C */ tMCOverlayManagerState mStateStack[0x10]; // the state stack
    /* 0x16C */ cPS2MemCard* mpMemCard;
};

#endif /* MAIN_MEMCARD_H */
