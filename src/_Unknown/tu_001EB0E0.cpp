#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "realmem.h"
#include "render/unknown295e90.h"
#include "render/bxps2tex.h"
struct tUnknown1EB258 {
    void loadShapeFile(const char* name);
    void loadShapes(void* data);
    void func_001EB370(const char* name);
    void func_001EB3B8(void* data);
};
extern "C" {
void* FILE_loadpack(const char* name, int flags);

}
struct tUnknown1EB530 {
    int getTextureIndex(int index);
    int Count;
    int Unknown04[13];
    int Unknown38[1];
};
struct tUnknown1EBC48 {
    char* allocate(int size);
    int Unknown00;
};
char* func_001EAFD8(unsigned int pool, int size);
// The members of the loader below that these functions use: up to ten four-letter tags and their textures
// (descriptive names).
struct tUnknown1EB0E0 {
    void addFixedTextures();
    int addTag(const char* tag);
    int findTexture(const char* tag);
    int Count;
    char Tags[10][5];
    int Textures[10];
};
// A block of packets and vertex data (descriptive names); the four offsets become pointers.
struct tUnknown1EBB68 {
    void relocateAndScale(int base, float scale);
    int Flags;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18;
};
extern "C" {
void* SHAPE_findentryz(void* file, const char* tag);
int func_0025BF10(const char* a, const char* b, int length);
char* scalePositionPackets(char* data, float scale);
char* scaleColourPackets(char* data, float scale);
char* scaleStripPackets(char* data, float scale);
}
struct tUnknown1EB2A0Name { // "plr": three bytes are copied
    char Text[3];
};
extern tUnknown1EB2A0Name D_002C54D0[];
char* scaleVertexPackets(char* data, float scale);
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
    int id = tagId(tag);
    int offset = static_cast<int>(tag >> 32);
    ASSERT(id == 3);
    const char* link = start + offset;
    *reinterpret_cast<unsigned long*>(data) = static_cast<unsigned long>(reinterpret_cast<unsigned int>(link)) << 32 | (tag & 0xFFFFFFFFu);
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
// What the first packet of a chain starts with (descriptive names): how many vertices each block has.
struct tPacketHead {
    char Unknown00[0x20];
    int NumBlocks;
    char Unknown24[0xC];
    int Blocks[1][4]; // NumBlocks of them; the first word is the count
};
// Past an array of a packet with its header: four bytes a vertex, and six (descriptive names).
static inline char* skipColours(char* data, int count)
{
    int whole = count / 4;
    char* end;
    if (count * 4 & 15) {
        end = data + (whole * 16 + 0x40);
    } else {
        end = data + (whole * 16 + 0x30);
    }
    return end;
}
static inline char* skipNormals(char* data, int count)
{
    int whole = count * 6 / 16;
    char* end;
    if (count * 6 & 15) {
        end = data + (whole * 16 + 0x40);
    } else {
        end = data + (whole * 16 + 0x30);
    }
    return end;
}

