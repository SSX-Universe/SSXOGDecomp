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

// The animation mixer at 0x20 of the player (_Unknown/tu_001493F0).
class cUnknown148998 {
public:
    void func_00148760(float value);
};
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010E6D8);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010EE48);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010F278);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010F4D8);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010FC30);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010FE48);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_001100D8__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Counts the changes of a direction: more the further the new one is from the old.
void cBoarder::func_001100D8(const t4Vector& direction)
{
    float dot = direction * Unknown2F0;
    Unknown2E4 += dot > 0.0f ? 1.0f - dot : 1.0f;
    Unknown2F0 = direction;
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110148);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110940);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110CB0);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110E58__8cBoarder);
#ifdef SKIP_ASM
// Moves the spheres to the pose and the broad phase box to the spheres.
void cBoarder::func_00110E58()
{
    Unknown470.Update();
    Unknown470.GetBoundBox(*reinterpret_cast<tBoundBox*>(Unknown6E0));
    D_002852F8.getGame()->Unknown30->func_001324E0(&Unknown700);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110EA8__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Moves the spheres and the box by an offset.
void cBoarder::func_00110EA8(const t4Vector& offset)
{
    ASSERT(offset.w() == 0.0f);
    t4Vector move = offset;
    if (Unknown424 == 2) {
        float dot = offset * Unknown2A0;
        if (dot < 0.0f) {
            move = offset + dot * Unknown2A0;
        }
    }
    Unknown470.ApplyOffset(offset);
    reinterpret_cast<t4Vector*>(Unknown6E0)[0] += offset;
    reinterpret_cast<t4Vector*>(Unknown6E0)[1] += offset;
    D_002852F8.getGame()->Unknown30->func_001324E0(&Unknown700);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110FB0);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00111098__15cBroadPhasePairP14cBroadPhaseBox);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_001110B8__14cUnknown151980f);
#ifdef SKIP_ASM
// Descriptive name of the class from the animation code.
void cUnknown151980::func_001110B8(float value)
{
    reinterpret_cast<cUnknown148998*>(Unknown20)->func_00148760(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", __ml__FRC8t4Vectorf);
