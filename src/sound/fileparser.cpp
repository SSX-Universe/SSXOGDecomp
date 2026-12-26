#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "stdio.h"
#include "string.h"
#include "sound/fileparser.h"

INCLUDE_ASM("sound/fileparser", __10FileParserPCci);
#ifdef SKIP_ASM
// Loads the file; a missing one reads as empty.
FileParser::FileParser(const char* Filename, int MemType)
{
    mStart = 0;
    mCursor = 0;
    mSize = FILE_size(Filename);
    if (mSize) {
        mStart = new ("ConfigFile", MemType) char[mSize + 1];
        FILE_loadat(Filename, mStart, mSize + 1);
        mCursor = mStart;
        mStart[mSize] = 0;
    }
}
#endif

INCLUDE_ASM("sound/fileparser", _$_10FileParser);
#ifdef SKIP_ASM
FileParser::~FileParser()
{
    delete mStart;
}
#endif

INCLUDE_ASM("sound/fileparser", GetChar__10FileParser);
#ifdef SKIP_ASM
// The next character.
char FileParser::GetChar()
{
    return *mCursor++;
}
#endif

INCLUDE_ASM("sound/fileparser", SkipSpace__10FileParser);
#ifdef SKIP_ASM
// Skips spaces, line ends and comments ("#" or ";" to the end of the line); true at the end of the file or at a
// "[" (a section). Tricky's has the comment test in a function of its own (SkipComment).
bool FileParser::SkipSpace()
{
    while (*mCursor) {
        if (*mCursor == '#' || *mCursor == ';') {
            if (FindEOL()) {
                return true;
            }
        }
        char c = *mCursor;
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            bool section = false;
            if (c == '[') {
                section = true;
            }
            return section;
        }
        GetChar();
    }
    return true;
}
#endif

INCLUDE_ASM("sound/fileparser", SkipSectionNames__10FileParser);
#ifdef SKIP_ASM
// Skips the names that follow the first: one block of settings can belong to several sections. True if nothing comes
// after them.
bool FileParser::SkipSectionNames()
{
    SkipSpace();
    while (*mCursor == '[') {
        FindNextSection();
        SkipSpace();
    }
    return IsEOF();
}
#endif

INCLUDE_ASM("sound/fileparser", FindEOL__10FileParser);
#ifdef SKIP_ASM
// Moves to the end of the line; true if the file ended first.
int FileParser::FindEOL()
{
    while (*mCursor) {
        char c = *mCursor;
        if (c == '\r' || c == '\n') {
            return 0;
        }
        GetChar();
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/fileparser", FindNextSection__10FileParser);
#ifdef SKIP_ASM
// Moves past the next "[name]" and returns the name (in mKey), or 0.
char* FileParser::FindNextSection()
{
    while (*mCursor) {
        if (GetChar() == '[') {
            int i = 0;
            while (*mCursor != ']') {
                mKey[i++] = GetChar();
            }
            if (!ExpectToken("]")) {
                mKey[i] = 0;
                return mKey;
            }
            break;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/fileparser", FindSection__10FileParserPCc);
#ifdef SKIP_ASM
// Moves past the "[name]" of the section, from here on.
bool FileParser::FindSection(const char* Section)
{
    char* section;
    while (*mCursor && (section = FindNextSection()) != 0) {
        if (stricmp_(section, Section) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", FindPartialSection__10FileParserPCc);
#ifdef SKIP_ASM
// The same for a section whose name holds the given one, or is held by it.
bool FileParser::FindPartialSection(const char* name)
{
    char* section;
    while (*mCursor && (section = FindNextSection()) != 0) {
        if (libc__strstr(name, section) || libc__strstr(section, name)) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", GetString__10FileParser);
#ifdef SKIP_ASM
// Reads a text in quotes into mKey.
char* FileParser::GetString()
{
    int i = 0;
    SkipSpace();
    ExpectToken("\"");
    while (*mCursor != '"') {
        mKey[i++] = GetChar();
    }
    ExpectToken("\"");
    mKey[i] = 0;
    return mKey;
}
#endif

INCLUDE_ASM("sound/fileparser", GetName__10FileParser);
#ifdef SKIP_ASM
// Reads the next word (up to a space, tab or line end) into mKey.
char* FileParser::GetName()
{
    int i = 0;
    SkipSpace();
    while (*mCursor != 0 && *mCursor != ' ' && *mCursor != '\t' && *mCursor != '\n' && *mCursor != '\r') {
        mKey[i++] = GetChar();
    }
    mKey[i] = 0;
    return mKey;
}
#endif

INCLUDE_ASM("sound/fileparser", GetFloat__10FileParser);
#ifdef SKIP_ASM
// Reads a number.
float FileParser::GetFloat()
{
    float value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%f", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/fileparser", GetInt__10FileParser);
#ifdef SKIP_ASM
// Reads a whole number.
int FileParser::GetInt()
{
    int value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%d", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/fileparser", ExpectToken__10FileParserPCc);
#ifdef SKIP_ASM
// Skips the given text; not 0 if something else is there.
int FileParser::ExpectToken(const char* Token)
{
    int i;
    SkipSpace();
    for (i = 0; *mCursor && Token[i]; i++) {
        if (GetChar() != Token[i]) {
            return 1;
        }
    }
    return Token[i];
}
#endif

INCLUDE_ASM("sound/fileparser", IsEOF__10FileParser);
#ifdef SKIP_ASM
// At the end of the file, or (after any space) of the section.
bool FileParser::IsEOF()
{
    if (mCursor - mStart >= mSize) {
        return true;
    }
    SkipSpace();
    char c = *mCursor;
    return c == 0 || c == '[';
}
#endif

INCLUDE_ASM("sound/fileparser", AssignString__10FileParserPCcPc);
#ifdef SKIP_ASM
// If the word just read is ID, reads = and a text into Dest. True if it did.
bool FileParser::AssignString(const char* ID, char* Dest)
{
    if (stricmp_(mKey, ID) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    char* value = GetString();
    if (value) {
        libc__strcpy_newlib_(Dest, value);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", AssignFloat__10FileParserPCcPf);
#ifdef SKIP_ASM
// The same as AssignString for a number.
bool FileParser::AssignFloat(const char* key, float* out)
{
    if (stricmp_(mKey, key) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    *out = GetFloat();
    return true;
}
#endif

INCLUDE_ASM("sound/fileparser", AssignInt__10FileParserPCcPi);
#ifdef SKIP_ASM
// The same as AssignString for a whole number.
bool FileParser::AssignInt(const char* ID, int* Dest)
{
    if (stricmp_(mKey, ID) != 0) {
        return false;
    }
    if (ExpectToken("=") == 0) {
        *Dest = GetInt();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", fileParserFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls it:
// the destructor calls __builtin_delete.
void fileParserFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
