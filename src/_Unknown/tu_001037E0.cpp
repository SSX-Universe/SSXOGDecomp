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
#include "ui/overlaycolours.h"
#endif

#ifdef SKIP_ASM
// Descriptive name: the middle of the rider's spheres (cBoarderSphereTree's vector at 0x10).
static inline const t4Vector& getCentre(const cBoarder* rider)
{
    return *reinterpret_cast<const t4Vector*>(reinterpret_cast<const char*>(&rider->Unknown470) + 0x10);
}
// Descriptive name: the angle of the vector (x, y), from fATan.
static inline float arcTangent(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) {
            return y;
        }
        return 0.0f <= y ? 1.57079637f : -1.57079637f;
    }
    float angle = EA::Math::fATan(y / x);
    if (x < 0.0f) {
        if (0.0f < y) {
            angle += 3.1415927f;
        } else {
            angle -= 3.1415927f;
        }
    }
    return angle;
}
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
        ai.Unknown9C[i]->Unknown100 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", func_00103DF8);
#ifdef SKIP_ASM
// 98.3%: the same size; only the registers round rider j's slot and the two cases of a right angle differ.
// Works out, for each pair of riders, how far apart they are on the ground and the direction from each to the other.
extern "C" void func_00103DF8(cRaceHandler* handler, cAI& ai)
{
    for (int i = 0; i < ai.Unknown88; i++) {
        cBoarder* rider = ai.Boarders[i];
        t4Vector position = getCentre(rider);
        for (int j = i + 1; j < ai.Unknown88; j++) {
            cBoarder* rival = ai.Boarders[j];
            t4Vector other = getCentre(rival);
            t4Vector offset;
            offset = position - other;
            float x = offset.Vector.X;
            float y = offset.Vector.Y;
            float distance = EA::Math::fSqrt(x * x + y * y);
            rider->Slots[j].Unknown00 = distance;
            rival->Slots[i].Unknown00 = distance;
            float angle = arcTangent(offset.Vector.Y, offset.Vector.X);
            rider->Slots[j].Unknown04 = angle + 3.1415927f;
            rival->Slots[i].Unknown04 = angle;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001037E0", _GLOBAL_$I$OnUpdate__21cReplayEndRaceHandlerR3cAI);
