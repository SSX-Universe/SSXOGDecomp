#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/riderplayer.h"
#include "bx/appman.h"
#include "main/game.h"
#include "sound/bxaudio.h"
#include "object/broadphasebox.h"
#include "intersect/worldboarder.h"
#include "ai/computer.h"
#include "bxassert.h"
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", OnUpdate__21cReplayEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cReplayEndRaceHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", OnGainState__21cReplayEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cReplayEndRaceHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", func_001037F0);

INCLUDE_ASM("_Unknown/tu_001037E0", func_00103DB8__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00103DB8(cAI& ai)
{
    for (int i = 0; i < ai.Unknown80; i++) {
        static_cast<cBoarder*>(ai.Unknown9C[i])->Unknown10C = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", func_00103DF8);

INCLUDE_ASM("_Unknown/tu_001037E0", func_00103FC0);
