#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/riderplayer.h"
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "main/game.h"
#include "sound/bxaudio.h"
#include "object/broadphasebox.h"
#include "intersect/worldboarder.h"
#include "ai/computer.h"
#include "bxassert.h"
#include "ai/riderscore.h"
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
static inline bool isClipType(int clip, int type) { return D_002AC2C0[clip].Unknown04 == type; }
// The byte of a rider's roster entry that sets how fast a grab is played.
struct tRiderTrickView {
    char Unknown00[0x14];
    unsigned char Unknown14;
};
void func_00150C60(cUnknown151980* player);
extern "C" int func_00151070(cUnknown151980* player, int kind);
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
static inline float Clamp(float value, float low, float high)
{
    return value < low ? low : (high < value ? high : value);
}

// 93.7%: retail loads the clamps' upper limit before the first test, and tests the first clamp with the other sense.
void cBoarder::func_001110F0(float turn)
{
    if (Unknown130 != 0.0f) {
        turn = Clamp(turn, -0.9051856f, 0.9051856f);
    }
    float full = 1138.2727f;
    if (Unknown420 != 2) {
        full = 1119.0095f;
        if (Unknown420 == 0) {
            full = 1134.9739f;
        }
    }
    float scale = Unknown160 / full;
    if (scale < 1.0f) {
        turn *= scale;
    }
    float rate = Clamp(fabsf(turn - Unknown214.X) * 7.0173593f, 0.1f, 8.018349f);
    if (static_cast<unsigned int>(Unknown290 - 3) < 2) {
        rate *= 0.5999726f;
    }
    Unknown214.RateSlide(turn, rate);
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_001111F0__8cBoarderf);
#ifdef SKIP_ASM
// 86.3%: retail loads the clamp's upper limit before the first test.
void cBoarder::func_001111F0(float turn)
{
    float rate = Clamp(fabsf(turn - Unknown214.X) * 7.0173593f, 0.1f, 8.018349f);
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
// 97.1%: retail keeps the address of Unknown1FC and other float registers.
void cBoarder::func_00111360(float value)
{
    if (Unknown130 == 0.0f && Unknown428 != 6) {
        value = Clamp(value, -1.0f, 1.0f);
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
            Unknown1FC.RateSlide(target, fabsf(Unknown214.Y * Unknown1FC.X / turn));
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
// 95.8%: retail reloads the handler pointer for the last store in another register.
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
    cSpinControlState* spin = static_cast<cSpinControl*>(Unknown5AE0);
    spin->Unknown76C = forward;
    spin->Unknown770 = side;
    Unknown220.clear();
    Unknown22C.clear();
    static_cast<cSpinControl*>(Unknown5AE0)->Unknown50 = 0.0f;
    func_00150848(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
    func_0010B330(0x10);
}
#endif

INCLUDE_ASM("_Unknown/tu_001110F0", func_00111670__8cBoarderii);
#ifdef SKIP_ASM
// 97% (4 bytes short): one register and the last return's branch are laid out differently
// Runs the grab trick held on the pad: starts its clip, holds it, lets it go and scores it. Returns whether the clip
// of a trick is still playing.
// behaviour_diff: retail tests the clip types 0xF and 0x10 one after the other, ours as a range; same behaviour.
bool cBoarder::func_00111670(int hold, int trick)
{
    if (Unknown1E8 == 3) {
        if (!(0.0f < Unknown150.Vector.Z)) {
            return 0;
        }
        Unknown1E8 = 0;
    }
    cUnknown151980* player;
    if (Unknown1E4 != 0x1A) {
        if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_00150EE0()) {
            if (Unknown1EC == 0) {
                getScoring()->func_001370C8(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08);
            }
            Unknown1EC++;
            D_002C56E8->func_00200A18(this);
        }
        if (hold && Unknown1E8 == 0 && !reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_00150EE0()) {
            Unknown1E8 = 2;
            return 1;
        }
        if (hold == (Unknown1E8 != 0)) {
            if (Unknown1E4 == trick) {
                return 1;
            }
        }
        if (Unknown1E4 != trick || Unknown1E8 != 0) {
            D_002C56E8->func_00200A20(this);
            player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
            if (isClipType(player->Unknown08, 0x10)) {
                player->func_00111F90(0x10);
            } else {
                if (!player->func_00150EE0()) {
                    if (func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x52, 0, 5) == 0x1A6) {
                        getScoring()->func_001370C8(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08);
                    }
                }
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_00111F90(0xF);
            }
            Unknown1E8 = 0;
            Unknown1E4 = 0x1A;
            Unknown1EC = 0;
        } else {
            player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
            if (isClipType(player->Unknown08, 0xF) && player->func_00150EE0()) {
                func_00150C60(reinterpret_cast<cUnknown151980*>(Unknown6CF4));
                getScoring()->func_001371F0(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08);
                Unknown1E8 = 1;
            }
        }
    } else if (trick != 0x1A) {
        player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
        if (!isClipType(player->Unknown08, 0x10)) {
            player->Unknown10Rate = reinterpret_cast<const tRiderTrickView*>(Unknown464)->Unknown14 * 0.80578339f *
                                        0.003921569f +
                                    0.78212035f;
            int anim = 0x1A6;
            switch (trick) {
            case 0:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xB8, 0, 5);
                break;
            case 1:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xB9, 0, 5);
                break;
            case 2:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xBA, 0, 5);
                break;
            case 3:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xBB, 0, 5);
                break;
            case 4:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xD1, 0, 5);
                break;
            case 5:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xBC, 0, 5);
                break;
            case 6:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xBD, 0, 5);
                break;
            case 7:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xBE, 0, 5);
                break;
            case 8:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xBF, 0, 5);
                break;
            case 9:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC0, 0, 5);
                break;
            case 10:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC1, 0, 5);
                break;
            case 11:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC2, 0, 5);
                break;
            case 12:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC3, 0, 5);
                break;
            case 13:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC4, 0, 5);
                break;
            case 14:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC5, 0, 5);
                break;
            case 15:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC6, 0, 5);
                break;
            case 16:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC7, 0, 5);
                break;
            case 17:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC8, 0, 5);
                break;
            case 18:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xC9, 0, 5);
                break;
            case 19:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xCA, 0, 5);
                break;
            case 20:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xCB, 0, 5);
                break;
            case 21:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xCE, 0, 5);
                break;
            case 22:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xCC, 0, 5);
                break;
            case 23:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xCD, 0, 5);
                break;
            case 24:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xCF, 0, 5);
                break;
            case 25:
                anim = func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0xD0, 0, 5);
                break;
            }
            reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown10Rate = 1.0f;
            if (anim != 0x1A6) {
                Unknown1E4 = trick;
                Unknown1EC = 0;
                Unknown1E8 = 0;
                return 1;
            }
        }
    }
    player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
    int type = D_002AC2C0[player->Unknown08].Unknown04;
    if (type == 0xF || type == 0x10) {
        if (func_00151070(player, 7)) {
            getScoring()->func_001372C8(reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08);
        }
        return 1;
    }
    return 0;
}
#endif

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
