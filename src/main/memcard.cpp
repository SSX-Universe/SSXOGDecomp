#include "common.h"
#include "main/memcard.h"
#include "string.h"
#include "bxassert.h"
#include "realmem.h"
#include "bx/appman.h"

#ifdef SKIP_ASM
#include "main/gametable.h"
#include "main/textids.h"
#include "input/padcache.h"
#include "ui/overlaytextcolours.h"
// The text of a string id (the second argument is not set at these calls).
unsigned short* getUnquotedString(int id); // the text of a string id
void formatText(unsigned short* dest, const unsigned short* format, ...);
unsigned short* widenText(unsigned short* dest, const char* src);
extern "C" int sprintf(char* dest, const char* format, ...);
extern "C" int MEM_checksum(const void* data, int size); // a checksum of the block
class cTextTable;
const unsigned short* LOCALE_getstr(cTextTable* table, int id); // the text of a string id
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
extern "C" char* libc__strcpy_newlib_(char* dest, const char* src);
// What the save holds: its last two words mark and check it.
struct tMemCardSettingsBlock {
    char Unknown0000[0x126C];
    int Checksum;
    int Magic;
};
enum { kSettingsMagic = 0x12300003 }; // descriptive name
extern cGameData gGameData;
extern tRaceRoster gRoster;
#endif

INCLUDE_ASM("main/memcard", __17cMCOverlayManager);
#ifdef SKIP_ASM
// Idle, with no save and no names of slots.
cMCOverlayManager::cMCOverlayManager()
{
    mSave = 0;
    mState = kMCOverlay_Idle;
    mFileCursor = 0;
    mProgress = 0;
    mStackDepth = 0;
    mDisplayWaitTicks = 0;
    mCardChanged = 0;
    mCanSaveTo = 0;
    mCanLoadFrom = 0;
    mCanDelete = 0;
    mCanCancel = kFalse;
    mSize = 0;
    mSavedSize = 0;
    mSaved = 0;
    mFlash = 0;
    mFileType = kMCFileType_Settings;
    mFlashStep = 0.01667f;
    MEM_fill(mActiveTitleString, 0, 0x42);
    mpMemCard = 0;
    for (int i = 0; i < 4; i++) {
        clearSlotName(i);
    }
}
#endif

INCLUDE_ASM("main/memcard", _$_17cMCOverlayManager);
#ifdef SKIP_ASM
// Empty: ManagerLoseState frees the access to the cards.
cMCOverlayManager::~cMCOverlayManager()
{
}
#endif

INCLUDE_ASM("main/memcard", writeSetFileType__17cMCOverlayManageri);
#ifdef SKIP_ASM
// Starts a save of this kind: a kMCFileType_...
void cMCOverlayManager::writeSetFileType(int mode)
{
    ASSERT(mpMemCard != 0);
    mFileType = mode;
    mpMemCard->setFileType(mode);
    mSave = 1;
}
#endif

