// ---- from SSX Tricky's src/ai/computer.cpp ----
#include "common.h"
#ifdef SKIP_ASM
#endif
#ifdef SKIP_ASM
#include "ai/computer.h"
#include "bxassert.h"
#include "ai/ai.h"
#include "string.h"
#include "main/gamedata.h"
// The table main/gamedata.h still declares under SSX Tricky's address.
extern tAIUnknownTable D_0027A598;
#include "main/loadmodules.h"
#include "math/eamath.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

unsigned int func_002109E0(); // a random number
float func_00218328(float angle); // cosine

// The part of the game's settings object that the mode is in (D_0027A598 + 0x1278).
struct tComputerSettings {
    /* 0x000 */ char Unknown000[0x278];
    /* 0x278 */ int Mode;
};
extern tComputerSettings D_0027B810;

// Descriptive name: whether a roll of 0 to 99, less 16, comes out below a rider's skill.
static inline bool rollSkill(int skill)
{
    return static_cast<int>(func_002109E0() % 100 - 16) < skill;
}

// Descriptive name: -1, 0 or 1, for a direction's sign with a dead zone of a half around zero.
static inline int direction(float value)
{
    return value < -0.5f ? -1 : (value > 0.5f ? 1 : 0);
}

// Descriptive name: a value kept inside a range, as clampTrack in object/railmannode.cpp does for integers.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}

extern int D_0027BA9C[]; // not small data

// The computer's input word in the air and in a spin (descriptive names).
struct tComputerSpinView {
    unsigned int Buttons : 8;
    unsigned int Unknown8 : 4;
    int Spin : 6;
    int Flip : 6;
};
struct tComputerAirView {
    unsigned int Buttons : 8;
    unsigned int Unknown8 : 3;
    unsigned int Left : 1;
    unsigned int Right : 1;
    unsigned int Unknown13 : 1;
    int Turn : 6;
    int Tilt : 6;
};

// Descriptive name: whether an angle in degrees is just short of or just past a whole number of periods.
static inline int turnSize(int x) { return x > -1 ? x : -x; } // descriptive name
static inline bool isNearTurn(int angle, int period)
{
    int rest = turnSize(angle) % period;
    return period - 20 < rest || rest < 5;
}

// The seconds before landing by which a rider of this skill has his trick set (descriptive names).
static inline float getSkillTime(int skill)
{
    float speed = skill * 0.805783391f * (1.0f / 255.0f) + 0.782120347f;
    ASSERT(0.0f < speed);
    return 0.8f / speed;
}
static inline float getJumpTime(int fixed, const tAIUnknownEntry* entry)
{
    if (fixed) {
        return 0.3f;
    }
    return getSkillTime(entry->Unknown0E[6]);
}

// The race that is set up: the part of the game's settings object (D_0027A598) from 0x1278.
struct tComputerRace {
    char Unknown000[0x278];
    int Mode;
    char Unknown27C[8];
    int Round; // the heat in the upper half
    char Unknown288[4];
    int Difficulty;
};
struct tComputerSettingsView {
    char Unknown0000[0x1278];
    tComputerRace Race;
};
static inline tComputerRace& computerRace(tAIUnknownTable& table)
{
    return reinterpret_cast<tComputerSettingsView&>(table).Race;
}

// The byte of a rider's roster entry that is read here.
struct tComputerEntry {
    char Unknown00[0x1C];
    unsigned char Unknown1C;
};
#endif

// ---- from SSX Tricky's src/ai/player.cpp ----
#include "common.h"
#ifdef SKIP_ASM
#endif
#ifdef SKIP_ASM
#include "ai/player.h"
#include "ai/ai.h"
#include "input/input.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "main/loadmodules.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "ui/overlayman.h"
#include "realmem.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

// The inputs of the tricks: three tables for each value of a roster entry's Unknown5C, with rows of four values.
extern int D_00333098[][3][15][4];
#endif

