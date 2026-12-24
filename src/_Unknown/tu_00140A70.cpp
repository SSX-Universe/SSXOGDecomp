#include "common.h"

// All that is left of this file is its static initialiser, which builds the file's copy of the colours of
// ui/overlaycolours.h, as in the files at 0x0019CA90. No C++: the function is named after the file's first global,
// which isn't known.
// With ui/overlaycolours.h included the compiled initialiser has retail's instructions; only the name differs.
INCLUDE_ASM("_Unknown/tu_00140A70", func_00140A70);
