#include "common.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "sound/asyncsys.h"
#endif

// All that is left of this file is its static initialiser, which builds the file's copy of the three colours of
// ui/overlaycolours.h (the same code as object/counternode's). Five such files sit in a row between path/pathsys
// and the animated-object nodes (0x0019CA90-0x0019CC48); SSX Tricky has nothing there. No C++: the function is
// named after the file's first global, which isn't known.
INCLUDE_ASM("_Unknown/tu_0019CAE8", func_0019CAE8);
// compiled as: _GLOBAL_$I$*
