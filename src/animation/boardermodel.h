// The model of a rider: its parts at each distance, their poses and their files. SSX Tricky's classes (its
// animation/boardermodel, ai/boardermodel and render/charmodel) in this game's layout; where Tricky's own names are
// descriptive, so are these. Descriptive file name (the real one isn't known).
#ifndef ANIMATION_BOARDERMODEL_H
#define ANIMATION_BOARDERMODEL_H

#include "math/matrix.h"
#include "math/vector.h"
#include "animation/animblend.h"

class cBoarderTextures; // animation/mdfmembank.h
struct tDrawMatrix; // render/graphicsman.h
struct cBoarderModel;
struct tCharModel;

// The parts of a rider's model, by the number their files give them; the names are those of the models
// (kRiderModelFiles). Those behind the board hang on the body.
enum tModelPartId {
    kModelPart_Body = 0,
    kModelPart_Board = 1,
    kModelPart_Head = 2,
    kModelPart_Gloves = 3,
    kModelPart_EliseHair = 7,
    kModelPart_KaoriHair = 11,
    kModelPart_KaoriPack = 12,
    kModelPart_ZoeHair = 15,
    kModelPart_ZoeSweater = 16,
    NUM_MODEL_PARTS = 17
};

// The header of a model in its file (0x40 bytes): offsets in the model's data, then counts.
struct tMdfModelHeader {
    /* 0x00 */ char Name[0x10];
    /* 0x10 */ int DataOffset; // in the archive's data
    /* 0x14 */ int DataSize;
    /* 0x18 */ int BoneOffset;
    /* 0x1C */ int HotSpotOffset;
    /* 0x20 */ int MaterialOffset;
    /* 0x24 */ char Unknown24[4]; // nothing reads it
    /* 0x28 */ short NumMaterials;
    /* 0x2A */ short NumBones;
    /* 0x2C */ signed char PartId; // a tModelPartId
    /* 0x2D */ char Unknown2D;     // nothing reads it
    /* 0x2E */ signed char NumTextureNames;
    /* 0x2F */ signed char NumHotSpots;
    /* 0x30 */ int NumBlendedMatrices;
    // The matrices of the rider that a blended part takes besides its own: a number that nothing reads (the part?) and
    // the matrix's place.
    /* 0x34 */ short BlendedMatrices[3][2];
};

// The start of a model file, then its models' headers and their data.
struct tMdfArchive {
    /* 0x0 */ int mCookie; // 3
    /* 0x4 */ short mNumModels;
    /* 0x6 */ short mHeaderOffset;
    /* 0x8 */ int mBodyOffset;
};

// What is drawn with one texture: two chains of packets of vertices. The offsets become pointers when the model is
// scaled.
enum tMdfMaterialFlags {
    kMaterial_Rigid = 1,     // it has packets whose vertices follow one bone each
    kMaterial_Skinned = 2,   // it has packets whose vertices follow up to three
    kMaterial_Shadow = 0x10, // only positions, for the shadow
};
struct tMdfMaterial {
    void relocateAndScale(int base, float scale);

    /* 0x00 */ int Flags;     // tMdfMaterialFlags
    /* 0x04 */ int TextureId; // the number of a texture name until resolveTextures puts the texture's id in its place
    /* 0x08 */ int TextureId2; // the same, negative for none; only resolveTextures uses it
    /* 0x0C */ int RigidPackets;
    /* 0x10 */ int RigidEnd; // the last packet: the call of the VU1 program is written there
    /* 0x14 */ int SkinnedPackets;
    /* 0x18 */ int SkinnedEnd;
};

struct tMdfTextureName {
    char Name[0x10]; // four letters
};

struct tModelBone {
    /* 0x00 */ char Unknown00[0x10]; // nothing reads it
    /* 0x10 */ short Part;           // which part the parent bone is in, a tModelPartId
    /* 0x12 */ short Parent;         // -1 for the first
    /* 0x14 */ t3Vector Position;
};

// A point of a part and the bone it follows: the board has the two that the feet stand on.
struct tHotSpot {
    float x;
    float y;
    float z;
    int Bone;
};

