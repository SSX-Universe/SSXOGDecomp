// The memory card screen: a 26-slot vtable (0x2B0358) over cMCOverlayManager, allocated as "FEMCOverlay". SSX
// Tricky's fe/fe3dstatemcoverlay (cFEStateMCOverlay) by role and slot order.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/graphicsman.h"
#include "sound/bxaudio.h"
#include "main/memcard.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "main/gametable.h"
extern cGameData gGameData;
#include "bxassert.h"
#include "util/bxps2memcard.h"
#include "ui/textblock.h"
#include "render/2drender.h"
#include "bx/appman.h"
#include "main/textids.h"
class cTextTable;
const unsigned short* LOCALE_getstr(cTextTable* table, int id);
extern c2DRender gShapeRenderer;
extern "C" {
void drawMenuLine(cFE3DMCOverlay* overlay, const unsigned short* text, float x, float y, float w, float h, float scale,
                   float height, int a, int b, int c);
void drawButtonLegend(cFE3DMCOverlay* overlay, int flags, const unsigned short* a, const unsigned short* b, int c,
                   const unsigned short* d);
void drawFileTitles(cFE3DMCOverlay* overlay, unsigned short** titles, int count, int selected);
void drawCardTitle(cFE3DMCOverlay* overlay);
void drawFileSelectionBar(int x, int y, int width, int height);
}
int textLength(const unsigned short* text);
extern float gPulseColour[];
extern "C" int MEM_checksum(const void* data, int size);
// Descriptive names. A replay's file: the race's roster as its header, then blocks of up to 0x4000 bytes, each with
// a checksum and its size in front.
enum { kReplayHeaderSize = 0x290, kReplayHeaderChecksum = 0x288, kReplayBlockSize = 0x4000 };
extern char* gReplaySaveBuffer[] asm("D_0027BEF4"); // gGameData.ReplayBuffer, by its own address as retail loads it
static inline bool stateIs(int state, int value) { return state == value; }
void getCardStatus(cPS2MemCard* card, unsigned short* out);
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", __14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii);
#ifdef SKIP_ASM
// mode: a kMCFileType_...; saving: 1 to save, 0 to load. Held keys stop repeating while it is up.
cFE3DMCOverlay::cFE3DMCOverlay(tFE3DModule* module, cFE3DScreen* screen, int mode, int saving)
{
    Module = module;
    Screen = screen;
    IsLoaded = 0;
    IsClosed = 0;
    FileType = mode;
    ReadsHeader = kFalse;
    Destination = 0;
    Font = &module->LocaleFont;
    SavedKeyRepeat = screen->setKeyRepeat(0);
    ManagerGainState();
    if (saving) {
        switch (mode) {
        case kMCFileType_Replay:
            break;
        case kMCFileType_Settings:
            setSaveSize(kSettingsSaveSize);
            TitleText = kOVSaveSettings;
            break;
        }
        writeSetFileType(mode);
    } else {
        switch (mode) {
        case kMCFileType_Settings:
            setSaveSize(kSettingsSaveSize);
            TitleText = kOVLoadSettings;
            break;
        case kMCFileType_Replay:
            setSaveSize(kReplaySaveSize);
            TitleText = kOVLoadReplay;
            break;
        }
        setLoadFileType(mode);
    }
    update();
    ManagerStart();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", _$_14cFE3DMCOverlay);
#ifdef SKIP_ASM
cFE3DMCOverlay::~cFE3DMCOverlay()
{
    ManagerLoseState();
    Screen->setKeyRepeat(SavedKeyRepeat);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", getInput__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Either player's buttons.
int cFE3DMCOverlay::getInput()
{
    return Screen->getInput(-1);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", isMemoryCardOverlayLoaded__FPCi);
#ifdef SKIP_ASM
int isMemoryCardOverlayLoaded(const int* object)
{
    return object[0x184 / 4];
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", UpdateLoadDone__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Only the settings get the message that they were loaded; after a replay the front end just goes on.
void cFE3DMCOverlay::UpdateLoadDone()
{
    if (FileType == kMCFileType_Settings) {
        cMCOverlayManager::UpdateLoadDone();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", process__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Moves the dialogue on, and notes when it is closed or a replay has been loaded.
void cFE3DMCOverlay::process()
{
    ASSERT(mFileCursor < 0 || mFileCursor < mpMemCard->MaxFiles);
    update();
    if (stateIs(mState, kMCOverlay_Done)) {
        IsClosed = 1;
    } else if (stateIs(mState, kMCOverlay_LoadDone) && FileType != kMCFileType_Settings) {
        IsLoaded = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", updateScreen__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::updateScreen()
{
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", draw__14cFE3DMCOverlayP5cFont);
#ifdef SKIP_ASM
// Draws the dialogue; the draw functions of its states change the layer.
void cFE3DMCOverlay::draw(cFont* font)
{
    int layer = gGraphicsMan.getDrawLayer();
    drawManagerState();
    gGraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawLoadScreen__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Draws the list of saved files to choose from, and what can be pressed.
void cFE3DMCOverlay::drawLoadScreen()
{
    drawCardTitle(this);
    ASSERT(mpMemCard->MaxFiles < 9);
    unsigned short names[8][0x40];
    int i;
    for (i = 0; i < mpMemCard->MaxFiles; i++) {
        getSlotText(i, names[i]);
    }
    unsigned short* titles[8];
    for (i = 7; i >= 0; i--) {
        titles[i] = names[i];
    }
    drawFileTitles(this, titles, mpMemCard->MaxFiles, mFileCursor);
    int flags = 0;
    if (!mCanLoadFrom) {
        flags = 1;
    }
    if (!mCanCancel) {
        flags |= 2;
    }
    if (!mCanDelete) {
        flags |= 8;
    }
    const unsigned short* a = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVDelete);
    const unsigned short* b = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVLoad);
    const unsigned short* d = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVCancel);
    drawButtonLegend(this, flags, a, b, 0, d);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawMenuLine);
#ifdef SKIP_ASM
// Draws a line of the memory card screen: white, dimmed or in the highlight's colour.
extern "C" void drawMenuLine(cFE3DMCOverlay* overlay, const unsigned short* text, float x, float y, float w, float h,
                              float scale, float height, int right, int dim, int highlight)
{
    gGraphicsMan.SetDrawLayer(kFELayer_Text);
    cTextBlock box;
    box.init();
    box.setFont(&overlay->Module->LocaleFont);
    box.setRect(x, y, w, h);
    box.setScale(scale, height);
    box.addText(text);
    if (right) {
        box.Centred = 0;
        box.RightAligned = 1;
    }
    box.wrapText();
    if (highlight) {
        tARGB colour = *reinterpret_cast<const tARGB*>(gPulseColour);
        box.TextColour = colour;
    } else if (dim) {
        box.TextColour = tARGB(0.3f, 1.0f, 1.0f, 1.0f);
    }
    box.drawCentred();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawCardTitle);
#ifdef SKIP_ASM
// 98.3%: retail has the dead load of the card's device in a1, ours in v0.
// Draws the screen's title when the card asks for it, and the card's status.
extern "C" void drawCardTitle(cFE3DMCOverlay* overlay)
{
    gGraphicsMan.SetBlendMode(GM_BLEND_OPAQUE);
    const unsigned short* title = 0;
    ASSERT(overlay->mpMemCard->Device >= 0);
    if (overlay->mpMemCard->GetCardType(overlay->mpMemCard->Device) == kMemCardType_PS2) {
        title = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVMemDevice);
    }
    if (title) {
        drawMenuLine(overlay, title, -111.0f, -80.0f, 222.0f, 20.0f, 1.0f, 1.0f, 0, 0, 0);
    }
    unsigned short status[0x40];
    getCardStatus(overlay->mpMemCard, status);
    drawMenuLine(overlay, status, -136.0f, -60.0f, 272.0f, 20.0f, 0.8f, 1.0f, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawButtonLegend);
#ifdef SKIP_ASM
// Draws the button legend: up to four lines, each dimmed by its bit of `flags`, with its button's model.
extern "C" void drawButtonLegend(cFE3DMCOverlay* overlay, int flags, const unsigned short* a, const unsigned short* b,
                              int c, const unsigned short* d)
{
    float y = -25.0f;
    if (b) {
        overlay->Screen->showObject(kMenuObject_ButtonX);
        overlay->Screen->resetObjectMatrix(-1);
        overlay->Screen->moveObject(-1, t4Vector(0.0f, -256.0f, 70.0f, 0.0f));
        drawMenuLine(overlay, b, 0.0f, y, 182.0f, 25.0f, 1.0f, 1.0f, 1, flags & 1, 0);
        y = -8.0f;
    } else {
        overlay->Screen->hideObject(kMenuObject_ButtonX);
    }
    flags >>= 1;
    if (d) {
        overlay->Screen->showObject(kMenuObject_ButtonTriangle);
        overlay->Screen->resetObjectMatrix(-1);
        overlay->Screen->moveObject(-1, t4Vector(0.0f, -255.0f, 70.0f, 0.0f));
        drawMenuLine(overlay, d, 0.0f, y, 182.0f, 25.0f, 1.0f, 1.0f, 1, flags & 1, 0);
        y += 17.0f;
    } else {
        overlay->Screen->hideObject(kMenuObject_ButtonTriangle);
    }
    flags >>= 1;
    if (c) {
        overlay->Screen->showObject(kMenuObject_ButtonSquare);
        overlay->Screen->resetObjectMatrix(-1);
        overlay->Screen->moveObject(-1, t4Vector(0.0f, -257.0f, 70.0f, 0.0f));
        drawMenuLine(overlay, reinterpret_cast<const unsigned short*>(c), 0.0f, y, 182.0f, 25.0f, 1.0f, 1.0f, 1,
                     flags & 1, 0);
        y += 17.0f;
    } else {
        overlay->Screen->hideObject(kMenuObject_ButtonSquare);
    }
    flags >>= 1;
    if (a) {
        overlay->Screen->showObject(kMenuObject_ButtonCircle);
        overlay->Screen->resetObjectMatrix(-1);
        overlay->Screen->moveObject(-1, t4Vector(0.0f, -180.0f, 70.0f, 0.0f));
        drawMenuLine(overlay, a, 0.0f, y, 182.0f, 25.0f, 1.0f, 1.0f, 1, flags & 1, 0);
    } else {
        overlay->Screen->hideObject(kMenuObject_ButtonCircle);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawFileSelectionBar);
#ifdef SKIP_ASM
// Draws the bar behind the chosen line: one pixel rows that get more opaque downwards.
extern "C" void drawFileSelectionBar(int x, int y, int width, int height)
{
    for (int i = 0; i <= height; i++) {
        gShapeRenderer.setColour(i / static_cast<float>(height) * 0.35f + 0.35f, 40.0f / 255.0f, 75.0f / 255.0f,
                                 200.0f / 255.0f);
        gShapeRenderer.drawRect(x, y + i, width, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawFileTitles);
#ifdef SKIP_ASM
// Draws the titles of the saved files, the chosen one on its bar.
extern "C" void drawFileTitles(cFE3DMCOverlay* overlay, unsigned short** titles, int count, int selected)
{
    float y = count == 1 ? -10.0f : -40.0f;
    for (int i = 0; i < count; i++) {
        if (i == selected) {
            gGraphicsMan.SetDrawLayer(kFELayer_Entries);
            gGraphicsMan.BoarderRenderSetTexture(-1, 1);
            gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
            if (textLength(titles[i])) {
                drawFileSelectionBar(-130, static_cast<int>(y - 1.0f), 230, 21);
            }
            gGraphicsMan.SetBlendMode(GM_BLEND_OPAQUE);
            gGraphicsMan.SetDrawLayer(kFELayer_Text);
            drawMenuLine(overlay, titles[i], -130.0f, y, 230.0f, 20.0f, 1.0f, 1.0f, 0, 0, 1);
        } else {
            drawMenuLine(overlay, titles[i], -130.0f, y, 230.0f, 20.0f, 1.0f, 1.0f, 0, 0, 0);
        }
        y += 20.0f;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawSaveScreen__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Draws the list of save slots' titles and what can be pressed.
void cFE3DMCOverlay::drawSaveScreen()
{
    drawCardTitle(this);
    unsigned short title[0x40];
    for (int i = 0; i < mpMemCard->MaxFiles; i++) {
        getSlotText(i, title);
    }
    unsigned short* titles[1];
    titles[0] = title;
    drawFileTitles(this, titles, 1, 0);
    int flags = 0;
    if (!mCanSaveTo) {
        flags = 1;
    }
    if (!mCanCancel) {
        flags |= 2;
    }
    if (!mCanDelete) {
        flags |= 8;
    }
    cTextTable* table = static_cast<cTextTable*>(gApplication.TextTable);
    const unsigned short* a = LOCALE_getstr(table, kOVDelete);
    const unsigned short* b = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVSave);
    const unsigned short* c = LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVCancel);
    drawButtonLegend(this, flags, a, b, 0, c);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawCardWarning__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Draws the line of help (text 0xAC) in the middle, with mFlash as its alpha.
void cFE3DMCOverlay::drawCardWarning()
{
    cTextBlock box;
    box.init();
    box.setFont(&Module->LocaleFont);
    box.TextColour = tARGB(*reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x3C), 1.0f,
                            1.0f, 1.0f);
    box.Centred = 1;
    box.RightAligned = 0;
    box.setRect(-180.0f, 115.0f, 360.0f, 25.0f);
    box.Centred = 1;
    box.RightAligned = 0;
    box.setScale(0.95f, 0.75f);
    box.addText(LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kOVDontRemoveCard));
    box.drawCentred();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawMessage__14cFE3DMCOverlayPCUs);
#ifdef SKIP_ASM
// Draws the text given in the box over the screen.
void cFE3DMCOverlay::drawMessage(const unsigned short* text)
{
    gGraphicsMan.SetDrawLayer(kFELayer_MessageText);
    cTextBlock box;
    box.init();
    box.setFont(&Module->LocaleFont);
    box.Centred = 1;
    box.RightAligned = 0;
    box.setRect(-211.0f, 170.0f, 344.0f, 40.0f);
    box.addText(text);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    box.draw();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", onCardIdle__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onCardIdle()
{
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawQuestion__14cFE3DMCOverlayPCUsT1T1i);
#ifdef SKIP_ASM
// Questions and messages are the screen's message box: the text, its two choices, and which of them is on X.
void cFE3DMCOverlay::drawQuestion(const unsigned short* a, const unsigned short* b, const unsigned short* c, int d)
{
    Screen->openMessageBox(&Module->LocaleFont, a, b, c, d);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", closeMessageBox__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::closeMessageBox()
{
    Screen->closeMessageBox();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackLoadStart__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// A replay needs its buffer.
void cFE3DMCOverlay::callbackLoadStart()
{
    if (FileType != kMCFileType_Replay) {
        ASSERT(FileType == kMCFileType_Settings);
    } else {
        gGameData.allocReplayFile();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackReadStart__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Reads all of the settings, or a replay's header.
void cFE3DMCOverlay::callbackReadStart()
{
    switch (FileType) {
    case kMCFileType_Settings:
        MEM_fill(Settings, 0, kSettingsSaveSize);
        ReadData(Settings, kSettingsSaveSize);
        break;
    case kMCFileType_Replay:
        Destination = gReplaySaveBuffer[0];
        ReadsHeader = kTrue;
        ReadData(Destination, kReplayHeaderSize);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackReadUpdate__14cFE3DMCOverlayi);
#ifdef SKIP_ASM
// A part of a replay has been read: checks it, puts it behind the ones before it and reads the next. size: what is
// left. Returns 0 when the checksum is wrong. The settings come in one part.
int cFE3DMCOverlay::callbackReadUpdate(int size)
{
    if (FileType == kMCFileType_Replay) {
        if (ReadsHeader) {
            char* header = Destination;
            ReadsHeader = kFalse;
            int checksum = *reinterpret_cast<int*>(header + kReplayHeaderChecksum);
            *reinterpret_cast<int*>(header + kReplayHeaderChecksum) = 0;
            int sum = MEM_checksum(header, kReplayHeaderSize);
            Destination += kReplayHeaderSize; // whether or not the header checks out
            if (sum != checksum) {
                return 0;
            }
        } else {
            int checksum = BlockChecksum;
            BlockChecksum = 0;
            if (MEM_checksum(&BlockChecksum, kReplayBlockSize) != checksum) {
                return 0;
            }
            MEM_copy(Destination, Block, BlockSize);
            Destination += BlockSize;
        }
        if (size > 0) {
            ReadData(reinterpret_cast<char*>(&BlockChecksum), size < kReplayBlockSize + 1 ? size : kReplayBlockSize);
            return 1;
        }
    } else {
        ASSERT(this);
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackReadEnd__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// All has been read: checks the settings and puts them to use, or sets the race up from the replay's header.
int cFE3DMCOverlay::callbackReadEnd()
{
    switch (FileType) {
    case kMCFileType_Settings: {
        int checksum = SettingsChecksum;
        SettingsChecksum = 0;
        if (MEM_checksum(Settings, kSettingsSaveSize) != checksum) {
            return 0;
        }
        ASSERT(SettingsMagic == 0x12300003);
        cGameData& table = gGameData;
        MEM_copy(reinterpret_cast<char*>(&table) + 4, Settings, kSettingsSaveSize);
        table.applyOptions();
        break;
    }
    case kMCFileType_Replay:
        gGameData.loadReplayRoster();
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackReadFailed__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Gives the replay's buffer back.
void cFE3DMCOverlay::callbackReadFailed()
{
    if (FileType != kMCFileType_Replay) {
        ASSERT(FileType == kMCFileType_Settings);
    } else {
        gGameData.freeReplayFile();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackWriteStart__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Only the settings are saved here; a replay is saved from the race.
void cFE3DMCOverlay::callbackWriteStart()
{
    switch (FileType) {
    case kMCFileType_Replay:
        break;
    case kMCFileType_Settings:
        SettingsWriteStart();
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackWriteUpdate__14cFE3DMCOverlayi);
#ifdef SKIP_ASM
int cFE3DMCOverlay::callbackWriteUpdate(int)
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackWriteFailed__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::callbackWriteFailed()
{
    if (FileType != kMCFileType_Replay) {
        ASSERT(FileType == kMCFileType_Settings);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", callbackWriteEnd__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// Applies the options that were saved.
void cFE3DMCOverlay::callbackWriteEnd()
{
    switch (FileType) {
    case kMCFileType_Replay:
        break;
    case kMCFileType_Settings:
        gGameData.applyOptions();
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", onAccept__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onAccept()
{
    gpBXAudio->PlayFrontEndSelect();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", onCancel__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onCancel()
{
    gpBXAudio->PlayFrontEndSelect();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", onCursorMove__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onCursorMove()
{
    gpBXAudio->PlayValueChange();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", onCursorBlocked__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onCursorBlocked()
{
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", _GLOBAL_$I$__14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii);

INCLUDE_ASM("fe/fe3dmcoverlay", onDeviceMove__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::onDeviceMove()
{
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawSaving__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::drawSaving()
{
    cMCOverlayManager::drawSaving();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", drawLoading__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::drawLoading()
{
    cMCOverlayManager::drawLoading();
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", isMemoryCardOverlayClosed__FPCi);
#ifdef SKIP_ASM
int isMemoryCardOverlayClosed(const int* object)
{
    return object[0x180 / 4];
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", getCardStatus__FP11cPS2MemCardPUs);
#ifdef SKIP_ASM
void getCardStatus(cPS2MemCard* card, unsigned short* out)
{
    card->GetStatus(card->Device, out);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", mcOverlaySetTexture__FP12cGraphicsManii);
#ifdef SKIP_ASM
void mcOverlaySetTexture(cGraphicsMan* graphics, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", mcOverlaySetDrawLayer__FP12cGraphicsMani);
#ifdef SKIP_ASM
void mcOverlaySetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3dmcoverlay", mcOverlaySetBlendMode__FP12cGraphicsMani);
#ifdef SKIP_ASM
void mcOverlaySetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif
