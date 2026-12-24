// Descriptive file name (the real one isn't known). Written for this game: the static initialisers of
// _Unknown/tu_0019AA08 (0x19B3D0) and replay/replay (0x19A598) build these after the three colours of
// ui/overlaycolours.h. SSX Tricky has no counterpart.
#ifndef UI_OVERLAYTEXTCOLOURS_H
#define UI_OVERLAYTEXTCOLOURS_H

#include "render/bxps2tex.h"
#include "ui/overlaycolours.h"

// Colours that every file including this header gets its own copy of (descriptive names): two whites and four
// translucent ones. The copies' order in .bss is the reverse of their declaration.
static tARGB OverlayWhite = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
static tARGB OverlayWhite2 = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
static tARGB OverlayTranslucent[4] = {
    tARGB(0.8f, 158.0f / 255.0f, 0.0f, 0.0f),
    tARGB(0.8f, 158.0f / 255.0f, 158.0f / 255.0f, 0.0f),
    tARGB(0.8f, 0.0f, 158.0f / 255.0f, 0.0f),
    tARGB(0.8f, 158.0f / 255.0f, 0.0f, 158.0f / 255.0f),
};

#endif /* UI_OVERLAYTEXTCOLOURS_H */