// A model loaded from a file (descriptive names): the file's 0x40-byte header, and a copy of its data with the
// entries and vertex arrays the header's offsets point to. The same class as tu_001EC068's tUnknown1EC068.
struct tUnknown1EBC68Header {
    char Unknown00[0x14];
    int Size;
    int Positions;
    int Normals;
    int Entries;
    char Unknown24[4];
    short NumEntries;
    short NumPositions;
    signed char Id;
    char Unknown2D[2];
    signed char NumNormals;
    char Unknown30[0x10];
};
struct tUnknown1EBC68 {
    void initModel(const tUnknown1EBC68Header* header, const void* data);
    void buildPackets(int arg);
    void scaleModel(const float* scale);
    char Unknown00[0x14];
    char* Buffer;
    tUnknown1EBC68Header* Header;
    char* Base;
    char* Records;
    char* Positions;
    char* Normals;
    tUnknown1EBB68* Entries;
};
extern "C" {
void* func_0025A55C(void* dest, const void* src, int size); // memcpy
}
extern "C" char D_00000000[]; // the two VU1 programs, by their addresses in micro memory
extern "C" char D_00000580[];
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", addFixedTextures__14tUnknown1EB0E0);
#ifdef SKIP_ASM
void tUnknown1EB0E0::addFixedTextures()
{
    addTag("face");
    addTag("head");
    addTag("hair");
    addTag("helm");
    addTag("boot");
    addTag("suit");
    addTag("bord");
    char* pixels = new ("dummy", 0x10) char[0x4000];
    for (int i = 0; i < Count; i++) {
        Textures[i] = D_00295E90.AddTexture(pixels, 0x80, 0x80, 3, 4, "plr", pixels, 1, 0);
    }
    if (pixels) {
        delete[] pixels;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", loadShapeFile__14tUnknown1EB258PCc);
#ifdef SKIP_ASM
// Loads a file and hands it to the reader above.
void tUnknown1EB258::loadShapeFile(const char* name)
{
    void* data = FILE_loadpack(name, 0x10);
    loadShapes(data);
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", loadShapes__14tUnknown1EB258Pv);
#ifdef SKIP_ASM
void tUnknown1EB258::loadShapes(void* data)
{
    tUnknown1EB0E0* self = reinterpret_cast<tUnknown1EB0E0*>(this);
    for (int i = 0; i < self->Count; i++) {
        void* shape = SHAPE_findentryz(data, self->Tags[i]);
        if (shape) {
            char name[0x10];
            *reinterpret_cast<tUnknown1EB2A0Name*>(name) = D_002C54D0[0];
            self->Textures[i] = D_00295E90.AddTexture(static_cast<SHAPE*>(shape), name, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB370__14tUnknown1EB258PCc);
#ifdef SKIP_ASM
void tUnknown1EB258::func_001EB370(const char* name)
{
    void* data = FILE_loadpack(name, 0x10);
    func_001EB3B8(data);
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB3B8__14tUnknown1EB258Pv);
#ifdef SKIP_ASM
void tUnknown1EB258::func_001EB3B8(void* data)
{
    tUnknown1EB0E0* self = reinterpret_cast<tUnknown1EB0E0*>(this);
    int count = self->Count;
    for (int i = 0; i < count; i++) {
        int texture = reinterpret_cast<tUnknown1EB530*>(this)->getTextureIndex(i);
        void* shape = SHAPE_findentryz(data, self->Tags[i]);
        if (shape && texture >= 0) {
            D_00295E90.SetNewTextureData(static_cast<SHAPE*>(shape), texture);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", addTag__14tUnknown1EB0E0PCc);
#ifdef SKIP_ASM
int tUnknown1EB0E0::addTag(const char* tag)
{
    for (int i = 0; i < Count; i++) {
        if (func_0025BF10(Tags[i], tag, 4) == 0) {
            return i;
        }
    }
    ASSERT(Count < 10);
    MEM_copy(Tags[Count], tag, 4);
    Tags[Count][4] = 0;
    return Count++;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", getTextureIndex__14tUnknown1EB530i);
#ifdef SKIP_ASM
int tUnknown1EB530::getTextureIndex(int index)
{
    ASSERT(index < Count);
    return Unknown38[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", findTexture__14tUnknown1EB0E0PCc);
#ifdef SKIP_ASM
int tUnknown1EB0E0::findTexture(const char* tag)
{
    for (int i = 0; i < Count; i++) {
        if (func_0025BF10(Tags[i], tag, 4) == 0) {
            return Textures[i];
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", scaleColourPackets);
#ifdef SKIP_ASM
// Scales the positions of a chain of packets that carry colours and a second array before them, and relocates the
// links; returns where the chain ends (descriptive reading).
char* scaleColourPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    do {
        int count = 0;
        tag = *reinterpret_cast<unsigned long*>(data);
        int id = tagId(tag);
        int qwords = tagQwords(tag);
        ASSERT(id == 1);
        data += 0x10;
        const tPacketHead* head = reinterpret_cast<const tPacketHead*>(data);
        for (int i = 0; i < head->NumBlocks; i++) {
            count += head->Blocks[i][0];
        }
        data += qwords * 16;
        tag = *reinterpret_cast<unsigned long*>(data);
        int secondId = tagId(tag);
        qwords = tagQwords(tag);
        ASSERT(secondId == 1);
        data += 0x10;
        for (int i = 0; i < count; i++) {
        }
        char* p = data;
        p = skipColours(p, count);
        p = skipNormals(p, count);
        float* vertex = reinterpret_cast<float*>(p + 0x30);
        for (int j = 0; j < count; j++) {
            vertex[0] *= scale;
            vertex[1] *= scale;
            vertex[2] *= scale;
            vertex += 3;
        }
        data += qwords * 16;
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

INCLUDE_ASM("_Unknown/tu_001EB0E0", scaleStripPackets);
#ifdef SKIP_ASM
// The same for a chain whose first packet lists strips: each entry gives how many positions to scale and how many
// to pass over.
char* scaleStripPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    do {
        tag = *reinterpret_cast<unsigned long*>(data);
        int id = tagId(tag);
        int qwords = tagQwords(tag);
        ASSERT(qwords > 0);
        ASSERT(id == 1);
        data += 0x10;
        int size = qwords * 16;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        const int* header = reinterpret_cast<const int*>(data + 0x30);
        float* vertex = reinterpret_cast<float*>(reinterpret_cast<char*>(const_cast<int*>(header)) + (blocks * 16 + 0x30));
        for (int i = 0; i < blocks; i++) {
            ASSERT(header[1] > 0);
            vertex = scaleVertices(vertex, header[1], scale);
            vertex += header[2] * 3;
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

INCLUDE_ASM("_Unknown/tu_001EB0E0", scalePositionPackets);
#ifdef SKIP_ASM
// The same for a chain whose second packet holds only positions.
char* scalePositionPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    do {
        int count = 0;
        tag = *reinterpret_cast<unsigned long*>(data);
        int id = tagId(tag);
        int qwords = tagQwords(tag);
        ASSERT(id == 1);
        data += 0x10;
        const tPacketHead* head = reinterpret_cast<const tPacketHead*>(data);
        for (int i = 0; i < head->NumBlocks; i++) {
            count += head->Blocks[i][0];
        }
        data += qwords * 16;
        tag = *reinterpret_cast<unsigned long*>(data);
        qwords = static_cast<int>(tag);
        ASSERT(qwords);
        int secondId = tagId(tag);
        ASSERT(secondId == 1);
        qwords &= 0xFFFF;
        ASSERT(qwords);
        data += 0x10;
        float* vertex = reinterpret_cast<float*>(data + 0x30);
        int size = qwords * 16;
        for (int j = 0; j < count; j++) {
            vertex[0] *= scale;
            vertex[1] *= scale;
            vertex[2] *= scale;
            vertex += 3;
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

INCLUDE_ASM("_Unknown/tu_001EB0E0", scaleVertexPackets__FPcf);
#ifdef SKIP_ASM
// Scales the vertices of a chain of packets and relocates the chain's links; returns where it ends
// (descriptive reading).
char* scaleVertexPackets(char* start, float scale)
{
    char* data = start;
    int done = 0;
    unsigned long tag;
    do {
        tag = *reinterpret_cast<unsigned long*>(data);
        int id = tagId(tag);
        int qwords = tagQwords(tag);
        ASSERT(qwords > 0);
        ASSERT(id == 1);
        data += 0x10;
        int size = qwords * 16;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        int* header = reinterpret_cast<int*>(data + 0x30);
        float* vertex = reinterpret_cast<float*>(reinterpret_cast<char*>(header) + (blocks * 16 + 0x30));
        for (int i = 0; i < blocks; i++) {
            ASSERT(i >= 0);
            vertex = scaleVertices(vertex, header[1], scale);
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

INCLUDE_ASM("_Unknown/tu_001EB0E0", relocateAndScale__14tUnknown1EBB68if);
#ifdef SKIP_ASM
void tUnknown1EBB68::relocateAndScale(int base, float scale)
{
    Unknown0C = base + Unknown0C;
    Unknown10 = base + Unknown10;
    Unknown14 = base + Unknown14;
    Unknown18 = base + Unknown18;
    if (Flags & 0x10) {
        if (Flags & 1) {
            char* end = scalePositionPackets(reinterpret_cast<char*>(Unknown0C), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown10));
        }
        if (Flags & 2) {
            char* end = scaleVertexPackets(reinterpret_cast<char*>(Unknown14), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown18));
        }
    } else {
        if (Flags & 1) {
            char* end = scaleColourPackets(reinterpret_cast<char*>(Unknown0C), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown10));
        }
        if (Flags & 2) {
            char* end = scaleStripPackets(reinterpret_cast<char*>(Unknown14), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown18));
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", allocate__14tUnknown1EBC48i);
#ifdef SKIP_ASM
char* tUnknown1EBC48::allocate(int size)
{
    return func_001EAFD8(Unknown00, size);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", initModel__14tUnknown1EBC68PC20tUnknown1EBC68HeaderPCv);
#ifdef SKIP_ASM
void tUnknown1EBC68::initModel(const tUnknown1EBC68Header* header, const void* data)
{
    ASSERT(!Buffer);
    Header = reinterpret_cast<tUnknown1EBC68Header*>(reinterpret_cast<tUnknown1EBC48*>(this)->allocate(0x40));
    *Header = *header;
    char* buffer = reinterpret_cast<tUnknown1EBC48*>(this)->allocate(header->Size);
    Buffer = buffer;
    Base = buffer;
    func_0025A55C(buffer, data, header->Size);
    char* base = Base;
    Records = base;
    Positions = base + header->Positions;
    Normals = base + header->Normals;
    Entries = reinterpret_cast<tUnknown1EBB68*>(base + header->Entries);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", buildPackets__14tUnknown1EBC68i);
#ifdef SKIP_ASM
// 99.6%: retail keeps the graphics manager's address in a1 and the first program in a2, ours the other way round
void tUnknown1EBC68::buildPackets(int arg)
{
    ASSERT(D_002913B0.State.Shader == 8);
    unsigned int first = reinterpret_cast<unsigned int>(D_00000000) >> 3;
    unsigned int second = reinterpret_cast<unsigned int>(D_00000580) >> 3;
    unsigned long*& packet = D_002913B0.VifPtr;
    cPS2DrawStateMan* list = D_002913B0.mDrawStateMan;
    for (int i = 0; i < Header->NumEntries; i++) {
        D_002913B0.SetTexture(Entries[i].Unknown04, 1);
        tUnknown1EBB68* entry = reinterpret_cast<tUnknown1EBB68*>(i * sizeof(tUnknown1EBB68) + reinterpret_cast<int>(Entries));
        ASSERT(!(entry->Flags & 0x10));
        if (entry->Flags & 1) {
            unsigned long* tail = reinterpret_cast<unsigned long*>(entry->Unknown10);
            tail[0] = 0;
            tail[1] = static_cast<unsigned long>(first | 0x14000000) << 32;
            unsigned long* start = packet;
            start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown0C)) << 32 | 0x50000000;
            start[1] = 0;
            packet = start + 4;
            list->AddDMA(start, start + 2, 0);
        }
        entry = reinterpret_cast<tUnknown1EBB68*>(i * sizeof(tUnknown1EBB68) + reinterpret_cast<int>(Entries));
        if (entry->Flags & 2) {
            unsigned long* tail = reinterpret_cast<unsigned long*>(entry->Unknown18);
            tail[0] = 0;
            tail[1] = static_cast<unsigned long>(second | 0x14000000) << 32;
            unsigned long* start = packet;
            start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown14)) << 32 | 0x50000000;
            start[1] = 0;
            packet = start + 4;
            list->AddDMA(start, start + 2, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", scaleModel__14tUnknown1EBC68PCf);
#ifdef SKIP_ASM
void tUnknown1EBC68::scaleModel(const float* pscale)
{
    float scale = *pscale;
    if (scale < 0.0f) {
        if (Header->Id == 1) {
            scale = 0.8f;
        } else {
            scale = -scale;
        }
    }
    tUnknown1EBB68* entries = Entries;
    for (int i = 0; i < Header->NumEntries; i++) {
        entries[i].relocateAndScale(reinterpret_cast<int>(Base), scale);
    }
    for (int j = 0; j < Header->NumPositions; j++) {
        float* position = reinterpret_cast<float*>(Positions + j * 0x20 + 0x14);
        position[0] *= scale;
        position[1] *= scale;
        position[2] *= scale;
    }
    for (int k = 0; k < Header->NumNormals; k++) {
        float* normal = reinterpret_cast<float*>(Normals) + k * 4;
        normal[0] *= scale;
        normal[1] *= scale;
        normal[2] *= scale;
    }
}
#endif

#ifdef SKIP_ASM
// The name the shapes of a loaded file are added under.
tUnknown1EB2A0Name D_002C54D0[1] = { { { 'p', 'l', 'r' } } };
#endif
