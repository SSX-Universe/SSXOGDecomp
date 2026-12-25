#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "realmem.h"
#include "render/unknown295e90.h"
#include "render/bxps2tex.h"
struct tUnknown1EB258 {
    void func_001EB258(const char* name);
    void func_001EB2A0(void* data);
    void func_001EB370(const char* name);
    void func_001EB3B8(void* data);
};
extern "C" {
void* func_00237128(const char* name, int flags);

}
struct tUnknown1EB530 {
    int func_001EB530(int index);
    int Count;
    int Unknown04[13];
    int Unknown38[1];
};
struct tUnknown1EBC48 {
    char* func_001EBC48(int size);
    int Unknown00;
};
char* func_001EAFD8(unsigned int pool, int size);
// The members of the loader below that these functions use: up to ten four-letter tags and their textures
// (descriptive names).
struct tUnknown1EB0E0 {
    void func_001EB0E0();
    int func_001EB468(const char* tag);
    int func_001EB548(const char* tag);
    int Count;
    char Tags[10][5];
    int Textures[10];
};
// A block of packets and vertex data (descriptive names); the four offsets become pointers.
struct tUnknown1EBB68 {
    void func_001EBB68(int base, float scale);
    int Flags;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    int Unknown18;
};
extern "C" {
void* func_0023C088(void* file, const char* tag);
int func_0025BF10(const char* a, const char* b, int length);
char* func_001EB900(char* data, float scale);
char* func_001EB5D8(char* data, float scale);
char* func_001EB7C0(char* data, float scale);
}
extern char D_002C5488[];
extern char D_002C5490[];
extern char D_002C5498[];
extern char D_002C54A0[];
extern char D_002C54A8[];
extern char D_002C54B0[];
extern char D_002C54B8[];
extern char D_002C54C0[];
extern char D_002C54C8[];
struct tUnknown1EB2A0Name { // "plr": three bytes are copied
    char Text[3];
};
extern tUnknown1EB2A0Name D_002C54D0[];
char* func_001EBA48(char* data, float scale);
// The length of a packet, from a tag of a chain (descriptive names).
static inline int tagQwords(unsigned long tag) { return static_cast<int>(tag) & 0xFFFF; }
static inline int tagId(unsigned long tag) { return static_cast<int>(tag >> 28) & 7; }
// Makes the chain's link relative to the chain's start an address.
static inline void relocateTag(char* data, const char* start)
{
    unsigned long tag = *reinterpret_cast<unsigned long*>(data);
    unsigned long address = reinterpret_cast<unsigned long>(start) + static_cast<int>(tag >> 32);
    *reinterpret_cast<unsigned long*>(data) = address << 32 | (tag & 0xFFFF0000u);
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
// The bytes a packet of vertex data takes, with its header.
static inline int packetBytes(int bytes)
{
    return bytes % 16 ? bytes / 16 * 16 + 0x40 : bytes / 16 * 16 + 0x30;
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
    void func_001EBC68(const tUnknown1EBC68Header* header, const void* data);
    void func_001EBD88(int arg);
    void func_001EBF28(const float* scale);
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
void func_0025A55C(void* dest, const void* src, int size);
}
extern "C" char D_00000000[]; // the two VU1 programs, by their addresses in micro memory
extern "C" char D_00000580[];
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB0E0__14tUnknown1EB0E0);
#ifdef SKIP_ASM
void tUnknown1EB0E0::func_001EB0E0()
{
    func_001EB468(D_002C5488);
    func_001EB468(D_002C5490);
    func_001EB468(D_002C5498);
    func_001EB468(D_002C54A0);
    func_001EB468(D_002C54A8);
    func_001EB468(D_002C54B0);
    func_001EB468(D_002C54B8);
    char* pixels = new (D_002C54C0, 0x10) char[0x4000];
    for (int i = 0; i < Count; i++) {
        Textures[i] = D_00295E90.func_001BE688(pixels, 0x80, 0x80, 3, 4, D_002C54C8, pixels, 1, 0);
    }
    if (pixels) {
        delete[] pixels;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB258__14tUnknown1EB258PCc);
#ifdef SKIP_ASM
// Loads a file and hands it to the reader above.
void tUnknown1EB258::func_001EB258(const char* name)
{
    void* data = func_00237128(name, 0x10);
    func_001EB2A0(data);
    REAL__MEM_free(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB2A0__14tUnknown1EB258Pv);
#ifdef SKIP_ASM
void tUnknown1EB258::func_001EB2A0(void* data)
{
    tUnknown1EB0E0* self = reinterpret_cast<tUnknown1EB0E0*>(this);
    for (int i = 0; i < self->Count; i++) {
        void* shape = func_0023C088(data, self->Tags[i]);
        if (shape) {
            char name[0x10];
            *reinterpret_cast<tUnknown1EB2A0Name*>(name) = D_002C54D0[0];
            self->Textures[i] = D_00295E90.func_001BE538(static_cast<SHAPE*>(shape), name, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB370__14tUnknown1EB258PCc);
#ifdef SKIP_ASM
void tUnknown1EB258::func_001EB370(const char* name)
{
    void* data = func_00237128(name, 0x10);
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
        int texture = reinterpret_cast<tUnknown1EB530*>(this)->func_001EB530(i);
        void* shape = func_0023C088(data, self->Tags[i]);
        if (shape && texture >= 0) {
            D_00295E90.func_001BE3C0(static_cast<SHAPE*>(shape), texture);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB468__14tUnknown1EB0E0PCc);
#ifdef SKIP_ASM
int tUnknown1EB0E0::func_001EB468(const char* tag)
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

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB530__14tUnknown1EB530i);
#ifdef SKIP_ASM
int tUnknown1EB530::func_001EB530(int index)
{
    ASSERT(index < Count);
    return Unknown38[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB548__14tUnknown1EB0E0PCc);
#ifdef SKIP_ASM
int tUnknown1EB0E0::func_001EB548(const char* tag)
{
    for (int i = 0; i < Count; i++) {
        if (func_0025BF10(Tags[i], tag, 4) == 0) {
            return Textures[i];
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB5D8);
#ifdef SKIP_ASM
// Scales the positions of a chain of packets that carry colours and a second array before them, and relocates the
// links; returns where the chain ends (descriptive reading).
// 54.53%: registers, the packet-length arithmetic and the assertions operands
char* func_001EB5D8(char* data, float scale)
{
    char* start = data;
    int done = 0;
    do {
        unsigned long tag = *reinterpret_cast<unsigned long*>(data);
        ASSERT(tagId(tag) == 1);
        data += 0x10;
        int count = 0;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        const int* header = reinterpret_cast<const int*>(data + 0x30);
        for (int i = 0; i < blocks; i++) {
            count += header[0];
            header += 4;
        }
        data += tagQwords(tag) * 16;
        unsigned long second = *reinterpret_cast<unsigned long*>(data);
        ASSERT(tagId(second) == 1);
        int qwords = tagQwords(second);
        data += 0x10;
        for (int i = 0; i < count; i++) {
        }
        char* normals = data + packetBytes(count * 4);
        float* vertex = reinterpret_cast<float*>(normals + packetBytes(count * 6) + 0x30);
        scaleVertices(vertex, count, scale);
        data += qwords * 16;
        relocateTag(data, start);
        data += 0x10;
        unsigned long end = *reinterpret_cast<unsigned long*>(data);
        if (tagId(end) == 6) {
            data += 0x10 + tagQwords(end) * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB7C0);
#ifdef SKIP_ASM
// The same for a chain whose first packet lists strips: each entry gives how many positions to scale and how many
// to pass over.
// 52.14%: registers, the packet-length arithmetic and the assertions operands
char* func_001EB7C0(char* data, float scale)
{
    char* start = data;
    int done = 0;
    do {
        unsigned long tag = *reinterpret_cast<unsigned long*>(data);
        ASSERT(tagId(tag) == 3);
        data += 0x10;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        const int* header = reinterpret_cast<const int*>(data + 0x30);
        float* vertex = reinterpret_cast<float*>(data + 0x30 + blocks * 16 + 0x30);
        for (int i = 0; i < blocks; i++) {
            int scaled = header[1];
            int passed = header[2];
            header += 4;
            vertex = scaleVertices(vertex, scaled, scale) + passed * 3;
        }
        data += tagQwords(tag) * 16;
        relocateTag(data, start);
        data += 0x10;
        unsigned long end = *reinterpret_cast<unsigned long*>(data);
        if (tagId(end) == 6) {
            data += 0x10 + tagQwords(end) * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EB900);
#ifdef SKIP_ASM
// The same for a chain whose second packet holds only positions.
// 60.84%: registers, the packet-length arithmetic and the assertions operands
char* func_001EB900(char* data, float scale)
{
    char* start = data;
    int done = 0;
    do {
        unsigned long tag = *reinterpret_cast<unsigned long*>(data);
        ASSERT(tagId(tag) == 1);
        data += 0x10;
        int count = 0;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        const int* header = reinterpret_cast<const int*>(data + 0x30);
        for (int i = 0; i < blocks; i++) {
            count += header[0];
            header += 4;
        }
        data += tagQwords(tag) * 16;
        unsigned long second = *reinterpret_cast<unsigned long*>(data);
        ASSERT(tagId(second) == 3);
        int qwords = tagQwords(second);
        data += 0x10;
        scaleVertices(reinterpret_cast<float*>(data + 0x30), count, scale);
        data += qwords * 16;
        relocateTag(data, start);
        data += 0x10;
        unsigned long end = *reinterpret_cast<unsigned long*>(data);
        if (tagId(end) == 6) {
            data += 0x10 + tagQwords(end) * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBA48__FPcf);
#ifdef SKIP_ASM
// 58%: the same steps; retail keeps the tag in one register through the field extraction and counts the vertices down
// Scales the vertices of a chain of packets and relocates the chain's links; returns where it ends
// (descriptive reading).
char* func_001EBA48(char* data, float scale)
{
    char* start = data;
    int done = 0;
    do {
        unsigned long tag = *reinterpret_cast<unsigned long*>(data);
        int id = static_cast<long>(tag << 4) >> 32 & 7;
        int qwords = static_cast<int>(tag) & 0xFFFF;
        data += 0x10;
        int blocks = *reinterpret_cast<int*>(data + 0x20);
        float* vertex = reinterpret_cast<float*>(data + 0x30 + (blocks * 16 + 0x30));
        int* header = reinterpret_cast<int*>(data + 0x30);
        for (int i = 0; i < blocks; i++) {
            int n = header[1];
            header += 4;
            for (int j = n; j > 0; j--) {
                vertex[0] *= scale;
                vertex[1] *= scale;
                vertex[2] *= scale;
                vertex += 3;
            }
        }
        data += qwords * 16;
        unsigned long next = *reinterpret_cast<unsigned long*>(data);
        unsigned long address = reinterpret_cast<unsigned long>(start) + static_cast<int>(next >> 32);
        *reinterpret_cast<unsigned long*>(data) = address << 32 | (next & 0x00000000FFFF0000);
        data += 0x10;
        unsigned long end = *reinterpret_cast<unsigned long*>(data);
        if (static_cast<long>(end << 4) >> 32 == 6) {
            data += 0x10 + (static_cast<int>(end) & 0xFFFF) * 16;
            done = 1;
        }
    } while (!done);
    return data;
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBB68__14tUnknown1EBB68if);
#ifdef SKIP_ASM
void tUnknown1EBB68::func_001EBB68(int base, float scale)
{
    Unknown0C = base + Unknown0C;
    Unknown10 = base + Unknown10;
    Unknown14 = base + Unknown14;
    Unknown18 = base + Unknown18;
    if (Flags & 0x10) {
        if (Flags & 1) {
            char* end = func_001EB900(reinterpret_cast<char*>(Unknown0C), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown10));
        }
        if (Flags & 2) {
            char* end = func_001EBA48(reinterpret_cast<char*>(Unknown14), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown18));
        }
    } else {
        if (Flags & 1) {
            char* end = func_001EB5D8(reinterpret_cast<char*>(Unknown0C), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown10));
        }
        if (Flags & 2) {
            char* end = func_001EB7C0(reinterpret_cast<char*>(Unknown14), scale);
            ASSERT(end == reinterpret_cast<char*>(Unknown18));
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBC48__14tUnknown1EBC48i);
#ifdef SKIP_ASM
char* tUnknown1EBC48::func_001EBC48(int size)
{
    return func_001EAFD8(Unknown00, size);
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBC68__14tUnknown1EBC68PC20tUnknown1EBC68HeaderPCv);
#ifdef SKIP_ASM
// 98%: two of the pointers made from the base are added in the other order
void tUnknown1EBC68::func_001EBC68(const tUnknown1EBC68Header* header, const void* data)
{
    ASSERT(!Buffer);
    Header = reinterpret_cast<tUnknown1EBC68Header*>(reinterpret_cast<tUnknown1EBC48*>(this)->func_001EBC48(0x40));
    *Header = *header;
    char* buffer = reinterpret_cast<tUnknown1EBC48*>(this)->func_001EBC48(header->Size);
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

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBD88__14tUnknown1EBC68i);
#ifdef SKIP_ASM
// 57%: the same packets; retail holds the two packet words and the draw state's members in saved registers
void tUnknown1EBC68::func_001EBD88(int arg)
{
    unsigned long second = static_cast<unsigned long>((reinterpret_cast<unsigned int>(D_00000580) >> 3) | 0x14000000) << 32;
    unsigned long first = static_cast<unsigned long>((reinterpret_cast<unsigned int>(D_00000000) >> 3) | 0x14000000) << 32;
    void* list = D_002913B0.Unknown08;
    for (int i = 0; i < Header->NumEntries; i++) {
        D_002913B0.func_001C5048(Entries[i].Unknown04, 1);
        tUnknown1EBB68* entry = &Entries[i];
        if (entry->Flags & 1) {
            unsigned long* tail = reinterpret_cast<unsigned long*>(entry->Unknown10);
            tail[1] = first;
            tail[0] = 0;
            unsigned long* start = D_002913B0.VifPtr;
            D_002913B0.VifPtr = start + 4;
            start[1] = 0;
            start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown0C)) << 32 | 0x50000000;
            static_cast<cPS2DrawStateMan*>(list)->func_001D39E8(start, start + 2, 0);
        }
        entry = &Entries[i];
        if (entry->Flags & 2) {
            unsigned long* tail = reinterpret_cast<unsigned long*>(entry->Unknown18);
            tail[1] = second;
            tail[0] = 0;
            unsigned long* start = D_002913B0.VifPtr;
            D_002913B0.VifPtr = start + 4;
            start[1] = 0;
            start[0] = static_cast<unsigned long>(static_cast<unsigned int>(entry->Unknown14)) << 32 | 0x50000000;
            static_cast<cPS2DrawStateMan*>(list)->func_001D39E8(start, start + 2, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001EB0E0", func_001EBF28__14tUnknown1EBC68PCf);
#ifdef SKIP_ASM
// 92%: the same steps; retail keeps the vertex loops' pointer and count in other registers
void tUnknown1EBC68::func_001EBF28(const float* pscale)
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
        entries[i].func_001EBB68(reinterpret_cast<int>(Base), scale);
    }
    for (int j = 0; j < Header->NumPositions; j++) {
        float* position = reinterpret_cast<float*>(Positions + j * 0x20 + 0x14);
        position[0] *= scale;
        position[1] *= scale;
        position[2] *= scale;
    }
    float* normal = reinterpret_cast<float*>(Normals);
    for (int k = 0; k < Header->NumNormals; k++) {
        normal[0] *= scale;
        normal[1] *= scale;
        normal[2] *= scale;
        normal += 4;
    }
}
#endif
