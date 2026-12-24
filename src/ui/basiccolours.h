// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829f, 2026-12-25). Layouts, offsets and
// placeholder names (func_<addr>, D_<addr>, tu_<addr>, Unknown<addr>) are Tricky's: only what a matching function
// of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
#ifndef UI_BASICCOLOURS_H
#define UI_BASICCOLOURS_H

#include "render/ps2graphicsman.h"

// Four colours that several files' static initialisers build, each file with its own copy. The header is inferred: the
// same four also stand alone in some units, without ui/overlaycolours.h. Include only under SKIP_ASM. The copies' order
// in .bss is the reverse of their declaration.
static tRGB Magenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names
static tRGB Purple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB Blue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB Navy = tRGB(0.0f, 0.0f, 0.5f);

#endif /* UI_BASICCOLOURS_H */
