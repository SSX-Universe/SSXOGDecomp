// The memory card overlay manager (SSX Tricky's cMCOverlayManager, src/main/memcard.cpp there, is the same class one
// year on). This game's layout and virtual functions are written from its assembly; the class name is Tricky's.
#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

#include "bxassert.h"
#include "common.h"
#include "util/bxps2memcard.h"

// Descriptive name: what the overlay is doing. An enum: retail stores it past loads of ints.
enum tMCState { kMCState0 };

// Size 0x174. The virtual functions are declared in the order of the retail vtable (0x002B7A00); their names are
// this game's addresses.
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
    void drawDeviceMessage();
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
    void countDownToIdle();
    void UpdateFormatProgress();
    void UpdateFormatFailed();
    void UpdateCreateFile();
    void UpdateSaveClosing();
    void UpdateCheckCards();
    void UpdateCardInvalid();
    void UpdateReadingCard();
    void UpdateNoCardsError();
    void CheckForCard(int choice);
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
        ASSERT(Unknown16C != 0);
        Unknown16C->SaveDataSize = size;
        Unknown28 = size + 0x1FB88;
    }
    // Descriptive name: what readSetFileType does, inlined in the other units.
    void setLoadFileType(int mode)
    {
        ASSERT(Unknown16C != 0);
        Unknown00 = mode;
        Unknown16C->setFileType(mode);
        Unknown04 = 0;
    }
    // Descriptive name (an inline of the original, inferred from the xori test).
    bool isUnknown44() const { return Unknown44 == 1; }
    void writeClose();
    int canCancel();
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
    // Shows a question with up to two answers.
    virtual void drawQuestion(const unsigned short* text, const unsigned short* first, const unsigned short* second,
                               int flag);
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
    virtual void func_001DC3E8();
    virtual void closeMessageBox();
    virtual void drawLoadScreen();
    virtual void drawLoading();
    virtual void UpdateLoadDone();

    /* 0x000 */ int Unknown00; // the card's use: setFileType's argument
    /* 0x004 */ int Unknown04;
    /* 0x008 */ int Unknown08;
    /* 0x00C */ int Unknown0C;
    /* 0x010 */ int mCanSaveTo;
    /* 0x014 */ int mCanLoadFrom;
    /* 0x018 */ tBool mCanDelete;
    /* 0x01C */ int mCanCancel;
    /* 0x020 */ int Unknown20; // bytes written
    /* 0x024 */ int Unknown24; // bytes read
    /* 0x028 */ int Unknown28;
    /* 0x02C */ int Unknown2C;
    /* 0x030 */ int Unknown30; // the depth of the state stack
    /* 0x034 */ int Unknown34;
    /* 0x038 */ float Unknown38; // the transfer's progress
    /* 0x03C */ float Unknown3C; // the alpha its text is drawn with
    /* 0x040 */ float Unknown40;
    /* 0x044 */ tMCState Unknown44; // the state
    /* 0x048 */ char Unknown48[4][0x20];
    /* 0x0C8 */ char Unknown0C8[0x20];
    /* 0x0E8 */ unsigned short Unknown0E8[0x21]; // the save's title
    /* 0x12A */ char Unknown12A[2];
    /* 0x12C */ tMCState Unknown12C[0x10]; // the state stack
    /* 0x16C */ cPS2MemCard* Unknown16C;
};

#endif /* MAIN_MEMCARD_H */
