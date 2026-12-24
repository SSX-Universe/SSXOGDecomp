#include "common.h"
#include "filesys.h"
#include "render/font.h"

// cFont's constructors, loader and purge (SSX Tricky's _Unknown/tu_0019C788); the rest of the class is render/font,
// which follows.

INCLUDE_ASM("_Unknown/tu_001A03B0", __5cFont);
#ifdef SKIP_ASM
cFont::cFont()
{
    TextureID = -1;
    Glyphs = 0;
    ScaleY = ScaleX = 1.0f;
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A03B0", __5cFontPCci);
#ifdef SKIP_ASM
cFont::cFont(const char* fileName, int memFlags)
{
    Glyphs = 0;
    TextureID = -1;
    loadFont(fileName, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001A03B0", _$_5cFont);
#ifdef SKIP_ASM
cFont::~cFont()
{
    purge();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A03B0", loadFont__5cFontPCci);
#ifdef SKIP_ASM
void cFont::loadFont(const char* fileName, int memFlags)
{
    Unknown00 = memFlags;
    char* data = static_cast<char*>(REAL__loadfileadr_(fileName, memFlags ? 0 : 0x10));
    linkFont(data, 0, 0);
    delete[] data;
    ScaleY = ScaleX = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A03B0", purge__5cFont);
#ifdef SKIP_ASM
void cFont::purge()
{
    delete[] Glyphs;
    Glyphs = 0;
    NumGlyphs = 0;
}
#endif
