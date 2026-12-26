#include "common.h"
#include "render/bxshadow.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "realmem.h"
#include "animation/mdfmembank.h"
#include "animation/boardermodel.h"
#include "ai/asyncbigfile.h"
#include "animation/riderload.h"
#include "ai/ai.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "bx/bxutil.h"
#include "main/gametable.h"

// One of the models in the riders' files.
struct tRiderModelFile {
    int PartId; // a tModelPartId
    const char* Name;
    int IsBlended; // see cBoarderModelPart
    int HasPose;   // it counts among the parts with a pose of their own (cBoarderModel's NumParts)
};
extern tRiderModelFile kRiderModelFiles[];
// Lines of that table: the first of the three boards of each kind (tBoardKind), and none.
enum tRiderModelType {
    kRiderModel_Board = 20,
    kRiderModel_BoardGoofy = 23,
    kRiderModel_BoardShadow = 26,
    kRiderModel_BoardShadowGoofy = 29,
    kRiderModel_None = 52
};
// The versions of a rider's model in the two tables below: the front end has the first and the shadow's, a race the
// others.
enum tModelLod { kLod_FrontEnd = 0, kLod_High = 1, kLod_Medium = 2, kLod_Low = 3, kLod_Shadow = 4, NUM_LODS = 5 };

// Notes which part's id a mesh of the model has, and the other way round (descriptive name).
static inline void setSlot(cBoarderModel* model, int index, int id)
{
    ASSERT(index < NUM_MODEL_PARTS);
    ASSERT(id < NUM_MODEL_PARTS);
    model->MeshParts[index] = id;
    model->PartMeshes[id] = index;
}
extern "C" void initAnimation(cBoarder* rider);

// The parts of each body: the body itself, what the rider wears on it, and the gloves; then those of each head (the
// hair or none, and the head).
extern int kBodyModelParts[][NUM_LODS][3];
extern int kHeadModelParts[36][NUM_LODS][2];
extern "C" void* FILE_loadpack(const char* name, int flags);
// The files of each body, head, suit, head's textures and board; of the first two the front end's, then a race's.
extern const char* kBodyModelFiles[][2];
extern const char* kHeadModelFiles[][2];
extern const char* kSuitTextureFiles[][2]; // the suit and the boots
extern const char* kHeadTextureFiles[][4]; // the face, the hair, the head and the helmet
extern const char* kBoardTextureFiles[];
extern const char* kBoardModelFile;
#endif

INCLUDE_ASM("animation/riderload", createTextures__8cBdrLoadP8cBoarderi);
#ifdef SKIP_ASM
// Makes room for the textures of a rider, and for the shadow's.
void cBdrLoad::createTextures(cBoarder* rider, int hasShadow)
{
    rider->Textures.createTextures();
    if (hasShadow) {
        rider->Handler->Shadow->LockShadowTexture();
    }
}
#endif

INCLUDE_ASM("animation/riderload", addPart__13cAsyncBdrLoadiP10tCharModelP11cMdfArchiveP13cBoarderModelPi);
#ifdef SKIP_ASM
// Adds a part to one version of the rider's model, if the version has it and its file was loaded.
void cAsyncBdrLoad::addPart(int type, tCharModel* model, cMdfArchive* archive, cBoarderModel* rider, int* count)
{
    if (type != kRiderModel_None && archive) {
        tRiderModelFile* file = &kRiderModelFiles[type];
        ASSERT(*count < model->NumParts);
        cBoarderModelPart* part = &model->Parts[*count];
        archive->loadModel(file->Name, file->PartId, part);
        if (file->IsBlended) {
            part->IsBlended = reinterpret_cast<void*>(1);
        }
        setSlot(rider, *count, file->PartId);
        (*count)++;
    }
}
#endif

INCLUDE_ASM("animation/riderload", buildBoarder__13cAsyncBdrLoadP12tBdrLoadSlot);
#ifdef SKIP_ASM
// Makes the rider's models from what the slot has loaded: the parts of each version and their textures.
void cAsyncBdrLoad::buildBoarder(tBdrLoadSlot* slot)
{
    cBoarder* rider = slot->Rider;
    unsigned int flags = *reinterpret_cast<unsigned int*>(&slot->Flags);
    tRosterEntry* entry = rider->Entry;
    cBoarderTextures* textures = &rider->Textures;
    int frontEnd = flags & 1;
    int shadow = flags >> kLoad_Shadow;
    shadow &= 1;
    initAnimation(rider);
    if (Flags.isSet(kLoad_BodyModel)) {
        cMdfArchive* bodyFile = 0;
        cMdfArchive body;
        cMdfArchive* headFile = 0;
        cMdfArchive board;
        cMdfArchive* boardFile = 0;
        cMdfArchive head;
        if (slot->ModelData[kBdrModel_Head]) {
            headFile = &head;
            headFile->linkArchive(slot->ModelData[kBdrModel_Head]);
        }
        if (slot->ModelData[kBdrModel_Body]) {
            body.linkArchive(slot->ModelData[kBdrModel_Body]);
            bodyFile = &body;
        }
        if (slot->ModelData[kBdrModel_Board]) {
            boardFile = &board;
            boardFile->linkArchive(slot->ModelData[kBdrModel_Board]);
        }
        int boardPart = entry->Goofy ? entry->BoardKind + kRiderModel_BoardGoofy : entry->BoardKind + kRiderModel_Board;
        int levels;
        int numParts = 1;
        int numPoses = 1;
        int lod;
        if (frontEnd) {
            levels = 1;
            lod = kLod_FrontEnd;
        } else {
            lod = kLod_High;
            levels = 3;
        }
        if (shadow) {
            levels++;
        }
        for (int i = 0; i < 2; i++) {
            int part = kHeadModelParts[entry->HeadModelId][lod][i];
            if (part != kRiderModel_None) {
                numParts++;
                if (kRiderModelFiles[part].HasPose) {
                    numPoses++;
                }
            }
        }
        for (int j = 0; j < 3; j++) {
            int part = kBodyModelParts[entry->BodyModelId][lod][j];
            if (part != kRiderModel_None) {
                numParts++;
                if (kRiderModelFiles[part].HasPose) {
                    numPoses++;
                }
            }
        }
        cBoarderModel* riderModel = &rider->Model;
        riderModel->allocModels(levels);
        for (int k = 0; k < levels; k++) {
            int count = 0;
            tCharModel* model = rider->Model.getModel(k);
            model->allocParts(numParts);
            addPart(kBodyModelParts[entry->BodyModelId][lod][0], model, bodyFile, &rider->Model, &count);
            addPart(boardPart, model, boardFile, &rider->Model, &count);
            addPart(kHeadModelParts[entry->HeadModelId][lod][0], model, headFile, &rider->Model, &count);
            addPart(kBodyModelParts[entry->BodyModelId][lod][1], model, bodyFile, &rider->Model, &count);
            addPart(kHeadModelParts[entry->HeadModelId][lod][1], model, headFile, &rider->Model, &count);
            addPart(kBodyModelParts[entry->BodyModelId][lod][2], model, bodyFile, &rider->Model, &count);
            if (frontEnd) {
                lod = kLod_Shadow;
            } else {
                lod++;
            }
            if (lod == kLod_Shadow) {
                boardPart = entry->Goofy ? entry->BoardKind + kRiderModel_BoardShadowGoofy
                                         : entry->BoardKind + kRiderModel_BoardShadow;
            }
        }
        rider->Model.NumParts = numPoses;
    }
    if (Flags.isSet(kLoad_SuitTextures) || Flags.isSet(kLoad_BodyModel)) {
        cBoarderModel* model = &rider->Model;
        model->cBoarderModel::addTextureNames(textures);
        if (!slot->ReplacesTextures) {
            for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
                if (slot->TextureData[i]) {
                    textures->loadTextures(slot->TextureData[i]);
                }
            }
            if (shadow) {
                rider->Handler->Shadow->LockShadowTexture();
            }
        } else {
            for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
                if (slot->TextureData[i]) {
                    textures->updateTextures(slot->TextureData[i]);
                }
            }
        }
        if (Flags.isSet(kLoad_BodyModel)) {
            rider->Model.cBoarderModel::resolveTextures(textures);
        }
    }
    cBoarderModel* model = &rider->Model;
    model->cBoarderModel::linkPoses();
    rider->setModelMatrixData(reinterpret_cast<char*>(rider->DefaultBones));
    if (Flags.isSet(kLoad_BodyModel)) {
        float size = entry->Scale;
        if (Flags.isSet(kLoad_SmallAlpineBoard) && entry->BoardKind == kBoard_Alpine) {
            size = -size; // cBoarderModelPart::scaleModel makes the board smaller then
        }
        float scale[3];
        scale[2] = scale[1] = scale[0] = size;
        model->setScale(scale);
    }
    ASSERT(model->InUse);
    model->InUse = 1;
}

