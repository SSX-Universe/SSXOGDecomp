#include "common.h"

// The start of SSX Tricky's _Unknown/tu_00257DC0 in this game (not written yet): the settings function of
// cAIUnknown28 (0x21BE10, 0x838 bytes against Tricky's 0x1268) and its empty neighbour, then four of the world
// intersection functions, of which only the last is paired with Tricky (func_0025A160, the rider's lighting from
// the terrain under it). intersect/aifwddiff follows at 0x21DB38, where Tricky's unit goes on, so this game cuts
// these files differently; the first two functions are probably a file of their own, as their counterparts for
// cAIUnknown24 at 0x21AA98 are.

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021BE10);

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021C648);

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021C650);

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021C970);

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021D2D0);

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021D410__FP17cObjUnknown346488PC6t4vectP20tBoarderRenderVectorT2T2);
