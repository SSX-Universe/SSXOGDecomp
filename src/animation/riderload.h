// The loading of the riders' parts and the making of their models (descriptive file name). SSX Tricky's classes, whose
// names there are descriptive too; the members and flags are this game's.
#ifndef ANIMATION_RIDERLOAD_H
#define ANIMATION_RIDERLOAD_H

class cBoarder;
class cAsyncBigFile;
struct tCharModel;
struct cMdfArchive;
struct cBoarderModel;

// What to load for a rider: the bits of tBoarderLoadFlags by their numbers, as the loading functions test them.
enum tBoarderLoadBit {
    kLoad_FrontEnd = 0,          // the most detailed models only, instead of the others in all versions
    kLoad_Shadow = 1,            // the shadow's model too
    kLoad_BoardModel = 2,        // the board's file; finishLoad drops the old models first
    kLoad_BodyModel = 3,         // the body's file, and the models are made
    kLoad_HeadModel = 4,         // the head's
    kLoad_BoardTexture = 5,
    kLoad_SuitTextures = 6,
    kLoad_HeadTextures = 7,
    kLoad_SmallAlpineBoard = 8   // an alpine board is made 0.8 of its size
};
struct tBoarderLoadFlags {
    int FrontEnd : 1;
    int Shadow : 1;
    int BoardModel : 1;
    int BodyModel : 1;
    int HeadModel : 1;
    int BoardTexture : 1;
    int SuitTextures : 1;
    int HeadTextures : 1;
    int SmallAlpineBoard : 1;

    int isSet(int bit) const { return (*reinterpret_cast<const unsigned int*>(this) >> bit) & 1; }
    void setForFrontEnd();    // everything for a menu or a lesson's demonstrator
    void setForStartSpeech(); // everything for the rider that the camera is close to before the race
    void setForRaceModels();  // the race's models for a rider who has his textures
    void setForRace();        // everything for a race
    void setForEndRace();     // the most detailed models for a rider who has his textures
    void setForNewSuit();     // only another suit
};

// The files of a rider's models, and those of the textures (the names are those in the files' names).
enum tBdrModelFile { kBdrModel_Body = 0, kBdrModel_Head = 1, kBdrModel_Board = 2, NUM_BDR_MODEL_FILES = 3 };
enum tBdrTextureFile {
    kBdrTexture_Head = 0,
    kBdrTexture_Helmet = 1,
    kBdrTexture_Suit = 2,
    kBdrTexture_Boots = 3,
    kBdrTexture_Board = 4,
    kBdrTexture_Face = 5,
    kBdrTexture_Hair = 6,
    NUM_BDR_TEXTURE_FILES = 7
};

enum tBdrLoadState { kBdrLoad_Free = 0, kBdrLoad_Loading = 1, kBdrLoad_Loaded = 2 };

// What is loaded for a rider.
struct tBdrLoadSlot {
    /* 0x00 */ int State; // a tBdrLoadState
    /* 0x04 */ cBoarder* Rider;
    /* 0x08 */ int ReplacesTextures; // the new textures go where the old ones are
    /* 0x0C */ tBoarderLoadFlags Flags;
    /* 0x10 */ int ModelFiles[NUM_BDR_MODEL_FILES]; // the requests, by tBdrModelFile; -1 for none
    /* 0x1C */ char* ModelData[NUM_BDR_MODEL_FILES];
    /* 0x28 */ int TextureFiles[NUM_BDR_TEXTURE_FILES]; // the same, by tBdrTextureFile
    /* 0x44 */ char* TextureData[NUM_BDR_TEXTURE_FILES];
};

// The front end also makes one of these on its own.
class cBdrLoad {
public:
    cBdrLoad() {}
    virtual ~cBdrLoad() {}
    void func_001E9478(); // empty
    void func_001E94C8(); // empty
    // Makes room for the textures of a rider.
    void createTextures(cBoarder* rider, int hasShadow);

    /* 0x0 */ tBoarderLoadFlags Flags; // of the load being finished; the vtable pointer follows it
};

// The loader (the AI manager's BoarderLoad): the game goes on while the files load. Size 0x310.
class cAsyncBdrLoad : public cBdrLoad {
public:
    void setArchives(cAsyncBigFile* models, cAsyncBigFile* textures);
    // Adds a part to one version of a rider's model (type is a line of kRiderModelFiles, or kRiderModel_None).
    void addPart(int type, tCharModel* model, cMdfArchive* archive, cBoarderModel* rider, int* count);
    void buildBoarder(tBdrLoadSlot* slot); // gives a rider what was loaded
    cAsyncBdrLoad();
    virtual ~cAsyncBdrLoad();
    void freeSlot(int index);
    int isSlotLoaded(int index);
    void finishLoad(int index); // gives the rider the loaded files of a slot

    enum { kNumSlots = 8 };

    /* 0x08 */ cAsyncBigFile* ModelArchive;
    /* 0x0C */ cAsyncBigFile* TextureArchive;
    /* 0x10 */ tBdrLoadSlot Slots[kNumSlots];
};

extern "C" int queueRiderLoad(cAsyncBdrLoad* loader, cBoarder* rider, int replacesTextures, tBoarderLoadFlags flags);
extern "C" void loadRiderNow(cAsyncBdrLoad* loader, cBoarder* rider, int replacesTextures, tBoarderLoadFlags flags);

#endif /* ANIMATION_RIDERLOAD_H */
