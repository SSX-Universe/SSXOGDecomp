// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24) and changed to this
// game's code: no null check in the lookups, the record table is at the start of the header, and there is no
// kind argument to the "data after" lookup. Descriptive file name (the real one isn't known).
#ifndef UNKNOWN_TU_00160688_H
#define UNKNOWN_TU_00160688_H

// The camera files (.cml): records of several kinds, found by their names. The places in a file are offsets
// from its start, -1 for none. Descriptive names, the types and their members.
struct tCamFileHeader {
    /* 0x00 */ int First[6]; // the first record of each kind
    /* 0x18 */ int Root;     // of the tree of suffixes
};

// What stands in front of a record's data.
struct tCamFileRecord {
    /* 0x00 */ int Next;           // of the same kind
    /* 0x04 */ int NextWithSuffix; // with the same suffix
    /* 0x08 */ int Data;
    /* 0x0C */ int Hash;
    /* 0x10 */ char Name[16];
};

// A node of the tree of suffixes.
struct tCamFileNode {
    /* 0x00 */ int Left;
    /* 0x04 */ int Right;
    /* 0x08 */ int First; // the first record with it
    /* 0x0C */ int Hash;  // of Name
    /* 0x10 */ char Name[16];
};

int func_00160688(const char* name, int length); // the hash of a name; length 0: all of it
void* func_001606D8(void** file, int offset);
int func_001606E8(void** file, int offset, const char* name, int hash); // the node with this name
int func_001607B8(void** file, const char* name);
void* func_00160828(void** file, const char* name, int kind); // the data of a record
void* func_001608F0(void** file, const char* name, const char* suffix, int kind); // the same with a suffix
void* func_001609C8(void** file, int kind); // the data of the kind's first record
void* func_00160A20(void** file, void* data, int kind); // the data after it
extern "C" void func_00160A70(void** file, const char* name); // loads a file
extern "C" void* func_00160AA0(void* self, const char* name, void** file, void** fallback, int kind);
extern "C" void* func_00160B08(void* self, const char* name, const char* suffix, void** file, void** fallback, int kind);

#endif /* UNKNOWN_TU_00160688_H */
