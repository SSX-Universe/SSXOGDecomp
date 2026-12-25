#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "stdio.h"
#include "string.h"
#include "realmem.h"

// A record of the venue table at 0x27E140 (0x18 bytes here; SSX Tricky's has 0x1C).
struct tUnknown27E140 {
    /* 0x00 */ int Unknown00; // the id the list finds the model by
    /* 0x04 */ char Unknown04[0xC];
    /* 0x10 */ const char* Unknown10; // the name
    /* 0x14 */ const char* Unknown14; // the model's file name
};
extern tUnknown27E140 gVenueRecords[];
extern "C" int func_0025B630(char* out, const char* format, ...); // sprintf
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", __14cModelNameList);
#ifdef SKIP_ASM
cModelNameList::cModelNameList()
{
    func_0018AD90();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", _$_14cModelNameList);
#ifdef SKIP_ASM
cModelNameList::~cModelNameList()
{
    func_0018AD90();
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", fill__14cModelNameList);
#ifdef SKIP_ASM
// Fills the list with the models of the first eleven records of the venue table.
int cModelNameList::fill()
{
    Unknown000 = 0;
    for (int i = 0; i < 11; i++) {
        libc__strcpy_newlib_(Unknown004[Unknown000].Name, gVenueRecords[i].Unknown10);
        func_0025B630(Unknown004[Unknown000].Path, "data/models/%s.big", gVenueRecords[i].Unknown14);
        Unknown004[Unknown000].Unknown80 = gVenueRecords[i].Unknown00;
        Unknown000++;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", func_0018AD90__14cModelNameList);
#ifdef SKIP_ASM
// Empties the list.
void cModelNameList::func_0018AD90()
{
    Unknown000 = 0;
    Unknown634 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", getModelEntryName__FP14cModelNameListi);
#ifdef SKIP_ASM
const char* getModelEntryName(cModelNameList* list, int index)
{
    ASSERT(index >= 0 && index < list->Unknown000);
    return list->Unknown004[index].Name;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", getPath__14cModelNameListi);
#ifdef SKIP_ASM
char* cModelNameList::getPath(int index)
{
    ASSERT(index >= 0 && index < Unknown000);
    return Unknown004[index].Path;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", findName__14cModelNameListPCc);
#ifdef SKIP_ASM
// The index of the entry with this name, or the number of entries when there is none.
int cModelNameList::findName(const char* name)
{
    int i = 0;
    ASSERT(name);
    while (i < Unknown000 && libc__strcmp(name, Unknown004[i].Name) != 0) {
        i++;
    }
    ASSERT(i < Unknown000);
    return i;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", findId__14cModelNameListi);
#ifdef SKIP_ASM
// The index of the entry with this id, or -1.
int cModelNameList::findId(int value)
{
    for (int i = 0; i < Unknown000; i++) {
        if (Unknown004[i].Unknown80 == value) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", func_0018AEA8__14cModelNameListi);
#ifdef SKIP_ASM
// The id of an entry, at most 11.
int cModelNameList::func_0018AEA8(int index)
{
    int id = Unknown004[index].Unknown80;
    if (id >= 12) {
        id = 11;
    }
    return id;
}
#endif

INCLUDE_ASM("_Unknown/tu_0018AC50", func_0018AEC8__FPv);
#ifdef SKIP_ASM
// The file's copy of the memory header's delete (see bx/bxobjnode.cpp).
void func_0018AEC8(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
