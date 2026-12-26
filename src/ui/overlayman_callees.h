// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef UI_OVERLAYMAN_CALLEES_H
#define UI_OVERLAYMAN_CALLEES_H

// Unnamed functions of the game's own code that the overlays call (the text helpers work on the 16-bit
// strings of the locale tables).
#include "ai/trickname.h"
#include "bx/appman.h"
#include "main/gametable.h"
#include "render/2drender.h"

class cTextTable;

class cScreenOverlay;
class cLessonMan;
class cGame;
class cBXAudio;

// Speech of the results and selection screens (_Unknown/tu_002307F0).

tVenue drawSlotList(int index); // entries of three tables, -1 when out of range

class cFont;
class t4Vector;

const unsigned short* func_002C5160(cTextTable* table, int id); // the text of a string id
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string, returns dest
// Descriptive name: appText. The text of a string id from the application's table.
inline const unsigned short* appText(int id)
{
    return func_002C5160(static_cast<cTextTable*>(gpApplication->TextTable), id);
}
unsigned short* widenText(unsigned short* out, const char* text); // widens a string

#endif /* UI_OVERLAYMAN_CALLEES_H */
