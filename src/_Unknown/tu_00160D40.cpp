#include "common.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "sound/asyncsys.h"
#endif

// All that is left of this file is its static initialiser, which builds the file's copy of the three colours of
// ui/overlaycolours.h. No C++: the function is named after the file's first global, which isn't known.

INCLUDE_ASM("_Unknown/tu_00160D40", func_00160D40);
// compiled as: _GLOBAL_$I$*
