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
#include "math/quat.h"
#include "_Unknown/tu_00257DC0.h"
#include "ai/riderscore.h"

// What the rider keeps about a blow (boarder.cpp's copy goes to the handler).
struct tRiderFrame {
    t4vect Rows[3];
    float Unknown30;
};
// What this file reads of an object of the course, and of the node that moves it.
struct tUnitNode {
    char Unknown00[8];
    virtual int func_1();
    virtual int func_2();
    virtual int func_3();
    virtual int func_4();
    virtual int func_5();
    virtual int func_6();
    virtual int func_7();
    virtual int func_8();
    virtual int func_9();
    virtual int func_10();
};
struct tUnitInstance {
    char Unknown000[0xEC];
    float Unknown0EC; // the mass, 0 for one that can't move
    char Unknown0F0[8];
    float Unknown0F8; // how much it gives back
    char Unknown0FC[4];
    tUnitNode* Unknown100;
};
// The value of the handler's control at 0x610 that the stumble sets.
struct tStumbleValue {
    char Unknown00[8];
    float Unknown08;
    float Unknown0C;
};
static inline tStumbleValue* stumbleOf(cBoarderHandler* handler)
{
    return reinterpret_cast<tStumbleValue*>(reinterpret_cast<char*>(handler) + 0x610);
}
static inline float clampTurn(float value, float low, float high)
{
    return value < low ? low : (high < value ? high : value);
}
extern float D_002A8728[5];
unsigned int func_002109E0();

class cUnknown148998 {
public:
    void func_00148760(float value);
};
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010E6D8);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010EE48);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010F278__8cBoarderRC8t4Vectori);
#ifdef SKIP_ASM
// Plays the stumble that fits the side the blow came from.
void cBoarder::func_0010F278(const t4Vector& normal, int flag)
{
    if (Unknown428 != 2 && !flag) {
        func_00107CB0(-0.0150390398f);
    }
    if (Unknown428 == 3 || Unknown428 == 0xE) {
        if (Unknown180 * normal > 0.70710701f) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x74, 0, 5);
        } else if (Unknown180 * normal < -0.70710701f) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x73, 0, 5);
        } else {
            float side = Unknown190 * normal;
            int isSlow = 0;
            if (Unknown160 < 2500.0f) {
                isSlow = (func_002109E0() & 1) ^ 1;
            }
            if (Unknown1B4) {
                side = -side;
            }
            if (side < 0.0f) {
                if (isSlow) {
                    if (Unknown420 == 2) {
                        float height = D_002A8728[func_002109E0() % 5];
                        tStumbleValue* value = stumbleOf(Unknown5AE0);
                        value->Unknown08 = height;
                        value->Unknown0C = 0.0f;
                    }
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x78, 0, 5);
                } else {
                    func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x76, 0, 5);
                }
            } else if (isSlow) {
                float height = D_002A8728[func_002109E0() % 5];
                tStumbleValue* value = stumbleOf(Unknown5AE0);
                value->Unknown08 = height;
                value->Unknown0C = 0.0f;
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x77, 0, 5);
            } else {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x75, 0, 5);
            }
        }
        func_0010B330(2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010F4D8__8cBoarder);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010FC30__8cBoarderRC14tIntersectInfo);
#ifdef SKIP_ASM
// Turns the rider a little towards the line of the surface he ran into.
void cBoarder::func_0010FC30(const tIntersectInfo& info)
{
    t4Vector across = !(Unknown1A0 % info.Inorm);
    t4Vector along = Unknown1A0 % across;
    float angle = EA::Math::fATan2(Unknown180 * across, Unknown180 * along);
    if (angle > 0.0f) {
        angle = clampTurn(1.9198622f - angle, 0.0f, 0.34906584f);
    } else {
        angle = clampTurn(-1.9198622f - angle, -0.34906584f, 0.0f);
    }
    if (angle != 0.0f) {
        func_001129E8(Unknown1A0, -angle);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_0010FE48__8cBoarderP15tInstanceRecordRC11tRiderFrameRC14tIntersectInfof);
#ifdef SKIP_ASM
// The rider against an object of the course: pushed out of a fixed one, or sharing the speed with one that moves.
void cBoarder::func_0010FE48(tInstanceRecord* inst, const tRiderFrame& hit, const tIntersectInfo& info, float depth)
{
    if (Unknown428 == 0x17) {
        return;
    }
    const tUnitInstance* object = reinterpret_cast<const tUnitInstance*>(inst);
    float mass = object->Unknown0EC;
    float elastic = object->Unknown0F8;
    if (mass == 0.0f) {
        func_0010F278(info.Inorm, 1);
        return;
    }
    func_001100D8(info.Inorm);
    float speed = -info.Inorm * Unknown150;
    float impulse;
    if (!object->Unknown100 || object->Unknown100->func_10()) {
        t4Vector offset = depth * 1.1f * info.Inorm;
        Unknown140 += offset;
        func_00110EA8(offset);
        impulse = elastic * speed + speed;
        if (impulse < speed + 55.555553f) {
            impulse = speed + 55.555553f;
        }
        if (Unknown424 == MS_Ground) {
            func_0010FC30(info);
        }
    } else {
        float share = 1.0f / (func_0010A030() / mass + 1.0f);
        float scaled = speed * share;
        float left = scaled * scaled - (1.0f - elastic) * share;
        if (left < 0.0f) {
            left = 0.0f;
        }
        impulse = EA::Math::fSqrt(left) - scaled;
    }
    func_00107A50(speed * 0.0012f);
    Unknown150 += impulse * info.Inorm;
    Unknown160 = ~Unknown150;
    func_00110CB0(hit, info.Inorm, impulse);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110148__8cBoarder);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110940__8cBoarder);

INCLUDE_ASM("_Unknown/tu_0010E6D8", func_00110CB0__8cBoarderRC11tRiderFrameRC8t4Vectorf);
#ifdef SKIP_ASM
// 98%: two float registers the other way round in the extra count of a blow in the air
// A blow against a surface: counts it, and by how hard it is knocks the rider off or turns him along it.
void cBoarder::func_00110CB0(const tRiderFrame& hit, const t4Vector& normal, float speed)
{
    float facing = Unknown1A0 * normal;
    float limit = facing * 833.33331f;
    if (Unknown424 == MS_Air && Unknown160 < 833.33331f) {
        float z = normal.Vector.Z;
        float rest = 2.5f - facing;
        float total = Unknown300;
        if (z < 0.2f) {
            rest *= 0.2f;
        } else {
            rest *= z;
        }
        Unknown300 = total + rest;
    }
    if (Unknown424 != MS_Wipeout) {
        if (limit + 1944.4443f < speed) {
            func_0010A088(&hit);
            func_00107CB0(getScoring()->func_00137A48(false));
        } else if (limit < speed) {
            func_0010F278(!(normal - Unknown1A0 * (normal * Unknown1A0)), 0);
        }
    }
}
#endif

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
