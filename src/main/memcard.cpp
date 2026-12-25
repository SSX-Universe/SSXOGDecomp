#include "common.h"
#include "main/memcard.h"
#include "string.h"
#include "bxassert.h"
#include "realmem.h"
#include "bx/appman.h"

#ifdef SKIP_ASM
#include "main/gametable.h"
#include "ui/overlaytextcolours.h"
// The text of a string id (the second argument is not set at these calls).
unsigned short* getUnquotedString(int id); // the text of a string id
void formatText(unsigned short* dest, const unsigned short* format, ...);
unsigned short* widenText(unsigned short* dest, const char* src);
extern "C" int sprintf(char* dest, const char* format, ...);
extern "C" int MEM_checksum(const void* data, int size); // a checksum of the block
class cUnknownTextTable;
const unsigned short* LOCALE_getstr(cUnknownTextTable* table, int id); // the text of a string id
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
extern "C" char* libc__strcpy_newlib_(char* dest, const char* src);
// What the save holds: its last two words mark and check it.
struct tMemCardSettingsBlock {
    char Unknown0000[0x126C];
    int Checksum;
    int Magic;
};
extern cGameData gGameData;
extern tRaceRoster D_0027B810;
struct tMemCardTrackName {
    char Unknown00[8];
    const char* Unknown08;
    char Unknown0C[0xC];
};
extern tMemCardTrackName gVenueRecords[];
#endif

