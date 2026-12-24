#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "_Unknown/tu_00160688.h"
#include "filesys.h"
#include "camera/camera.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_00160688__FPCci);
#ifdef SKIP_ASM
int func_00160688(const char* name, int length)
{
    int left = length ? length : -1;
    int hash = 0;
    int letter = *name;
    while (letter && left) {
        hash = (hash << 23) ^ (hash >> 7) ^ letter;
        letter = *++name;
        left--;
    }
    return hash;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_001606D8__FPPvi);
#ifdef SKIP_ASM
void* func_001606D8(void** file, int offset)
{
    return static_cast<char*>(*file) + offset;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_001606E8__FPPviPCci);
#ifdef SKIP_ASM
int func_001606E8(void** file, int offset, const char* name, int hash)
{
    tCamFileNode* node = static_cast<tCamFileNode*>(func_001606D8(file, offset));
    if (node->Left != -1) {
        int found = func_001606E8(file, node->Left, name, hash);
        if (found != -1) {
            return found;
        }
    }
    if (node->Right != -1) {
        int found = func_001606E8(file, node->Right, name, hash);
        if (found != -1) {
            return found;
        }
    }
    if (node->Hash == hash && libc__strcmp(node->Name, name) == 0) {
        return offset;
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_001607B8__FPPvPCc);
#ifdef SKIP_ASM
int func_001607B8(void** file, const char* name)
{
    int root = static_cast<tCamFileHeader*>(*file)->Root;
    if (root != -1) {
        return func_001606E8(file, root, name, func_00160688(name, 0));
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_00160828__FPPvPCci);
#ifdef SKIP_ASM
void* func_00160828(void** file, const char* name, int kind)
{
    int offset = static_cast<tCamFileHeader*>(*file)->First[kind];
    if (offset != -1) {
        int hash = func_00160688(name, 0);
        do {
            tCamFileRecord* record = static_cast<tCamFileRecord*>(func_001606D8(file, offset));
            if (record->Hash == hash && libc__strcmp(record->Name, name) == 0) {
                return func_001606D8(file, record->Data);
            }
            offset = record->Next;
        } while (offset != -1);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_001608F0__FPPvPCcT1i);
#ifdef SKIP_ASM
void* func_001608F0(void** file, const char* name, const char* suffix, int kind)
{
    int offset = func_001607B8(file, suffix);
    if (offset != -1) {
        offset = static_cast<tCamFileNode*>(func_001606D8(file, offset))->First;
        if (offset != -1) {
            int hash = func_00160688(name, 0);
            do {
                tCamFileRecord* record = static_cast<tCamFileRecord*>(func_001606D8(file, offset));
                if (record->Hash == hash && libc__strcmp(record->Name, name) == 0) {
                    return func_001606D8(file, record->Data);
                }
                offset = record->NextWithSuffix;
            } while (offset != -1);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_001609C8__FPPvi);
#ifdef SKIP_ASM
void* func_001609C8(void** file, int kind)
{
    int offset = static_cast<tCamFileHeader*>(*file)->First[kind];
    if (offset != -1) {
        return func_001606D8(file, static_cast<tCamFileRecord*>(func_001606D8(file, offset))->Data);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_00160A20__FPPvPvi);
#ifdef SKIP_ASM
void* func_00160A20(void** file, void* data, int kind)
{
    int offset = static_cast<tCamFileRecord*>(data)[-1].Next;
    if (offset != -1) {
        return func_001606D8(file, static_cast<tCamFileRecord*>(func_001606D8(file, offset))->Data);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_00160A70);
#ifdef SKIP_ASM
extern "C" void func_00160A70(void** file, const char* name)
{
    *file = REAL__loadfileadr_(name, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_00160AA0__14cOfflineObjectPCcPPvT2i);
#ifdef SKIP_ASM
void* cOfflineObject::func_00160AA0(const char* name, void** file, void** fallback, int kind)
{
    void* data = 0;
    if (file) {
        data = func_00160828(file, name, kind);
    }
    if (!data && fallback) {
        data = func_00160828(fallback, name, kind);
    }
    return data;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", func_00160B08__14cOfflineObjectPCcT1PPvT3i);
#ifdef SKIP_ASM
void* cOfflineObject::func_00160B08(const char* name, const char* suffix, void** file, void** fallback, int kind)
{
    void* data = 0;
    if (file) {
        data = func_001608F0(file, name, suffix, kind);
    }
    if (!data && fallback) {
        data = func_001608F0(fallback, name, suffix, kind);
    }
    if (!data) {
        data = func_00160AA0(name, file, fallback, kind);
    }
    return data;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160688", _GLOBAL_$I$func_00160688__FPCci);