// The base of the classes here, whose vtable pointer follows its one word: what allocates from one of the pools of
// animation/mdfmembank.
struct cMdfPoolUser {
    cMdfPoolUser() { Pool = 0; }
    virtual ~cMdfPoolUser();
    virtual void setPool(int pool);
    virtual void addTextureNames(cBoarderTextures* textures) = 0; // adds the names of its textures to the list
    virtual void resolveTextures(cBoarderTextures* textures) = 0; // finds the ids of its textures there
    char* allocate(int size);

    /* 0x0 */ int Pool;
};

// One part of a rider's model, 0x30 bytes.
struct cBoarderModelPart : cMdfPoolUser {
    cBoarderModelPart();
    // The constructor again, in line, for allocParts: retail has it both in line there and out of line.
    cBoarderModelPart(int)
    {
        Pose = 0;
        IsBlended = 0;
        Buffer = 0;
    }
    virtual ~cBoarderModelPart();
    virtual void addTextureNames(cBoarderTextures* textures);
    virtual void resolveTextures(cBoarderTextures* textures);
    virtual void setPose(const tBlendedPose* pose);
    virtual void draw(tCharModel* model); // unless it is blended
    virtual void drawUntextured(tCharModel* model);
    virtual void drawBlendedModel(tCharModel* model, cBoarderModel* rider); // only if it is blended
    virtual void poseBones(tCharModel* model);
    void initModel(const tMdfModelHeader* header, const void* data);
    void buildPackets(tCharModel* model);
    void scaleModel(const float* scale);
    t4Vector transformHotSpot(int index, const t4Matrix* matrices);
    int getNumMatrices();
    int getNumBones();

    /* 0x08 */ const tBlendedPose* Pose;
    // The part's bones are placed by the animation, and it is drawn with matrices of other parts too. A pointer: only
    // then does allocParts store it where retail does.
    /* 0x0C */ void* IsBlended;
    /* 0x10 */ tDrawMatrix* Matrices; // a bone each
    /* 0x14 */ char* Buffer;          // the model's data
    /* 0x18 */ tMdfModelHeader* Header;
    /* 0x1C */ char* Data; // the same again; the four pointers below are into it
    /* 0x20 */ tMdfTextureName* TextureNames;
    /* 0x24 */ tModelBone* Bones;
    /* 0x28 */ tHotSpot* HotSpots;
    /* 0x2C */ tMdfMaterial* Materials;
    /* 0x30 */ char Unknown30[4]; // nothing uses it
};

// One of the versions of a rider's model, for a distance or for the shadow.
struct tCharModel : cMdfPoolUser {
    tCharModel();
    // The constructor again, in line, for allocModels, as for the parts.
    tCharModel(int)
    {
        NumParts = 0;
        Parts = 0;
    }
    virtual ~tCharModel();
    virtual void setPool(int pool);
    virtual void addTextureNames(cBoarderTextures* textures);
    virtual void resolveTextures(cBoarderTextures* textures);
    virtual void setMeshPose(int index, const tBlendedPose* pose);
    void allocParts(int count);
    t4Vector transformHotSpot(int index, int hotSpot, const t4Matrix* matrices);
    cBoarderModelPart* findPart(int id);
    void drawMesh(int index);
    void drawBlended(cBoarderModel* rider);
    void scaleMeshes(const float* scale);
    void setMatrixBuffers(char* data);
    void drawMeshes();
    void drawMeshUntextured(int index);
    void poseMesh(int index);
    void poseAttachedMesh(int index, const t4Matrix* matrix);
    void poseRider(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    cBoarderModelPart* getPart(int id);
    int getNumParts();
    cBoarderModelPart* getPartAt(int index);
    void setPartIndices(int* indices);
    void func_001EF690(int* indices); // the same as setPartIndices; nothing calls it
    void func_001EF698(); // sets the word at 0xC to 1; nothing calls it
    int func_001EF6A8(); // nothing calls it
    int getPartCount(); // the same as getNumParts

    /* 0x08 */ int NumParts;
    /* 0x0C */ cBoarderModelPart* Parts;
    /* 0x10 */ int* PartIndices; // where each tModelPartId is in Parts (the rider's model's PartMeshes)
};

// A loaded model file.
struct cMdfArchive {
    cMdfArchive() { File = 0; }
    ~cMdfArchive(); // animation/riderload
    void loadFile(const char* path);
    void linkArchive(char* data);
    // Loads the model with this name and part from the file.
    void loadModel(const char* name, int part, cBoarderModelPart* model);