INCLUDE_ASM("main/memcard", __17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::cMCOverlayManager()
{
    Unknown04 = 0;
    Unknown44 = 0;
    Unknown2C = 0;
    Unknown38 = 0;
    Unknown30 = 0;
    Unknown34 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    mCanSaveTo = 0;
    mCanLoadFrom = 0;
    mCanDelete = 0;
    Unknown28 = 0;
    Unknown20 = 0;
    mCanCancel = 0;
    Unknown3C = 0;
    Unknown00 = 1;
    Unknown40 = 0.01667f;
    MEM_fill(Unknown0E8, 0, 0x42);
    Unknown16C = 0;
    for (int i = 0; i < 4; i++) {
        clearSlotName(i);
    }
}
#endif

INCLUDE_ASM("main/memcard", _$_17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::~cMCOverlayManager()
{
}
#endif

INCLUDE_ASM("main/memcard", writeSetFileType__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::writeSetFileType(int mode)
{
    ASSERT(Unknown16C != 0);
    Unknown00 = mode;
    Unknown16C->setFileType(mode);
    Unknown04 = 1;
}
#endif

INCLUDE_ASM("main/memcard", setTitleString__17cMCOverlayManageri);
// 96.9%: the track index and the table address come out in each other's registers
#ifdef SKIP_ASM
void cMCOverlayManager::setTitleString(int slot)
{
    ASSERT(Unknown16C != 0);
    char title[0x40];
    if (Unknown00 == 0) {
        char name[0x10];
        libc__strcpy_newlib_(name, gVenueRecords[D_0027B810.Track].Unknown08);
        sprintf(title, "SSX Replay%d %s", slot + 1, name);
    } else {
        strcpy(title, "SSX Game/Options");
    }
    Unknown16C->SetTitleString(title);
    widenText(Unknown0E8, title);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCheckCards()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0xA5), Unknown16C->Device + 1);
    drawMessage(text);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCheckCardsWait()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0xA5), Unknown16C->Device + 1);
    drawMessage(text);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteConfirm()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x7F), Unknown0E8);
    drawQuestion(text, getUnquotedString(0x77), getUnquotedString(0x78), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteStartWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteStartWait()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x81), Unknown0E8);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteProgress()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x81), Unknown0E8);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteDone()
{
    drawQuestion(getUnquotedString(0x83), getUnquotedString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteFailed()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        drawQuestion(getUnquotedString(0x9E), getUnquotedString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(0x93), Unknown16C->Device + 1);
        drawQuestion(text, getUnquotedString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawOverwriteConfirm()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x80), Unknown0E8);
    drawQuestion(text, getUnquotedString(0x77), getUnquotedString(0x78), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoCardsError()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x85), Unknown16C->Device + 1);
    drawQuestion(text, getUnquotedString(0x86), getUnquotedString(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCardInvalid()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x9A), Unknown16C->Device + 1);
    drawQuestion(text, getUnquotedString(0x86), getUnquotedString(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeviceMessage__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeviceMessage()
{
    if (Unknown16C->Device != 0) {
        drawMessage(getUnquotedString(0x90));
    } else {
        drawMessage(getUnquotedString(0x8F));
    }
}
#endif

INCLUDE_ASM("main/memcard", drawReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawReadingCard()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x8E), Unknown16C->Device + 1);
    drawMessage(text);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatConfirm()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x89), Unknown16C->Device + 1);
    drawQuestion(text, getUnquotedString(0x77), getUnquotedString(0x79), 0);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatProgress()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x8A), Unknown16C->Device + 1);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatFailed()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        drawQuestion(getUnquotedString(0x9E), getUnquotedString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(0x94), Unknown16C->Device + 1);
        drawQuestion(text, getUnquotedString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawSaving__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaving()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0x75), Unknown0E8);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawSaveFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveFailed()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        drawQuestion(getUnquotedString(0x9E), getUnquotedString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(0x92), Unknown16C->Device + 1);
        drawQuestion(text, getUnquotedString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawSaveDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveDone()
{
    drawQuestion(getUnquotedString(0x82), getUnquotedString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawLoading__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoading()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0xAA), Unknown0E8);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawLoadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoadFailed()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        drawQuestion(getUnquotedString(0x9E), getUnquotedString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(0x95), Unknown16C->Device + 1);
        drawQuestion(text, getUnquotedString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoadDone()
{
    drawQuestion(getUnquotedString(0x9D), getUnquotedString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveTooBig()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0xAD), Unknown16C->Device + 1, cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize));
    drawQuestion(text, getUnquotedString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoFreeBlocks()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(0xAD), Unknown16C->Device + 1, cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize));
    drawQuestion(text, getUnquotedString(0x86), getUnquotedString(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", clearSlotName__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::clearSlotName(int index)
{
    Unknown48[index][0] = 0;
}
#endif

INCLUDE_ASM("main/memcard", getSlotText__17cMCOverlayManageriPUs);
// 95.6%: the last two calls are laid out slightly differently
#ifdef SKIP_ASM
void cMCOverlayManager::getSlotText(int slot, unsigned short* title)
{
    if (static_cast<unsigned int>(Unknown44 - 2) < 2 || Unknown44 == 7) {
        widenText(title, "");
    } else if (!Unknown16C->IsAvailable(Unknown16C->Device) || Unknown16C->IsInvalid(Unknown16C->Device)) {
        widenText(title, "");
    } else if (Unknown04 != 0) {
        Unknown16C->GetTitleString(slot, title);
    } else {
        if (Unknown16C->IsFileSlotDisabled(slot)) {
            copyText(title, LOCALE_getstr(static_cast<cUnknownTextTable*>(D_002852F8.TextTable), 0x7E));
        } else {
            Unknown16C->GetTitleString(slot, title);
        }
        ASSERT(Unknown16C != 0);
    }
}
#endif

INCLUDE_ASM("main/memcard", SetState__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::SetState(int state)
{
    switch (state) {
    case 1:
        Unknown16C->CleanUp();
        break;
    case 3:
        Unknown2C = 0;
        Unknown16C->CheckDevice();
        break;
    case 21:
        // pushState, in line.
        ASSERT(Unknown30 < 15);
        Unknown12C[Unknown30++] = Unknown44;
        break;
    case 2:
    case 6:
        Unknown2C = 0;
        Unknown34 = 30;
        break;
    case 7:
        Unknown2C = 0;
        Unknown08 = 0;
        Unknown34 = 30;
        Unknown16C->GetDir();
        break;
    case 12:
        Unknown16C->Format();
        break;
    case 14:
        setTitleString(Unknown2C);
        Unknown38 = 0.0f;
        Unknown20 = 0x1FB88;
        Unknown16C->Unknown28 = 0;
        Unknown16C->Unknown2C = 0;
        Unknown16C->CreateFileSlot(Unknown2C);
        break;
    case 15:
        callbackWriteStart();
        break;
    case 27:
        Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
        Unknown16C->Unknown30 = 0;
        Unknown24 = 0x1FB88;
        Unknown38 = 0.0f;
        callbackLoadStart();
        Unknown16C->StartFileSlotRead(Unknown2C);
        break;
    case 28:
        callbackReadStart();
        break;
    case 22:
        Unknown34 = 30;
        break;
    case 23:
        Unknown16C->DeleteFileSlot(Unknown2C);
        break;
    case 17:
        Unknown16C->initFileEntry(Unknown2C);
        mCanCancel = 1;
        break;
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 16:
    case 18:
    case 19:
    case 20:
    case 24:
    case 25:
    case 26:
    case 29:
    case 30:
    case 31:
        break;
    }
    Unknown44 = state;
}
#endif

INCLUDE_ASM("main/memcard", ManagerGainState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerGainState()
{
    ASSERT(Unknown16C == 0);
    Unknown16C = new ("MemCard", 0) cPS2MemCard;
    Unknown40 = 0.01667f;
    Unknown3C = 0;
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoseState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerLoseState()
{
    delete Unknown16C;
    Unknown16C = 0;
}
#endif

INCLUDE_ASM("main/memcard", update__17cMCOverlayManager);
#ifdef SKIP_ASM
// 90.7%: 24 bytes shorter; the early case's place and some registers differ (checked against the assembly)
// The dialogue's update: fades its text in and out, follows the card (and the chosen slot), then runs the state and
// shows it.
void cMCOverlayManager::update()
{
    if (Unknown44 == 1) {
        func_001DC3E8();
        closeMessageBox();
        return;
    }
    Unknown3C += Unknown40;
    float limit;
    bool past;
    if (Unknown40 < 0.0f) {
        limit = 0.2f;
        past = Unknown3C < limit;
    } else {
        limit = 1.0f;
        past = limit < Unknown3C;
    }
    if (past) {
        Unknown3C = limit;
        Unknown40 = -Unknown40;
    }
    Unknown0C = 0;
    mCanSaveTo = 0;
    mCanLoadFrom = 0;
    mCanDelete = 0;
    if (Unknown16C->IsBusy() || (Unknown44 != 0x12 && Unknown44 != 0x20 && Unknown44 != 0x19)) {
        Unknown16C->Update();
        if (Unknown44 == 8 || Unknown44 == 0x1A) {
            mCanDelete = 1;
            int usable = 0;
            if (Unknown16C->IsAvailable(Unknown16C->Device) && !Unknown16C->IsFileSlotBroken(Unknown2C)) {
                if (!Unknown16C->IsFileSlotDisabled(Unknown2C)) {
                    usable = 1;
                }
            }
            Unknown0C = usable;
            int filled = 0;
            if (Unknown16C->IsFormatted(Unknown16C->Device) && Unknown16C->HasFileName(Unknown2C)
                && !Unknown16C->IsFileSlotBroken(Unknown2C)) {
                filled = static_cast<int>(Unknown16C->IsFileSlotDisabled(Unknown2C)) == 0;
            }
            mCanSaveTo = filled;
            if (Unknown44 == 0x1A) {
                mCanLoadFrom = 0;
            } else {
                mCanLoadFrom = Unknown16C->HasFileName(Unknown2C);
            }
        }
        if (Unknown16C->CardChanged(Unknown16C->Device)) {
            Unknown16C->ClearCardChanged();
            Unknown08 = 1;
        }
    }
    switch (Unknown44) {
    case 2:
        UpdateCheckCardsWait();
        break;
    case 3:
        UpdateCheckCards();
        break;
    case 4:
        UpdateNoCardsError();
        break;
    case 5:
        UpdateCardInvalid();
        break;
    case 6:
        countDownToIdle();
        break;
    case 7:
        UpdateReadingCard();
        break;
    case 11:
        UpdateFormatConfirm();
        break;
    case 12:
        UpdateFormatProgress();
        break;
    case 13:
        UpdateFormatFailed();
        break;
    case 17:
        UpdateSaveDone();
        break;
    case 18:
        UpdateSaveFailed();
        break;
    case 19:
        UpdateSaveTooBig();
        break;
    case 20:
        UpdateNoFreeBlocks();
        break;
    case 14:
        UpdateCreateFile();
        break;
    case 15:
        UpdateSaveProgress();
        break;
    case 8:
        UpdateSave();
        break;
    case 16:
        UpdateSaveClosing();
        break;
    case 30:
        UpdateLoadDoneWait();
        break;
    case 31:
        UpdateLoadDone();
        break;
    case 32:
        UpdateLoadFailed();
        break;
    case 27:
        UpdateLoadStart();
        break;
    case 28:
        UpdateLoadProgress();
        break;
    case 26:
        UpdateLoad();
        break;
    case 29:
        UpdateLoadClosing();
        break;
    case 21:
        UpdateDeleteConfirm();
        break;
    case 22:
        UpdateDeleteStartWait();
        break;
    case 23:
        UpdateDeleteProgress();
        break;
    case 24:
        UpdateDeleteDone();
        break;
    case 25:
        UpdateDeleteFailed();
        break;
    case 10:
        UpdateOverwriteConfirm();
        break;
    }
    switch (Unknown44) {
    case 0:
        break;
    case 1:
    case 8:
    case 9:
    case 16:
    case 26:
    case 29:
        func_001DC3E8();
        closeMessageBox();
        break;
    case 6:
    case 12:
    case 15:
    case 22:
    case 23:
    case 28:
        closeMessageBox();
        break;
    case 2:
    case 3:
    case 7:
        closeMessageBox();
    case 4:
    case 5:
    case 10:
    case 11:
    case 13:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 24:
    case 25:
    case 31:
    case 32:
        func_001DC3E8();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", drawFileScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFileScreen()
{
    if (Unknown04 != 0) {
        drawSaveScreen();
    } else {
        drawLoadScreen();
    }
}
#endif

INCLUDE_ASM("main/memcard", drawManagerState__17cMCOverlayManager);
#ifdef SKIP_ASM
// Does what the state asks for (read from the jump table).
void cMCOverlayManager::drawManagerState()
{
    switch (Unknown44) {
    case 2:
        drawFileScreen();
        drawCheckCardsWait();
        break;
    case 3:
        drawFileScreen();
        break;
    case 8:
        drawSaveScreen();
        break;
    case 26:
        drawLoadScreen();
        break;
    case 4:
        drawFileScreen();
        drawNoCardsError();
        break;
    case 5:
        drawFileScreen();
        drawCardInvalid();
        break;
    case 6:
        drawFileScreen();
        drawDeviceMessage();
        break;
    case 11:
        drawSaveScreen();
        drawFormatConfirm();
        break;
    case 12:
        drawSaveScreen();
        drawFormatProgress();
        break;
    case 13:
        drawSaveScreen();
        drawFormatFailed();
        break;
    case 18:
        drawSaveScreen();
        drawSaveFailed();
        break;
    case 19:
        drawSaveScreen();
        drawSaveTooBig();
        break;
    case 20:
        drawSaveScreen();
        drawNoFreeBlocks();
        break;
    case 14:
    case 15:
    case 16:
        drawSaveScreen();
        drawSaving();
        break;
    case 17:
        drawSaveScreen();
        drawSaveDone();
        break;
    case 32:
        Unknown34 = 0;
        drawLoadScreen();
        drawLoadFailed();
        break;
    case 27:
    case 28:
    case 29:
        Unknown34 = 0x78;
        drawLoadScreen();
        drawLoading();
        break;
    case 30:
        drawLoadScreen();
        drawLoading();
        break;
    case 31:
        Unknown34 = 0;
        drawLoadScreen();
        drawLoadDone();
        break;
    case 7:
        drawFileScreen();
        drawReadingCard();
        break;
    case 10:
        drawSaveScreen();
        drawOverwriteConfirm();
        break;
    case 21:
        drawFileScreen();
        drawDeleteConfirm();
        break;
    case 22:
        drawFileScreen();
        drawDeleteStartWait();
        break;
    case 23:
        drawFileScreen();
        drawDeleteProgress();
        break;
    case 24:
        drawFileScreen();
        drawDeleteDone();
        break;
    case 25:
        drawFileScreen();
        drawDeleteFailed();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCheckCardsWait()
{
    if (Unknown34-- <= 0) {
        SetState(0x3);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
// Picks the screen once the cards have been looked at.
void cMCOverlayManager::UpdateCheckCards()
{
    if (!Unknown16C->IsBusy()) {
        if (!Unknown16C->countAvailableDevices()) {
            if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                SetState(5);
            } else {
                SetState(4);
            }
        } else {
            if (Unknown16C->Unknown58 && !Unknown16C->IsAvailable(Unknown16C->Device)) {
                Unknown16C->SetDevice(Unknown16C->Device == 0);
            }
            if (Unknown04) {
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    SetState(7);
                } else {
                    SetState(8);
                }
            } else if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                SetState(7);
            } else {
                SetState(0x1A);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateNoCardsError()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x20) {
            onCancel();
            SetState(1);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(2);
        } else {
            CheckForCard(1);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", CheckForCard__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::CheckForCard(int choice)
{
    if (!Unknown16C->IsAvailable(Unknown16C->Device)) {
        if (Unknown16C->Unknown58) {
            if (Unknown16C->IsAvailable(Unknown16C->Device == 0)) {
                Unknown16C->SetDevice(Unknown16C->Device == 0);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    SetState(7);
                } else if (Unknown04) {
                    SetState(8);
                } else {
                    SetState(0x1A);
                }
            } else if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                SetState(5);
            } else if (Unknown16C->IsInvalid(Unknown16C->Device == 0)) {
                Unknown16C->SetDevice(Unknown16C->Device == 0);
                SetState(5);
            } else if (Unknown44 != 4) {
                SetState(4);
            }
        } else if (Unknown16C->IsInvalid(Unknown16C->Device)) {
            SetState(5);
        } else if (Unknown44 != 4) {
            SetState(4);
        }
    } else if (Unknown16C->IsFormatted(Unknown16C->Device)) {
        if (choice) {
            SetState(7);
        }
    } else if (Unknown04) {
        SetState(8);
    } else {
        SetState(0x1A);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCardInvalid()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x20) {
            onCancel();
            SetState(1);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(2);
        } else if (!Unknown16C->IsAvailable(Unknown16C->Device)) {
            if (Unknown16C->Unknown58) {
                if (Unknown16C->IsAvailable(Unknown16C->Device == 0)) {
                    Unknown16C->SetDevice(Unknown16C->Device == 0);
                    if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                        SetState(7);
                    } else if (Unknown04) {
                        SetState(8);
                    } else {
                        SetState(0x1A);
                    }
                } else if (!Unknown16C->IsInvalid(Unknown16C->Device)) {
                    SetState(4);
                }
            } else if (!Unknown16C->IsInvalid(Unknown16C->Device)) {
                SetState(4);
            }
        } else if (Unknown16C->IsFormatted(Unknown16C->Device)) {
            SetState(7);
        } else if (Unknown04) {
            SetState(8);
        } else {
            SetState(0x1A);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", countDownToIdle__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::countDownToIdle()
{
    if (Unknown34-- <= 0) {
        SetState(0x2);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
// Once the countdown is over, picks the screen for the card in the slot.
void cMCOverlayManager::UpdateReadingCard()
{
    if (Unknown34-- <= 0 && !Unknown16C->IsBusy()) {
        if (Unknown08) {
            SetState(7);
            return;
        }
        if (Unknown04) {
            if (Unknown16C->IsAvailable(Unknown16C->Device)) {
                if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                    SetState(4);
                    return;
                }
                if (!Unknown16C->GetNumFiles()
                    && cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize)
                           > Unknown16C->GetFreeSpace(Unknown16C->Device)) {
                    SetState(0x14);
                    return;
                }
            } else {
                SetState(4);
                return;
            }
            SetState(8);
        } else {
            if (Unknown16C->IsAvailable(Unknown16C->Device)) {
                if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                    SetState(4);
                    return;
                }
            } else {
                SetState(4);
                return;
            }
            SetState(0x1A);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatConfirm()
{
    if (Unknown16C->GetResult(Unknown16C->Device) != 0 && Unknown16C->GetResult(Unknown16C->Device) != -2) {
        getInput();
        SetState(0xD);
    } else if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x800) {
            onCancel();
            SetState(8);
        } else if (buttons & 0x20) {
            onAccept();
            SetState(0xC);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatProgress()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            SetState(0xD);
        } else {
            SetState(0xE);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatFailed()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x80) {
            onAccept();
            SetState(8);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(8);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveFailed()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x80) {
            onAccept();
            SetState(7);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveTooBig()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x80) {
            onAccept();
            SetState(8);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(8);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateNoFreeBlocks()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x800) {
            onAccept();
            SetState(2);
        } else if (buttons & 0x20) {
            onCancel();
            SetState(1);
        } else {
            CheckForCard(0);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveDone()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x80) {
            onAccept();
            SetState(1);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(1);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCreateFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCreateFile()
{
    Unknown38 = static_cast<float>(Unknown16C->Unknown28) / static_cast<float>(Unknown28);
    if (Unknown16C->IsWriteWaiting() == true) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            SetState(0x12);
        } else {
            SetState(0xF);
        }
    } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        SetState(0x12);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveProgress()
{
    Unknown38 = static_cast<float>(Unknown16C->Unknown28) / static_cast<float>(Unknown28);
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        SetState(0x12);
        callbackWriteFailed();
    } else {
        bool waiting = Unknown16C->IsWriteWaiting();
        if (waiting == true) {
            if (Unknown20 < Unknown28) {
                if (!callbackWriteUpdate(Unknown28 - Unknown20)) {
                    WriteFailed();
                    return;
                }
            } else {
                writeClose();
                callbackWriteEnd();
                SetState(0x10);
            }
        } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            waiting = false;
            callbackWriteFailed();
            SetState(0x12);
        }
        ASSERT(waiting);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSave__17cMCOverlayManager);
#ifdef SKIP_ASM
// The slot screen's update: follows the card's state, then the buttons (save, load, the card and the slot chosen).
void cMCOverlayManager::UpdateSave()
{
    if (Unknown16C->IsBusy()) {
        return;
    }
    int buttons = getInput();
    if (!Unknown16C->countAvailableDevices()) {
        SetState(2);
        return;
    }
    if (Unknown16C->Unknown58 != 0 && !Unknown16C->IsAvailable(Unknown16C->Device)) {
        Unknown16C->SetDevice(Unknown16C->Device < 1u);
        SetState(6);
        return;
    }
    if (Unknown16C->IsInvalid(Unknown16C->Device)) {
        SetState(5);
        return;
    }
    if (Unknown08 && Unknown16C->IsFormatted(Unknown16C->Device)) {
        SetState(7);
        return;
    }
    if (!Unknown16C->GetNumFiles() && Unknown16C->IsFormatted(Unknown16C->Device)) {
        int size = cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize);
        if (Unknown16C->GetFreeSpace(Unknown16C->Device) < size) {
            SetState(0x14);
            return;
        }
    }
    if (buttons & 0x20) {
        onCancel();
        SetState(1);
    } else if (buttons & 0x800) {
        if (!Unknown16C->hasDeviceError(Unknown16C->Device) && Unknown0C) {
            onAccept();
            if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                if (!Unknown16C->HasFileName(Unknown2C)) {
                    int size = cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize);
                    if (Unknown16C->GetFreeSpace(Unknown16C->Device) < size) {
                        SetState(0x13);
                        return;
                    }
                }
                if (Unknown16C->HasFileName(Unknown2C)) {
                    Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
                    SetState(0xA);
                } else {
                    SetState(0xE);
                }
            } else {
                SetState(0xB);
            }
        }
    } else if (buttons & 0x40) {
        if (!Unknown16C->hasDeviceError(Unknown16C->Device) && mCanLoadFrom) {
            onAccept();
            Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
            SetState(0x15);
        }
    } else if (buttons & 0x100008) {
        onDeviceMove();
        if (Unknown16C->Device > 0) {
            int device = Unknown16C->Device - 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->SetDevice(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    SetState(7);
                }
            }
        }
    } else if (buttons & 0x80004) {
        onDeviceMove();
        if (Unknown16C->Device <= 0) {
            int device = Unknown16C->Device + 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->SetDevice(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    SetState(7);
                }
            }
        }
    } else if (buttons & 0x20001) {
        if (Unknown2C > 0) {
            onCursorMove();
            Unknown2C--;
        } else {
            onCursorBlocked();
        }
    } else if (buttons & 0x40002) {
        if (Unknown2C < Unknown16C->MaxFiles - 1) {
            onCursorMove();
            Unknown2C++;
        } else {
            onCursorBlocked();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveClosing()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            SetState(0x12);
        } else {
            SetState(0x11);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadFailed()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x80) {
            onAccept();
            SetState(7);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDoneWait()
{
    if (Unknown34-- <= 0) {
        SetState(0x1F);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDone()
{
    int buttons = getInput();
    if (buttons & 0x80) {
        onAccept();
        SetState(1);
    } else if (buttons & 0x800) {
        onAccept();
        SetState(1);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadStart()
{
    if (Unknown16C->IsReadWaiting() == true) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            SetState(0x20);
            callbackReadFailed();
        } else {
            SetState(0x1C);
        }
    } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        SetState(0x20);
        callbackReadFailed();
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadProgress()
{
    Unknown38 = static_cast<float>(Unknown16C->GetDataSize()) / static_cast<float>(Unknown28);
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        SetState(0x20);
        callbackReadFailed();
    } else {
        bool waiting = Unknown16C->IsReadWaiting();
        if (waiting == true) {
            if (Unknown24 < Unknown28) {
                if (!callbackReadUpdate(Unknown28 - Unknown24)) {
                    ReadFailed();
                    return;
                }
            } else if (!callbackReadEnd()) {
                ReadFailed();
                return;
            } else {
                readClose();
                SetState(0x1D);
            }
        } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            waiting = false;
            callbackReadFailed();
            SetState(0x20);
        }
        ASSERT(waiting);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoad__17cMCOverlayManager);
#ifdef SKIP_ASM
// The load screen's update: as the slot screen's, without the free space checks.
void cMCOverlayManager::UpdateLoad()
{
    if (Unknown16C->IsBusy()) {
        return;
    }
    int buttons = getInput();
    if (!Unknown16C->countAvailableDevices()) {
        SetState(2);
        return;
    }
    if (Unknown16C->Unknown58 != 0 && !Unknown16C->IsAvailable(Unknown16C->Device)) {
        Unknown16C->SetDevice(Unknown16C->Device < 1u);
        SetState(6);
        return;
    }
    if (Unknown16C->IsInvalid(Unknown16C->Device)) {
        SetState(5);
        return;
    }
    if (Unknown08 && Unknown16C->IsFormatted(Unknown16C->Device)) {
        SetState(7);
        return;
    }
    if (buttons & 0x20) {
        onCancel();
        SetState(1);
    } else if (buttons & 0x800) {
        if (!Unknown16C->hasDeviceError(Unknown16C->Device) && mCanSaveTo) {
            onAccept();
            if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                SetState(0x1B);
            }
        }
    } else if (buttons & 0x40) {
        if (!Unknown16C->hasDeviceError(Unknown16C->Device) && mCanLoadFrom) {
            onAccept();
            Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
            SetState(0x15);
        }
    } else if (buttons & 0x100008) {
        onDeviceMove();
        if (Unknown16C->Device > 0) {
            int device = Unknown16C->Device - 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->SetDevice(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    SetState(7);
                }
            }
        }
    } else if (buttons & 0x80004) {
        onDeviceMove();
        if (Unknown16C->Device <= 0) {
            int device = Unknown16C->Device + 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->SetDevice(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    SetState(7);
                }
            }
        }
    } else if (buttons & 0x20001) {
        if (Unknown2C > 0) {
            onCursorMove();
            Unknown2C--;
        } else {
            onCursorBlocked();
        }
    } else if (buttons & 0x40002) {
        if (Unknown2C < Unknown16C->MaxFiles - 1) {
            onCursorMove();
            Unknown2C++;
        } else {
            onCursorBlocked();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadClosing()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            SetState(0x20);
        } else {
            SetState(0x1E);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteConfirm__17cMCOverlayManager);
// 97%: in the first pop retail stores the new depth one instruction later
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteConfirm()
{
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        getInput();
        ASSERT(Unknown30 > 0);
        Unknown44 = Unknown12C[--Unknown30];
        SetState(0x19);
    } else if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x20) {
            onCancel();
            ASSERT(Unknown30 > 0);
            Unknown44 = Unknown12C[--Unknown30];
        } else if (buttons & 0x800) {
            onAccept();
            ASSERT(Unknown30 > 0);
            Unknown44 = Unknown12C[--Unknown30];
            SetState(0x16);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteStartWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteStartWait()
{
    if (Unknown34-- <= 0) {
        SetState(0x17);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteProgress()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            SetState(0x19);
        } else {
            SetState(0x18);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteFailed()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x80) {
            onAccept();
            SetState(7);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteDone()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x80) {
            onAccept();
            SetState(7);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateOverwriteConfirm()
{
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        getInput();
        SetState(0x12);
    } else if (!Unknown16C->IsBusy()) {
        int buttons = getInput();
        if (buttons & 0x20) {
            onCancel();
            SetState(8);
        } else if (buttons & 0x800) {
            onAccept();
            SetState(0xE);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", WriteData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteData(char* data, int size)
{
    Unknown20 += size;
    Unknown16C->WriteData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", WriteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFailed()
{
    Unknown16C->SetWriteFailed();
    SetState(0x12);
    callbackWriteFailed();
}
#endif

INCLUDE_ASM("main/memcard", ReadData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::ReadData(char* data, int size)
{
    Unknown24 += size;
    Unknown16C->ReadData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", ReadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ReadFailed()
{
    Unknown16C->SetReadFailed();
    SetState(0x20);
    callbackReadFailed();
}
#endif

INCLUDE_ASM("main/memcard", SettingsWriteStart__17cMCOverlayManager);
// 99.2%: the marker word is built in another register
#ifdef SKIP_ASM
void cMCOverlayManager::SettingsWriteStart()
{
    gGameData.takeSoundOptions();
    tMemCardSettingsBlock* block = reinterpret_cast<tMemCardSettingsBlock*>(&gGameData.Unknown0004);
    block->Checksum = 0;
    block->Magic = 0x12300003;
    block->Checksum = MEM_checksum(block, 0x1274);
    WriteData(reinterpret_cast<char*>(block), 0x1274);
}
#endif

INCLUDE_ASM("main/memcard", _GLOBAL_$I$__17cMCOverlayManager);
// Not decompiled: a static initialiser of the overlay colours.

INCLUDE_ASM("main/memcard", popState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::popState()
{
    Unknown30--;
    Unknown44 = Unknown12C[Unknown30];
}
#endif

INCLUDE_ASM("main/memcard", pushState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::pushState()
{
    ASSERT(Unknown30 < 15);
    Unknown12C[Unknown30++] = Unknown44;
}
#endif

INCLUDE_ASM("main/memcard", cleanUp__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::cleanUp()
{
    Unknown16C->CleanUp();
}
#endif

INCLUDE_ASM("main/memcard", readSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::readSetSize(int size)
{
    ASSERT(Unknown16C != 0);
    Unknown16C->SaveDataSize = size;
    Unknown28 = size + 0x1FB88;
}
#endif

INCLUDE_ASM("main/memcard", readClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::readClose()
{
    Unknown16C->SetReadClose();
}
#endif

INCLUDE_ASM("main/memcard", readSetFileType__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::readSetFileType(int mode)
{
    ASSERT(Unknown16C != 0);
    Unknown00 = mode;
    Unknown16C->setFileType(mode);
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("main/memcard", writeSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::writeSetSize(int size)
{
    ASSERT(Unknown16C != 0);
    Unknown16C->SaveDataSize = size;
    Unknown28 = size + 0x1FB88;
}
#endif

INCLUDE_ASM("main/memcard", writeClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::writeClose()
{
    Unknown16C->SetWriteClose();
}
#endif

INCLUDE_ASM("main/memcard", canCancel__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::canCancel()
{
    return mCanCancel;
}
#endif

INCLUDE_ASM("main/memcard", isManagerLoaded__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerLoaded()
{
    return Unknown44 == 0x1F;
}
#endif

INCLUDE_ASM("main/memcard", isManagerDone__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerDone()
{
    return Unknown44 == 1;
}
#endif

INCLUDE_ASM("main/memcard", ManagerStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerStart()
{
    mCanCancel = 0;
    SetState(3);
}
#endif

INCLUDE_ASM("main/memcard", drawLoadScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoadScreen()
{
}
#endif

INCLUDE_ASM("main/memcard", closeMessageBox__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::closeMessageBox()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC3E8()
{
}
#endif

INCLUDE_ASM("main/memcard", onCursorBlocked__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::onCursorBlocked()
{
    onAccept();
}
#endif

INCLUDE_ASM("main/memcard", onDeviceMove__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::onDeviceMove()
{
    onCursorMove();
}
#endif

INCLUDE_ASM("main/memcard", onCursorMove__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::onCursorMove()
{
}
#endif

INCLUDE_ASM("main/memcard", onCancel__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::onCancel()
{
}
#endif

INCLUDE_ASM("main/memcard", onAccept__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::onAccept()
{
}
#endif

INCLUDE_ASM("main/memcard", drawCardWarning__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCardWarning()
{
}
#endif

INCLUDE_ASM("main/memcard", getInput__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::getInput()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", drawSaveScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveScreen()
{
}
#endif

INCLUDE_ASM("main/memcard", drawMessage__17cMCOverlayManagerPCUs);
#ifdef SKIP_ASM
void cMCOverlayManager::drawMessage(const unsigned short* text)
{
}
#endif

INCLUDE_ASM("main/memcard", drawQuestion__17cMCOverlayManagerPCUsT1T1i);
#ifdef SKIP_ASM
void cMCOverlayManager::drawQuestion(const unsigned short* text, const unsigned short* first,
                                      const unsigned short* second, int flag)
{
}
#endif

INCLUDE_ASM("main/memcard", callbackReadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::callbackReadFailed()
{
}
#endif

INCLUDE_ASM("main/memcard", callbackReadEnd__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::callbackReadEnd()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", callbackReadUpdate__17cMCOverlayManageri);
#ifdef SKIP_ASM
int cMCOverlayManager::callbackReadUpdate(int remaining)
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", callbackReadStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::callbackReadStart()
{
}
#endif

INCLUDE_ASM("main/memcard", callbackLoadStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::callbackLoadStart()
{
}
#endif

INCLUDE_ASM("main/memcard", callbackWriteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::callbackWriteFailed()
{
}
#endif

INCLUDE_ASM("main/memcard", callbackWriteEnd__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::callbackWriteEnd()
{
}
#endif

INCLUDE_ASM("main/memcard", callbackWriteUpdate__17cMCOverlayManageri);
#ifdef SKIP_ASM
int cMCOverlayManager::callbackWriteUpdate(int remaining)
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", callbackWriteStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::callbackWriteStart()
{
}
#endif

INCLUDE_ASM("main/memcard", memcardFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void memcardFreeBlock(void* block)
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
