// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// object/counternode compiles. Checked against this game: object/counternode's static initialiser (0x122B88)
// builds these three colours with the same values.
// Descriptive file name (the real one isn't known).
#ifndef UI_OVERLAYCOLOURS_H
#define UI_OVERLAYCOLOURS_H

#include "render/graphicstypes.h"

// Three colours that every file including this header gets its own copy of. The "= tRGB(...)" form matters:
// written as "OverlayRed(...)" the zeros are loaded into a register first, which the retail code doesn't do.
static tRGB OverlayRed = tRGB(1.0f, 0.0758f, 0.002f); // descriptive names
static tRGB OverlayOrange = tRGB(1.0f, 0.4746f, 0.0f);
static tRGB OverlayYellow = tRGB(1.0f, 0.9645f, 0.0f);

#endif /* UI_OVERLAYCOLOURS_H */