#endif

INCLUDE_ASM("animation/riderload", loadRiderNow);
#ifdef SKIP_ASM
// A slot of its own for loading at once: what it loads is freed with it.
struct tUnknownLoadSlot : tBdrLoadSlot {
    void clear()
    {
        for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
            ModelData[i] = 0;
        }
        for (int j = 0; j < NUM_BDR_TEXTURE_FILES; j++) {
            TextureData[j] = 0;
        }
    }
    void release()
    {
        for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
            if (ModelData[i]) {
                REAL__MEM_free(ModelData[i]);
            }
        }
        for (int j = 0; j < NUM_BDR_TEXTURE_FILES; j++) {
            if (TextureData[j]) {
                REAL__MEM_free(TextureData[j]);
            }
        }
    }
};
// Loads the files of a rider's parts, makes the models from them and frees them again.
extern "C" void loadRiderNow(cAsyncBdrLoad* object, cBoarder* boarder, int replacesTextures, tBoarderLoadFlags flags)
{
    MEM_copy(&object->Flags, &flags, sizeof(flags));
    tUnknownLoadSlot local;
    tUnknownLoadSlot* slot = &local;
    tRosterEntry* entry = boarder->Entry;
    slot->clear();
    if (flags.isSet(kLoad_BoardModel)) {
        slot->ModelData[kBdrModel_Board] = static_cast<char*>(FILE_loadpack(kBoardModelFile, 0x10));
    }
    if (flags.isSet(kLoad_FrontEnd)) {
        if (flags.isSet(kLoad_BodyModel)) {
            slot->ModelData[kBdrModel_Body] =
                static_cast<char*>(FILE_loadpack(kBodyModelFiles[entry->BodyModelId][0], 0x10));
        }
        if (flags.isSet(kLoad_HeadModel)) {
            slot->ModelData[kBdrModel_Head] =
                static_cast<char*>(FILE_loadpack(kHeadModelFiles[entry->HeadModelId][0], 0x10));
        }
    } else {
        if (flags.isSet(kLoad_BodyModel)) {
            slot->ModelData[kBdrModel_Body] =
                static_cast<char*>(FILE_loadpack(kBodyModelFiles[entry->BodyModelId][1], 0x10));
        }
        if (flags.isSet(kLoad_HeadModel)) {
            slot->ModelData[kBdrModel_Head] =
                static_cast<char*>(FILE_loadpack(kHeadModelFiles[entry->HeadModelId][1], 0x10));
        }
    }
    if (flags.isSet(kLoad_HeadTextures)) {
        slot->TextureData[kBdrTexture_Head] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFiles[entry->HeadTextureId][2], 0x10));
        slot->TextureData[kBdrTexture_Helmet] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFiles[entry->HeadTextureId][3], 0x10));
        slot->TextureData[kBdrTexture_Face] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFiles[entry->HeadTextureId][0], 0x10));
        slot->TextureData[kBdrTexture_Hair] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFiles[entry->HeadTextureId][1], 0x10));
    }
    if (flags.isSet(kLoad_SuitTextures)) {
        slot->TextureData[kBdrTexture_Suit] =
            static_cast<char*>(FILE_loadpack(kSuitTextureFiles[entry->SuitTextureId][0], 0x10));
        slot->TextureData[kBdrTexture_Boots] =
            static_cast<char*>(FILE_loadpack(kSuitTextureFiles[entry->SuitTextureId][1], 0x10));
    }
    if (flags.isSet(kLoad_BoardTexture)) {
        slot->TextureData[kBdrTexture_Board] =
            static_cast<char*>(FILE_loadpack(kBoardTextureFiles[entry->BoardTextureId], 0x10));
    }
    slot->Rider = boarder;
    slot->State = kBdrLoad_Loaded;
    slot->ReplacesTextures = replacesTextures;
    slot->Flags = flags;
    object->buildBoarder(slot);
    slot->release();
}

#endif

INCLUDE_ASM("animation/riderload", setForFrontEnd__17tBoarderLoadFlags);
#ifdef SKIP_ASM
// Everything, the models only in the most detailed version.
void tBoarderLoadFlags::setForFrontEnd()
{
    FrontEnd = 1;
    Shadow = 0;
    BoardModel = 1;
    BodyModel = 1;
    HeadModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    SmallAlpineBoard = 1;
}
#endif

INCLUDE_ASM("animation/riderload", setForStartSpeech__17tBoarderLoadFlags);
#ifdef SKIP_ASM
// The same with the shadow, for the player's rider in a race that starts with the speech.
void tBoarderLoadFlags::setForStartSpeech()
{
    FrontEnd = 1;
    Shadow = 1;
    BoardModel = 1;
    BodyModel = 1;
    HeadModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    SmallAlpineBoard = 0;
}
#endif

INCLUDE_ASM("animation/riderload", setForRaceModels__17tBoarderLoadFlags);
#ifdef SKIP_ASM
// The models of a race for a rider who has his textures: after that speech.
void tBoarderLoadFlags::setForRaceModels()
{
    FrontEnd = 0;
    Shadow = 1;
    BoardModel = 1;
    BodyModel = 1;
    HeadModel = 1;
    BoardTexture = 0;
    SuitTextures = 0;
    HeadTextures = 0;
    SmallAlpineBoard = 0;
}
#endif