    /* 0x0 */ void* File; // what loadFile loaded
    /* 0x4 */ tMdfArchive* Header;
    /* 0x8 */ tMdfModelHeader* ModelHeaders;
    /* 0xC */ char* Data;
};

// The list of the animations that move a part: the nodes at its two ends (0x3A8 bytes; as ai/sequencelist.h's list).
struct tPartSequences {
    tPartSequences(); // in line; ai/boarder defines it
    cSkelSequence First;
    cSkelSequence Last;
};

// The rider's model object (at 0x6CC of the rider).
struct cBoarderModel : cMdfPoolUser {
    cBoarderModel(); // in line in the rider's constructor; ai/boarder defines it
    virtual ~cBoarderModel();
    void reset();
    void addSequence(int part, cSkelSequence* sequence);
    void initSequences(int part);
    void allocModels(int count);
    t4Vector transformHotSpot(int mesh, int index, const t4Matrix* matrices);
    // Scales every version of the model. A negative scale makes the board 0.8 of its size and is taken as positive for
    // the rest.
    void setScale(const float* scale);
    void drawParts(int flag); // of the most detailed version: only the board, or all but the board
    tCharModel* getModel(int index);
    void copyMatrix(void* dest, int unused, int index);
    void drawPart(int index, int part);
    void drawPartUntextured(int part); // of the last version, the shadow's
    void drawBlended();
    void sendShadowMatrices(const char* data, void* object);
    void setMatrixData(char* data);
    void sendMatrices(char* data);
    void drawLevel(int index);
    void poseMeshes(int first); // poses the parts from this one on
    // The vtable's slots after the destructor, in retail's order.
    virtual void setPool(int pool);
    virtual void addTextureNames(cBoarderTextures* textures);
    virtual void resolveTextures(cBoarderTextures* textures);
    virtual void linkPoses();
    void poseBoard(const t4Matrix* matrix);
    void poseBody(const t4Matrix* matrix);
    // Poses the body with the legs bent so that the feet reach two points.
    void poseRider(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    char* getMatrixData();
    int getNumModels();
    void setNumParts(int value);
    int getNumParts();
    int getNumMeshes();
    int getPartMesh(int part);
    int getMeshPart(int mesh);
    void mapMeshToPart(int mesh, int part);
    void clearInUse();
    void setInUse();
    int isInUse();
    tBlendedPose* getPose(int part);
    void resetPoses();
    void applyPoseBlends();

    /* 0x0008 */ tPartSequences Sequences[NUM_MODEL_PARTS];
    /* 0x3E30 */ tBlendedPose Poses[NUM_MODEL_PARTS];
    /* 0x6580 */ int InUse;
    /* 0x6584 */ tCharModel* Models; // the most detailed first, the shadow's last
    /* 0x6588 */ int MeshParts[NUM_MODEL_PARTS];  // the part's id of each of a model's Parts, -1 for none
    /* 0x65CC */ int PartMeshes[NUM_MODEL_PARTS]; // where each part's id is in a model's Parts, -1 for none
    /* 0x6610 */ int NumModels;
    /* 0x6614 */ int NumParts; // how many of the parts have a pose of their own
    /* 0x6618 */ char* MatrixData;
    /* 0x661C */ t3vect Scale;
};

class cPlayerShadow;
struct tARGB;
void drawColouredRider(cBoarderModel* model, cPlayerShadow* shadow, const tARGB* colour, const tARGB* colour2);

#endif /* ANIMATION_BOARDERMODEL_H */
