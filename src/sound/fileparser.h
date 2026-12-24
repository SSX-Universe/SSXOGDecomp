// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// sound/fileparser compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef SOUND_FILEPARSER_H
#define SOUND_FILEPARSER_H

#include "common.h"

// A reader for the sound .INF files (SSX 3's PSP name; cMusicSys reads data/config/music.inf with it). Tricky's has a
// 0x800-byte key buffer where the PSP's has 0x804. Its methods are in sound/fileparser.cpp
// (SSX 3's file).
// This game (SSX 2000) has no SkipComment: SkipSpace holds the comment test.
class FileParser {
public:
    FileParser(const char* Filename, int MemType); // loads the whole file
    ~FileParser();
    bool FindSection(const char* Section);
    char* GetName();
    char* FindNextSection();
    bool FindPartialSection(const char* name);
    bool SkipSectionNames();
    bool IsEOF();
    bool AssignString(const char* ID, char* Dest);
    bool AssignFloat(const char* key, float* out);
    bool AssignInt(const char* ID, int* Dest);
    int ExpectToken(const char* Token);
    char* GetString();
    int GetInt();
    float GetFloat();
    char GetChar();
    bool SkipSpace();
    int FindEOL();
    void rewind() { mCursor = mStart; } // back to the start of the file (SSX 3's name)

    /* 0x000 */ int mSize; // the file's length
    /* 0x004 */ char* mStart;
    /* 0x008 */ char* mCursor;
    /* 0x00C */ char mKey[0x800]; // the current key
};

#endif /* SOUND_FILEPARSER_H */
