#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "render/bxps2tex.h"
#include "animation/mdfmembank.h"
#include "animation/boardermodel.h"
extern "C" void* FILE_loadpack(const char* name, int flags);
extern "C" {
void* SHAPE_findentryz(void* file, const char* tag);
int libc__strncmp(const char* a, const char* b, int length);
char* scaleRigidShadowPackets(char* data, float scale);
char* scaleRigidPackets(char* data, float scale);
char* scaleSkinnedPackets(char* data, float scale);
}
struct tTextureLabel { // "plr": three bytes are copied
    char Text[3];
};
extern tTextureLabel kRiderTextureLabel[];
char* scaleSkinnedShadowPackets(char* data, float scale);
// The length of a packet, from a tag of a chain (descriptive names).
static inline int tagQwords(unsigned long tag) { return static_cast<int>(tag) & 0xFFFF; }
static inline int tagId(unsigned long tag) { return static_cast<int>(tag >> 28) & 7; }
// Makes the chain's link relative to the chain's start an address.
static inline void relocateTag(char* data, const char* start)
{
    unsigned long tag = *reinterpret_cast<unsigned long*>(data);
    int id = tagId(tag);
    ASSERT(id == 3);
    unsigned long address = reinterpret_cast<unsigned int>(start + static_cast<int>(tag >> 32));
    *reinterpret_cast<unsigned long*>(data) = address << 32 | (tag & 0xFFFFFFFFu);
}
static inline void relocateLink(unsigned long& tag, char* data, const char* start)
{
    tag = *reinterpret_cast<unsigned long*>(data);
    int offset = static_cast<int>(tag >> 32);
    int id = tagId(tag);
    ASSERT(id == 3);
    unsigned long address = reinterpret_cast<unsigned int>(start + offset);
    *reinterpret_cast<unsigned long*>(data) = address << 32 | (tag & 0xFFFFFFFFu);
}
static inline float* scaleVertices(float* vertex, int count, float scale)
{
    for (int j = 0; j < count; j++) {
        vertex[0] *= scale;
        vertex[1] *= scale;
        vertex[2] *= scale;
        vertex += 3;
    }
    return vertex;
}
extern "C" {
void* libc__memcpy(void* dest, const void* src, int size);
}
extern "C" char Vu1DrawRigid[]; // the two VU1 programs, by their addresses in micro memory
extern "C" char Vu1DrawSkinned[];
#endif

INCLUDE_ASM("animation/boardertextures", createTextures__16cBoarderTextures);
#ifdef SKIP_ASM
// Enters the seven names of a rider's textures and makes room for each, a texture of 128 x 128 without a picture.
void cBoarderTextures::createTextures()
{
    addName("face");
    addName("head");
    addName("hair");
    addName("helm");
    addName("boot");
    addName("suit");
    addName("bord");
    char* pixels = new ("dummy", 0x10) char[0x4000];
    for (int i = 0; i < NumTextures; i++) {
        TextureIds[i] = gGraphicsMan.AddTexture(pixels, 0x80, 0x80, 3, 4, "plr", pixels, 1, 0);
    }
    if (pixels) {
        delete[] pixels;
    }
}
#endif