INCLUDE_ASM("main/memcard", setTitleString__17cMCOverlayManageri);
#ifdef SKIP_ASM
// The save's title, for the card's file and the dialogue: a replay has its slot and the course.
void cMCOverlayManager::setTitleString(int slot)
{
    ASSERT(mpMemCard != 0);
    char title[0x40];
    if (mFileType == kMCFileType_Replay) {
        char name[0x10];
        libc__strcpy_newlib_(name, (gVenueRecords + gRoster.Track)->CapitalName);
        sprintf(title, "SSX Replay%d %s", slot + 1, name);
    } else {
        strcpy(title, "SSX Game/Options");
    }
    mpMemCard->SetTitleString(title);
    widenText(mActiveTitleString, title);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
// The draw functions from here to drawNoFreeBlocks show the message or the question of a state. A question has the
// text, its two choices, and whether the first of them is on X.
void cMCOverlayManager::drawCheckCards()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVMCCheckingCard), mpMemCard->Device + 1);
    drawMessage(text);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCheckCardsWait()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVMCCheckingCard), mpMemCard->Device + 1);
    drawMessage(text);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteConfirm()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVDeleteFile), mActiveTitleString);
    drawQuestion(text, getUnquotedString(kOVYes), getUnquotedString(kOVNo), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteStartWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteStartWait()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVDeleting), mActiveTitleString);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteProgress()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVDeleting), mActiveTitleString);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteDone()
{
    drawQuestion(getUnquotedString(kOVDeleteDone), getUnquotedString(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
// Pulled out, or any other reason; the same in the other three that failed.
void cMCOverlayManager::drawDeleteFailed()
{
    if (mpMemCard->GetResult(mpMemCard->Device) == kMCResult_SystemError) {
        drawQuestion(getUnquotedString(kOVPulledOut), getUnquotedString(kOVContinue), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(kOVDeleteFailed), mpMemCard->Device + 1);
        drawQuestion(text, getUnquotedString(kOVContinue), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawOverwriteConfirm()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVOverWriteFile), mActiveTitleString);
    drawQuestion(text, getUnquotedString(kOVYes), getUnquotedString(kOVNo), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoCardsError()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVNotDetectedInSlot), mpMemCard->Device + 1);
    drawQuestion(text, getUnquotedString(kOVRetry), getUnquotedString(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCardInvalid()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVNoCardInserted), mpMemCard->Device + 1);
    drawQuestion(text, getUnquotedString(kOVRetry), getUnquotedString(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeviceWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeviceWait()
{
    if (mpMemCard->Device != 0) {
        drawMessage(getUnquotedString(kOVChangingToSlot2));
    } else {
        drawMessage(getUnquotedString(kOVChangingToSlot1));
    }
}
#endif

INCLUDE_ASM("main/memcard", drawReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawReadingCard()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVReadingCard), mpMemCard->Device + 1);
    drawMessage(text);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
// The first choice is on triangle here, so that X, pressed in haste, formats nothing.
void cMCOverlayManager::drawFormatConfirm()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVFormatCard), mpMemCard->Device + 1);
    drawQuestion(text, getUnquotedString(kOVYes), getUnquotedString(kOVCancel), 0);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatProgress()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVFormatting), mpMemCard->Device + 1);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatFailed()
{
    if (mpMemCard->GetResult(mpMemCard->Device) == kMCResult_SystemError) {
        drawQuestion(getUnquotedString(kOVPulledOut), getUnquotedString(kOVContinue), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(kOVFormatFailed), mpMemCard->Device + 1);
        drawQuestion(text, getUnquotedString(kOVContinue), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawSaving__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaving()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOvSaveSaving), mActiveTitleString);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawSaveFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveFailed()
{
    if (mpMemCard->GetResult(mpMemCard->Device) == kMCResult_SystemError) {
        drawQuestion(getUnquotedString(kOVPulledOut), getUnquotedString(kOVContinue), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(kOVSaveFailed), mpMemCard->Device + 1);
        drawQuestion(text, getUnquotedString(kOVContinue), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawSaveDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveDone()
{
    drawQuestion(getUnquotedString(kOVSaveDone), getUnquotedString(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawLoading__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoading()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVLoading), mActiveTitleString);
    drawMessage(text);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawLoadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoadFailed()
{
    if (mpMemCard->GetResult(mpMemCard->Device) == kMCResult_SystemError) {
        drawQuestion(getUnquotedString(kOVPulledOut), getUnquotedString(kOVContinue), 0, 1);
    } else {
        unsigned short text[0x100];
        formatText(text, getUnquotedString(kOVLoadFailed), mpMemCard->Device + 1);
        drawQuestion(text, getUnquotedString(kOVContinue), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoadDone()
{
    drawQuestion(getUnquotedString(kOVLoadDone), getUnquotedString(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
// How much room the save needs.
void cMCOverlayManager::drawSaveTooBig()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVTooBig), mpMemCard->Device + 1,
               cPS2MemCard::SpaceRequired(mpMemCard->SaveDataSize));
    drawQuestion(text, getUnquotedString(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoFreeBlocks()
{
    unsigned short text[0x100];
    formatText(text, getUnquotedString(kOVTooBig), mpMemCard->Device + 1,
               cPS2MemCard::SpaceRequired(mpMemCard->SaveDataSize));
    drawQuestion(text, getUnquotedString(kOVRetry), getUnquotedString(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", clearSlotName__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::clearSlotName(int index)
{
    mSlotNames[index][0] = 0;
}
#endif

INCLUDE_ASM("main/memcard", getSlotText__17cMCOverlayManageriPUs);
#ifdef SKIP_ASM
// What the list shows for a slot: nothing before the card has been read, and when loading "empty" for a slot that
// can't be loaded.
void cMCOverlayManager::getSlotText(int slot, unsigned short* title)
{
    if (static_cast<unsigned int>(mState - kMCOverlay_CheckCardsWait) < 2 || mState == kMCOverlay_ReadingCard) {
        widenText(title, "");
    } else if (!mpMemCard->IsAvailable(mpMemCard->Device) || mpMemCard->IsInvalid(mpMemCard->Device)) {
        widenText(title, "");
    } else if (mSave != 0) {
        mpMemCard->GetTitleString(slot, title);
    } else {
        if (mpMemCard->IsFileSlotDisabled(slot)) {
            copyText(title, LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVEmpty));
        } else {
            mpMemCard->GetTitleString(slot, title);
        }
        ASSERT(this);
    }
}
#endif

INCLUDE_ASM("main/memcard", SetState__17cMCOverlayManageri);
#ifdef SKIP_ASM
// Enters a state and starts what it needs the card for.
void cMCOverlayManager::SetState(int state)
{
    switch (state) {
    case kMCOverlay_Done:
        mpMemCard->CleanUp();
        break;
    case kMCOverlay_CheckCards:
        mFileCursor = 0;
        mpMemCard->CheckDevice();
        break;
    case kMCOverlay_DeleteConfirm:
        // pushState, in line.
        ASSERT(mStackDepth < 15);
        mStateStack[mStackDepth++] = static_cast<tMCOverlayManagerState>(mState);
        break;
    case kMCOverlay_CheckCardsWait:
    case kMCOverlay_DeviceWait:
        mFileCursor = 0;
        mDisplayWaitTicks = 30;
        break;
    case kMCOverlay_ReadingCard:
        mFileCursor = 0;
        mCardChanged = 0;
        mDisplayWaitTicks = 30;
        mpMemCard->GetDir();
        break;
    case kMCOverlay_FormatProgress:
        mpMemCard->Format();
        break;
    case kMCOverlay_CreateFile:
        setTitleString(mFileCursor);
        mProgress = 0.0f;
        mSavedSize = kSaveIconsSize;
        mpMemCard->BytesWritten = 0;
        mpMemCard->WriteSize = 0;
        mpMemCard->CreateFileSlot(mFileCursor);
        break;
    case kMCOverlay_SaveProgress:
        callbackWriteStart();
        break;
    case kMCOverlay_LoadStart:
        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
        mpMemCard->BytesRead = 0;
        mLoadedSize = kSaveIconsSize;
        mProgress = 0.0f;
        callbackLoadStart();
        mpMemCard->StartFileSlotRead(mFileCursor);
        break;
    case kMCOverlay_LoadProgress:
        callbackReadStart();
        break;
    case kMCOverlay_DeleteStartWait:
        mDisplayWaitTicks = 30;
        break;
    case kMCOverlay_DeleteProgress:
        mpMemCard->DeleteFileSlot(mFileCursor);
        break;
    case kMCOverlay_SaveDone:
        mpMemCard->initFileEntry(mFileCursor);
        mSaved = 1;
        break;
    case kMCOverlay_NoCardsError:
    case kMCOverlay_CardInvalid:
    case kMCOverlay_Save:
    case 9:
    case kMCOverlay_OverwriteConfirm:
    case kMCOverlay_FormatConfirm:
    case kMCOverlay_FormatFailed:
    case kMCOverlay_SaveClosing:
    case kMCOverlay_SaveFailed:
    case kMCOverlay_SaveTooBig:
    case kMCOverlay_NoFreeBlocks:
    case kMCOverlay_DeleteDone:
    case kMCOverlay_DeleteFailed:
    case kMCOverlay_Load:
    case kMCOverlay_LoadClosing:
    case kMCOverlay_LoadDoneWait:
    case kMCOverlay_LoadDone:
        break;
    }
    mState = static_cast<tMCOverlayManagerState>(state);
}
#endif

INCLUDE_ASM("main/memcard", ManagerGainState__17cMCOverlayManager);
#ifdef SKIP_ASM
// The dialogue opens: makes the access to the cards.
void cMCOverlayManager::ManagerGainState()
{
    ASSERT(mpMemCard == 0);
    mpMemCard = new ("MemCard", 0) cPS2MemCard;
    mFlashStep = 0.01667f;
    mFlash = 0;
    mStackDepth = 0;
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoseState__17cMCOverlayManager);
#ifdef SKIP_ASM
// The dialogue is gone.
void cMCOverlayManager::ManagerLoseState()
{
    delete mpMemCard;
    mpMemCard = 0;
}
#endif

INCLUDE_ASM("main/memcard", update__17cMCOverlayManager);
#ifdef SKIP_ASM
// One frame: the warning's flashing, what can be done with the chosen slot, the card's work, and the state's own
// update.
void cMCOverlayManager::update()
{
    if (mState == kMCOverlay_Done) {
        onCardIdle();
        closeMessageBox();
        return;
    }
    mFlash += mFlashStep;
    if (mFlashStep < 0.0f) {
        if (mFlash < 0.2f) {
            mFlash = 0.2f;
            mFlashStep = -mFlashStep;
        }
    } else if (mFlash > 1.0f) {
        mFlash = 1.0f;
        mFlashStep = -mFlashStep;
    }
    mCanSaveTo = 0;
    mCanLoadFrom = 0;
    mCanDelete = 0;
    mCanCancel = kFalse;
    if (mpMemCard->IsBusy() ||
        (mState != kMCOverlay_SaveFailed && mState != kMCOverlay_LoadFailed && mState != kMCOverlay_DeleteFailed)) {
        mpMemCard->Update();
        if (mState == kMCOverlay_Save || mState == kMCOverlay_Load) {
            mCanCancel = kTrue;
            int usable = 0;
            if (mpMemCard->IsAvailable(mpMemCard->Device) && !mpMemCard->IsFileSlotBroken(mFileCursor)) {
                if (!mpMemCard->IsFileSlotDisabled(mFileCursor)) {
                    usable = 1;
                }
            }
            mCanSaveTo = usable;
            int filled = 0;
            if (mpMemCard->IsFormatted(mpMemCard->Device) && mpMemCard->HasFileName(mFileCursor)
                && !mpMemCard->IsFileSlotBroken(mFileCursor)) {
                filled = static_cast<int>(mpMemCard->IsFileSlotDisabled(mFileCursor)) == 0;
            }
            mCanLoadFrom = filled;
            if (mState == kMCOverlay_Load) {
                mCanDelete = 0;
            } else {
                mCanDelete = mpMemCard->HasFileName(mFileCursor);
            }
        }
        if (mpMemCard->CardChanged(mpMemCard->Device)) {
            mCardChanged = 1;
            mpMemCard->ClearCardChanged();
        }
    }
    switch (mState) {
    case kMCOverlay_CheckCardsWait:
        UpdateCheckCardsWait();
        break;
    case kMCOverlay_CheckCards:
        UpdateCheckCards();
        break;
    case kMCOverlay_NoCardsError:
        UpdateNoCardsError();
        break;
    case kMCOverlay_CardInvalid:
        UpdateCardInvalid();
        break;
    case kMCOverlay_DeviceWait:
        UpdateDeviceWait();
        break;
    case kMCOverlay_ReadingCard:
        UpdateReadingCard();
        break;
    case kMCOverlay_FormatConfirm:
        UpdateFormatConfirm();
        break;
    case kMCOverlay_FormatProgress:
        UpdateFormatProgress();
        break;
    case kMCOverlay_FormatFailed:
        UpdateFormatFailed();
        break;
    case kMCOverlay_SaveDone:
        UpdateSaveDone();
        break;
    case kMCOverlay_SaveFailed:
        UpdateSaveFailed();
        break;
    case kMCOverlay_SaveTooBig:
        UpdateSaveTooBig();
        break;
    case kMCOverlay_NoFreeBlocks:
        UpdateNoFreeBlocks();
        break;
    case kMCOverlay_CreateFile:
        UpdateCreateFile();
        break;
    case kMCOverlay_SaveProgress:
        UpdateSaveProgress();
        break;
    case kMCOverlay_Save:
        UpdateSave();
        break;
    case kMCOverlay_SaveClosing:
        UpdateSaveClosing();
        break;
    case kMCOverlay_LoadDoneWait:
        UpdateLoadDoneWait();
        break;
    case kMCOverlay_LoadDone:
        UpdateLoadDone();
        break;
    case kMCOverlay_LoadFailed:
        UpdateLoadFailed();
        break;
    case kMCOverlay_LoadStart:
        UpdateLoadStart();
        break;
    case kMCOverlay_LoadProgress:
        UpdateLoadProgress();
        break;
    case kMCOverlay_Load:
        UpdateLoad();
        break;
    case kMCOverlay_LoadClosing:
        UpdateLoadClosing();
        break;
    case kMCOverlay_DeleteConfirm:
        UpdateDeleteConfirm();
        break;
    case kMCOverlay_DeleteStartWait:
        UpdateDeleteStartWait();
        break;
    case kMCOverlay_DeleteProgress:
        UpdateDeleteProgress();
        break;
    case kMCOverlay_DeleteDone:
        UpdateDeleteDone();
        break;
    case kMCOverlay_DeleteFailed:
        UpdateDeleteFailed();
        break;
    case kMCOverlay_OverwriteConfirm:
        UpdateOverwriteConfirm();
        break;
    default:
        ASSERT(0);
    }
    switch (mState) {
    case kMCOverlay_Idle:
        break;
    case kMCOverlay_Done:
    case kMCOverlay_Save:
    case 9:
    case kMCOverlay_SaveClosing:
    case kMCOverlay_Load:
    case kMCOverlay_LoadClosing:
        onCardIdle();
        closeMessageBox();
        break;
    case kMCOverlay_DeviceWait:
    case kMCOverlay_FormatProgress:
    case kMCOverlay_SaveProgress:
    case kMCOverlay_DeleteStartWait:
    case kMCOverlay_DeleteProgress:
    case kMCOverlay_LoadProgress:
        closeMessageBox();
        break;
    case kMCOverlay_CheckCardsWait:
    case kMCOverlay_CheckCards:
    case kMCOverlay_ReadingCard:
        closeMessageBox();
    case kMCOverlay_NoCardsError:
    case kMCOverlay_CardInvalid:
    case kMCOverlay_OverwriteConfirm:
    case kMCOverlay_FormatConfirm:
    case kMCOverlay_FormatFailed:
    case kMCOverlay_SaveDone:
    case kMCOverlay_SaveFailed:
    case kMCOverlay_SaveTooBig:
    case kMCOverlay_NoFreeBlocks:
    case kMCOverlay_DeleteConfirm:
    case kMCOverlay_DeleteDone:
    case kMCOverlay_DeleteFailed:
    case kMCOverlay_LoadDone:
    case kMCOverlay_LoadFailed:
        onCardIdle();
        break;
    default:
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", drawFileScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
// The list of the slots.
void cMCOverlayManager::drawFileScreen()
{
    if (mSave != 0) {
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
    switch (mState) {
    case kMCOverlay_CheckCardsWait:
        drawFileScreen();
        drawCheckCardsWait();
        break;
    case kMCOverlay_CheckCards:
        drawFileScreen();
        break;
    case kMCOverlay_Save:
        drawSaveScreen();
        break;
    case kMCOverlay_Load:
        drawLoadScreen();
        break;
    case kMCOverlay_NoCardsError:
        drawFileScreen();
        drawNoCardsError();
        break;
    case kMCOverlay_CardInvalid:
        drawFileScreen();
        drawCardInvalid();
        break;
    case kMCOverlay_DeviceWait:
        drawFileScreen();
        drawDeviceWait();
        break;
    case kMCOverlay_FormatConfirm:
        drawSaveScreen();
        drawFormatConfirm();
        break;
    case kMCOverlay_FormatProgress:
        drawSaveScreen();
        drawFormatProgress();
        break;
    case kMCOverlay_FormatFailed:
        drawSaveScreen();
        drawFormatFailed();
        break;
    case kMCOverlay_SaveFailed:
        drawSaveScreen();
        drawSaveFailed();
        break;
    case kMCOverlay_SaveTooBig:
        drawSaveScreen();
        drawSaveTooBig();
        break;
    case kMCOverlay_NoFreeBlocks:
        drawSaveScreen();
        drawNoFreeBlocks();
        break;
    case kMCOverlay_CreateFile:
    case kMCOverlay_SaveProgress:
    case kMCOverlay_SaveClosing:
        drawSaveScreen();
        drawSaving();
        break;
    case kMCOverlay_SaveDone:
        drawSaveScreen();
        drawSaveDone();
        break;
    case kMCOverlay_LoadFailed:
        mDisplayWaitTicks = 0;
        drawLoadScreen();
        drawLoadFailed();
        break;
    case kMCOverlay_LoadStart:
    case kMCOverlay_LoadProgress:
    case kMCOverlay_LoadClosing:
        mDisplayWaitTicks = 0x78;
        drawLoadScreen();
        drawLoading();
        break;
    case kMCOverlay_LoadDoneWait:
        drawLoadScreen();
        drawLoading();
        break;
    case kMCOverlay_LoadDone:
        mDisplayWaitTicks = 0;
        drawLoadScreen();
        drawLoadDone();
        break;
    case kMCOverlay_ReadingCard:
        drawFileScreen();
        drawReadingCard();
        break;
    case kMCOverlay_OverwriteConfirm:
        drawSaveScreen();
        drawOverwriteConfirm();
        break;
    case kMCOverlay_DeleteConfirm:
        drawFileScreen();
        drawDeleteConfirm();
        break;
    case kMCOverlay_DeleteStartWait:
        drawFileScreen();
        drawDeleteStartWait();
        break;
    case kMCOverlay_DeleteProgress:
        drawFileScreen();
        drawDeleteProgress();
        break;
    case kMCOverlay_DeleteDone:
        drawFileScreen();
        drawDeleteDone();
        break;
    case kMCOverlay_DeleteFailed:
        drawFileScreen();
        drawDeleteFailed();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
// Leaves its message up for half a second before the card is looked at.
void cMCOverlayManager::UpdateCheckCardsWait()
{
    if (mDisplayWaitTicks-- <= 0) {
        SetState(kMCOverlay_CheckCards);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
// Picks the screen once the cards have been looked at.
void cMCOverlayManager::UpdateCheckCards()
{
    if (!mpMemCard->IsBusy()) {
        if (!mpMemCard->countAvailableDevices()) {
            if (mpMemCard->IsInvalid(mpMemCard->Device)) {
                SetState(kMCOverlay_CardInvalid);
            } else {
                SetState(kMCOverlay_NoCardsError);
            }
        } else {
            if (mpMemCard->HasSecondSlot && !mpMemCard->IsAvailable(mpMemCard->Device)) {
                mpMemCard->SetDevice(mpMemCard->Device == 0);
            }
            if (mSave) {
                if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                    SetState(kMCOverlay_ReadingCard);
                } else {
                    SetState(kMCOverlay_Save);
                }
            } else if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                SetState(kMCOverlay_ReadingCard);
            } else {
                SetState(kMCOverlay_Load);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
// X looks again, triangle leaves; a card put in is noticed too.
void cMCOverlayManager::UpdateNoCardsError()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_TRIANGLE) {
            onCancel();
            SetState(kMCOverlay_Done);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_CheckCardsWait);
        } else {
            CheckForCard(1);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", CheckForCard__17cMCOverlayManageri);
#ifdef SKIP_ASM
// Goes on when a card is there, in this slot or the other one. choice: whether a formatted card is read again.
void cMCOverlayManager::CheckForCard(int choice)
{
    if (!mpMemCard->IsAvailable(mpMemCard->Device)) {
        if (mpMemCard->HasSecondSlot) {
            if (mpMemCard->IsAvailable(mpMemCard->Device == 0)) {
                mpMemCard->SetDevice(mpMemCard->Device == 0);
                if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                    SetState(kMCOverlay_ReadingCard);
                } else if (mSave) {
                    SetState(kMCOverlay_Save);
                } else {
                    SetState(kMCOverlay_Load);
                }
            } else if (mpMemCard->IsInvalid(mpMemCard->Device)) {
                SetState(kMCOverlay_CardInvalid);
            } else if (mpMemCard->IsInvalid(mpMemCard->Device == 0)) {
                mpMemCard->SetDevice(mpMemCard->Device == 0);
                SetState(kMCOverlay_CardInvalid);
            } else if (mState != kMCOverlay_NoCardsError) {
                SetState(kMCOverlay_NoCardsError);
            }
        } else if (mpMemCard->IsInvalid(mpMemCard->Device)) {
            SetState(kMCOverlay_CardInvalid);
        } else if (mState != kMCOverlay_NoCardsError) {
            SetState(kMCOverlay_NoCardsError);
        }
    } else if (mpMemCard->IsFormatted(mpMemCard->Device)) {
        if (choice) {
            SetState(kMCOverlay_ReadingCard);
        }
    } else if (mSave) {
        SetState(kMCOverlay_Save);
    } else {
        SetState(kMCOverlay_Load);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
// As UpdateNoCardsError, for a card that isn't a PlayStation 2 one.
void cMCOverlayManager::UpdateCardInvalid()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_TRIANGLE) {
            onCancel();
            SetState(kMCOverlay_Done);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_CheckCardsWait);
        } else if (!mpMemCard->IsAvailable(mpMemCard->Device)) {
            if (mpMemCard->HasSecondSlot) {
                if (mpMemCard->IsAvailable(mpMemCard->Device == 0)) {
                    mpMemCard->SetDevice(mpMemCard->Device == 0);
                    if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                        SetState(kMCOverlay_ReadingCard);
                    } else if (mSave) {
                        SetState(kMCOverlay_Save);
                    } else {
                        SetState(kMCOverlay_Load);
                    }
                } else if (!mpMemCard->IsInvalid(mpMemCard->Device)) {
                    SetState(kMCOverlay_NoCardsError);
                }
            } else if (!mpMemCard->IsInvalid(mpMemCard->Device)) {
                SetState(kMCOverlay_NoCardsError);
            }
        } else if (mpMemCard->IsFormatted(mpMemCard->Device)) {
            SetState(kMCOverlay_ReadingCard);
        } else if (mSave) {
            SetState(kMCOverlay_Save);
        } else {
            SetState(kMCOverlay_Load);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeviceWait__17cMCOverlayManager);
#ifdef SKIP_ASM
// After the message about the change of slot.
void cMCOverlayManager::UpdateDeviceWait()
{
    if (mDisplayWaitTicks-- <= 0) {
        SetState(kMCOverlay_CheckCardsWait);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
// Once the countdown is over, picks the screen for the card in the slot.
void cMCOverlayManager::UpdateReadingCard()
{
    if (mDisplayWaitTicks-- <= 0 && !mpMemCard->IsBusy()) {
        if (mCardChanged) {
            SetState(kMCOverlay_ReadingCard);
            return;
        }
        if (mSave) {
            if (mpMemCard->IsAvailable(mpMemCard->Device)) {
                if (mpMemCard->IsInvalid(mpMemCard->Device)) {
                    SetState(kMCOverlay_NoCardsError);
                    return;
                }
                if (!mpMemCard->GetNumFiles()
                    && cPS2MemCard::SpaceRequired(mpMemCard->SaveDataSize)
                           > mpMemCard->GetFreeSpace(mpMemCard->Device)) {
                    SetState(kMCOverlay_NoFreeBlocks);
                    return;
                }
            } else {
                SetState(kMCOverlay_NoCardsError);
                return;
            }
            SetState(kMCOverlay_Save);
        } else {
            if (mpMemCard->IsAvailable(mpMemCard->Device)) {
                if (mpMemCard->IsInvalid(mpMemCard->Device)) {
                    SetState(kMCOverlay_NoCardsError);
                    return;
                }
            } else {
                SetState(kMCOverlay_NoCardsError);
                return;
            }
            SetState(kMCOverlay_Load);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
// Triangle formats the card, X goes back.
void cMCOverlayManager::UpdateFormatConfirm()
{
    if (mpMemCard->GetResult(mpMemCard->Device) != 0 && mpMemCard->GetResult(mpMemCard->Device) != kMCResult_NoFormat) {
        getInput();
        SetState(kMCOverlay_FormatFailed);
    } else if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_X) {
            onCancel();
            SetState(kMCOverlay_Save);
        } else if (buttons & PAD_TRIANGLE) {
            onAccept();
            SetState(kMCOverlay_FormatProgress);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
// The save goes on once the card is formatted.
void cMCOverlayManager::UpdateFormatProgress()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            SetState(kMCOverlay_FormatFailed);
        } else {
            SetState(kMCOverlay_CreateFile);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
// START or X closes the message.
void cMCOverlayManager::UpdateFormatFailed()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_START) {
            onAccept();
            SetState(kMCOverlay_Save);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_Save);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
// START or X closes the message; the card is read again.
void cMCOverlayManager::UpdateSaveFailed()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_START) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveTooBig()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_START) {
            onAccept();
            SetState(kMCOverlay_Save);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_Save);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
// X tries again, triangle leaves.
void cMCOverlayManager::UpdateNoFreeBlocks()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_CheckCardsWait);
        } else if (buttons & PAD_TRIANGLE) {
            onCancel();
            SetState(kMCOverlay_Done);
        } else {
            CheckForCard(0);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveDone__17cMCOverlayManager);
#ifdef SKIP_ASM
// START or X closes the message, and the dialogue with it.
void cMCOverlayManager::UpdateSaveDone()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_START) {
            onAccept();
            SetState(kMCOverlay_Done);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_Done);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCreateFile__17cMCOverlayManager);
#ifdef SKIP_ASM
// Waits until the file is there with its icons, then writes the data.
void cMCOverlayManager::UpdateCreateFile()
{
    mProgress = static_cast<float>(mpMemCard->BytesWritten) / static_cast<float>(mSize);
    if (mpMemCard->IsWriteWaiting() == true) {
        if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            SetState(kMCOverlay_SaveFailed);
        } else {
            SetState(kMCOverlay_SaveProgress);
        }
    } else if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
        SetState(kMCOverlay_SaveFailed);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
// Writes the next part whenever the card has taken the last one; after the last it closes the file.
void cMCOverlayManager::UpdateSaveProgress()
{
    mProgress = static_cast<float>(mpMemCard->BytesWritten) / static_cast<float>(mSize);
    if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
        SetState(kMCOverlay_SaveFailed);
        callbackWriteFailed();
    } else {
        bool waiting = mpMemCard->IsWriteWaiting();
        if (waiting == true) {
            if (mSavedSize < mSize) {
                if (!callbackWriteUpdate(mSize - mSavedSize)) {
                    WriteFailed();
                    return;
                }
            } else {
                writeClose();
                callbackWriteEnd();
                SetState(kMCOverlay_SaveClosing);
            }
        } else if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            waiting = false;
            callbackWriteFailed();
            SetState(kMCOverlay_SaveFailed);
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
    if (mpMemCard->IsBusy()) {
        return;
    }
    int buttons = getInput();
    if (!mpMemCard->countAvailableDevices()) {
        SetState(kMCOverlay_CheckCardsWait);
        return;
    }
    if (mpMemCard->HasSecondSlot != 0 && !mpMemCard->IsAvailable(mpMemCard->Device)) {
        mpMemCard->SetDevice(mpMemCard->Device < 1u);
        SetState(kMCOverlay_DeviceWait);
        return;
    }
    if (mpMemCard->IsInvalid(mpMemCard->Device)) {
        SetState(kMCOverlay_CardInvalid);
        return;
    }
    if (mCardChanged && mpMemCard->IsFormatted(mpMemCard->Device)) {
        SetState(kMCOverlay_ReadingCard);
        return;
    }
    if (!mpMemCard->GetNumFiles() && mpMemCard->IsFormatted(mpMemCard->Device)) {
        int size = cPS2MemCard::SpaceRequired(mpMemCard->SaveDataSize);
        if (mpMemCard->GetFreeSpace(mpMemCard->Device) < size) {
            SetState(kMCOverlay_NoFreeBlocks);
            return;
        }
    }
    if (buttons & PAD_TRIANGLE) {
        onCancel();
        SetState(kMCOverlay_Done);
    } else if (buttons & PAD_X) {
        if (!mpMemCard->hasDeviceError(mpMemCard->Device) && mCanSaveTo) {
            onAccept();
            if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                if (!mpMemCard->HasFileName(mFileCursor)) {
                    int size = cPS2MemCard::SpaceRequired(mpMemCard->SaveDataSize);
                    if (mpMemCard->GetFreeSpace(mpMemCard->Device) < size) {
                        SetState(kMCOverlay_SaveTooBig);
                        return;
                    }
                }
                if (mpMemCard->HasFileName(mFileCursor)) {
                    mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                    SetState(kMCOverlay_OverwriteConfirm);
                } else {
                    SetState(kMCOverlay_CreateFile);
                }
            } else {
                SetState(kMCOverlay_FormatConfirm);
            }
        }
    } else if (buttons & PAD_CIRCLE) {
        if (!mpMemCard->hasDeviceError(mpMemCard->Device) && mCanDelete) {
            onAccept();
            mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
            SetState(kMCOverlay_DeleteConfirm);
        }
    } else if (buttons & PAD_LEFT) {
        onDeviceMove();
        if (mpMemCard->Device > 0) {
            int device = mpMemCard->Device - 1;
            if (mpMemCard->IsAvailable(device)) {
                mpMemCard->SetDevice(device);
                if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                    SetState(kMCOverlay_ReadingCard);
                }
            }
        }
    } else if (buttons & PAD_RIGHT) {
        onDeviceMove();
        if (mpMemCard->Device <= 0) {
            int device = mpMemCard->Device + 1;
            if (mpMemCard->IsAvailable(device)) {
                mpMemCard->SetDevice(device);
                if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                    SetState(kMCOverlay_ReadingCard);
                }
            }
        }
    } else if (buttons & PAD_UP) {
        if (mFileCursor > 0) {
            onCursorMove();
            mFileCursor--;
        } else {
            onCursorBlocked();
        }
    } else if (buttons & PAD_DOWN) {
        if (mFileCursor < mpMemCard->MaxFiles - 1) {
            onCursorMove();
            mFileCursor++;
        } else {
            onCursorBlocked();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
// Waits until the file is closed.
void cMCOverlayManager::UpdateSaveClosing()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            SetState(kMCOverlay_SaveFailed);
        } else {
            SetState(kMCOverlay_SaveDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadFailed()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_START) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
// Leaves the message about loading up for a moment.
void cMCOverlayManager::UpdateLoadDoneWait()
{
    if (mDisplayWaitTicks-- <= 0) {
        SetState(kMCOverlay_LoadDone);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDone()
{
    int buttons = getInput();
    if (buttons & PAD_START) {
        onAccept();
        SetState(kMCOverlay_Done);
    } else if (buttons & PAD_X) {
        onAccept();
        SetState(kMCOverlay_Done);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadStart__17cMCOverlayManager);
#ifdef SKIP_ASM
// Waits until the file is open.
void cMCOverlayManager::UpdateLoadStart()
{
    if (mpMemCard->IsReadWaiting() == true) {
        if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            SetState(kMCOverlay_LoadFailed);
            callbackReadFailed();
        } else {
            SetState(kMCOverlay_LoadProgress);
        }
    } else if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
        SetState(kMCOverlay_LoadFailed);
        callbackReadFailed();
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
// Hands on each part that has been read and asks for the next; after the last it closes the file.
void cMCOverlayManager::UpdateLoadProgress()
{
    mProgress = static_cast<float>(mpMemCard->GetDataSize()) / static_cast<float>(mSize);
    if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
        SetState(kMCOverlay_LoadFailed);
        callbackReadFailed();
    } else {
        bool waiting = mpMemCard->IsReadWaiting();
        if (waiting == true) {
            if (mLoadedSize < mSize) {
                if (!callbackReadUpdate(mSize - mLoadedSize)) {
                    ReadFailed();
                    return;
                }
            } else if (!callbackReadEnd()) {
                ReadFailed();
                return;
            } else {
                readClose();
                SetState(kMCOverlay_LoadClosing);
            }
        } else if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            waiting = false;
            callbackReadFailed();
            SetState(kMCOverlay_LoadFailed);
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
    if (mpMemCard->IsBusy()) {
        return;
    }
    int buttons = getInput();
    if (!mpMemCard->countAvailableDevices()) {
        SetState(kMCOverlay_CheckCardsWait);
        return;
    }
    if (mpMemCard->HasSecondSlot != 0 && !mpMemCard->IsAvailable(mpMemCard->Device)) {
        mpMemCard->SetDevice(mpMemCard->Device < 1u);
        SetState(kMCOverlay_DeviceWait);
        return;
    }
    if (mpMemCard->IsInvalid(mpMemCard->Device)) {
        SetState(kMCOverlay_CardInvalid);
        return;
    }
    if (mCardChanged && mpMemCard->IsFormatted(mpMemCard->Device)) {
        SetState(kMCOverlay_ReadingCard);
        return;
    }
    if (buttons & PAD_TRIANGLE) {
        onCancel();
        SetState(kMCOverlay_Done);
    } else if (buttons & PAD_X) {
        if (!mpMemCard->hasDeviceError(mpMemCard->Device) && mCanLoadFrom) {
            onAccept();
            if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                SetState(kMCOverlay_LoadStart);
            }
        }
    } else if (buttons & PAD_CIRCLE) {
        if (!mpMemCard->hasDeviceError(mpMemCard->Device) && mCanDelete) {
            onAccept();
            mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
            SetState(kMCOverlay_DeleteConfirm);
        }
    } else if (buttons & PAD_LEFT) {
        onDeviceMove();
        if (mpMemCard->Device > 0) {
            int device = mpMemCard->Device - 1;
            if (mpMemCard->IsAvailable(device)) {
                mpMemCard->SetDevice(device);
                if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                    SetState(kMCOverlay_ReadingCard);
                }
            }
        }
    } else if (buttons & PAD_RIGHT) {
        onDeviceMove();
        if (mpMemCard->Device <= 0) {
            int device = mpMemCard->Device + 1;
            if (mpMemCard->IsAvailable(device)) {
                mpMemCard->SetDevice(device);
                if (mpMemCard->IsFormatted(mpMemCard->Device)) {
                    SetState(kMCOverlay_ReadingCard);
                }
            }
        }
    } else if (buttons & PAD_UP) {
        if (mFileCursor > 0) {
            onCursorMove();
            mFileCursor--;
        } else {
            onCursorBlocked();
        }
    } else if (buttons & PAD_DOWN) {
        if (mFileCursor < mpMemCard->MaxFiles - 1) {
            onCursorMove();
            mFileCursor++;
        } else {
            onCursorBlocked();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
// Waits until the file is closed.
void cMCOverlayManager::UpdateLoadClosing()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            SetState(kMCOverlay_LoadFailed);
        } else {
            SetState(kMCOverlay_LoadDoneWait);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteConfirm__17cMCOverlayManager);
// 97%: in the first pop retail stores the new depth one instruction later
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteConfirm()
{
    if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
        getInput();
        ASSERT(mStackDepth > 0);
        mState = mStateStack[--mStackDepth];
        SetState(kMCOverlay_DeleteFailed);
    } else if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_TRIANGLE) {
            onCancel();
            ASSERT(mStackDepth > 0);
            mState = mStateStack[--mStackDepth];
        } else if (buttons & PAD_X) {
            onAccept();
            ASSERT(mStackDepth > 0);
            mState = mStateStack[--mStackDepth];
            SetState(kMCOverlay_DeleteStartWait);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteStartWait__17cMCOverlayManager);
#ifdef SKIP_ASM
// Leaves its message up for half a second first.
void cMCOverlayManager::UpdateDeleteStartWait()
{
    if (mDisplayWaitTicks-- <= 0) {
        SetState(kMCOverlay_DeleteProgress);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
// Waits until the file is deleted.
void cMCOverlayManager::UpdateDeleteProgress()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
            SetState(kMCOverlay_DeleteFailed);
        } else {
            SetState(kMCOverlay_DeleteDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteFailed()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_START) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
// START or X closes the message; the card is read again.
void cMCOverlayManager::UpdateDeleteDone()
{
    if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_START) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_ReadingCard);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
// X writes over the save, triangle goes back.
void cMCOverlayManager::UpdateOverwriteConfirm()
{
    if (mpMemCard->GetResult(mpMemCard->Device) != 0) {
        getInput();
        SetState(kMCOverlay_SaveFailed);
    } else if (!mpMemCard->IsBusy()) {
        int buttons = getInput();
        if (buttons & PAD_TRIANGLE) {
            onCancel();
            SetState(kMCOverlay_Save);
        } else if (buttons & PAD_X) {
            onAccept();
            SetState(kMCOverlay_CreateFile);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", WriteData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
// Gives the card a part of the save.
void cMCOverlayManager::WriteData(char* data, int size)
{
    mSavedSize += size;
    mpMemCard->WriteData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", WriteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
// Gives the save up.
void cMCOverlayManager::WriteFailed()
{
    mpMemCard->SetWriteFailed();
    SetState(kMCOverlay_SaveFailed);
    callbackWriteFailed();
}
#endif

INCLUDE_ASM("main/memcard", ReadData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
// Asks the card for a part of the save.
void cMCOverlayManager::ReadData(char* data, int size)
{
    mLoadedSize += size;
    mpMemCard->ReadData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", ReadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
// Gives the loading up.
void cMCOverlayManager::ReadFailed()
{
    mpMemCard->SetReadFailed();
    SetState(kMCOverlay_LoadFailed);
    callbackReadFailed();
}
#endif

INCLUDE_ASM("main/memcard", SettingsWriteStart__17cMCOverlayManager);
#ifdef SKIP_ASM
// Writes all of the settings, the table from OpenCourses on, with a checksum.
void cMCOverlayManager::SettingsWriteStart()
{
    gGameData.takeSoundOptions();
    tMemCardSettingsBlock* block = reinterpret_cast<tMemCardSettingsBlock*>(&gGameData.OpenCourses);
    block->Checksum = 0;
    block->Magic = kSettingsMagic;
    block->Checksum = MEM_checksum(block, kSettingsSaveSize);
    WriteData(reinterpret_cast<char*>(block), kSettingsSaveSize);
}
#endif

INCLUDE_ASM("main/memcard", _GLOBAL_$I$__17cMCOverlayManager);
// Not decompiled: a static initialiser of the overlay colours.

INCLUDE_ASM("main/memcard", popState__17cMCOverlayManager);
#ifdef SKIP_ASM
// Goes back to the state before a question.
void cMCOverlayManager::popState()
{
    mStackDepth--;
    mState = mStateStack[mStackDepth];
}
#endif

INCLUDE_ASM("main/memcard", pushState__17cMCOverlayManager);
#ifdef SKIP_ASM
// Keeps the state to go back to after a question.
void cMCOverlayManager::pushState()
{
    ASSERT(mStackDepth < 15);
    mStateStack[mStackDepth++] = static_cast<tMCOverlayManagerState>(mState);
}
#endif

INCLUDE_ASM("main/memcard", cleanUp__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::cleanUp()
{
    mpMemCard->CleanUp();
}
#endif

INCLUDE_ASM("main/memcard", readSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
// How long the save to load is, without its icons.
void cMCOverlayManager::readSetSize(int size)
{
    ASSERT(mpMemCard != 0);
    mpMemCard->SaveDataSize = size;
    mSize = size + kSaveIconsSize;
}
#endif

INCLUDE_ASM("main/memcard", readClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::readClose()
{
    mpMemCard->SetReadClose();
}
#endif

INCLUDE_ASM("main/memcard", readSetFileType__17cMCOverlayManageri);
#ifdef SKIP_ASM
// Starts loading a save of this kind: a kMCFileType_...
void cMCOverlayManager::readSetFileType(int mode)
{
    ASSERT(mpMemCard != 0);
    mFileType = mode;
    mpMemCard->setFileType(mode);
    mSave = 0;
}
#endif

INCLUDE_ASM("main/memcard", writeSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
// How long the save to write is, without its icons.
void cMCOverlayManager::writeSetSize(int size)
{
    ASSERT(mpMemCard != 0);
    mpMemCard->SaveDataSize = size;
    mSize = size + kSaveIconsSize;
}
#endif

INCLUDE_ASM("main/memcard", writeClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::writeClose()
{
    mpMemCard->SetWriteClose();
}
#endif

INCLUDE_ASM("main/memcard", isManagerSaved__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::isManagerSaved()
{
    return mSaved;
}
#endif

INCLUDE_ASM("main/memcard", isManagerLoaded__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerLoaded()
{
    return mState == kMCOverlay_LoadDone;
}
#endif

INCLUDE_ASM("main/memcard", isManagerDone__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerDone()
{
    return mState == kMCOverlay_Done;
}
#endif

INCLUDE_ASM("main/memcard", ManagerStart__17cMCOverlayManager);
#ifdef SKIP_ASM
// Starts by looking for the cards.
void cMCOverlayManager::ManagerStart()
{
    mSaved = 0;
    SetState(kMCOverlay_CheckCards);
}
#endif

INCLUDE_ASM("main/memcard", drawLoadScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
// From here on what an overlay can do in its own way; empty here but for the sounds of the cursor.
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

INCLUDE_ASM("main/memcard", onCardIdle__17cMCOverlayManager);
#ifdef SKIP_ASM
// Called for as long as the card isn't being used; empty here and in all the overlays.
void cMCOverlayManager::onCardIdle()
{
}
#endif

INCLUDE_ASM("main/memcard", onCursorBlocked__17cMCOverlayManager);
#ifdef SKIP_ASM
// The cursor can't go further.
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
// The buttons just pressed: none without an overlay.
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
// All has been read. Returns 0 when it is no good.
int cMCOverlayManager::callbackReadEnd()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", callbackReadUpdate__17cMCOverlayManageri);
#ifdef SKIP_ASM
// A part has been read; remaining: what is left. Returns 0 to give up.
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
// The card is ready for the next part; remaining: what is left. Returns 0 to give up.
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
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
