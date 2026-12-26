// The load screen ("Loading...") and the flipbook screen (trick book, "%2d OF 50 TRICKS COMPLETED"). SSX
// Tricky's cFE3DStateTrickBook by role.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "fe/fe3dscreen.h"
#include "fe/fe3dmodule.h"
#include "object/counternode.h"
#include "main/gametable.h"
extern cGameData gGameData;
#include "bxassert.h"
#include "realmem.h"
#include "main/loadmodules.h"
#include "render/unknown337fe8.h"
extern cUnknown295E90 D_00295E90;
extern c2DRender gShapeRenderer;
extern int D_00284118[];
extern int D_00284DF0[];
extern int kRiderTrickIndex[];
extern int gTrickPageTextureIds[];
#include "sound/bxaudio.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "ui/textblock.h"
#include "bx/appman.h"
#include "stdio.h"
struct tFE3DTrickMark { // a character of a trick's name that is drawn as a model (descriptive name)
    char Key;
    float Scale;
    int OffsetX;
    int OffsetY;
    int Width;
    int Used;
    int Object;
    int Second;
};
struct tFE3DTrickName { // descriptive name
    const char* Name;
    int Kind;
};
class cCourseData;
extern cCourseData gCourseData;
extern cBXAudio* gpBXAudio;
extern tFE3DTrickMark D_00284EA8[13];
extern tFE3DTrickName D_00284128[];
extern int kRiderTrickTextBase[];
extern int D_00284DC8[];
extern int D_00284E38[];
extern const char* kTrickBookPictures[];
extern int D_00284E78[];
extern int D_00284E98[];
extern char gTricksCompletedText[];
extern char D_002C4CE8[];
int ASYNCFILE_load(const char* name, int flags);
int ASYNCFILE_release(int handle, void** out, int* size);
int ASYNCFILE_getstatus(int handle);
bool isInTweenWindow(float x, float length, float rate);
void getTweenTime(float* value, float* period);
void restoreTweenTime(float value, float period);
void shiftTweenTime(float delta, float period);
float tweenFloat(float from, float to);
float fSin(float angle);
float fCos(float angle);
unsigned short* getUnquotedString(int id);
extern "C" {
void USTR_copy(unsigned short* to, const unsigned short* from);
int USTR_length(const unsigned short* text);
void textShadowed__5cFontffPCce(cFont* font, float x, float y, const char* format, ...);
void copyObjectTexture(cFE3DScreen* screen, int from, int to);
void drawLoadingNotice(cFE3DCharFlipbookScreen* screen);
void PopViewport(cUnknown295E90* manager);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", __15cFE3DLoadScreenP11tFE3DModule);
#ifdef SKIP_ASM
cFE3DLoadScreen::cFE3DLoadScreen(tFE3DModule* module)
    : cFE3DScreen(module)
{
    UnknownB38 = 8;
    UnknownB3C = module;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _$_15cFE3DLoadScreen);
#ifdef SKIP_ASM
cFE3DLoadScreen::~cFE3DLoadScreen()
{
    if (gGameData.Unknown073C) {
        D_002913B0.Widescreen = 1;
    } else {
        D_002913B0.Widescreen = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", addScreenEntries__15cFE3DLoadScreen);
#ifdef SKIP_ASM
void cFE3DLoadScreen::addScreenEntries()
{
    addCommonObjects(0);
    for (int i = 0; i < 2; i++) {
        hideObject((i << 24) | 0x1B0);
        hideObject((i << 24) | 0x364);
        hideObject((i << 24) | 0x1B1);
        hideObject((i << 24) | 0x365);
    }
    hideObject(0x35A);
    hideObject(0x35B);
    hideObject(0x358);
    hideObject(0x359);
    setEntries(D_00284118, 0, -1);
    hideObject(0x16C);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", process__15cFE3DLoadScreen);
#ifdef SKIP_ASM
int cFE3DLoadScreen::process()
{
    if (gpBXAudio->isNarratorDone()) {
        UnknownB3C->requestExit();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", update__15cFE3DLoadScreen);
#ifdef SKIP_ASM
void cFE3DLoadScreen::update()
{
    cFE3DScreen::update();
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", draw__15cFE3DLoadScreenP5cFont);
#ifdef SKIP_ASM
void cFE3DLoadScreen::draw(cFont* font)
{
    cFE3DScreen::draw(font);
    if (UnknownB3C->Unknown4EC == 2) {
        D_00295E90.BoarderRenderSetTexture(-1, 1);
        D_00295E90.SetBlendMode(3);
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(-400.0f, -300.0f, 800.0f, 600.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", flipbookSetTexture__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void flipbookSetTexture(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", flipbookSetBlendMode__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void flipbookSetBlendMode(cUnknown295E90* graphics, int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", __23cFE3DCharFlipbookScreenP11tFE3DModulei);
#ifdef SKIP_ASM
cFE3DCharFlipbookScreen::cFE3DCharFlipbookScreen(tFE3DModule* module, int player)
    : cFE3DRiderScreen(module)
{
    UnknownB38 = 6;
    UnknownBA0 = kRiderTrickIndex[gGameData.getRiderId(player)];
    ASSERT(this);
    ASSERT(UnknownBA0 < 8);
    UnknownBA4 = 0;
    UnknownBAC = 0;
    UnknownBB0 = 0;
    UnknownC80 = reinterpret_cast<tFE3DTrickBits*>(gGameData.getTrickBook(player));
    UnknownBB4 = 0;
    UnknownC88 = 0;
    UnknownC8C = 0;
    int first = UnknownBAC;
    for (int i = 0; i < 50; i++) {
        int trick = first;
        trick += i;
        int word = trick >= 31;
        if (word) {
            trick -= 30;
        }
        if ((UnknownC80->UnknownC[word] >> trick & 1) || (UnknownC80->Unknown4[word] >> trick & 1)) {
            UnknownBB4++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _$_23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 96.87%: checked against the assembly; the behaviour is the same; retail has a lone li $v1,1 before the release
// call
cFE3DCharFlipbookScreen::~cFE3DCharFlipbookScreen()
{
    if (UnknownC94) {
        ASYNCFILE_cancel(UnknownC90);
        void* data = 0;
        int size = 0;
        ASSERT(ASYNCFILE_release(UnknownC90, &data, &size));
    } else {
        REAL__MEM_free(UnknownC84);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", copyObjectTexture);
#ifdef SKIP_ASM
// Two of a kind, passed about by value (descriptive names). Retail copies each pair through the stack; the empty
// constructors are there for that: without them the compiler keeps a pair in one register. That an address is a union
// with an int is seen in the loads retail makes again after each store.
struct tObjectPair {
    tObjectPair() {}
    cFE3DObject* First;
    cFE3DObject* Second;
};
union tModelAddress {
    int Value;
    char* Pointer;
};
struct tAddressPair {
    tAddressPair() {}
    tModelAddress First;
    tModelAddress Second;
};

static inline tObjectPair objectsOf(cFE3DScreen* screen, int first, int second)
{
    tObjectPair pair;
    pair.First = screen->findObject(first);
    pair.Second = screen->findObject(second);
    return pair;
}

static inline char* modelOfObject(cFE3DObject* object)
{
    int index = object->Instance->UnknownCC;
    return *reinterpret_cast<char**>(*reinterpret_cast<char**>(reinterpret_cast<char*>(&gCourseData) + 0x18)
                                     + index * 8);
}

static inline tAddressPair modelsOf(const tObjectPair& objects)
{
    ASSERT(objects.First);
    ASSERT(objects.First->Instance);
    ASSERT(objects.First->Instance->UnknownCC);
    ASSERT(objects.Second);
    ASSERT(objects.Second->Instance);
    ASSERT(objects.Second->Instance->UnknownCC);
    tAddressPair pair;
    pair.First.Pointer = modelOfObject(objects.First);
    pair.Second.Pointer = modelOfObject(objects.Second);
    return pair;
}

static inline tAddressPair materialSlotsOf(const tAddressPair& models)
{
    tAddressPair pair;
    pair.First.Pointer = models.First.Pointer + 0x24;
    pair.Second.Pointer = models.Second.Pointer + 0x24;
    return pair;
}

static inline tAddressPair materialsOf(const tAddressPair& slots)
{
    // Retail reads both for the assertions and then again for use.
    const volatile int& first = slots.First.Value;
    const volatile int& second = slots.Second.Value;
    ASSERT(first);
    ASSERT(second);
    tAddressPair pair;
    pair.First.Pointer = *reinterpret_cast<char**>(slots.First.Pointer);
    pair.Second.Pointer = *reinterpret_cast<char**>(slots.Second.Pointer);
    return pair;
}

// Gives one object the texture of another's model.
extern "C" void copyObjectTexture(cFE3DScreen* screen, int from, int to)
{
    tObjectPair objects = objectsOf(screen, from, to);
    tAddressPair models = modelsOf(objects);
    tAddressPair slots = materialSlotsOf(models);
    tAddressPair materials = materialsOf(slots);
    *reinterpret_cast<int*>(materials.Second.Pointer + 0x24) = *reinterpret_cast<int*>(materials.First.Pointer + 0x24);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", loadPageTextures__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::loadPageTextures()
{
    if (!UnknownC94) {
        for (int i = 0; i < 10; i++) {
            SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(UnknownC84, UnknownBAC + i));
            ASSERT(shape);
            D_00295E90.SetNewTextureData(shape, gTrickPageTextureIds[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", greyUntriedTricks__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// A shape's header: its type and how far on the next one is (descriptive names, like the inlines below).
struct tShapeHeader {
    unsigned int Type : 8;
    int Next : 24;
};

static inline int isTrickDone(const tFE3DTrickBits* bits, int word, int bit) { return bits->UnknownC[word] >> bit & 1; }
static inline int isTrickNew(const tFE3DTrickBits* bits, int word, int bit) { return bits->Unknown4[word] >> bit & 1; }

static inline unsigned char* nextShape(tShapeHeader* shape)
{
    ASSERT(shape);
    return shape->Next ? reinterpret_cast<unsigned char*>(shape) + shape->Next : 0;
}

void cFE3DCharFlipbookScreen::greyUntriedTricks()
{
    for (int i = 0; i < 50; i++) {
        int word = i >= 31;
        int bit = word ? i - 30 : i;
        if (!isTrickDone(UnknownC80, word, bit) && !isTrickNew(UnknownC80, word, bit)) {
            tShapeHeader* shape = reinterpret_cast<tShapeHeader*>(SHAPE_pointer(UnknownC84, i));
            unsigned char* palette = nextShape(shape);
            unsigned char* colours = palette + 0x10;
            for (int j = 0; j < *reinterpret_cast<short*>(palette + 4); j++) {
                unsigned char* colour = colours + j * 4;
                int grey = (colour[0] + colour[1] + colour[2]) / 3;
                colour[2] = colour[1] = colour[0] = grey;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", updateTrickMarks__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::updateTrickMarks()
{
    for (int i = 0; i < 10; i++) {
        int bit = UnknownBAC + i;
        int word = bit >= 31; // 31 tricks to a word
        if (word) {
            bit -= 30;
        }
        int mask = 1 << bit;
        if (UnknownC80->UnknownC[word] & mask) {
            showObject(D_00284DF0[i]);
        } else {
            hideObject(D_00284DF0[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", addScreenEntries__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// Descriptive names: a model of the course, its materials, and the parts of the course the flipbook reads.
struct tFlipbookModel {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ char* Meshes[1];
};
struct tFlipbookModelEntry {
    /* 0x0 */ tFlipbookModel* Model;
    /* 0x4 */ int Unknown4;
};
struct tFlipbookMaterial {
    /* 0x0 */ int Flags;
    /* 0x4 */ short Texture;
    /* 0x6 */ short TexFlip;
    /* 0x8 */ int Unknown8;
};
struct tFlipbookCourse {
    /* 0x00 */ char Unknown00[0x18];
    /* 0x18 */ tFlipbookModelEntry* Models;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ tFlipbookMaterial* Materials;
};
static inline tFlipbookModel* getInstanceModel(int index)
{
    return reinterpret_cast<tFlipbookCourse&>(gCourseData).Models[index].Model;
}
static inline char* getMesh(tFlipbookModel* model, int i)
{
    char** meshes = model->Meshes;
    ASSERT(meshes);
    return meshes[i];
}
static inline tFlipbookMaterial* getWorldMaterial(int i)
{
    return &reinterpret_cast<tFlipbookCourse&>(gCourseData).Materials[i];
}

// Sets the flipbook up: the ten tricks shown, the file of the pages' pictures being read, and every other object of
// the screen put away.
void cFE3DCharFlipbookScreen::addScreenEntries()
{
    addCommonObjects(1);
    addObject(0x362, 0xE);
    addObject(0x363, 0xE);
    setEntries(D_00284E98, UnknownB3C->Unknown46C, -1);
    hideObject(0x31A);
    int rider = UnknownBA0;
    setHelpLists(0, D_00284E78);
    addObject(D_00284E38[rider], 8);
    addObject(0x326, 8);
    for (int i = 9; i >= 0; i--) {
        addObject(D_00284DC8[i], 9);
        hideObject(D_00284DC8[i]);
        addObject(D_00284DF0[i], 9);
        hideObject(D_00284DF0[i]);
    }
    UnknownC84 = 0;
    UnknownC90 = ASYNCFILE_load(kTrickBookPictures[UnknownBA0], 0);
    UnknownC94 = 1;
    UnknownC98 = 0.0f;
    for (int j = 0; j < 10; j++) {
        cFE3DObject* object = findObject(D_00284DC8[j]);
        ASSERT(object);
        int index = object->Instance->UnknownCC;
        ASSERT(index >= 0);
        tFlipbookModel* model = getInstanceModel(index);
        ASSERT(model);
        char* mesh = getMesh(model, 0);
        gTrickPageTextureIds[j] = getWorldMaterial(*reinterpret_cast<int*>(mesh + 0x24))->Texture;
    }
    for (int k = 0; k < 50; k++) {
        PageOfTrick[k] = k % 10;
    }
    loadPageTextures();
    addObject(0x156, 9);
    hideObject(0x156);
    addObject(0x10C, 0xF);
    addObject(0x10B, 0xF);
    addObject(0x10A, 0xF);
    addObject(0x109, 0xF);
    addObject(0x137, 0xF);
    addObject(0x126, 0xF);
    addObject(0x138, 0xF);
    addObject(0x125, 0xF);
    addObject(0x13D, 0xF);
    addObject(0x128, 0xF);
    addObject(0x13C, 0xF);
    addObject(0x127, 0xF);
    addObject(0x112, 0xF);
    addObject(0x113, 0xF);
    addObject(0x114, 0xF);
    addObject(0x115, 0xF);
    addObject(0x101, 0xF);
    addObject(0x10D, 0xF);
    addObject(0x139, 0xF);
    addObject(0x13A, 0xF);
    addObject(0x13B, 0xF);
    addObject(0x12A, 0xF);
    addObject(0x129, 0xF);
    addObject(0x31E, 0xF);
    addObject(0x31F, 0xF);
    addObject(0x320, 0xF);
    addObject(0x321, 0xF);
    addObject(0x31B, 0xF);
    addObject(0x31C, 0xF);
    addObject(0x31D, 0xF);
    addObject(0x11E, 0xF);
    addObject(0x11F, 0xF);
    addObject(0x120, 0xF);
    hideObject(0x11F);
    hideObject(0x31C);
    hideObject(0x31B);
    hideObject(0x31D);
    hideObject(0x11E);
    hideObject(0x120);
    hideObject(0x31E);
    hideObject(0x320);
    hideObject(0x31F);
    hideObject(0x321);
    hideObject(0x13A);
    hideObject(0x139);
    hideObject(0x13B);
    hideObject(0x12A);
    hideObject(0x129);
    hideObject(0x10C);
    hideObject(0x10B);
    hideObject(0x109);
    hideObject(0x10A);
    hideObject(0x13D);
    hideObject(0x128);
    hideObject(0x137);
    hideObject(0x126);
    hideObject(0x13D);
    hideObject(0x128);
    hideObject(0x13C);
    hideObject(0x127);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", updatePageArrows__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::updatePageArrows()
{
    switch (UnknownBAC) {
    case 0:
    case 5:
    case 10:
        showObject(0x11F);
        showObject(0x31C);
        break;
    case 15:
        showObject(0x11F);
        showObject(0x31B);
        break;
    case 20:
    case 25:
    case 30:
        showObject(0x11E);
        showObject(0x31B);
        break;
    case 35:
        showObject(0x11E);
        showObject(0x31D);
        break;
    case 40:
        showObject(0x120);
        showObject(0x31D);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", onInput__23cFE3DCharFlipbookScreeni);
#ifdef SKIP_ASM
// The flipbook's input: opening and closing a trick's page, and moving the cursor over the fifty tricks, which are
// shown five to a row, two rows at a time.
int cFE3DCharFlipbookScreen::onInput(int arg)
{
    const int rows[4] = {798, 799, 800, 801};
    const int details[11] = {314, 313, 315, 298, 297, 795, 797, 286, 288, 796, 287};
    int moved = 0;
    int buttons = getInput(-1);
    if (UnknownBB0) {
        buttons &= 0xFFE1FFF0;
    }
    if ((buttons & 0x120) && !UnknownBB0) {
        gpBXAudio->PlayFrontEndSelect();
        UnknownB3C->func_00168030();
        return 3;
    }
    if (UnknownC94) {
        return 0;
    }
    if ((buttons & 0x880) || ((buttons & 0x120) && UnknownBB0)) {
        UnknownBB0 ^= 1;
        if (UnknownBB0) {
            gpBXAudio->PlayFlipbookOpen();
            copyObjectTexture(this, D_00284DC8[UnknownBA4 - UnknownBAC], 0x156);
            showObject(0x156);
            for (int i = 0; i < 10; i++) {
                hideObject(D_00284DC8[i]);
                hideObject(D_00284DF0[i]);
            }
            for (int j = 0; j < 4; j++) {
                hideObject(rows[j]);
            }
            for (int k = 0; k < 11; k++) {
                hideObject(details[k]);
            }
            int trick = UnknownBA4;
            tFE3DTrickBits* bits = UnknownC80;
            UnknownC8C = 0;
            UnknownC88 = 0;
            int word = trick >= 31;
            if (word) {
                trick -= 30;
            }
            if (bits->UnknownC[word] >> trick & 1) {
                bits->UnknownC[word] &= ~(1 << trick);
                bits->Unknown4[word] |= 1 << trick;
            }
        } else {
            hideObject(0x156);
            for (int i = 0; i < 10; i++) {
                showObject(D_00284DC8[i]);
            }
            updateTrickMarks();
            updatePageArrows();
            if (UnknownBA4 >= 5) {
                showObject(0x31E);
            }
            if (UnknownBA4 < 0x2D) {
                showObject(0x320);
            }
        }
    }
    int before = UnknownBA4;
    if (buttons & 0x80004) {
        int next = UnknownBA4 + 1;
        if (next < 50) {
            UnknownBA4 = next;
            if (next % 5 != 0 || UnknownBA8 > 0) {
                moved = 1;
            } else {
                UnknownBA8++;
                if (next < 0x2D) {
                    showObject(0x320);
                    if (UnknownBA4 < 0xA) {
                        showObject(0x31E);
                    }
                } else {
                    UnknownC8C = 0;
                    hideObject(0x320);
                    hideObject(0x321);
                }
                moved = 1;
            }
        } else {
            gpBXAudio->PlayValueLimit();
        }
    }
    if (buttons & 0x100008) {
        if (UnknownBA4 > 0) {
            int previous = UnknownBA4 - 1;
            UnknownBA4 = previous;
            if (previous % 5 == 4 && UnknownBA8 > 0) {
                UnknownBA8--;
                if (previous >= 5) {
                    showObject(0x31E);
                    if (UnknownBA4 >= 0x28) {
                        showObject(0x320);
                    }
                } else {
                    UnknownC88 = 0;
                    hideObject(0x31E);
                    hideObject(0x31F);
                }
            }
            moved++;
        } else {
            gpBXAudio->PlayValueLimit();
        }
    }
    if (buttons & 0x20001) {
        if (UnknownBA4 >= 5) {
            UnknownBA4 -= 5;
            if (UnknownBA8 > 0) {
                UnknownBA8--;
            }
            moved++;
            if (UnknownBA4 >= 5) {
                UnknownC88 = 0x1E;
                hideObject(0x31E);
                showObject(0x31F);
                if (UnknownBA4 >= 0x28) {
                    showObject(0x320);
                }
            } else {
                UnknownC88 = 0;
                hideObject(0x31E);
                hideObject(0x31F);
            }
        } else {
            gpBXAudio->PlayValueLimit();
        }
    }
    if (buttons & 0x40002) {
        int next = UnknownBA4 + 5;
        if (next < 50) {
            UnknownBA4 = next;
            if (UnknownBA8 <= 0) {
                UnknownBA8++;
            }
            moved++;
            if (UnknownBA4 < 0x2D) {
                UnknownC8C = 0x1E;
                hideObject(0x320);
                showObject(0x321);
                if (UnknownBA4 < 0xA) {
                    showObject(0x31E);
                }
            } else {
                UnknownC8C = 0;
                hideObject(0x320);
                hideObject(0x321);
            }
        } else {
            gpBXAudio->PlayValueLimit();
        }
    }
    ASSERT(UnknownBA4 < 50);
    if (before != UnknownBA4) {
        resetObjectMatrix(D_00284DC8[before - UnknownBAC]);
        resetObjectMatrix(D_00284DF0[before - UnknownBAC]);
    }
    int row = UnknownBA4 / 5 * 5;
    int top = UnknownBA8 * 5;
    UnknownBAC = row - top;
    if (moved) {
        gpBXAudio->PlayFrontEndSelect();
        loadPageTextures();
        updateTrickMarks();
        for (int i = 0; i < 11; i++) {
            hideObject(details[i]);
        }
        updatePageArrows();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", process__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
// 99.3%: register choice
// The flipbook's frame: the pulse of the chosen trick, the blinking of the arrows, and the pages' pictures once
// they have been read; then the input.
int cFE3DCharFlipbookScreen::process()
{
    setTweenClock(D_002852F8.Unknown6DC / 60.0f);
    if (isInTweenWindow(0.0f, 5.0f, 0.0f)) {
        float value;
        float period;
        getTweenTime(&value, &period);
        shiftTweenTime(0.0f, 5.0f);
        float wave = fSin(tweenFloat(0.0f, 6.2831855f) * 4.0f);
        float pulse = (wave + 1.0f) / 11.0f + 1.01f;
        resetObjectMatrix(D_00284DC8[UnknownBA4 - UnknownBAC]);
        scaleObject(-1, pulse);
        resetObjectMatrix(D_00284DF0[UnknownBA4 - UnknownBAC]);
        scaleObject(-1, pulse);
        restoreTweenTime(value, period);
    }
    if (--UnknownC88 == 1) {
        showObject(0x31E);
        hideObject(0x31F);
    }
    if (--UnknownC8C == 1) {
        showObject(0x320);
        hideObject(0x321);
    }
    if (UnknownC94 && ASYNCFILE_getstatus(UnknownC90) == 1) {
        int size = 0;
        ASYNCFILE_release(UnknownC90, reinterpret_cast<void**>(&UnknownC84), &size);
        UnknownC94 = 0;
        greyUntriedTricks();
        loadPageTextures();
        for (int i = 0; i < 10; i++) {
            showObject(D_00284DC8[i]);
        }
        showObject(0x320);
        showObject(0x11F);
        showObject(0x31C);
        updateTrickMarks();
    }
    return onInput(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", drawPreview__23cFE3DCharFlipbookScreenP8cBoarderi);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::drawPreview(cBoarder* rider, int shadow)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", update__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
void cFE3DCharFlipbookScreen::update()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", draw__23cFE3DCharFlipbookScreenP5cFont);
#ifdef SKIP_ASM
// Draws the flipbook: the chosen trick's name with its buttons as models, its description, and how many tricks
// are completed.
void cFE3DCharFlipbookScreen::draw(cFont* shown)
{
    cUnknown19AA08 title;
    cUnknown19AA08 count;
    cFE3DScreen::draw(shown);
    UnknownB3C->func_001686C0(shown);
    D_00295E90.SetDrawLayer(0xF);
    for (int i = 0; i < 13; i++) {
        hideObject(D_00284EA8[i].Object);
        if (D_00284EA8[i].Second != -1) {
            hideObject(D_00284EA8[i].Second);
        }
        D_00284EA8[i].Used = 0;
    }
    if (!UnknownC94) {
        cFont* font = UnknownB3C->getFont();
        float fontWidth = font->ScaleX;
        float fontHeight = font->ScaleY;
        font->ScaleX = fontWidth * 0.8f;
        font->ScaleY = fontHeight * 0.8f;
        float width = 0.0f;
        for (const char* s = D_00284128[UnknownBA0 * 50 + UnknownBA4].Name; *s; s++) {
            for (int mark = 0;; mark++) {
                if (mark == 13) {
                    width += UnknownB3C->getFont()->getCharWidth(*s) * 1.6f * 0.8f;
                    break;
                }
                if (*s == D_00284EA8[mark].Key) {
                    width += D_00284EA8[mark].Width * 0.8f;
                    break;
                }
            }
        }
        UnknownB3C->getFont()->setScale(fontWidth, fontHeight);
        float x = -width * 0.5f;
        for (const char* t = D_00284128[UnknownBA0 * 50 + UnknownBA4].Name; *t; t++) {
            int mark = 0;
            while (true) {
                if (mark == 13) {
                    float tall = 0.8f;
                    float drop = 0.0f;
                    if (*t == '(' || *t == ')') {
                        tall = 1.4399999f;
                        drop = -4.0f;
                    }
                    char text[2];
                    text[0] = *t;
                    text[1] = 0;
                    float height = UnknownB3C->getFont()->getScaleY();
                    float wide = UnknownB3C->getFont()->getScaleX();
                    UnknownB3C->getFont()->setScale(wide * 0.8f, height * tall * 0.8f);
                    textShadowed__5cFontffPCce(UnknownB3C->getFont(), x / 1.6f, drop + 117.5f, text);
                    float advance = UnknownB3C->getFont()->getCharWidth(*t);
                    UnknownB3C->getFont()->setScale(wide, height);
                    x += advance * 1.6f;
                    break;
                }
                if (*t == D_00284EA8[mark].Key) {
                    ASSERT(static_cast<unsigned int>(D_00284EA8[mark].Used) < 2);
                    int object = D_00284EA8[mark].Used == 0 ? D_00284EA8[mark].Object : D_00284EA8[mark].Second;
                    ASSERT(object != -1);
                    D_00284EA8[mark].Used++;
                    showObject(object);
                    resetObjectMatrix(object);
                    scaleObject(object, D_00284EA8[mark].Scale * 0.8f);
                    setObjectPosition2D(object, static_cast<int>(-x + D_00284EA8[mark].OffsetX * 0.8f),
                                        static_cast<int>(D_00284EA8[mark].OffsetY * 1.25f + 188.0f));
                    x += D_00284EA8[mark].Width * 0.8f;
                    break;
                }
                mark++;
            }
        }
    }
    title.init();
    title.setLineFlags(1, 0);
    title.setFont(UnknownB3C->getFont());
    title.setRect(-200.0f, -129.0f, 400.0f, 30.0f);
    if (!UnknownC94) {
        unsigned short text[0x200];
        ASSERT(UnknownBA0 < 8);
        USTR_copy(text, getUnquotedString(kRiderTrickTextBase[UnknownBA0] + UnknownBA4));
        unsigned short* end = text + USTR_length(text);
        while (end > text && end[-1] == ' ') {
            end--;
        }
        *end = 0;
        title.addText(D_002C4CE8);
        title.addText(text);
        title.draw();
        int right = title.FirstLineX;
        int bottom = title.FirstLineY;
        right = -(right << 4) / 10;
        bottom -= 30;
        setObjectPosition2D(0x13A, right - 50, bottom);
        setObjectPosition2D(0x139, right - 50, bottom);
        setObjectPosition2D(0x13B, right - 50, bottom);
        setObjectPosition2D(0x12A, right - 30, bottom);
        setObjectPosition2D(0x129, right - 10, bottom);
        switch (D_00284128[UnknownBA0 * 50 + UnknownBA4].Kind) {
        case 0:
            showObject(0x13A);
            break;
        case 1:
            showObject(0x139);
            break;
        case 4:
            showObject(0x129);
        case 3:
            showObject(0x12A);
        case 2:
            showObject(0x13B);
            break;
        default:
            ASSERT(0);
            ASSERT(0);
        }
    }
    count.init();
    count.Centred = 0;
    count.setLineFlags(1, 0);
    count.setFont(UnknownB3C->getFont());
    count.setRect(-200.0f, 164.0f, 400.0f, 30.0f);
    sprintf(gTricksCompletedText, "\\%2d OF 50 TRICKS COMPLETED", UnknownBB4);
    count.addText(gTricksCompletedText);
    count.draw();
    if (UnknownC94) {
        UnknownC98 += 1.0f / 60.0f;
        drawLoadingNotice(this);
    }
    D_00295E90.SetDrawLayer(0xC);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", drawLoadingNotice);
#ifdef SKIP_ASM
// Draws the loading notice with its turning disc while the pages' pictures are read.
extern "C" void drawLoadingNotice(cFE3DCharFlipbookScreen* screen)
{
    __typeof__(D_00295E90.ViewportStack)& stack = D_00295E90.ViewportStack;
    ASSERT(D_00295E90.mViewportStackIdx < 3);
    stack[D_00295E90.mViewportStackIdx + 1] = stack[D_00295E90.mViewportStackIdx];
    float width = D_002913B0.FrameWidth;
    float height = D_002913B0.FrameHeight;
    D_00295E90.mViewportStackIdx++;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, width, height);
    D_00295E90.setOrtho(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    cFont* font = &screen->UnknownB3C->Unknown400;
    textShadowed__5cFontffPCce(font, 560.0f, 367.0f, "Loading...");
    float turn = fCos(screen->UnknownC98 * 1.5707964f) * 40.5f;
    float x = 540.0f - turn * 0.5f;
    D_00295E90.BoarderRenderSetTexture(screen->UnknownB3C->Unknown468, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    gShapeRenderer.drawTexturedRect(x + 2.0f, 356.5f, turn, 45.0f, 0.44313726f, 0.36862746f, 0.68235296f, 0.8f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawTexturedRect(x, 354.5f, turn, 45.0f, 0.44313726f, 0.36862746f, 0.68235296f, 0.8f);
    PopViewport(&D_00295E90);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", getHelpChoice__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
int cFE3DCharFlipbookScreen::getHelpChoice()
{
    return -0x1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", isChoiceLocked__23cFE3DCharFlipbookScreen);
#ifdef SKIP_ASM
int cFE3DCharFlipbookScreen::isChoiceLocked()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", _GLOBAL_$I$__15cFE3DLoadScreenP11tFE3DModule);

INCLUDE_ASM("_Unknown/tu_0017EA00", playerScreenSetTexture__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void playerScreenSetTexture(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", playerScreenSetDrawLayer__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void playerScreenSetDrawLayer(cUnknown295E90* graphics, int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", PopViewport__14cUnknown295E90);
#ifdef SKIP_ASM
void cUnknown295E90::PopViewport()
{
    ASSERT(this);
    ASSERT(mViewportStackIdx > 0);
    mViewportStackIdx--;
    cUnknown295E90::tView& view = ViewportStack[mViewportStackIdx];
    SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        func_00131958(view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float right = view.Right;
        float bottom = view.Bottom;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cUnknown295E90::tView& current = ViewportStack[mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.Right = right;
        current.Bottom = bottom;
        current.ZNear = zNear;
        current.ZFar = zFar;
        D_002913B0.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.Right, current.Bottom);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", SetViewportPerspective__14cUnknown295E90fff);
#ifdef SKIP_ASM
void cUnknown295E90::SetViewportPerspective(float fov, float zNear, float zFar)
{
    tView& view = ViewportStack[mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    D_002913B0.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017EA00", PlayerScreenSetViewportWindow__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::PlayerScreenSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int D_00284118[3] = { 364, -1, -1 };

int kRiderTrickTextBase[8] = { 560, 610, 660, 710, 760, 810, 860, 910 };

int D_00284DC8[10] = { 352, 351, 350, 349, 348, 816, 815, 814, 813, 812 };

int D_00284DF0[10] = { 347, 346, 345, 344, 343, 811, 810, 809, 808, 807 };

// Per rider: which run of 50 entries of D_00284128 is theirs.
int kRiderTrickIndex[8] = { 2, 3, 7, 0, 1, 6, 5, 4 };

int D_00284E38[8] = { 341, 340, 334, 339, 336, 338, 337, 335 };

// Each rider's trick book picture.
const char* kTrickBookPictures[8] = {
    "data/textures/tb_mac.ssh", "data/textures/tb_moby.ssh", "data/textures/tb_hiro.ssh",
    "data/textures/tb_kaori.ssh", "data/textures/tb_elise.ssh", "data/textures/tb_jp.ssh",
    "data/textures/tb_zoe.ssh", "data/textures/tb_jurg.ssh",
};

int D_00284E78[8] = { -3, 371, -11, 0, 484, 560, -999, -999 };

int D_00284E98[3] = { 794, -1, -1 };

int gTrickPageTextureIds[10] = { 0 };

char gTricksCompletedText[32] = { 0 };

// The characters of a trick's name that are drawn as models.
tFE3DTrickMark D_00284EA8[13] = {
    { 37, 1.6f, -70, -16, 60, 0, 311, 294 }, { 38, 1.6f, -70, -16, 60, 0, 312, 293 },
    { 42, 1.6f, -70, -16, 60, 0, 316, 295 }, { 39, 1.6f, -70, -16, 60, 0, 317, 296 },
    { 64, 1.5f, -60, -16, 38, 0, 257, 269 }, { 97, 1.0f, -54, -16, 30, 0, 265, -1 },
    { 100, 1.0f, -56, -16, 30, 0, 266, -1 }, { 119, 1.0f, -56, -16, 30, 0, 267, -1 },
    { 120, 1.0f, -56, -16, 30, 0, 268, -1 }, { 113, 1.0f, -56, -16, 30, 0, 276, -1 },
    { 101, 1.0f, -56, -16, 30, 0, 275, -1 }, { 122, 1.0f, -56, -16, 30, 0, 277, -1 },
    { 99, 1.0f, -56, -16, 30, 0, 274, -1 },
};

tFE3DTrickName D_00284128[400] = {
    { "%'", 0 }, { "'&", 0 }, { "'*&", 0 }, { "%&'*", 0 }, { "%&@", 0 }, { "%'*@", 0 }, { "'*", 0 }, { "%*", 0 },
    { "%'*", 0 }, { "&*%@", 0 }, { "(aORd360) &*", 0 }, { "'* TO %'", 0 }, { "%* TO &'", 0 }, { "%&' TO '*", 0 },
    { "'*% TO %&*", 0 }, { "'*& TO %&'*", 0 }, { "(aORd360) %", 0 }, { "(aORd360) %*", 0 }, { "(aORd180) %&", 0 },
    { "'*& TO &* ", 0 }, { "w360 %* TO '&@", 1 }, { "(aORd540+w360) ", 1 }, { "(aORd720) '*@", 1 },
    { "(aORd360+x360) '&@", 1 }, { "w360 '*", 1 }, { "(aORd180+w360) &'*", 1 }, { "(aORd180+w360) '%@", 1 },
    { "(aORd720) %*@", 1 }, { "(aORd900) %'@", 1 }, { "x360 %&'@", 1 }, { "(aORd360+w360) %'&@ TO %'*", 1 },
    { "(aORd360+x360) %&'*@ TO &*'", 1 }, { "(aORd720+w360) %&'*", 1 }, { "(aORd900) '*@ TO %&@", 1 },
    { "(aORd360+w360) &@ TO &*%@", 1 }, { "(aORd1260) '@", 1 }, { "(aORd720+w360) %&*", 1 },
    { "(aORd540+x360)", 1 }, { "(aORd540+w360) '*", 1 }, { "(aORd1080) %*", 1 }, { "(aORd720+x360) %& TO %'@", 2 },
    { "(aORd720+w360) %&'* TO %*@", 2 }, { "(aORd720+x720) &*@ TO '", 2 }, { "(aORd1080+x720) &*%@", 2 },
    { "(aORd540+x360) '% TO *&", 2 }, { "(aORd900+x360) '@ TO &", 2 }, { "(aORd1440+x360)", 2 },
    { "(aORd1080+w360)", 2 }, { "(aORd1260+w360) '* TO %&", 2 }, { "(aORd1080+w720) %*", 2 }, { "%'", 0 },
    { "&*", 0 }, { "%'*", 0 }, { "%'&", 0 }, { "&*'", 0 }, { "&*%", 0 }, { "%*@", 0 }, { "%'@", 0 }, { "%'*@", 0 },
    { "(aORd360)", 0 }, { "%&'*@", 0 }, { "x360", 0 }, { "(aORd540) %*'", 0 }, { "(aORd540) '", 0 },
    { "(aORd180) %& TO '*", 0 }, { "w360", 0 }, { "(aORd720)", 0 }, { "x360 *", 0 }, { "(aORd360) %", 0 },
    { "(aORd360) &*@", 0 }, { "(aORd540) %'*@", 1 }, { "(aORd540+w360)", 1 }, { "(aORd900) %&@", 1 },
    { "(aORd720) '*@", 1 }, { "x360 %@", 1 }, { "w360 &'*@", 1 }, { "(aORd720) %'@", 1 },
    { "(aORd540) '& TO %*", 1 }, { "w360 %&*@", 1 }, { "(aORd900) %&'@", 1 }, { "(aORd540+x360)", 1 },
    { "(aORd900) '&", 1 }, { "(aORd900) &*@", 1 }, { "(aORd540+x360) *@", 1 }, { "(aORd360+w360) %'@", 1 },
    { "(aORd1260) '&", 1 }, { "(aORd1080) '@", 1 }, { "x720 &@", 1 }, { "(aORd540+w360) %&@", 1 },
    { "(aORd540+x360) &*@", 1 }, { "(aORd360+x360) '&@", 2 }, { "(aORd360+w360) &@ TO &*%@", 2 },
    { "(aORd720+w360) %&'*", 2 }, { "(aORd900) %*@", 2 }, { "(aORd360+x360) * TO ' TO * TO % TO &", 2 },
    { "x720 &* TO '@", 2 }, { "(aORd900+w720) *", 2 }, { "(aORd720+w360) %&'* TO %*@", 2 },
    { "(aORd1080+x720) %* TO *@", 2 }, { "(aORd900) '*@ TO %&@", 2 }, { "&", 0 }, { "%&", 0 }, { "%*", 0 },
    { "&*%", 0 }, { "%&'*", 0 }, { "'@", 0 }, { "'&@", 0 }, { "%&'@", 0 }, { "%&'*@", 0 }, { "(aORd360)", 0 },
    { "(aORd360) '@", 0 }, { "(aORd360) '*%&", 0 }, { "(aORd180) &*@", 0 }, { "(aORd180) * TO %", 0 },
    { "w360 '", 0 }, { "(aORd360) '%", 0 }, { "(aORd360) %&'@", 0 }, { "(aORd360) %&'*@", 0 }, { "x360", 0 },
    { "w360", 0 }, { "x360 *&@", 1 }, { "(aORd540) %*", 1 }, { "(aORd720) %* TO '&@", 1 },
    { "(aORd360+x360) '*@ TO &", 1 }, { "w360 '&", 1 }, { "(aORd360+x360)", 1 }, { "(aORd1080)", 1 },
    { "(aORd360) %*@", 1 }, { "(aORd720) *", 1 }, { "'*@ TO %&@", 1 }, { "(aORd360+x360) %'", 1 },
    { "(aORd360+w360) '* TO %'*@", 1 }, { "(aORd360+w360) %'TO %'*@", 1 }, { "(aORd720) %'* TO %&'@", 1 },
    { "(aORd360+w360) &@ ", 1 }, { "(aORd540+w360)", 1 }, { "(aORd540+x360)", 1 }, { "(aORd720+x360)", 1 },
    { "w360 %&'*@", 1 }, { "x720 %&*", 1 }, { "w720 %&'*@", 2 }, { "(aORd900) '*@ TO %&@", 2 },
    { "(aORd720+w720) %&'* TO %'@", 2 }, { "x1080", 2 }, { "(aORd540+x360) '*@", 2 }, { "x360 %&@ TO '*@", 2 },
    { "(aORd360+w720) &@", 2 }, { "x720 %&'* TO %*@", 2 }, { "(aORd720+w720) '@ TO %&'*", 2 },
    { "(aORd1080+x720)", 2 }, { "&*", 0 }, { "*", 0 }, { "%'", 0 }, { "%*", 0 }, { "%'&", 0 }, { "&*'", 0 },
    { "%'*@", 0 }, { "%&*@", 0 }, { "&'@", 0 }, { "%&'@", 0 }, { "(aORd360) %*@", 0 }, { "(aORd540) '@", 0 },
    { "%&'* TO %'*", 0 }, { "(aORd360) &*", 0 }, { "x360", 0 }, { "(aORd360) '*", 0 }, { "w360", 0 },
    { "x360 %", 0 }, { "(aORd360) %'*", 0 }, { "%'* TO &'*", 0 }, { "w360 %*", 1 }, { "(aORd720) &*", 1 },
    { "(aORd720) &'", 1 }, { "(aORd360+w360)", 1 }, { "x360 '", 1 }, { "w360 &'*", 1 }, { "(aORd720) %'", 1 },
    { "(aORd540) %&'*@", 1 }, { "(aORd540) %&*", 1 }, { "(aORd720) %'*", 1 }, { "(aORd360+x360) %&", 1 },
    { "(aORd900) '& TO %*", 1 }, { "(aORd900) %&@", 1 }, { "x360 '*%&@", 1 }, { "(aORd900) %'*@", 1 },
    { "(aORd900) %' TO &*", 1 }, { "(aORd540+x360)", 1 }, { "w360 '*", 1 }, { "(aORd900) %'", 1 },
    { "(aORd360+x360) &'@", 1 }, { "(aORd540+w360) '*%@", 2 }, { "(aORd540+w360) '*% TO &'*", 2 },
    { "(aORd540+x360) '* TO % &@", 2 }, { "(aORd540+w360) '*& TO ' TO &*", 2 },
    { "(aORd540+w360) %'&*@ TO '&", 2 }, { "(aORd900) '*%&@ TO &'*@", 2 }, { "(aORd720+w720) %&'*", 2 },
    { "(aORd540+x360) &' TO  %*", 2 }, { "(aORd1080+w720) &'", 2 }, { "(aORd1080+x720) %'* TO  &'*", 2 },
    { "%&", 0 }, { "%'", 0 }, { "'&", 0 }, { "%'*", 0 }, { "&*'", 0 }, { "%&'*", 0 }, { "&@", 0 }, { "%&@", 0 },
    { "%'*@", 0 }, { "%'&@", 0 }, { "(aORd360) &*@", 0 }, { "(aORd360) '* TO %&", 0 }, { "(aORd720) %&", 0 },
    { "x360 % TO &", 0 }, { "(aORd360) %&*@", 0 }, { "(aORd540)", 0 }, { "(aORd360) &'*@", 0 },
    { "(aORd360+x360)", 0 }, { "(aORd360+w360)", 0 }, { "(aORd360) %", 0 }, { "(aORd720) % TO *", 1 },
    { "(aORd540+w360)", 1 }, { "(aORd540+x360)", 1 }, { "(aORd360+x360) '@", 1 }, { "(aORd900) '%", 1 },
    { "(aORd540+w360) %&", 1 }, { "(aORd360+x360) % TO &", 1 }, { "(aORd720) &'", 1 }, { "x360 &'*", 1 },
    { "(aORd180+w360) &*", 1 }, { "w720 *@", 1 }, { "(aORd900) ' TO * TO &", 1 }, { "(aORd540+w360) %*", 1 },
    { "(aORd900) %&'*", 1 }, { "(aORd540+x360) %&", 1 }, { "(aORd360+w360) &' TO *%", 1 },
    { "(aORd540+w360) *", 1 }, { "(aORd900) &", 1 }, { "(aORd360+x360) * TO &", 1 }, { "(aORd360+x360) '*", 1 },
    { "(aORd1080) *@ TO &@", 2 }, { "(aORd900+w720)", 2 }, { "(aORd1080) %&'*@", 2 },
    { "(aORd1080+x720) %&'*", 2 }, { "(aORd1080+w720) ' TO &", 2 }, { "(aORd1080) %&'", 2 },
    { "(aORd900+w360)", 2 }, { "x720 %&'*", 2 }, { "(aORd720+w360)  %'*@", 2 }, { "(aORd1080+w360)", 2 },
    { "*", 0 }, { "%", 0 }, { "%*", 0 }, { "&'*", 0 }, { "'%&", 0 }, { "*%&", 0 }, { "'*@", 0 }, { "%*@", 0 },
    { "&'*@", 0 }, { "(aORd180) &", 0 }, { "(aORd540) '*", 0 }, { "(aORd540) ", 0 }, { "(aORd360) '", 0 },
    { "(aORd180) %&", 0 }, { "(aORd360) %*", 0 }, { "(aORd180) &'", 0 }, { "(aORd540) %'*", 0 }, { "x360", 0 },
    { "%& TO '*@", 0 }, { "(aORd720)", 0 }, { "(aORd900)", 1 }, { "(aORd360+x360)", 1 }, { "w360 %* TO '*", 1 },
    { "(aORd720) &*", 1 }, { "w360 '", 1 }, { "(aORd720) %&", 1 }, { "(aORd360+w360) &*", 1 },
    { "(aORd720+w360)", 1 }, { "x360 %'", 1 }, { "(aORd720) %'*", 1 }, { "(aORd540+w360)", 1 },
    { "(aORd900) '%&", 1 }, { "(aORd360+w360) &' TO *", 1 }, { "(aORd540+x360)", 1 }, { "(aORd900) %*@", 1 },
    { "(aORd180+x360) %&'* TO %'*", 1 }, { "(aORd900) &* TO %'", 1 }, { "(aORd360+x360) %& TO  %", 1 },
    { "(aORd540+x360) &'", 1 }, { "(aORd360+w360) %&@", 1 }, { "(aORd1260+w360)", 2 }, { "(aORd1080+x720) %", 2 },
    { "(aORd720+w360) %&'*", 2 }, { "(aORd1260+x720)", 2 }, { "(aORd540+x360) %* TO &'", 2 },
    { "(aORd360+w360) %&'*@ TO %&*'", 2 }, { "(aORd360+w360) %&'* TO '*", 2 }, { "(aORd1080+w360) &'*", 2 },
    { "(aORd720+x360) %& TO %'@", 2 }, { "w1080 &", 2 }, { "'", 0 }, { "*", 0 }, { "'*", 0 }, { "%'", 0 },
    { "&*", 0 }, { "'&", 0 }, { "%'&", 0 }, { "%&'*", 0 }, { "'*@", 0 }, { "%'*@", 0 }, { "x360 ", 0 },
    { "(aORd540) &%'", 0 }, { "(aORd720)", 0 }, { "(aORd540) '", 0 }, { "x360 &%'", 0 }, { "(aORd540) %'", 0 },
    { "w360 %'*", 0 }, { "w360", 0 }, { "(aORd540) &%'*", 0 }, { "(aORd180) &*%", 0 }, { "(aORd360+x360) %'*", 1 },
    { "(aORd720) &'@", 1 }, { "(aORd180+w360) '@", 1 }, { "(aORd1080)", 1 }, { "(aORd900) &*%", 1 },
    { "w360 '*", 1 }, { "(aORd360+w360) &*", 1 }, { "(aORd900) '*@", 1 }, { "(aORd180+x360) %*", 1 },
    { "x360 %&'*@", 1 }, { "(aORd900) '%", 1 }, { "(aORd540+w360)", 1 }, { "(aORd900) &*@", 1 },
    { "(aORd360+x360) %&@", 1 }, { "(aORd720) %'*@", 1 }, { "(aORd540+x360)", 1 }, { "(aORd540+x360) %'@", 1 },
    { "(aORd900) %*@", 1 }, { "(aORd540+w360) '*", 1 }, { "(aORd360+w360) ' TO %", 1 },
    { "(aORd180+x360) '* TO %&@", 2 }, { "(aORd1080) '*@ TO %&@", 2 }, { "(aORd360+w360) &@ TO &'%@", 2 },
    { "x720 &*@ TO '", 2 }, { "w720 %'@ TO *", 2 }, { "(aORd900+x360) %&'* TO  %'@", 2 },
    { "(aORd900+x720) '*", 2 }, { "(aORd900+w720) %&'@", 2 }, { "(aORd720+w360) &*% TO &'@", 2 },
    { "(aORd720+x360) %& TO %'&@", 2 }, { "%", 0 }, { "'*", 0 }, { "%'", 0 }, { "&*", 0 }, { "%'*", 0 },
    { "%'&", 0 }, { "&*%", 0 }, { "&@", 0 }, { "%@", 0 }, { "&*@", 0 }, { "(aORd540) %'*", 0 }, { "%&'*@", 0 },
    { "(aORd360) %*", 0 }, { "(aORd180) %&*@", 0 }, { "x360", 0 }, { "(aORd540) *", 0 },
    { "(aORd180) '& TO %*", 0 }, { "(aORd360) %'", 0 }, { "(aORd360) '*@", 0 }, { "w360", 0 },
    { "(aORd720) '*%&", 1 }, { "(aORd720) %'@", 1 }, { "(aORd900) &@", 1 }, { "x360 %@", 1 }, { "w360 '*&@", 1 },
    { "(aORd900) *&", 1 }, { "(aORd720) %&'", 1 }, { "w360 '&", 1 }, { "x360 %&*", 1 }, { "(aORd1080)", 1 },
    { "(aORd900) '*@", 1 }, { "(aORd540+w360)", 1 }, { "(aORd540+x360)", 1 }, { "(aORd540+w360) %*@", 1 },
    { "(aORd360+w360) %&'* TO  %&'", 1 }, { "(aORd540+x360) %'*@", 1 }, { "(aORd540+x360) %@", 1 },
    { "(aORd360+w360) %&*@", 1 }, { "(aORd540+w360) %'*@", 1 }, { "(aORd540+x360) %&'*@", 1 },
    { "(aORd360+w360) %* TO '&", 2 }, { "(aORd360+x360) %*@ TO '&@", 2 }, { "(aORd720+w360) %'@", 2 },
    { "(aORd540+w360) &* TO %'@", 2 }, { "(aORd540+w360) &*@ TO %&'*@", 2 }, { "(aORd900+w720) % TO %'", 2 },
    { "(aORd900+x720) %' TO %'*", 2 }, { "(aORd1080+x720) %&@", 2 }, { "(aORd900) &*@", 2 },
    { "(aORd1080+x720) *@", 2 },
};
#endif
