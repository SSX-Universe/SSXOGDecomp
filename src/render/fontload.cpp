#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "render/font.h"

// cFont's constructors, loader and purge (SSX Tricky's _Unknown/tu_0019C788); the rest of the class is render/font,
// which follows.

INCLUDE_ASM("render/fontload", __5cFont);
#ifdef SKIP_ASM
cFont::cFont()
{
    TextureID = -1;
    Glyphs = 0;
    ScaleY = ScaleX = 1.0f;
    MemFlags = 0;
}
#endif

INCLUDE_ASM("render/fontload", __5cFontPCci);
#ifdef SKIP_ASM
cFont::cFont(const char* fileName, int memFlags)
{
    Glyphs = 0;
    TextureID = -1;
    loadFont(fileName, 0);
}
#endif

INCLUDE_ASM("render/fontload", _$_5cFont);
#ifdef SKIP_ASM
cFont::~cFont()
{
    purge();
}
#endif

INCLUDE_ASM("render/fontload", loadFont__5cFontPCci);
#ifdef SKIP_ASM
// Loads a font's file, takes what it needs out of it and frees the file again.
void cFont::loadFont(const char* fileName, int memFlags)
{
    MemFlags = memFlags;
    char* data = static_cast<char*>(REAL__loadfileadr_(fileName, memFlags ? 0 : MEMF_FROMTOP));
    linkFont(data, 0, 0);
    delete[] data;
    ScaleY = ScaleX = 1.0f;
}
#endif

INCLUDE_ASM("render/fontload", purge__5cFont);
#ifdef SKIP_ASM
void cFont::purge()
{
    delete[] Glyphs;
    Glyphs = 0;
    NumGlyphs = 0;
}
#endif
