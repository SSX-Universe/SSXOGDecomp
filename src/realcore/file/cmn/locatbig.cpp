#include "common.h"

#ifdef SKIP_ASM
// Members of BIG archives.
extern int gUnusedEntrySize; // takes the sizes the calls below have no use for

extern "C" {
unsigned int func_0023B9EC(const void* data, int bytes); // getm
int libc__strlen__FPCc(const char* text);               // strlen
int stricmp_(const char* a, const char* b);
char* func_0025B910(const char* text, int ch);           // strchr
char* libc__strcpy_newlib_(char* dest, const char* src);
char* BIG_locateentryz(const void* data, const char* name, int index, int* offset, int* size);
int BIG_typeofheader(const void* data);
int BIG_sizeofheader(const void* data);
}
// Retail inlines BIG_typeofheader and BIG_sizeofheader into their callers.
inline int bigtype(const void* data)
{
    int type;

    if (func_0023B9EC(data, 2) == 0xC0FB) {
        type = 1;
    } else {
        type = func_0023B9EC(data, 4) == 0x42494746 ? 2 : 0;
    }
    return type;
}
inline int bigsize(const void* data)
{
    const char* header = static_cast<const char*>(data);
    int size = 0;

    switch (bigtype(data)) {
    case 1:
        size = func_0023B9EC(header + 2, 2) + 4;
        break;
    case 2:
        size = func_0023B9EC(header + 0xC, 4);
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentryz);
#ifdef SKIP_ASM
// 88.5%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Finds the member with this name (or, with a null name, this index) in a BIG header. Stores its offset and size
// and returns its name, or 0.
extern "C" char* BIG_locateentryz(const void* data, const char* name, int index, int* offset, int* size)
{
    const char* header = static_cast<const char*>(data);
    int i = 0;
    const char* end = header + bigsize(data);
    const char* entry;

    switch (bigtype(data)) {
    case 1:
        entry = header + 6;
        while (entry < end) {
            char* entryname = const_cast<char*>(entry) + 6;
            if ((name == 0 && i == index) || (name != 0 && stricmp_(entryname, name) == 0)) {
                if (offset != 0) {
                    *offset = func_0023B9EC(entry, 3);
                }
                if (size != 0) {
                    *size = func_0023B9EC(entry + 3, 3);
                }
                return entryname;
            }
            i++;
            entry = entry + libc__strlen__FPCc(entryname) + 7;
        }
        break;
    case 2:
        entry = header + 16;
        while (entry < end) {
            char* entryname = const_cast<char*>(entry) + 8;
            if ((name == 0 && i == index) || (name != 0 && stricmp_(entryname, name) == 0)) {
                if (offset != 0) {
                    *offset = func_0023B9EC(entry, 4);
                }
                if (size != 0) {
                    *size = func_0023B9EC(entry + 4, 4);
                }
                return entryname;
            }
            i++;
            entry = entry + libc__strlen__FPCc(entryname) + 9;
        }
        break;
    }
    if (offset != 0) {
        *offset = 0;
    }
    if (size != 0) {
        *size = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_count);
#ifdef SKIP_ASM
// 91.4%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Tried the type helper with the test reversed and with early returns: no better.
extern "C" int BIG_count(const void* data)
{
    const char* header = static_cast<const char*>(data);
    int count = 0;

    switch (bigtype(data)) {
    case 1:
        count = func_0023B9EC(header + 4, 2);
        break;
    case 2:
        count = func_0023B9EC(header + 8, 4);
        break;
    }
    return count;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_name);
#ifdef SKIP_ASM
// Copies the name of member number index into buffer.
extern "C" char* BIG_name(const void* data, int index, char* buffer)
{
    char* name = BIG_locateentryz(data, 0, index, 0, 0);

    if (name != 0) {
        libc__strcpy_newlib_(buffer, name);
        return buffer;
    }
    *buffer = 0;
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_pointer);
#ifdef SKIP_ASM
extern "C" void* BIG_pointer(const void* data, int index)
{
    int offset;

    if (BIG_locateentryz(data, 0, index, &offset, &gUnusedEntrySize) != 0) {
        return static_cast<char*>(const_cast<void*>(data)) + offset;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locate);
#ifdef SKIP_ASM
extern "C" void* BIG_locate(const void* data, const char* name)
{
    int offset = 0;

    if (name != 0) {
        BIG_locateentryz(data, name, 0, &offset, &gUnusedEntrySize);
    }
    return offset != 0 ? static_cast<char*>(const_cast<void*>(data)) + offset : 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateoffset);
#ifdef SKIP_ASM
extern "C" int BIG_locateoffset(const void* data, const char* name)
{
    int offset = 0;

    if (name != 0) {
        BIG_locateentryz(data, name, 0, &offset, &gUnusedEntrySize);
    }
    return offset;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locatemany);
#ifdef SKIP_ASM
// 91.2%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Stores the address of each member of a comma-separated list; the list is split while it's read.
extern "C" void BIG_locatemany(const void* data, char* names, void** addresses)
{
    char* comma;

    do {
        comma = func_0025B910(names, ',');
        if (comma != 0) {
            *comma = 0;
        }
        int offset = 0;
        if (names != 0) {
            BIG_locateentryz(data, names, 0, &offset, &gUnusedEntrySize);
        }
        *addresses++ = offset != 0 ? static_cast<char*>(const_cast<void*>(data)) + offset : 0;
        if (comma != 0) {
            *comma++ = ',';
            names = comma;
        }
    } while (comma != 0);
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentry);
#ifdef SKIP_ASM
extern "C" char* BIG_locateentry(const void* data, const char* name, int index, int* offset, int* size)
{
    return BIG_locateentryz(data, name, index, offset, size);
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_typeofheader);
#ifdef SKIP_ASM
// 80.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// The header type: 1 for the 16-bit-count format, 2 for "BIGF", or 0.
extern "C" int BIG_typeofheader(const void* data)
{
    return bigtype(data);
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_sizeofheader);
#ifdef SKIP_ASM
// 91.4%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int BIG_sizeofheader(const void* data)
{
    return bigsize(data);
}
#endif

#ifdef SKIP_ASM
int gUnusedEntrySize = 0;
#endif
