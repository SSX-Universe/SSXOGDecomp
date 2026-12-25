#include "common.h"

#ifdef SKIP_ASM
// The string tables (SSX Tricky's locale.cpp). This game reads the header's fields directly, without Tricky's
// byte-by-byte reads.
struct LOCALE_HEADER {
    /* 0x00 */ int id;
    /* 0x04 */ int chunksize; // the offset of the id index, if there is one
    /* 0x08 */ int flags;     // bit 0: ids go through the index
    /* 0x0C */ unsigned short languagecount;
    /* 0x0E */ unsigned short languageid; // the current language
    /* 0x10 */ int LanguageOffsets[1];
};

struct LOCALE_LANGUAGE {
    /* 0x00 */ int id;
    /* 0x04 */ int chunksize;
    /* 0x08 */ int flags;
    /* 0x0C */ int stringcount;
    /* 0x10 */ int StringOffsets[1];
};

// The index: 4-byte entries after a 0x10-byte header, sorted by id.
struct LOCALE_INDEX {
    /* 0x00 */ int id;
    /* 0x04 */ int chunksize;
    /* 0x08 */ int stringcount;
    /* 0x0C */ int flags;
};

class cUnknownTextTable;

extern "C" {
void* func_002599D8(const void* key, const void* base, int count, int size,
                    int (*compare)(const void*, const void*)); // bsearch
int LOCALE_compareid(const unsigned short* key, const unsigned short* entry);
int LOCALE_findindex(unsigned short key, const LOCALE_INDEX* index);
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_getstate);
#ifdef SKIP_ASM
extern "C" int LOCALE_getstate(const void* data, unsigned int state)
{
    const LOCALE_HEADER* header = static_cast<const LOCALE_HEADER*>(data);

    switch (state) {
    case 0:
        return header->languageid;
    case 1:
        return header->languagecount;
    case 2: {
        // only the low byte of the language's offset is read
        unsigned char offset =
            *reinterpret_cast<const unsigned char*>(&header->LanguageOffsets[header->languageid]);
        return reinterpret_cast<const LOCALE_LANGUAGE*>(static_cast<const char*>(data) + offset)->stringcount;
    }
    case 3:
        return header->flags & 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_setstate);
#ifdef SKIP_ASM
extern "C" void LOCALE_setstate(LOCALE_HEADER* header, int state, int value)
{
    if (state == 0) {
        header->languageid = value;
    }
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_compareid);
#ifdef SKIP_ASM
// bsearch's comparator for the index.
extern "C" int LOCALE_compareid(const unsigned short* key, const unsigned short* entry)
{
    return *key - *entry;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_findindex);
#ifdef SKIP_ASM
// The string number of an id in a file's index, or -1.
extern "C" int LOCALE_findindex(unsigned short key, const LOCALE_INDEX* index)
{
    const void* found =
        func_002599D8(&key, index + 1, index->stringcount, 4,
                      reinterpret_cast<int (*)(const void*, const void*)>(LOCALE_compareid));
    if (found) {
        return static_cast<const unsigned short*>(found)[1];
    }
    return -1;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_getstr__FP17cUnknownTextTablei);
#ifdef SKIP_ASM
// 96.5%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// The string of an id in the current language, or 0 when it is out of range.
const unsigned short* LOCALE_getstr(cUnknownTextTable* table, int id)
{
    const char* data = reinterpret_cast<const char*>(table);
    const LOCALE_HEADER* header = reinterpret_cast<const LOCALE_HEADER*>(table);

    if (header->flags & 1) {
        id = LOCALE_findindex(id, reinterpret_cast<const LOCALE_INDEX*>(data + header->chunksize));
    }
    const LOCALE_LANGUAGE* language =
        reinterpret_cast<const LOCALE_LANGUAGE*>(data + header->LanguageOffsets[header->languageid]);
    if (id >= 0 && id < language->stringcount) {
        language = reinterpret_cast<const LOCALE_LANGUAGE*>(reinterpret_cast<const char*>(language)
                                                            + language->StringOffsets[id]);
    } else {
        language = 0;
    }
    return reinterpret_cast<const unsigned short*>(language);
}
#endif
