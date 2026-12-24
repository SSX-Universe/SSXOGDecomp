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

class cUnknown148998 {
public:
    void func_00148A70(int value);
};
unsigned int func_002109E0(); // a random number
void func_00150460(cUnknown151980* player);
extern "C" void func_00150848(cUnknown151980* player);
// The byte of a rider's roster entry that is read here.
struct tRiderValueView {
    char Unknown00[0x1A];
    unsigned char Unknown1A;
};
// What the handler keeps for a spin (at 0x750).
struct tRiderSpin {
    char Unknown00[0x2C];
    float Unknown2C;
    float Unknown30;
};
// An entry of the trick list the scoring state holds (0x8370 + 0x100).
struct tRiderTrick {
    int Kind;
    char Unknown04[0xC];
};
struct tRiderScoringView {
    char Unknown000[0x100];
    tRiderTrick Tricks[10];
};
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_001110F0__8cBoarderf);
#ifdef SKIP_ASM
// 72.1%: the choice of the full speed and the clamps branch differently.
void cBoarder::func_001110F0(float turn)
{
    if (Unknown130 != 0.0f) {
        turn = turn < -0.9051856f ? -0.9051856f : (turn > 0.9051856f ? 0.9051856f : turn);
    }
    float full = Unknown420 == 2 ? 1138.2727f : (Unknown420 != 0 ? 1119.0095f : 1134.9739f);
    float scale = Unknown160 / full;
    if (scale < 1.0f) {
        turn *= scale;
    }
    float rate = fabsf(turn - Unknown214.X) * 7.0173593f;
    if (rate < 0.1f) {
        rate = 0.1f;
    } else if (rate > 8.018349f) {
        rate = 8.018349f;
    }
    if (static_cast<unsigned int>(Unknown290 - 3) < 2) {
        rate *= 0.5999726f;
    }
    Unknown214.RateSlide(turn, rate);
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_001111F0__8cBoarderf);
#ifdef SKIP_ASM
// 85.8%: the clamp's two branches and the register of the rate differ.
void cBoarder::func_001111F0(float turn)
{
    float rate = fabsf(turn - Unknown214.X) * 7.0173593f;
    if (rate < 0.1f) {
        rate = 0.1f;
    } else if (rate > 8.018349f) {
        rate = 8.018349f;
    }
    Unknown214.RateSlide(turn, rate);
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111248__8cBoarderff);
#ifdef SKIP_ASM
void cBoarder::func_00111248(float first, float second)
{
    if (first > 0.0f && Unknown1FC.X != 0.0f) {
        Unknown1FC.RateSlide(0.0f, 5.0353317f);
    } else if (second != 0.0f && Unknown208.X > 0.0f) {
        Unknown208.RateSlide(0.0f, 5.002488f);
    } else {
        func_001112F8(first);
        func_00111360(second);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_001112F8__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_001112F8(float value)
{
    if (value > 0.0f && Unknown1FC.X != 0.0f) {
        value = 0.0f;
    }
    float rate = fabsf(value - Unknown208.X);
    rate = rate < 0.1f ? 0.1f : rate;
    Unknown208.RateSlide(value, rate * 5.002488f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111360__8cBoarderf);
#ifdef SKIP_ASM
// 75.0%: read from the assembly; the order of the sign tests and the registers differ.
void cBoarder::func_00111360(float value)
{
    if (Unknown130 == 0.0f && Unknown428 != 6) {
        value = value < -1.0f ? -1.0f : (value > 1.0f ? 1.0f : value);
    }
    float target = value;
    float turn = Unknown214.X;
    float goal = Unknown214.Z;
    if (target != 0.0f && Unknown208.X > 0.0f) {
        target = 0.0f;
    }
    if ((goal < 0.0f && target > 0.0f) || (goal > 0.0f && target < 0.0f)) {
        target = -value;
        if ((turn > 0.0f && goal < 0.0f) || (turn < 0.0f && goal > 0.0f)) {
            Unknown1FC.Z = target;
            Unknown1FC.Y = fabsf(Unknown214.Y * Unknown1FC.X / turn);
        }
    }
    float rate = fabsf(target - Unknown1FC.X);
    if (rate < 0.1f) {
        rate = 0.1f;
    }
    if (target == 0.0f) {
        rate = 1.1f - rate;
    }
    Unknown1FC.RateSlide(target, rate * 5.0353317f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111500__8cBoarder);
#ifdef SKIP_ASM
// 94.8%: the two spin values are loaded and stored in another order.
void cBoarder::func_00111500()
{
    func_00115308();
    switch (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08) {
    case 0x47:
    case 0xA0:
    case 0xA1:
        Unknown1F0.set(1.0f - Unknown208.X);
        func_00150460(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
        func_0010B330(0x13);
        return;
    case 0xAA:
    case 0xAB:
        Unknown22C.X = -Unknown22C.X;
        break;
    }
    float scale = (reinterpret_cast<tRiderValueView*>(Unknown464)->Unknown1A * 0.6741781f * (1.0f / 255.0f) +
                   0.5449139f) * 11.5171995f;
    float forward = scale * Unknown220.X;
    float side = scale * (2.0f / 3.0f) * Unknown22C.X;
    if (Unknown420 == 2) {
        forward *= 2.0f / 3.0f;
    }
    if (Unknown1B4) {
        side = -side;
    }
    tRiderSpin* spin = reinterpret_cast<tRiderSpin*>(reinterpret_cast<char*>(Unknown5AE0) + 0x750);
    spin->Unknown2C = forward;
    spin->Unknown30 = side;
    Unknown220.clear();
    Unknown22C.clear();
    reinterpret_cast<int*>(Unknown5AE0)[0x7A0 / 4] = 0;
    func_00150848(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
    func_0010B330(0x10);
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111670);

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111AF8__8cBoarderii);
#ifdef SKIP_ASM
// Starts one of the two grab animations, mirrored by the rider's stance.
void cBoarder::func_00111AF8(int first, int second)
{
    if (!first && !second) {
        return;
    }
    int state = Unknown1E0;
    if (state == 2 || state == 3) {
        return;
    }
    if (state != 0) {
        cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
        player->Unknown08 = func_001486C8(player->Unknown20);
        Unknown1E0 = 0;
    }
    reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown14 = 0x1FFE;
    if (first) {
        if (Unknown1B4) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x3A, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x3B, 0, 5);
        }
        Unknown1E0 = 2;
    } else if (second) {
        if (Unknown1B4) {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x3B, 0, 5);
        } else {
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x3A, 0, 5);
        }
        Unknown1E0 = 3;
    }
    reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown14 = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111C18__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00111C18()
{
    if (Unknown1E0 != 0) {
        return;
    }
    float turn = Unknown214.X;
    float size = fabsf(turn);
    if (size > 0.5502836f && turn * Unknown214.Y > 0.0f) {
        if (func_002109E0() % 96 == 0) {
            float crouch = Unknown208.X;
            Unknown1E0 = 1;
            reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown14 = 0x1FE0;
            if (crouch < 0.2f) {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), size > 0.8000276f ? 0x3E : 0x3D, 0, 5);
            } else if (crouch > 0.9f) {
                func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x3C, 0, 5);
            }
            reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown14 = 0xFFFFFFFF;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111D30__8cBoarder);
#ifdef SKIP_ASM
// 85.1%: retail takes the trick list's address again inside the loop.
void cBoarder::func_00111D30()
{
    if (Unknown1E0 != 0) {
        return;
    }
    if (Unknown1C > 0.5f) {
        cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
        if (player->Unknown08 == 0x34) {
            int found = 0;
            tRiderScoringView* scoring = reinterpret_cast<tRiderScoringView*>(reinterpret_cast<char*>(this) + 0x8370);
            for (int i = 0; i < 10; i++) {
                if (scoring->Tricks[i].Kind == 2) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                player->Unknown14 = 0x1FFE;
                func_0014CD18(reinterpret_cast<int>(player), 0x44, 0, 5);
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown14 = 0xFFFFFFFF;
                Unknown1E0 = 4;
                D_002C56E8->func_001F26A0(this);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111E20__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00111E20()
{
    cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
    if (player->Unknown08 != 0x45 && Unknown1E0 == 0) {
        player->Unknown14 = 0x1DC0;
        func_0014CD18(reinterpret_cast<int>(player), 0x45, 0, 5);
        reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown14 = 0xFFFFFFFF;
        Unknown1E0 = 6;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111E98__8cBoarder);
#ifdef SKIP_ASM
// Forgets the extra animation once the player has moved on from it.
void cBoarder::func_00111E98()
{
    int id = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    switch (Unknown1E0) {
    case 1:
        if (static_cast<unsigned int>(id - 0x3C) >= 3) {
            Unknown1E0 = 0;
        }
        break;
    case 2:
    case 3:
        if (static_cast<unsigned int>(id - 0x3A) >= 2) {
            Unknown1E0 = 0;
        }
        break;
    case 4:
        if (id != 0x44) {
            Unknown1E0 = 0;
        }
        break;
    case 5:
        if (static_cast<unsigned int>(id - 0x42) >= 2) {
            Unknown1E0 = 0;
        }
        break;
    case 6:
        if (id != 0x45) {
            Unknown1E0 = 0;
        }
        break;
    case 7:
        if (static_cast<unsigned int>(id - 0x3F) >= 3) {
            Unknown1E0 = 0;
            func_00111D30();
        }
        break;
    case 0:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", _GLOBAL_$I$func_001110F0__8cBoarderf);

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111F90__14cUnknown151980i);
#ifdef SKIP_ASM
void cUnknown151980::func_00111F90(int value)
{
    reinterpret_cast<cUnknown148998*>(Unknown20)->func_00148A70(value);
}
#endif