INCLUDE_ASM("animation/boardertextures", loadTextureFile__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
// Loads a shape file and adds its textures.
void cBoarderTextures::loadTextureFile(const char* name)
{
    void* shapes = FILE_loadpack(name, 0x10);
    loadTextures(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("animation/boardertextures", loadTextures__16cBoarderTexturesPv);
#ifdef SKIP_ASM
// Adds the textures of a shape file that have one of the names.
void cBoarderTextures::loadTextures(void* shapes)
{
    for (int i = 0; i < NumTextures; i++) {
        void* shape = SHAPE_findentryz(shapes, Names[i]);
        if (shape) {
            char name[0x10];
            *reinterpret_cast<tTextureLabel*>(name) = kRiderTextureLabel[0];
            TextureIds[i] = gGraphicsMan.AddTexture(static_cast<SHAPE*>(shape), name, 0);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardertextures", updateTextureFile__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
// Loads a shape file and replaces the pictures of the textures that it has.
void cBoarderTextures::updateTextureFile(const char* name)
{
    void* shapes = FILE_loadpack(name, 0x10);
    updateTextures(shapes);
    REAL__MEM_free(shapes);
}
#endif

INCLUDE_ASM("animation/boardertextures", updateTextures__16cBoarderTexturesPv);
#ifdef SKIP_ASM
// Replaces the pictures of the textures that a shape file has.
void cBoarderTextures::updateTextures(void* shapes)
{
    int count = NumTextures;
    for (int i = 0; i < count; i++) {
        int texture = getTextureId(i);
        void* shape = SHAPE_findentryz(shapes, Names[i]);
        if (shape && texture >= 0) {
            gGraphicsMan.SetNewTextureData(static_cast<SHAPE*>(shape), texture);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardertextures", addName__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
// The index of a name; a new one is added.
int cBoarderTextures::addName(const char* name)
{
    for (int i = 0; i < NumTextures; i++) {
        if (libc__strncmp(Names[i], name, 4) == 0) {
            return i;
        }
    }
    ASSERT(NumTextures < 10);
    MEM_copy(Names[NumTextures], name, 4);
    Names[NumTextures][4] = 0;
    return NumTextures++;
}
#endif

INCLUDE_ASM("animation/boardertextures", getTextureId__16cBoarderTexturesi);
#ifdef SKIP_ASM
// The id of the texture at an index.
int cBoarderTextures::getTextureId(int index)
{
    ASSERT(index < NumTextures);
    return TextureIds[index];
}
#endif

INCLUDE_ASM("animation/boardertextures", findTextureId__16cBoarderTexturesPCc);
#ifdef SKIP_ASM
// The id of the texture with a name, -1 when there is none.
int cBoarderTextures::findTextureId(const char* name)
{
    for (int i = 0; i < NumTextures; i++) {
        if (libc__strncmp(Names[i], name, 4) == 0) {
            return TextureIds[i];
        }
    }
    return -1;
}
#endif

// The bytes a packet of vertex data takes, with its header: its bytes, and the quadwords that are full.
static inline int packetLength(int bytes, int quads)
{
    return bytes % 16 ? quads * 16 + 0x40 : quads * 16 + 0x30;
}

INCLUDE_ASM("animation/boardertextures", scaleRigidPackets);
#ifdef SKIP_ASM
// Scales the positions in the packets of a rigid material and relocates the chain's links; returns where the chain
// ends. A batch has two packets: its strips with the vertices of each, then for each vertex its texture coordinates
// (4 bytes), its normal (6 bytes) and its position (src/render/vu/character.vu).
char* scaleRigidPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    int id;
    int qwords;
    do {
        int count = 0;
        tag = *reinterpret_cast<unsigned long*>(data);
        id = tagId(tag);
        qwords = tagQwords(tag);
        ASSERT(id == 1);
        data += 0x10;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        for (int i = 0; i < blocks; i++) {
            count += *reinterpret_cast<const int*>(data + 0x30 + i * 16);
        }
        data += qwords * 16;
        tag = *reinterpret_cast<unsigned long*>(data);
        id = tagId(tag);
        qwords = tagQwords(tag);
        ASSERT(id == 1);
        data += 0x10;
        for (int i = 0; i < count; i++) {
        }
        // The address of the second array, then the length of that array: one variable, as retail's registers show.
        int next = reinterpret_cast<int>(data + packetLength(count * 4, count * 4 / 16));
        ASSERT(next);
        char* normals = reinterpret_cast<char*>(next);
        next = packetLength(count * 6, count * 6 / 16);
        float* vertex = reinterpret_cast<float*>(normals + next + 0x30);
        scaleVertices(vertex, count, scale);
        data += qwords * 16;
        relocateLink(tag, data, start);
        data += 0x10;
        tag = *reinterpret_cast<unsigned long*>(data);
        id = tagId(tag);
        qwords = tagQwords(tag);
        if (id == 6) {
            data += 0x10;
            data += qwords * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("animation/boardertextures", scaleSkinnedPackets);
#ifdef SKIP_ASM
// The same for a skinned material: a batch's one packet has a row for each bone, with how many positions and how many
// normals follow it, then each bone's positions and its normals, which are passed over.
char* scaleSkinnedPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    do {
        tag = *reinterpret_cast<unsigned long*>(data);
        int id = tagId(tag);
        int qwords = tagQwords(tag);
        ASSERT(id == 1);
        ASSERT(id >= 0); // compiled out like the two below; they decide the masks' order and the registers
        data += 0x10;
        int size = qwords * 16;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        const int* header = reinterpret_cast<const int*>(data + 0x30);
        float* vertex = reinterpret_cast<float*>(reinterpret_cast<char*>(const_cast<int*>(header)) +
                                                 (blocks * 16 + 0x30));
        for (int i = 0; i < blocks; i++) {
            int count = header[1];
            ASSERT(count);
            for (int j = 0; j < count; j++) {
                vertex[0] *= scale;
                vertex[1] *= scale;
                vertex[2] *= scale;
                vertex += 3;
            }
            vertex += header[2] * 3;
            header += 4;
        }
        ASSERT(data);
        data += size;
        relocateLink(tag, data, start);
        data += 0x10;
        tag = *reinterpret_cast<unsigned long*>(data);
        int endId = tagId(tag);
        int endQwords = tagQwords(tag);
        if (endId == 6) {
            data += 0x10;
            data += endQwords * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("animation/boardertextures", scaleRigidShadowPackets);
#ifdef SKIP_ASM
// The same as scaleRigidPackets for the shadow's materials, whose vertices are only positions.
char* scaleRigidShadowPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    int id;
    int qwords;
    do {
        int count = 0;
        tag = *reinterpret_cast<unsigned long*>(data);
        id = tagId(tag);
        qwords = tagQwords(tag);
        ASSERT(id == 1);
        ASSERT(id >= 0);
        data += 0x10;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        for (int i = 0; i < blocks; i++) {
            count += *reinterpret_cast<const int*>(data + 0x30 + i * 16);
        }
        data += qwords * 16;
        tag = *reinterpret_cast<unsigned long*>(data);
        id = tagId(tag);
        qwords = tagQwords(tag);
        ASSERT(id == 1);
        ASSERT(id >= 0);
        int size = qwords * 16;
        data += 0x10;
        scaleVertices(reinterpret_cast<float*>(data + 0x30), count, scale);
        data += size;
        relocateLink(tag, data, start);
        data += 0x10;
        tag = *reinterpret_cast<unsigned long*>(data);
        id = tagId(tag);
        qwords = tagQwords(tag);
        if (id == 6) {
            data += 0x10;
            data += qwords * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("animation/boardertextures", scaleSkinnedShadowPackets__FPcf);
#ifdef SKIP_ASM
// The same as scaleSkinnedPackets for the shadow's materials, which have no normals.
char* scaleSkinnedShadowPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    do {
        tag = *reinterpret_cast<unsigned long*>(data);
        int id = tagId(tag);
        int qwords = tagQwords(tag);
        ASSERT(id == 1);
        ASSERT(id >= 0); // compiled out; with it the tag's two masks come out in retail's order
        data += 0x10;
        int size = qwords * 16;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        int* header = reinterpret_cast<int*>(data + 0x30);
        float* vertex = reinterpret_cast<float*>(reinterpret_cast<char*>(header) + (blocks * 16 + 0x30));
        for (int i = 0; i < blocks; i++) {
            int count = header[1];
            for (int j = 0; j < count; j++) {
                vertex[0] *= scale;
                vertex[1] *= scale;
                vertex[2] *= scale;
                vertex += 3;
            }
            header += 4;
        }
        data += size;
        relocateLink(tag, data, start);
        data += 0x10;
        tag = *reinterpret_cast<unsigned long*>(data);
        int endId = tagId(tag);
        int endQwords = tagQwords(tag);
        if (endId == 6) {
            data += 0x10;
            data += endQwords * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("animation/boardertextures", relocateAndScale__12tMdfMaterialif);
#ifdef SKIP_ASM
// Makes the offsets of the packets pointers and scales their vertices.
void tMdfMaterial::relocateAndScale(int base, float scale)
{
    RigidPackets = base + RigidPackets;
    RigidEnd = base + RigidEnd;
    SkinnedPackets = base + SkinnedPackets;
    SkinnedEnd = base + SkinnedEnd;
    if (Flags & kMaterial_Shadow) {
        if (Flags & kMaterial_Rigid) {
            char* end = scaleRigidShadowPackets(reinterpret_cast<char*>(RigidPackets), scale);
            ASSERT(end == reinterpret_cast<char*>(RigidEnd));
        }
        if (Flags & kMaterial_Skinned) {
            char* end = scaleSkinnedShadowPackets(reinterpret_cast<char*>(SkinnedPackets), scale);
            ASSERT(end == reinterpret_cast<char*>(SkinnedEnd));
        }
    } else {
        if (Flags & kMaterial_Rigid) {
            char* end = scaleRigidPackets(reinterpret_cast<char*>(RigidPackets), scale);
            ASSERT(end == reinterpret_cast<char*>(RigidEnd));
        }
        if (Flags & kMaterial_Skinned) {
            char* end = scaleSkinnedPackets(reinterpret_cast<char*>(SkinnedPackets), scale);
            ASSERT(end == reinterpret_cast<char*>(SkinnedEnd));
        }
    }
}
#endif

INCLUDE_ASM("animation/boardertextures", allocate__12cMdfPoolUseri);
#ifdef SKIP_ASM
// Takes memory from the object's pool.
char* cMdfPoolUser::allocate(int size)
{
    return allocFromMdfPool(Pool, size);
}
#endif

INCLUDE_ASM("animation/boardertextures", initModel__17cBoarderModelPartPC15tMdfModelHeaderPCv);
#ifdef SKIP_ASM
// Copies a model from its file to the pool.
void cBoarderModelPart::initModel(const tMdfModelHeader* header, const void* data)
{
    ASSERT(!Buffer);
    Header = reinterpret_cast<tMdfModelHeader*>(allocate(0x40));
    *Header = *header;
    char* buffer = allocate(header->DataSize);
    Buffer = buffer;
    Data = buffer;
    libc__memcpy(buffer, data, header->DataSize);
    char* base = Data;
    TextureNames = reinterpret_cast<tMdfTextureName*>(base);
    Bones = reinterpret_cast<tModelBone*>(base + header->BoneOffset);
    HotSpots = reinterpret_cast<tHotSpot*>(base + header->HotSpotOffset);
    Materials = reinterpret_cast<tMdfMaterial*>(base + header->MaterialOffset);
}
#endif

INCLUDE_ASM("animation/boardertextures", buildPackets__17cBoarderModelPartP10tCharModel);
#ifdef SKIP_ASM
// Draws the part: the call of the VU1 program is written at the end of each chain of packets.
void cBoarderModelPart::buildPackets(tCharModel* model)
{
    ASSERT(gPS2GraphicsMan.State.Shader == 8);
    unsigned int first = reinterpret_cast<unsigned int>(Vu1DrawRigid) >> 3;
    unsigned int second = reinterpret_cast<unsigned int>(Vu1DrawSkinned) >> 3;
    unsigned long*& packet = gPS2GraphicsMan.VifPtr;
    cPS2DrawStateMan* list = gPS2GraphicsMan.mDrawStateMan;
    unsigned long* start;
    for (int i = 0; i < Header->NumMaterials; i++) {
        gPS2GraphicsMan.SetTexture(Materials[i].TextureId, 1);
        tMdfMaterial* material = reinterpret_cast<tMdfMaterial*>(i * sizeof(tMdfMaterial) +
                                                                 reinterpret_cast<int>(Materials));
        ASSERT(!(material->Flags & kMaterial_Shadow));
        if (material->Flags & kMaterial_Rigid) {
            unsigned long* tail = reinterpret_cast<unsigned long*>(material->RigidEnd);
            tail[0] = 0;
            tail[1] = static_cast<unsigned long>(first | 0x14000000) << 32;
            start = packet;
            start[0] = static_cast<unsigned long>(static_cast<unsigned int>(material->RigidPackets)) << 32 | 0x50000000;
            start[1] = 0;
            packet = start + 4;
            list->AddDMA(start, start + 2, 0);
        }
        material = reinterpret_cast<tMdfMaterial*>(i * sizeof(tMdfMaterial) + reinterpret_cast<int>(Materials));
        if (material->Flags & kMaterial_Skinned) {
            unsigned long* tail = reinterpret_cast<unsigned long*>(material->SkinnedEnd);
            tail[0] = 0;
            tail[1] = static_cast<unsigned long>(second | 0x14000000) << 32;
            start = packet;
            start[0] = static_cast<unsigned long>(static_cast<unsigned int>(material->SkinnedPackets)) << 32 |
                       0x50000000;
            start[1] = 0;
            packet = start + 4;
            list->AddDMA(start, start + 2, 0);
        }
    }
}
#endif

INCLUDE_ASM("animation/boardertextures", scaleModel__17cBoarderModelPartPCf);
#ifdef SKIP_ASM
// Scales the vertices, bones and hot spots. A negative scale makes the board 0.8 of its size and is taken as positive
// for the other parts.
void cBoarderModelPart::scaleModel(const float* pscale)
{
    float scale = *pscale;
    if (scale < 0.0f) {
        if (Header->PartId == kModelPart_Board) {
            scale = 0.8f;
        } else {
            scale = -scale;
        }
    }
    tMdfMaterial* materials = Materials;
    for (int i = 0; i < Header->NumMaterials; i++) {
        materials[i].relocateAndScale(reinterpret_cast<int>(Data), scale);
    }
    for (int j = 0; j < Header->NumBones; j++) {
        float* position = &Bones[j].Position.Vector.X;
        position[0] *= scale;
        position[1] *= scale;
        position[2] *= scale;
    }
    for (int k = 0; k < Header->NumHotSpots; k++) {
        float* spot = &HotSpots[k].x;
        spot[0] *= scale;
        spot[1] *= scale;
        spot[2] *= scale;
    }
}
#endif

#ifdef SKIP_ASM
// The name the shapes of a loaded file are added under.
tTextureLabel kRiderTextureLabel[1] = { { { 'p', 'l', 'r' } } };
#endif
