#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "sound/asyncsys.h"
#endif

// All that is left of this file is its static initialiser, which builds the file's copy of the three colours of
// ui/overlaycolours.h. The empty function before it is the file's first, which the initialiser is named after.

INCLUDE_ASM("_Unknown/tu_00160180", func_00160180);
#ifdef SKIP_ASM
extern "C" void func_00160180()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00160180", _GLOBAL_$I$func_00160180);
