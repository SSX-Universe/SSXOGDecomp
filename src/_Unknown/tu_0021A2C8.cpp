#include "common.h"

// All that is left of this file is its static initialiser, which builds the file's copy of the three colours of
// ui/overlaycolours.h, as the five files at 0x0019CA90-0x0019CC48 do. Three such files sit in a row between
// bx/asyncbigfile and the model loader at 0x0021A378 (this is the second); SSX Tricky has nothing there. No C++:
// the function is named after the file's first global, which isn't known.
// With ui/overlaycolours.h included the compiled initialiser has retail's instructions; only the name differs.
INCLUDE_ASM("_Unknown/tu_0021A2C8", func_0021A2C8);
