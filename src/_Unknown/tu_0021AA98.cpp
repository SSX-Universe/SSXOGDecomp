#include "common.h"
#include "main/game.h"

// The first two functions of SSX Tricky's _Unknown/tu_00256188. In this game they are a file of their own: six
// functions of another class (0x21B428-0x21B5A8) stand between them and the VU0 patch object.

// Not written yet: it fills in the settings as Tricky's func_00256188 does, with this game's values (0x988 bytes
// against Tricky's 0x1428).
INCLUDE_ASM("_Unknown/tu_0021AA98", func_0021AA98__12cAIUnknown24);

INCLUDE_ASM("_Unknown/tu_0021AA98", func_0021B420__12cAIUnknown24);
#ifdef SKIP_ASM
void cAIUnknown24::func_0021B420()
{
}
#endif
