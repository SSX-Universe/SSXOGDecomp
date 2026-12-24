#include "common.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

// All that is left of this file is its static initialiser, which builds the file's copy of the colours of
// ui/overlaycolours.h, as in the files at 0x0019CA90. No C++: the function is named after the file's first global,
// which isn't known.
INCLUDE_ASM("_Unknown/tu_00140A70", func_00140A70);
// compiled as: _GLOBAL_$I$*