INCLUDE_ASM("animation/riderload", setForRace__17tBoarderLoadFlags);
#ifdef SKIP_ASM
// Everything in the versions of a race.
void tBoarderLoadFlags::setForRace()
{
    FrontEnd = 0;
    Shadow = 1;
    BoardModel = 1;
    BodyModel = 1;
    HeadModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    SmallAlpineBoard = 0;
}
#endif

INCLUDE_ASM("animation/riderload", setForEndRace__17tBoarderLoadFlags);
#ifdef SKIP_ASM
// The most detailed models for a rider who has his textures: the scene after the race.
void tBoarderLoadFlags::setForEndRace()
{
    FrontEnd = 1;
    Shadow = 1;
    BoardModel = 1;
    BodyModel = 1;
    HeadModel = 1;
    BoardTexture = 0;
    SuitTextures = 0;
    HeadTextures = 0;
    SmallAlpineBoard = 0;
}
#endif

INCLUDE_ASM("animation/riderload", func_001E9478__8cBdrLoad);
#ifdef SKIP_ASM
// Empty; nothing calls it.
void cBdrLoad::func_001E9478()
{
}
#endif

INCLUDE_ASM("animation/riderload", setForNewSuit__17tBoarderLoadFlags);
#ifdef SKIP_ASM
// Only the suit's textures.
void tBoarderLoadFlags::setForNewSuit()
{
    FrontEnd = 1;
    Shadow = 0;
    BoardModel = 0;
    BodyModel = 0;
    HeadModel = 0;
    BoardTexture = 0;
    SuitTextures = 1;
    HeadTextures = 0;
    SmallAlpineBoard = 1;
}
#endif

INCLUDE_ASM("animation/riderload", func_001E94C8__8cBdrLoad);
#ifdef SKIP_ASM
// Empty; nothing calls it.
void cBdrLoad::func_001E94C8()
{
}
#endif

INCLUDE_ASM("animation/riderload", __13cAsyncBdrLoad);
#ifdef SKIP_ASM
// All slots are free.
cAsyncBdrLoad::cAsyncBdrLoad()
{
    for (int i = kNumSlots - 1; i >= 0; i--) {
        Slots[i].State = kBdrLoad_Free;
    }
}
#endif

INCLUDE_ASM("animation/riderload", _$_13cAsyncBdrLoad);
#ifdef SKIP_ASM
// Nothing to do: whoever queued a load frees its slot.
cAsyncBdrLoad::~cAsyncBdrLoad()
{
}
#endif

INCLUDE_ASM("animation/riderload", setArchives__13cAsyncBdrLoadP13cAsyncBigFileT1);
#ifdef SKIP_ASM
// Sets the archives that the files come from.
void cAsyncBdrLoad::setArchives(cAsyncBigFile* models, cAsyncBigFile* textures)
{
    ModelArchive = models;
    TextureArchive = textures;
}
#endif

INCLUDE_ASM("animation/riderload", freeSlot__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
// Gives up the files of a slot and the slot.
void cAsyncBdrLoad::freeSlot(int index)
{
    ASSERT(static_cast<unsigned int>(index) < kNumSlots);
    tBdrLoadSlot* slot = &Slots[index];
    for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
        if (slot->ModelFiles[i] >= 0) {
            ModelArchive->releaseFile(slot->ModelFiles[i]);
        }
    }
    for (int j = 0; j < NUM_BDR_TEXTURE_FILES; j++) {
        if (slot->TextureFiles[j] >= 0) {
            TextureArchive->releaseFile(slot->TextureFiles[j]);
        }
    }
    slot->State = kBdrLoad_Free;
}
#endif

INCLUDE_ASM("animation/riderload", isSlotLoaded__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
// Returns 1 once all files of the slot are loaded.
int cAsyncBdrLoad::isSlotLoaded(int index)
{
    ASSERT(static_cast<unsigned int>(index) < kNumSlots);
    ASSERT(Slots[index].State);
    tBdrLoadSlot* slot = &Slots[index];
    if (slot->State != kBdrLoad_Loading) {
        return 1;
    }
    int done = 1;
    for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
        if (slot->ModelFiles[i] >= 0) {
            done = ModelArchive->isLoaded(slot->ModelFiles[i]);
            if (!done) {
                break;
            }
        }
    }
    if (done) {
        for (int j = 0; j < NUM_BDR_TEXTURE_FILES; j++) {
            if (slot->TextureFiles[j] >= 0) {
                done = TextureArchive->isLoaded(slot->TextureFiles[j]);
                if (!done) {
                    break;
                }
            }
        }
    }
    ASSERT(!done); // placed for the match: retail's registers need a second test here
    if (!done) {
        return 0;
    }
    slot->State = kBdrLoad_Loaded;
    return 1;
}
#endif