INCLUDE_ASM("ai/computer", __9cComputerii);
#ifdef SKIP_ASM
// 88.6%: not analysed; the members the constructor sets up still partly have SSX Tricky's types.
cComputer::cComputer(const int bucket) : cBoarderHandler(bucket)
{
    func_0011FE48();
}
#endif

INCLUDE_ASM("ai/computer", func_0011FE48__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_0011FE48()
{
    Unknown87C = 0;
    Unknown880 = 0;
    Unknown884 = 0;
    Unknown41C = tUnknown41C_0;
    Unknown888 = 0.0f;
    Unknown88C = 0.0f;
    Unknown878 = 26;
    Unknown868 = 0.0f;
    Unknown894 = 0;
    Unknown898 = 0;
    func_00121CB0();
    Unknown890 = -1;
    Unknown86C = Unknown870;
    CurrentHandler = D_00277BA0[1];
    HandlerIndex = 1;
}
#endif

INCLUDE_ASM("ai/computer", func_0011FED0__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_0011FED0()
{
    func_0011FE48();
    cBoarder::func_001050F0();
}
#endif

INCLUDE_ASM("ai/computer", func_0011FEF8__9cComputer);
#ifdef SKIP_ASM
// 89.5%: not analysed.
float cComputer::func_0011FEF8()
{
    if (!D_0027BA9C[0]) {
        return 0.0f;
    }
    if (Unknown86C != 1.0f) {
        return Unknown86C / 1.104f;
    }
    return 1.0f;
}
#endif

INCLUDE_ASM("ai/computer", func_0011FF48__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_0011FF48(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tComputerInput));
    func_001099B0(func_00121AE8());
    switch (Unknown428) {
    case 5:
        input->Sit.Unknown8 = 31;
        break;
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
    case 18:
        func_00120410(input);
        break;
    case 14:
        func_00120270(input);
        break;
    case 13:
        func_00120508(input);
        break;
    case 10:
        func_00120408(input);
        break;
    case 16:
        func_001209F8(input);
        break;
    case 19:
        func_001207B8(input);
        break;
    case 20:
        func_001205B8(input);
        break;
    case 21:
        input->Ground.Unknown0 = func_00121560();
        break;
    case 15:
        func_00120610(input);
        break;
    case 8:
        func_001200D0(input);
        break;
    case 9:
    case 17:
        input->Rail.Unknown0 = 31;
        break;
    case 1:
    case 6:
    case 7:
    case 22:
    case 23:
        break;
    }
    func_00121C00();
}
#endif

INCLUDE_ASM("ai/computer", func_001200D0__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_001200D0(tComputerInput* input)
{
    float left = -D_002852F8.getGame()->Unknown1C->Unknown08;
    if (left < (Unknown86C == 1.0f ? 30.0f : Unknown86C / 3.2585914f * 30.0f)) {
        input->Rail.Unknown0 = 31;
        return;
    }
    if (left < (Unknown86C == 1.0f ? 60.0f : Unknown86C / 3.2585914f * 60.0f)) {
        input->Rail.Unknown0 = -31;
        return;
    }
    if (Unknown238.X == 0.0f || Unknown868 == 0.0f) {
        Unknown868 = -1.0f;
    } else if (Unknown238.X == 1.0f) {
        Unknown868 = 1.0f;
    }
    input->Rail.Unknown0 = static_cast<int>(Unknown868 * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", func_00120270__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 73.3%: not analysed.
void cComputer::func_00120270(tComputerInput* input)
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 50.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 14) {
            if (mask & 0x4000) {
                if (Unknown160 < Unknown868 - 138.88889f) {
                    input->Steer.Unknown3 = 1;
                }
                input->Steer.Unknown1 = 1;
            }
            break;
        }
    }
    input->Steer.Unknown16 = static_cast<int>(calcTurn(Unknown360) * 31.0f);
    input->Steer.Unknown4 = static_cast<int>(Unknown888 * 31.0f);
    input->Steer.Unknown10 = static_cast<int>(Unknown88C * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", func_00120408__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_00120408(tComputerInput* input)
{
}
#endif

INCLUDE_ASM("ai/computer", func_00120410__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 87.2%: not analysed.
void cComputer::func_00120410(tComputerInput* input)
{
    input->Ground.Unknown0 = func_00121560();
    int value;
    if (func_00120F18(&value)) {
        input->Attack.Unknown7 = value;
        input->Attack.Unknown6 = value ^ 1;
    }
    (this->*CurrentHandler)(input);
}
#endif

INCLUDE_ASM("ai/computer", func_00120508__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_00120508(tComputerInput* input)
{
    Unknown884 = 1;
    Unknown87C = 0;
    Unknown880 = 0;
    if (Unknown57B0.getUnknown08() < 0.5f) {
        input->Sit.Unknown8 = static_cast<int>(-calcTurn(Unknown360) * 31.0f);
        Unknown878 = 26;
    }
}
#endif

INCLUDE_ASM("ai/computer", func_001205B8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_001205B8(tComputerInput* input)
{
    input->Ground.Unknown1 = 0;
    input->Ground.Unknown7 = 0;
    input->Ground.Unknown0 = func_00121560();
}
#endif

INCLUDE_ASM("ai/computer", func_00120610__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_00120610(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (func_00120CF0(&Unknown868, &passed, &left, &right) && passed) {
        input->Air.Unknown1 = 1;
        func_001217D8(left, right);
        return;
    }
    float turn = clamp(-Unknown190.Vector.Z * 2.0f, -1.0f, 1.0f);
    float size = EA::Math::fAbs(turn);
    if (size > 0.1f) {
        input->Air.Unknown5 = static_cast<int>(turn * 31.0f);
    } else if (rollSkill(Unknown464->Unknown0E[15])) {
        input->Air.Unknown3 = 1;
        if (Unknown888 == 0.0f) {
            Unknown888 = turn;
        }
        float away = Unknown888 < 0.0f ? 1.0f : -1.0f;
        input->Air.Unknown5 = static_cast<int>(away * 31.0f);
    }
}
#endif

INCLUDE_ASM("ai/computer", func_001207B8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 79.7% (4 bytes short): the two skill-time blocks are laid out differently.
// behaviour_diff: retail reaches the landing point as 0x30 from the address of Unknown57B0 (ours folds the sum), and
// ours loads 0x1A once more.
// The buttons in the air: the trick held, a hit at a rider alongside, and turning to the landing.
void cComputer::func_001207B8(tComputerInput* input)
{
    float time = Unknown57B0.getUnknown08();
    if (Unknown878 != 0x1A) {
        if (time < getJumpTime(Unknown880, Unknown464)) {
            Unknown878 = 0x1A;
        }
    }
    reinterpret_cast<tComputerSpinView*>(input)->Buttons = Unknown878;
    if (Unknown878 != 0x1A) {
        return;
    }
    if (Unknown884) {
        float needed = getSkillTime(Unknown464->Unknown0E[6]);
        if (needed < Unknown57B0.getUnknown4C() && needed < time) {
            Unknown878 = func_00109C50();
            Unknown884 = 0;
        }
    }
    int side;
    if (func_00120F18(&side)) {
        reinterpret_cast<tComputerAirView*>(input)->Right = side & 1;
        reinterpret_cast<tComputerAirView*>(input)->Left = (side ^ 1) & 1;
    }
    reinterpret_cast<tComputerAirView*>(input)->Turn = EA::Math::floatToInt(-calcTurn(Unknown360) * 31.0f);
    t4Vector landing = Unknown57B0.Unknown30;
    reinterpret_cast<tComputerAirView*>(input)->Tilt = EA::Math::floatToInt(-calcTilt(landing) * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", func_001209F8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 58.5%: the registers and the order around the two turn tests; retail keeps the period in a register for the flip's
// remainder too. behaviour_diff lists only the constant -1 of its absolute values.
// Holds the spin and the flip until there is just time to finish the turn before landing.
void cComputer::func_001209F8(tComputerInput* input)
{
    float time = Unknown57B0.getUnknown08();
    if (Unknown87C) {
        if (Unknown88C != 0.0f) {
            int angle = EA::Math::floatToInt(Unknown1D4 * 57.2957764f);
            int rest = __builtin_abs(angle) % 360;
            if (340 < rest || rest < 5) {
                if (time < 6.2831855f / EA::Math::fAbs(Unknown5AE0->Unknown770)) {
                    Unknown88C = 0.0f;
                }
            }
        }
        if (Unknown888 != 0.0f) {
            int angle = EA::Math::floatToInt(Unknown1D0 * 57.2957764f);
            int period = 180;
            if (Unknown420 == 2) {
                period = 360;
            }
            if (isNearTurn(angle, period)) {
                if (time < period * 0.0174532924f / EA::Math::fAbs(Unknown5AE0->Unknown76C)) {
                    Unknown888 = 0.0f;
                }
            }
        }
    }
    if (Unknown878 != 0x1A) {
        if (time < getJumpTime(Unknown880, Unknown464)) {
            Unknown878 = 0x1A;
        }
    }
    reinterpret_cast<tComputerSpinView*>(input)->Spin = EA::Math::floatToInt(Unknown888 * 31.0f);
    reinterpret_cast<tComputerSpinView*>(input)->Flip = EA::Math::floatToInt(Unknown88C * 31.0f);
    reinterpret_cast<tComputerSpinView*>(input)->Buttons = Unknown878;
}
#endif

INCLUDE_ASM("ai/computer", func_00120C58__9cComputer);
#ifdef SKIP_ASM
int cComputer::func_00120C58()
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 0.0f,
                                                     &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 18) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", func_00120CF0__9cComputerPfPiT2T2);
#ifdef SKIP_ASM
bool cComputer::func_00120CF0(float* angle, int* passed, int* left, int* right)
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 300.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 14) {
            int arg = events[i]->Arg;
            *angle = (arg >> 2) * 27.777777f;
            *left = (arg >> 1) & 1;
            *right = arg & 1;
            *passed = events[i]->ParamStart <= Unknown344;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", func_00120E20__9cComputerPfPi);
#ifdef SKIP_ASM
bool cComputer::func_00120E20(float* angle, int* passed)
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 600.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 16) {
            *angle = events[i]->Arg * 27.777777f;
            *passed = Unknown344 >= events[i]->ParamStart;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", func_00120F18__9cComputerPi);
#ifdef SKIP_ASM
// 80.0% (16 bytes long): retail reads the game through %lo(D_002852F8+0x6EC) and keeps no address of the application;
// float registers differ too.
// behaviour_diff: ours strength-reduces the walk of Slots and tests the loop twice; retail indexes the rider each time.
// Looks for a rider beside this one to hit: returns whether there is one, and which side it is on.
bool cComputer::func_00120F18(int* side)
{
    if (Unknown1E0 == 2 || Unknown1E0 == 3) {
        return false;
    }
    if (D_002852F8.getGame()->Unknown1C->Tick % 60 != 0) {
        return false;
    }
    float roll = func_002109E0() % 100;
    float chance = Unknown86C != 1.0f ? 1.0f - Unknown86C / 61.050213f : 0.0f;
    if (20.0f < roll * chance) {
        return false;
    }
    if (D_0027B810.Mode == 0) {
        int skill = Unknown464->Unknown0E[1];
        if (!(static_cast<int>(func_002109E0() % 100 - 90) < skill)) {
            return false;
        }
    } else {
        int skill = Unknown464->Unknown0E[1];
        if (!(static_cast<int>(func_002109E0() % 100 - 48) < skill)) {
            return false;
        }
    }
    cGame* game = D_002852F8.getGame();
    for (int i = 0; i < game->Unknown1C->Unknown88; i++) {
        if (i != Unknown460 && Slots[i].Unknown00 < 200.0f) {
            float across = minradian(Unknown1B0 - Slots[i].Unknown04);
            if (0.523598790f < EA::Math::fAbs(across) && EA::Math::fAbs(across) < 2.61799383f) {
                *side = 0.0f < across ? 1 : 0;
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", func_001211A8__9cComputerPi);
#ifdef SKIP_ASM
bool cComputer::func_001211A8(int* value)
{
    if (Unknown890 >= 0) {
        if (Slots[Unknown890].Unknown00 > 1050.0f || Unknown348 > 500.0f) {
            Unknown890 = -1;
        }
    }
    if (Unknown890 < 0 && Unknown348 < 450.0f && D_002852F8.getGame()->Unknown1C->Tick % 12 == 0) {
        float best = 1e10f;
        for (int i = 0; i < D_002852F8.getGame()->Unknown1C->Unknown88; i++) {
            if (i != Unknown460) {
                cBoarder* other = D_002852F8.getGame()->func_00189B78(i);
                if (other->Unknown464->Unknown50 == Unknown464->Unknown50 && other->Unknown464->Unknown50 != 8) {
                    continue;
                }
                float distance = Slots[i].Unknown00;
                if (!(distance > 500.0f)) {
                    int hit = func_001213F0(i);
                    float ahead = func_00218328(minradian(Slots[i].Unknown04 - Unknown1B0));
                    if (hit) {
                        distance *= __builtin_fabsf(ahead) + 1.0f;
                    } else {
                        distance *= 1.0f - ahead;
                    }
                    if (distance <= best) {
                        *value = hit;
                        best = distance;
                        Unknown890 = i;
                    }
                }
            }
        }
    }
    return Unknown890 >= 0;
}
#endif

INCLUDE_ASM("ai/computer", func_001213F0__9cComputeri);
#ifdef SKIP_ASM
bool cComputer::func_001213F0(int index)
{
    if (D_0027B810.Mode == 0) {
        return true;
    }
    if (Slots[index].Unknown0C > reinterpret_cast<tComputerEntry*>(Unknown464)->Unknown1C * 0.0f) {
        Slots[index].Unknown0C = 0;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", func_00121460__9cComputer);
#ifdef SKIP_ASM
int cComputer::func_00121460()
{
    int index = Unknown100;
    if (index >= 0) {
        tAIUnknownSlot* slot = &Slots[index];
        if (slot->Unknown00 * func_00218328(slot->Unknown04 - Unknown370 + 3.1415927f) < Unknown104) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", func_001214E0__9cComputer);
#ifdef SKIP_ASM
int cComputer::func_001214E0()
{
    int index = Unknown100;
    if (index >= 0) {
        tAIUnknownSlot* slot = &Slots[index];
        if (slot->Unknown00 * func_00218328(slot->Unknown04 - Unknown370 + 3.1415927f) > Unknown108) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", func_00121560__9cComputer);
#ifdef SKIP_ASM
// Whether the rider has been stuck, or going the wrong way, for long enough to be put back on the course.
bool cComputer::func_00121560()
{
    float angle = minradian(Unknown370 - Unknown1B0);
    if (Unknown890 < 0 && EA::Math::fAbs(angle) > 1.0471976f) {
        Unknown898++;
    } else {
        Unknown898 = 0;
    }
    bool wrong = Unknown898 > 60;
    if (Unknown424 == MS_Wipeout) {
        wrong = false;
        Unknown894++;
    } else if (Unknown424 == MS_Railslide && Unknown898 > 0) {
        return true;
    } else if (D_0027B810.Mode == 0) {
        if (Unknown348 < 1500.0f) {
            Unknown894 = 0;
        } else {
            Unknown894++;
        }
    } else if (Unknown424 == MS_Air || Unknown424 == MS_WipeoutRecover || Unknown348 < 1000.0f) {
        wrong = false;
        Unknown894 = 0;
        if (Unknown424 == MS_Air && Unknown57B0.getUnknown4C() > 30.0f) {
            return true;
        }
    } else {
        Unknown894++;
    }
    bool stuck = false;
    if (wrong) {
        stuck = true;
    } else {
        float time = Unknown894;
        if ((Unknown86C == 1.0f ? time : time * (Unknown86C / 31.410845f)) > 222.0f) {
            stuck = true;
        }
    }
    switch (Unknown428) {
    case 20:
    case 21:
        stuck = (stuck || func_00121460()) && !func_001214E0();
        break;
    default:
        stuck = stuck && Unknown890 < 0;
        break;
    }
    return stuck;
}
#endif

INCLUDE_ASM("ai/computer", func_001217D8__9cComputerii);
#ifdef SKIP_ASM
// Picks what the rider does in the next jump: a trick for the better riders, and which ways it spins.
void cComputer::func_001217D8(int left, int right)
{
    int spin = 0;
    Unknown878 = 26;
    if (left || right) {
        spin = rollSkill(Unknown464->Unknown0E[15]);
    }
    Unknown87C = spin;
    Unknown880 = (func_002109E0() % 100) * (Unknown86C == 1.0f ? 0.0f : 1.0f - Unknown86C / 14.454015f) > 20.0f;
    Unknown884 = 0;
    if (rollSkill(Unknown464->Unknown0E[15])) {
        Unknown878 = func_00109C50();
    } else {
        Unknown878 = 26;
    }
    if (Unknown87C) {
        Unknown888 = left ? 1.0f : 0.0f;
        Unknown88C = right ? 1.0f : 0.0f;
        if (func_002109E0() & 1) {
            Unknown888 = -Unknown888;
        }
        if (func_002109E0() & 1) {
            Unknown88C = -Unknown88C;
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", func_001219D8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 62.7%: not analysed.
void cComputer::func_001219D8(tComputerInput* input)
{
    float scale;
    if (Unknown86C == 1.0f) {
        scale = 1.0f;
    } else {
        scale = Unknown86C / 2.211699f;
    }
    if (Unknown160 < 833.3333f) {
        scale = 1.0f;
    }
    input->Tuck.Unknown14 = static_cast<int>(scale * 31.0f);
}
#endif

INCLUDE_ASM("ai/computer", func_00121A60__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 65.6%: not analysed.
void cComputer::func_00121A60(tComputerInput* input)
{
    float scale;
    if (Unknown86C == 1.0f) {
        scale = 1.0f;
    } else {
        scale = Unknown86C / 2.211699f;
    }
    if (Unknown160 < 833.3333f) {
        scale = 1.0f;
    }
    input->Tuck.Unknown14 = static_cast<int>(scale * 31.0f);
    input->Tuck.Unknown4 = 1;
}
#endif

INCLUDE_ASM("ai/computer", func_00121AE8__9cComputer);
#ifdef SKIP_ASM
// 83.4%: not analysed.
// How fast the rider should go for how far ahead the rider he follows is.
float cComputer::func_00121AE8()
{
    int index = Unknown100;
    if (index < 0) {
        return 1.0f;
    }
    ASSERT(Unknown104 < Unknown108);
    tAIUnknownSlot* slot = &Slots[index];
    float ahead = -slot->Unknown00 * func_00218328(slot->Unknown04 - Unknown370);
    float speed;
    if (ahead < Unknown104) {
        speed = ((ahead - Unknown104) / Unknown104 + 1.0f) * 1.1359849f;
    } else if (ahead > Unknown108) {
        speed = 1.0f / (ahead - Unknown108);
        speed *= 2.0487268f;
    } else {
        speed = 1.0f;
    }
    return clamp(speed, 0.7592164f, 1.1961861f);
}
#endif

INCLUDE_ASM("ai/computer", func_00121C00__9cComputer);
#ifdef SKIP_ASM
// 95.0%: the closing assertions' compares and the epilogue are arranged differently.
void cComputer::func_00121C00()
{
    cGame* game = D_002852F8.getGame();
    if (game->Unknown1C->Tick % 60 == 0) {
        int index = Unknown100;
        if (index < 0) {
            Unknown86C = Unknown870;
        } else if (game->func_00189B78(index)->Unknown110 < Unknown110) {
            Unknown86C = Unknown870;
        } else {
            Unknown86C = Unknown874;
        }
    }
    ASSERT(Unknown86C > 0.0f);
    ASSERT(Unknown86C <= 1.0f);
}
#endif

INCLUDE_ASM("ai/computer", func_00121CB0__9cComputer);
#ifdef SKIP_ASM
// The rider's two skill factors for the mode, the round and the difficulty.
void cComputer::func_00121CB0()
{
    tComputerRace& race = computerRace(D_0027A598);
    if (race.Mode == 4) {
        int round = race.Round & 0xFFFF;
        unsigned int heat = static_cast<unsigned int>(race.Round) >> 16;
        if (round < 4) {
            Unknown874 = 0.40481392f;
            Unknown870 = 0.75485283f;
        } else if (round < 6) {
            Unknown874 = 0.7084023f;
            Unknown870 = 0.9092155f;
        } else {
            Unknown874 = 1.0f;
            Unknown870 = 1.0f;
        }
        float scale = 1.0f;
        // Retail's jump table has six equal entries: the cases are written out.
        switch (heat) {
        case 0:
            scale = 1.0f;
            break;
        case 1:
            scale = 1.0f;
            break;
        case 2:
            scale = 1.0f;
            break;
        case 3:
            scale = 1.0f;
            break;
        case 4:
            scale = 1.0f;
            break;
        case 5:
            scale = 1.0f;
            break;
        }
        Unknown874 *= scale;
        Unknown870 *= scale;
    } else if (race.Mode == 2) {
        if (race.Difficulty == 0) {
            Unknown874 = 0.27413622f;
            Unknown870 = 0.6069216f;
        } else if (race.Difficulty == 1) {
            Unknown874 = 0.60664713f;
            Unknown870 = 0.8423254f;
        } else {
            Unknown874 = 1.0f;
            Unknown870 = 1.0f;
        }
    } else {
        Unknown874 = 0.50875026f;
        Unknown870 = 1.0f;
    }
    if (Unknown874 > 1.0f) {
        Unknown874 = 1.0f;
    }
    if (Unknown870 > 1.0f) {
        Unknown870 = 1.0f;
    }
    ASSERT(Unknown874 > 0.0f);
    ASSERT(Unknown870 > 0.0f);
}
#endif

INCLUDE_ASM("ai/computer", writeToReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cComputer::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::writeToReplayFrame(data);
    cComputerState* state = this;
    state->StateSize = sizeof(cComputerState);
    state->StateMarker = 0xDEADBEFD;
    data->write(reinterpret_cast<const char*>(state), sizeof(cComputerState));
}
#endif

INCLUDE_ASM("ai/computer", readFromReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cComputer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(static_cast<cComputerState*>(this)), sizeof(cComputerState));
    ASSERT(cComputerState::StateSize == sizeof(cComputerState));
    func_00121F50(HandlerIndex);
}
#endif

INCLUDE_ASM("ai/computer", _GLOBAL_$I$__9cComputerii);


INCLUDE_ASM("ai/computer", func_00121F50__9cComputeri);


INCLUDE_ASM("ai/computer", _$_9cComputer);
#ifdef SKIP_ASM
// 83.5%: not analysed.
cComputer::~cComputer()
{
}
#endif

INCLUDE_ASM("ai/computer", func_00122090__Fv);
#ifdef SKIP_ASM
// No reference to this function or to the next one is known.
int func_00122090()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", func_00122098__Fv);
#ifdef SKIP_ASM
int func_00122098()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/computer", func_001220A0__Fv);
#ifdef SKIP_ASM
void func_001220A0()
{
}
#endif

INCLUDE_ASM("ai/computer", func_001220A8__Fv);
#ifdef SKIP_ASM
void func_001220A8()
{
}
#endif

INCLUDE_ASM("ai/computer", func_001220B0__Fv);
#ifdef SKIP_ASM
void func_001220B0()
{
}
#endif

INCLUDE_ASM("ai/computer", func_001220B8__Fv);
#ifdef SKIP_ASM
void func_001220B8()
{
}
#endif

INCLUDE_ASM("ai/computer", func_001220C0);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
extern "C" void func_001220C0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