INCLUDE_ASM("animation/riderload", queueRiderLoad);
#ifdef SKIP_ASM
// Takes a free slot and queues the files of a rider's parts; returns the slot, or -1 when there is none.
extern "C" int queueRiderLoad(cAsyncBdrLoad* object, cBoarder* boarder, int replacesTextures, tBoarderLoadFlags flags)
{
    MEM_copy(&object->Flags, &flags, sizeof(flags));
    tRosterEntry* entry = boarder->Entry;
    for (int i = 0; i < cAsyncBdrLoad::kNumSlots; i++) {
        tBdrLoadSlot* slot = &object->Slots[i];
        if (!slot->State) {
            slot->State = kBdrLoad_Loading;
            slot->Flags = flags;
            slot->Rider = boarder;
            slot->ReplacesTextures = replacesTextures;
            ASSERT(*reinterpret_cast<void**>(object->ModelArchive));
            ASSERT(*reinterpret_cast<void**>(object->TextureArchive));
            for (int j = 0; j < NUM_BDR_MODEL_FILES; j++) {
                slot->ModelFiles[j] = -1;
            }
            for (int k = 0; k < NUM_BDR_TEXTURE_FILES; k++) {
                slot->TextureFiles[k] = -1;
            }
            if (flags.isSet(kLoad_BoardModel)) {
                slot->ModelFiles[kBdrModel_Board] = object->ModelArchive->requestFile(kBoardModelFile, 0x10, 0, 0);
            }
            if (flags.isSet(kLoad_FrontEnd)) {
                if (flags.isSet(kLoad_BodyModel)) {
                    slot->ModelFiles[kBdrModel_Body] =
                        object->ModelArchive->requestFile(kBodyModelFiles[entry->BodyModelId][0], 0x10, 0, 0);
                }
                if (flags.isSet(kLoad_HeadModel)) {
                    slot->ModelFiles[kBdrModel_Head] =
                        object->ModelArchive->requestFile(kHeadModelFiles[entry->HeadModelId][0], 0x10, 0, 0);
                }
            } else {
                if (flags.isSet(kLoad_BodyModel)) {
                    slot->ModelFiles[kBdrModel_Body] =
                        object->ModelArchive->requestFile(kBodyModelFiles[entry->BodyModelId][1], 0x10, 0, 0);
                }
                if (flags.isSet(kLoad_HeadModel)) {
                    slot->ModelFiles[kBdrModel_Head] =
                        object->ModelArchive->requestFile(kHeadModelFiles[entry->HeadModelId][1], 0x10, 0, 0);
                }
            }
            if (flags.isSet(kLoad_HeadTextures)) {
                slot->TextureFiles[kBdrTexture_Head] =
                    object->TextureArchive->requestFile(kHeadTextureFiles[entry->HeadTextureId][2], 0x10, 0, 0);
                slot->TextureFiles[kBdrTexture_Helmet] =
                    object->TextureArchive->requestFile(kHeadTextureFiles[entry->HeadTextureId][3], 0x10, 0, 0);
                slot->TextureFiles[kBdrTexture_Face] =
                    object->TextureArchive->requestFile(kHeadTextureFiles[entry->HeadTextureId][0], 0x10, 0, 0);
                slot->TextureFiles[kBdrTexture_Hair] =
                    object->TextureArchive->requestFile(kHeadTextureFiles[entry->HeadTextureId][1], 0x10, 0, 0);
            }
            if (flags.isSet(kLoad_SuitTextures)) {
                slot->TextureFiles[kBdrTexture_Suit] =
                    object->TextureArchive->requestFile(kSuitTextureFiles[entry->SuitTextureId][0], 0x10, 0, 0);
                slot->TextureFiles[kBdrTexture_Boots] =
                    object->TextureArchive->requestFile(kSuitTextureFiles[entry->SuitTextureId][1], 0x10, 0, 0);
            }
            if (flags.isSet(kLoad_BoardTexture)) {
                slot->TextureFiles[kBdrTexture_Board] =
                    object->TextureArchive->requestFile(kBoardTextureFiles[entry->BoardTextureId], 0x10, 0, 0);
            }
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("animation/riderload", finishLoad__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
// Gives the rider the files of a slot that are loaded.
void cAsyncBdrLoad::finishLoad(int index)
{
    ASSERT(static_cast<unsigned int>(index) < kNumSlots);
    ASSERT(Slots[index].State == kBdrLoad_Loaded);
    tBdrLoadSlot* slot = &Slots[index];
    cBoarder* rider = slot->Rider;
    for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
        if (slot->ModelFiles[i] >= 0) {
            ModelArchive->isLoaded(slot->ModelFiles[i]);
            slot->ModelData[i] = ModelArchive->getFile(slot->ModelFiles[i], 0x10);
        } else {
            slot->ModelData[i] = 0;
        }
    }
    cBoarderModel* model = &rider->Model;
    for (int j = 0; j < NUM_BDR_TEXTURE_FILES; j++) {
        if (slot->TextureFiles[j] >= 0) {
            TextureArchive->isLoaded(slot->TextureFiles[j]);
            slot->TextureData[j] = TextureArchive->getFile(slot->TextureFiles[j], 0x10);
        } else {
            slot->TextureData[j] = 0;
        }
    }
    if (Flags.isSet(kLoad_BoardModel)) {
        if (model->InUse) {
            rider->dropModel();
        }
    }
    buildBoarder(slot);
}
#endif

INCLUDE_ASM("animation/riderload", _GLOBAL_$I$createTextures__8cBdrLoadP8cBoarderi);

// This file's copy of the inline destructor of the loader's base, whose name another address has.
INCLUDE_ASM("animation/riderload", func_001E9CB0);
// compiled as: _$_8cBdrLoad

INCLUDE_ASM("animation/riderload", _$_11cMdfArchive);
#ifdef SKIP_ASM
// Frees the file that loadFile loaded.
cMdfArchive::~cMdfArchive()
{
    if (File) {
        REAL__MEM_free(File);
    }
}
#endif

INCLUDE_ASM("animation/riderload", riderLoadFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the inline that frees a block: to the pool it came from, or to REAL (operator delete).
void riderLoadFreeBlock(void* block)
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
tRiderModelFile kRiderModelFiles[52] = {
    { 0, "BodyBasic5000", 0, 1 }, { 0, "BodyBasic2500", 0, 1 },
    { 0, "BodyBasic1200", 0, 1 }, { 0, "BodyBasic750", 0, 1 },
    { 0, "BodyShdw750", 0, 1 }, { 12, "KaoriPack5000", 0, 1 },
    { 12, "KaoriPack2500", 0, 1 }, { 12, "KaoriPack1200", 0, 1 },
    { 12, "KaoriPack750", 0, 1 }, { 12, "KaoriPackShdw750", 0, 1 },
    { 16, "ZoeSweater5000", 0, 1 }, { 16, "ZoeSweater2500", 0, 1 },
    { 16, "ZoeSweater1200", 0, 1 }, { 16, "ZoeSweater750", 0, 1 },
    { 16, "ZoeSweaterShdw750", 0, 1 }, { 3, "GloveBasic5000", 0, 0 },
    { 3, "GloveBasic2500", 0, 0 }, { 3, "GloveBasic1200", 0, 0 },
    { 3, "GloveBasic750", 0, 0 }, { 3, "GloveShdw750", 0, 0 },
    { 1, "Bx", 0, 1 }, { 1, "Fr", 0, 1 },
    { 1, "Al", 0, 1 }, { 1, "BxGoofy", 0, 1 },
    { 1, "FrGoofy", 0, 1 }, { 1, "AlGoofy", 0, 1 },
    { 1, "ShdwBx", 0, 1 }, { 1, "ShdwFr", 0, 1 },
    { 1, "ShdwAl", 0, 1 }, { 1, "ShdwBx", 0, 1 },
    { 1, "ShdwFr", 0, 1 }, { 1, "ShdwAlGoofy", 0, 1 },
    { 11, "KaoriHair5000", 0, 1 }, { 11, "KaoriHair2500", 0, 1 },
    { 11, "KaoriHair1200", 0, 1 }, { 11, "KaoriHair750", 0, 1 },
    { 11, "KaoriHairShdw750", 0, 1 }, { 7, "Elise2nd5000", 0, 1 },
    { 7, "Elise2nd2500", 0, 1 }, { 7, "Elise2nd1200", 0, 1 },
    { 7, "Elise2nd750", 0, 1 }, { 7, "Elise2ndShdw750", 0, 1 },
    { 15, "ZoeHair5000", 0, 1 }, { 15, "ZoeHair2500", 0, 1 },
    { 15, "ZoeHair1200", 0, 1 }, { 15, "ZoeHair750", 0, 1 },
    { 15, "ZoeHairShdw750", 0, 1 }, { 2, "HeadBasic5000", 1, 1 },
    { 2, "HeadBasic2500", 0, 0 }, { 2, "HeadBasic1200", 0, 0 },
    { 2, "HeadBasic750", 0, 0 }, { 2, "HeadShdw750", 0, 0 },
};

int kBodyModelParts[16][5][3] = {
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 5, 15 }, { 1, 6, 16 }, { 2, 7, 17 }, { 3, 8, 18 }, { 4, 9, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 10, 15 }, { 1, 11, 16 }, { 2, 12, 17 }, { 3, 13, 18 }, { 4, 14, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 0, 52, 15 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
    { { 1, 52, 16 }, { 1, 52, 16 }, { 2, 52, 17 }, { 3, 52, 18 }, { 4, 52, 19 } },
};

// The model files of each entry.
const char* kBodyModelFiles[16][2] = {
    { "|data/char/models/hiro_body_hi.mpf", "|data/char/models/hiro_body_lo.mpf" },
    { "|data/char/models/kaori_body_hi.mpf", "|data/char/models/kaori_body_lo.mpf" },
    { "|data/char/models/jurgen_body_hi.mpf", "|data/char/models/jurgen_body_lo.mpf" },
    { "|data/char/models/mac_body_hi.mpf", "|data/char/models/mac_body_lo.mpf" },
    { "|data/char/models/moby_body_hi.mpf", "|data/char/models/moby_body_lo.mpf" },
    { "|data/char/models/zoe_body_hi.mpf", "|data/char/models/zoe_body_lo.mpf" },
    { "|data/char/models/jp_body_hi.mpf", "|data/char/models/jp_body_lo.mpf" },
    { "|data/char/models/elise_body_hi.mpf", "|data/char/models/elise_body_lo.mpf" },
    { "|data/char/models/m_small_body_lo.mpf", "|data/char/models/m_small_body_lo.mpf" },
    { "|data/char/models/m_med_body_lo.mpf", "|data/char/models/m_med_body_lo.mpf" },
    { "|data/char/models/m_large_body_lo.mpf", "|data/char/models/m_large_body_lo.mpf" },
    { "|data/char/models/f_small_body_lo.mpf", "|data/char/models/f_small_body_lo.mpf" },
    { "|data/char/models/f_med_body_lo.mpf", "|data/char/models/f_med_body_lo.mpf" },
    { "|data/char/models/f_large_body_lo.mpf", "|data/char/models/f_large_body_lo.mpf" },
    { "|data/char/models/mike_body_lo.mpf", "|data/char/models/mike_body_lo.mpf" },
    { "|data/char/models/razel_body_lo.mpf", "|data/char/models/razel_body_lo.mpf" },
};

const char* kHeadModelFiles[36][2] = {
    { "|data/char/models/hiro_head_hi.mpf", "|data/char/models/hiro_head_lo.mpf" },
    { "|data/char/models/kaori_head_hi.mpf", "|data/char/models/kaori_head_lo.mpf" },
    { "|data/char/models/jurgen_head_hi.mpf", "|data/char/models/jurgen_head_lo.mpf" },
    { "|data/char/models/mac_head_hi.mpf", "|data/char/models/mac_head_lo.mpf" },
    { "|data/char/models/moby_head_hi.mpf", "|data/char/models/moby_head_lo.mpf" },
    { "|data/char/models/zoe_head_hi.mpf", "|data/char/models/zoe_head_lo.mpf" },
    { "|data/char/models/jp_head_hi.mpf", "|data/char/models/jp_head_lo.mpf" },
    { "|data/char/models/elise_head_hi.mpf", "|data/char/models/elise_head_lo.mpf" },
    { "|data/char/models/hiro_team_head_hi.mpf", "|data/char/models/hiro_team_head_lo.mpf" },
    { "|data/char/models/kaori_team_head_hi.mpf", "|data/char/models/kaori_team_head_lo.mpf" },
    { "|data/char/models/jurgen_team_head_hi.mpf", "|data/char/models/jurgen_team_head_lo.mpf" },
    { "|data/char/models/mac_team_head_hi.mpf", "|data/char/models/mac_team_head_lo.mpf" },
    { "|data/char/models/moby_team_head_hi.mpf", "|data/char/models/moby_team_head_lo.mpf" },
    { "|data/char/models/zoe_team_head_hi.mpf", "|data/char/models/zoe_team_head_lo.mpf" },
    { "|data/char/models/jp_team_head_hi.mpf", "|data/char/models/jp_team_head_lo.mpf" },
    { "|data/char/models/elise_team_head_hi.mpf", "|data/char/models/elise_team_head_lo.mpf" },
    { "|data/char/models/m_ffs_lo.mpf", "|data/char/models/m_ffs_lo.mpf" },
    { "|data/char/models/m_knk_lo.mpf", "|data/char/models/m_knk_lo.mpf" },
    { "|data/char/models/m_mot_lo.mpf", "|data/char/models/m_mot_lo.mpf" },
    { "|data/char/models/m_spd_lo.mpf", "|data/char/models/m_spd_lo.mpf" },
    { "|data/char/models/f_ffs_lo.mpf", "|data/char/models/f_ffs_lo.mpf" },
    { "|data/char/models/f_knk_lo.mpf", "|data/char/models/f_knk_lo.mpf" },
    { "|data/char/models/f_mot_lo.mpf", "|data/char/models/f_mot_lo.mpf" },
    { "|data/char/models/f_spd_lo.mpf", "|data/char/models/f_spd_lo.mpf" },
    { "|data/char/models/m_large_ffs_lo.mpf", "|data/char/models/m_large_ffs_lo.mpf" },
    { "|data/char/models/m_large_knk_lo.mpf", "|data/char/models/m_large_knk_lo.mpf" },
    { "|data/char/models/m_large_mot_lo.mpf", "|data/char/models/m_large_mot_lo.mpf" },
    { "|data/char/models/m_large_spd_lo.mpf", "|data/char/models/m_large_spd_lo.mpf" },
    { "|data/char/models/f_ballcap_lo.mpf", "|data/char/models/f_ballcap_lo.mpf" },
    { "|data/char/models/f_toque_lo.mpf", "|data/char/models/f_toque_lo.mpf" },
    { "|data/char/models/m_ballcap_lo.mpf", "|data/char/models/m_ballcap_lo.mpf" },
    { "|data/char/models/m_toque_lo.mpf", "|data/char/models/m_toque_lo.mpf" },
    { "|data/char/models/m_large_ballcap_lo.mpf", "|data/char/models/m_large_ballcap_lo.mpf" },
    { "|data/char/models/m_large_toque_lo.mpf", "|data/char/models/m_large_toque_lo.mpf" },
    { "|data/char/models/mike_head_lo.mpf", "|data/char/models/mike_head_lo.mpf" },
    { "|data/char/models/razel_head_lo.mpf", "|data/char/models/razel_head_lo.mpf" },
};

const char* kSuitTextureFiles[66][2] = {
    { "|data/char/textures/m_rammstein_suit.ssh", "|data/char/textures/rammstein_boot.ssh" },
    { "|data/char/textures/m_volt_suit.ssh", "|data/char/textures/volt_boot.ssh" },
    { "|data/char/textures/m_vite_suit.ssh", "|data/char/textures/vite_boot.ssh" },
    { "|data/char/textures/m_jacked_suit.ssh", "|data/char/textures/jacked_boot.ssh" },
    { "|data/char/textures/m_kikomota_suit.ssh", "|data/char/textures/kikomota_boot.ssh" },
    { "|data/char/textures/m_omatic_suit.ssh", "|data/char/textures/omatic_boot.ssh" },
    { "|data/char/textures/m_peel_suit.ssh", "|data/char/textures/peel_boot.ssh" },
    { "|data/char/textures/m_merqury_suit.ssh", "|data/char/textures/merqury_boot.ssh" },
    { "|data/char/textures/f_rammstein_suit.ssh", "|data/char/textures/rammstein_boot.ssh" },
    { "|data/char/textures/f_volt_suit.ssh", "|data/char/textures/volt_boot.ssh" },
    { "|data/char/textures/f_vite_suit.ssh", "|data/char/textures/vite_boot.ssh" },
    { "|data/char/textures/f_jacked_suit.ssh", "|data/char/textures/jacked_boot.ssh" },
    { "|data/char/textures/f_kikomota_suit.ssh", "|data/char/textures/kikomota_boot.ssh" },
    { "|data/char/textures/f_omatic_suit.ssh", "|data/char/textures/omatic_boot.ssh" },
    { "|data/char/textures/f_peel_suit.ssh", "|data/char/textures/peel_boot.ssh" },
    { "|data/char/textures/f_merqury_suit.ssh", "|data/char/textures/merqury_boot.ssh" },
    { "|data/char/textures/hiro1_suit.ssh", "|data/char/textures/hiro1_boot.ssh" },
    { "|data/char/textures/hiro2_suit.ssh", "|data/char/textures/hiro2_boot.ssh" },
    { "|data/char/textures/hiro3_suit.ssh", "|data/char/textures/hiro3_boot.ssh" },
    { "|data/char/textures/hiro4_suit.ssh", "|data/char/textures/hiro4_boot.ssh" },
    { "|data/char/textures/kaori1_suit.ssh", "|data/char/textures/kaori1_boot.ssh" },
    { "|data/char/textures/kaori2_suit.ssh", "|data/char/textures/kaori2_boot.ssh" },
    { "|data/char/textures/kaori3_suit.ssh", "|data/char/textures/kaori3_boot.ssh" },
    { "|data/char/textures/kaori4_suit.ssh", "|data/char/textures/kaori4_boot.ssh" },
    { "|data/char/textures/jurgen1_suit.ssh", "|data/char/textures/jurgen1_boot.ssh" },
    { "|data/char/textures/jurgen2_suit.ssh", "|data/char/textures/jurgen2_boot.ssh" },
    { "|data/char/textures/jurgen3_suit.ssh", "|data/char/textures/jurgen3_boot.ssh" },
    { "|data/char/textures/jurgen4_suit.ssh", "|data/char/textures/jurgen4_boot.ssh" },
    { "|data/char/textures/mac1_suit.ssh", "|data/char/textures/mac1_boot.ssh" },
    { "|data/char/textures/mac2_suit.ssh", "|data/char/textures/mac2_boot.ssh" },
    { "|data/char/textures/mac3_suit.ssh", "|data/char/textures/mac3_boot.ssh" },
    { "|data/char/textures/mac4_suit.ssh", "|data/char/textures/mac4_boot.ssh" },
    { "|data/char/textures/moby1_suit.ssh", "|data/char/textures/moby1_boot.ssh" },
    { "|data/char/textures/moby2_suit.ssh", "|data/char/textures/moby2_boot.ssh" },
    { "|data/char/textures/moby3_suit.ssh", "|data/char/textures/moby3_boot.ssh" },
    { "|data/char/textures/moby4_suit.ssh", "|data/char/textures/moby4_boot.ssh" },
    { "|data/char/textures/zoe1_suit.ssh", "|data/char/textures/zoe1_boot.ssh" },
    { "|data/char/textures/zoe2_suit.ssh", "|data/char/textures/zoe2_boot.ssh" },
    { "|data/char/textures/zoe3_suit.ssh", "|data/char/textures/zoe3_boot.ssh" },
    { "|data/char/textures/zoe4_suit.ssh", "|data/char/textures/zoe4_boot.ssh" },
    { "|data/char/textures/jp1_suit.ssh", "|data/char/textures/jp1_boot.ssh" },
    { "|data/char/textures/jp2_suit.ssh", "|data/char/textures/jp2_boot.ssh" },
    { "|data/char/textures/jp3_suit.ssh", "|data/char/textures/jp3_boot.ssh" },
    { "|data/char/textures/jp4_suit.ssh", "|data/char/textures/jp4_boot.ssh" },
    { "|data/char/textures/elise1_suit.ssh", "|data/char/textures/elise1_boot.ssh" },
    { "|data/char/textures/elise2_suit.ssh", "|data/char/textures/elise2_boot.ssh" },
    { "|data/char/textures/elise3_suit.ssh", "|data/char/textures/elise3_boot.ssh" },
    { "|data/char/textures/elise4_suit.ssh", "|data/char/textures/elise4_boot.ssh" },
    { "|data/char/textures/m_npc1_suit.ssh", "|data/char/textures/m_npc1_boot.ssh" },
    { "|data/char/textures/m_npc2_suit.ssh", "|data/char/textures/m_npc2_boot.ssh" },
    { "|data/char/textures/m_npc3_suit.ssh", "|data/char/textures/m_npc3_boot.ssh" },
    { "|data/char/textures/m_npc4_suit.ssh", "|data/char/textures/m_npc4_boot.ssh" },
    { "|data/char/textures/m_npc5_suit.ssh", "|data/char/textures/m_npc5_boot.ssh" },
    { "|data/char/textures/m_npc6_suit.ssh", "|data/char/textures/m_npc6_boot.ssh" },
    { "|data/char/textures/m_npc7_suit.ssh", "|data/char/textures/m_npc7_boot.ssh" },
    { "|data/char/textures/m_npc8_suit.ssh", "|data/char/textures/m_npc8_boot.ssh" },
    { "|data/char/textures/m_npc9_suit.ssh", "|data/char/textures/m_npc9_boot.ssh" },
    { "|data/char/textures/m_npc10_suit.ssh", "|data/char/textures/m_npc10_boot.ssh" },
    { "|data/char/textures/f_npc1_suit.ssh", "|data/char/textures/f_npc1_boot.ssh" },
    { "|data/char/textures/f_npc2_suit.ssh", "|data/char/textures/f_npc2_boot.ssh" },
    { "|data/char/textures/f_npc3_suit.ssh", "|data/char/textures/f_npc3_boot.ssh" },
    { "|data/char/textures/f_npc4_suit.ssh", "|data/char/textures/f_npc4_boot.ssh" },
    { "|data/char/textures/f_npc5_suit.ssh", "|data/char/textures/f_npc5_boot.ssh" },
    { "|data/char/textures/f_npc6_suit.ssh", "|data/char/textures/f_npc6_boot.ssh" },
    { "|data/char/textures/mike1_suit.ssh", "|data/char/textures/mike1_boot.ssh" },
    { "|data/char/textures/mike1_suit.ssh", "|data/char/textures/mike1_boot.ssh" },
};

const char* kHeadTextureFiles[42][4] = {
    { "|data/char/textures/hiro_face.ssh", "|data/char/textures/hiro_hair.ssh", "|data/char/textures/hiro_head.ssh",
     "|data/char/textures/hiro_helm.ssh" },
    { "|data/char/textures/kaori_face.ssh", "|data/char/textures/kaori_hair.ssh",
     "|data/char/textures/kaori_head.ssh", "|data/char/textures/kaori_helm.ssh" },
    { "|data/char/textures/jurgen_face.ssh", "|data/char/textures/jurgen_hair.ssh",
     "|data/char/textures/jurgen_head.ssh", "|data/char/textures/jurgen_helm.ssh" },
    { "|data/char/textures/mac_face.ssh", "|data/char/textures/mac_hair.ssh", "|data/char/textures/mac_head.ssh",
     "|data/char/textures/mac_helm.ssh" },
    { "|data/char/textures/moby_face.ssh", "|data/char/textures/moby_hair.ssh", "|data/char/textures/moby_head.ssh",
     "|data/char/textures/moby_helm.ssh" },
    { "|data/char/textures/zoe_face.ssh", "|data/char/textures/zoe_hair.ssh", "|data/char/textures/zoe_head.ssh",
     "|data/char/textures/zoe_helm.ssh" },
    { "|data/char/textures/jp_face.ssh", "|data/char/textures/jp_hair.ssh", "|data/char/textures/jp_head.ssh",
     "|data/char/textures/jp_helm.ssh" },
    { "|data/char/textures/elise_face.ssh", "|data/char/textures/elise_hair.ssh",
     "|data/char/textures/elise_head.ssh", "|data/char/textures/elise_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/rammstein_helm.ssh",
     "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/rammstein_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/volt_helm.ssh", "|data/char/textures/ffs_head.ssh",
     "|data/char/textures/volt_helm.ssh" },
    { "|data/char/textures/m_mot2_head.ssh", "|data/char/textures/vite_helm.ssh",
     "|data/char/textures/m_mot2_head.ssh", "|data/char/textures/vite_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/jacked_helm.ssh", "|data/char/textures/ffs_head.ssh",
     "|data/char/textures/jacked_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/kikomota_helm.ssh", "|data/char/textures/ffs_head.ssh",
     "|data/char/textures/kikomota_helm.ssh" },
    { "|data/char/textures/m_knk_head.ssh", "|data/char/textures/omatic_helm.ssh",
     "|data/char/textures/m_knk_head.ssh", "|data/char/textures/omatic_helm.ssh" },
    { "|data/char/textures/m_mot3_head.ssh", "|data/char/textures/peel_helm.ssh",
     "|data/char/textures/m_mot3_head.ssh", "|data/char/textures/peel_helm.ssh" },
    { "|data/char/textures/m_spd_head.ssh", "|data/char/textures/merqury_helm.ssh",
     "|data/char/textures/m_spd_head.ssh", "|data/char/textures/merqury_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/rammstein_helm.ssh",
     "|data/char/textures/f_mot_head.ssh", "|data/char/textures/rammstein_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/volt_helm.ssh", "|data/char/textures/ffs_head.ssh",
     "|data/char/textures/volt_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/vite_helm.ssh", "|data/char/textures/f_mot_head.ssh",
     "|data/char/textures/vite_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/jacked_helm.ssh", "|data/char/textures/ffs_head.ssh",
     "|data/char/textures/jacked_helm.ssh" },
    { "|data/char/textures/ffs_head.ssh", "|data/char/textures/kikomota_helm.ssh", "|data/char/textures/ffs_head.ssh",
     "|data/char/textures/kikomota_helm.ssh" },
    { "|data/char/textures/f_knk_head.ssh", "|data/char/textures/omatic_helm.ssh",
     "|data/char/textures/f_knk_head.ssh", "|data/char/textures/omatic_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/peel_helm.ssh", "|data/char/textures/f_mot_head.ssh",
     "|data/char/textures/peel_helm.ssh" },
    { "|data/char/textures/f_spd_head.ssh", "|data/char/textures/merqury_helm.ssh",
     "|data/char/textures/f_spd_head.ssh", "|data/char/textures/merqury_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc1_helm.ssh",
     "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc1_helm.ssh" },
    { "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc2_helm.ssh",
     "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc2_helm.ssh" },
    { "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc3_helm.ssh",
     "|data/char/textures/m_knk_head.ssh", "|data/char/textures/m_npc3_helm.ssh" },
    { "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc4_helm.ssh",
     "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc4_helm.ssh" },
    { "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc5_helm.ssh",
     "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc5_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc6_helm.ssh",
     "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc6_helm.ssh" },
    { "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc7_helm.ssh",
     "|data/char/textures/m_ballcap_head.ssh", "|data/char/textures/m_npc7_helm.ssh" },
    { "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc8_helm.ssh",
     "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc8_helm.ssh" },
    { "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc9_helm.ssh",
     "|data/char/textures/m_mot1_head.ssh", "|data/char/textures/m_npc9_helm.ssh" },
    { "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc10_helm.ssh",
     "|data/char/textures/m_toque_head.ssh", "|data/char/textures/m_npc10_helm.ssh" },
    { "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc1_helm.ssh",
     "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc1_helm.ssh" },
    { "|data/char/textures/f_mot_head.ssh", "|data/char/textures/f_npc2_helm.ssh",
     "|data/char/textures/f_mot_head.ssh", "|data/char/textures/f_npc2_helm.ssh" },
    { "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc3_helm.ssh",
     "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc3_helm.ssh" },
    { "|data/char/textures/f_knk_head.ssh", "|data/char/textures/f_npc4_helm.ssh",
     "|data/char/textures/f_knk_head.ssh", "|data/char/textures/f_npc4_helm.ssh" },
    { "|data/char/textures/f_ballcap_head.ssh", "|data/char/textures/f_npc5_helm.ssh",
     "|data/char/textures/f_ballcap_head.ssh", "|data/char/textures/f_npc5_helm.ssh" },
    { "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc6_helm.ssh",
     "|data/char/textures/f_toque_head.ssh", "|data/char/textures/f_npc6_helm.ssh" },
    { "|data/char/textures/mike_head.ssh", "|data/char/textures/mike_helm.ssh", "|data/char/textures/mike_head.ssh",
     "|data/char/textures/mike_helm.ssh" },
    { "|data/char/textures/mike_head.ssh", "|data/char/textures/mike_helm.ssh", "|data/char/textures/mike_head.ssh",
     "|data/char/textures/mike_helm.ssh" },
};

// The boards' texture files.
const char* kBoardTextureFiles[116] = {
    "|data/char/textures/hiro1_bord.ssh", "|data/char/textures/hiro2_bord.ssh",
    "|data/char/textures/hiro3_bord.ssh", "|data/char/textures/hiro4_bord.ssh",
    "|data/char/textures/hiro5_bord.ssh", "|data/char/textures/hiro6_bord.ssh",
    "|data/char/textures/hiro7_bord.ssh", "|data/char/textures/hiro8_bord.ssh",
    "|data/char/textures/hiro9_bord.ssh", "|data/char/textures/hiro10_bord.ssh",
    "|data/char/textures/hiro11_bord.ssh", "|data/char/textures/kaori1_bord.ssh",
    "|data/char/textures/kaori2_bord.ssh", "|data/char/textures/kaori3_bord.ssh",
    "|data/char/textures/kaori4_bord.ssh", "|data/char/textures/kaori5_bord.ssh",
    "|data/char/textures/kaori6_bord.ssh", "|data/char/textures/kaori7_bord.ssh",
    "|data/char/textures/kaori8_bord.ssh", "|data/char/textures/kaori9_bord.ssh",
    "|data/char/textures/kaori10_bord.ssh", "|data/char/textures/kaori11_bord.ssh",
    "|data/char/textures/jurgen1_bord.ssh", "|data/char/textures/jurgen2_bord.ssh",
    "|data/char/textures/jurgen3_bord.ssh", "|data/char/textures/jurgen4_bord.ssh",
    "|data/char/textures/jurgen5_bord.ssh", "|data/char/textures/jurgen6_bord.ssh",
    "|data/char/textures/jurgen7_bord.ssh", "|data/char/textures/jurgen8_bord.ssh",
    "|data/char/textures/jurgen9_bord.ssh", "|data/char/textures/jurgen10_bord.ssh",
    "|data/char/textures/jurgen11_bord.ssh", "|data/char/textures/mac1_bord.ssh",
    "|data/char/textures/mac2_bord.ssh", "|data/char/textures/mac3_bord.ssh", "|data/char/textures/mac4_bord.ssh",
    "|data/char/textures/mac5_bord.ssh", "|data/char/textures/mac6_bord.ssh", "|data/char/textures/mac7_bord.ssh",
    "|data/char/textures/mac8_bord.ssh", "|data/char/textures/mac9_bord.ssh", "|data/char/textures/mac10_bord.ssh",
    "|data/char/textures/mac11_bord.ssh", "|data/char/textures/moby1_bord.ssh",
    "|data/char/textures/moby2_bord.ssh", "|data/char/textures/moby3_bord.ssh",
    "|data/char/textures/moby4_bord.ssh", "|data/char/textures/moby5_bord.ssh",
    "|data/char/textures/moby6_bord.ssh", "|data/char/textures/moby7_bord.ssh",
    "|data/char/textures/moby8_bord.ssh", "|data/char/textures/moby9_bord.ssh",
    "|data/char/textures/moby10_bord.ssh", "|data/char/textures/moby11_bord.ssh",
    "|data/char/textures/zoe1_bord.ssh", "|data/char/textures/zoe2_bord.ssh", "|data/char/textures/zoe3_bord.ssh",
    "|data/char/textures/zoe4_bord.ssh", "|data/char/textures/zoe5_bord.ssh", "|data/char/textures/zoe6_bord.ssh",
    "|data/char/textures/zoe7_bord.ssh", "|data/char/textures/zoe8_bord.ssh", "|data/char/textures/zoe9_bord.ssh",
    "|data/char/textures/zoe10_bord.ssh", "|data/char/textures/zoe11_bord.ssh", "|data/char/textures/jp1_bord.ssh",
    "|data/char/textures/jp2_bord.ssh", "|data/char/textures/jp3_bord.ssh", "|data/char/textures/jp4_bord.ssh",
    "|data/char/textures/jp5_bord.ssh", "|data/char/textures/jp6_bord.ssh", "|data/char/textures/jp7_bord.ssh",
    "|data/char/textures/jp8_bord.ssh", "|data/char/textures/jp9_bord.ssh", "|data/char/textures/jp10_bord.ssh",
    "|data/char/textures/jp11_bord.ssh", "|data/char/textures/elise1_bord.ssh",
    "|data/char/textures/elise2_bord.ssh", "|data/char/textures/elise3_bord.ssh",
    "|data/char/textures/elise4_bord.ssh", "|data/char/textures/elise5_bord.ssh",
    "|data/char/textures/elise6_bord.ssh", "|data/char/textures/elise7_bord.ssh",
    "|data/char/textures/elise8_bord.ssh", "|data/char/textures/elise9_bord.ssh",
    "|data/char/textures/elise10_bord.ssh", "|data/char/textures/elise11_bord.ssh",
    "|data/char/textures/rammstein_bord.ssh", "|data/char/textures/volt_bord.ssh",
    "|data/char/textures/vite_bord.ssh", "|data/char/textures/jacked_bord.ssh",
    "|data/char/textures/kikomota_bord.ssh", "|data/char/textures/omatic_bord.ssh",
    "|data/char/textures/peel_bord.ssh", "|data/char/textures/merqury_bord.ssh",
    "|data/char/textures/m_npc1_bord.ssh", "|data/char/textures/m_npc2_bord.ssh",
    "|data/char/textures/m_npc3_bord.ssh", "|data/char/textures/m_npc4_bord.ssh",
    "|data/char/textures/m_npc5_bord.ssh", "|data/char/textures/m_npc6_bord.ssh",
    "|data/char/textures/m_npc7_bord.ssh", "|data/char/textures/m_npc8_bord.ssh",
    "|data/char/textures/m_npc9_bord.ssh", "|data/char/textures/m_npc10_bord.ssh",
    "|data/char/textures/f_npc1_bord.ssh", "|data/char/textures/f_npc2_bord.ssh",
    "|data/char/textures/f_npc3_bord.ssh", "|data/char/textures/f_npc4_bord.ssh",
    "|data/char/textures/f_npc5_bord.ssh", "|data/char/textures/f_npc6_bord.ssh",
    "|data/char/textures/m_npc9_bord.ssh", "|data/char/textures/m_npc1_bord.ssh",
    "|data/char/textures/m_npc1_bord.ssh", 0,
};
#endif

#ifdef SKIP_ASM
// An order of 19 joints. Nothing in the program refers to it; animation/animblend has the same table, so it was a
// constant of a header the two include.
extern const int D_002BBD40[22] = { 0, 1, 2, 3, 4, 9, 10, 11, 12, 5, 6, 7, 8, 16, 17, 18, 13, 14, 15 };

int kHeadModelParts[36][5][2] = {
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 32, 47 }, { 33, 48 }, { 34, 49 }, { 35, 50 }, { 36, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 42, 47 }, { 43, 48 }, { 44, 49 }, { 45, 50 }, { 46, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 37, 47 }, { 38, 48 }, { 39, 49 }, { 40, 50 }, { 41, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 32, 47 }, { 33, 48 }, { 34, 49 }, { 35, 50 }, { 36, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 42, 47 }, { 43, 48 }, { 44, 49 }, { 45, 50 }, { 46, 51 } },
    { { 52, 47 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 37, 47 }, { 38, 48 }, { 39, 49 }, { 40, 50 }, { 41, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
    { { 52, 48 }, { 52, 48 }, { 52, 49 }, { 52, 50 }, { 52, 51 } },
};
#endif

#ifdef SKIP_ASM
// The unit's small variables.
const char* kBoardModelFile = "|data/char/models/board.mpf";
#endif
