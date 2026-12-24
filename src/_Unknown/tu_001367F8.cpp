#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bxassert.h"
#include "main/game.h"
#include "replay/frame.h"
#include "replay/replay.h"
#include "main/gametable.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"

#include <string.h>

extern "C" {
void func_001367F8(char* text, const tTrickName* trick);
float func_001377D0(cAIUnknown5820* scoring, int which, int fakie, int steep);
}
// The parts of a trick's name, by the fields of tTrickNameDef.
extern const char* D_00278D38[];
extern const char* D_00278D48[];
extern const char* D_00278D58[];
extern const char* D_00278D88[];
extern const char* D_00278D98[];
extern const char* D_00278DB0[];
extern const char* D_00278F28[];
extern const char* D_00278F58[];
extern const char* D_00278F68[];
extern const char* D_00278F88[];
extern const char* D_00278FA0[];
extern const char* D_00278FD0[];
extern const char* D_002C42A0[];
extern char D_002AB678[];
extern int D_00284E18[];
extern tAIUnknownTable D_0027A598;
extern tTrickName D_002780B8[];
int func_0025B630(char* buffer, const char* format, ...);
// The special tricks by the spin (which way and how far) and the flips; the second table for a steep take-off.
extern unsigned char D_002790A8[][7][4];
extern unsigned char D_002792F8[][7][4];
// What the list of tricks reads of the rider's roster entry (descriptive name).
struct tScoringRiderEntry {
    char Unknown00[0x54];
    signed char Unknown54;
};
extern cBXAudio* D_002C56E8;
extern float D_002C4308[];

// tTrickNameDef's fields as one 64-bit word, which the writes here take it for (descriptive name).
struct tTrickNameBits {
    unsigned long special : 8;
    unsigned long grab : 8;
    unsigned long lateGrab : 8;
    unsigned long spin : 4;
    unsigned long postSpin : 4;
    unsigned long monster : 4;
    unsigned long railSpin : 4;
    unsigned long flip : 4;
    unsigned long rail : 4;
    unsigned long takeoff : 4;
    unsigned long land : 4;
    unsigned long reps : 3;
    unsigned long orient : 3;
    unsigned long toLate : 2;
};

// The two words of the sound object (D_002C56E8) a rail changes (descriptive names).
struct tRiderVoiceState {
    char Unknown00000[0x8BB38];
    int Unknown8BB38;
    int Unknown8BB3C;
};
extern "C" void func_00138540(cAIUnknown5820* scoring, const tTrickName* trick);
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001367F8);
#ifdef SKIP_ASM
// 61.7%: retail takes the name's parts and the tables in another order; behaviour_diff is clean.
// Writes a trick's name from the parts the tables give.
void func_001367F8(char* text, const tTrickName* trick)
{
    const tTrickNameDef* name = reinterpret_cast<const tTrickNameDef*>(trick);
    func_0025B630(text, D_002AB678, D_00278F88[name->rail], D_00278FA0[name->railSpin], D_00278D38[name->takeoff],
                  D_00278D48[name->orient], D_00278D58[name->spin], D_00278D88[name->reps], D_00278D98[name->flip],
                  D_00278DB0[name->special], D_00278F28[name->postSpin], D_00278FD0[name->grab],
                  D_002C42A0[name->toLate], D_00278FD0[name->lateGrab], D_00278F58[name->land],
                  D_00278F68[name->monster]);
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", __14cAIUnknown5820);
#ifdef SKIP_ASM
cAIUnknown5820::cAIUnknown5820()
{
    Rider = 0;
    func_00136BA8();
    func_00136C30();
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136A48__14cAIUnknown5820);
#ifdef SKIP_ASM
// 97.9%: retail loads the points before the factor, into the other register of the product.
float cAIUnknown5820::func_00136A48()
{
    float points = Unknown20 * 0.6786545f;
    if (points < 0.0f) {
        points = 0.0f;
    }
    return points;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136A70__14cAIUnknown5820);
#ifdef SKIP_ASM
int cAIUnknown5820::func_00136A70()
{
    ASSERT(Multiplier >= 1.0f);
    float points = Multiplier * Unknown20 * 0.6786545f;
    if (points < 0.0f) {
        return 0;
    }
    int score = EA::Math::floatToInt(points * 10000.0f + 5.0f);
    return score - score % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136AF0__14cAIUnknown5820);
#ifdef SKIP_ASM
int cAIUnknown5820::func_00136AF0()
{
    float points = Unknown20 * 0.6786545f;
    if (points < 0.0f) {
        return 0;
    }
    int score = EA::Math::floatToInt(points * 10000.0f + 5.0f);
    return score - score % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136B58__14cAIUnknown5820Pi);
#ifdef SKIP_ASM
char* cAIUnknown5820::func_00136B58(int* flag)
{
    *flag = 0;
    for (int i = 0; i < 10; i++) {
        int type = Messages[i].Type;
        *flag = type == 8;
        if (*flag || type == 7) {
            return Text;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136BA8__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136BA8()
{
    MEM_fill(Unknown60, 0, 0x74);
    UnknownC4 = -1;
    tScoreMessage* message = Messages;
    for (int i = 0; i < 10; i++, message++) {
        message->Type = 0;
    }
    MEM_fill(History, 0, 0x28);
    Unknown0C = 0;
    HistoryNext = 0;
    Multiplier = 1.0f;
    Unknown28 = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136C30__14cAIUnknown5820);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00136C30()
{
    int score = func_00136A70();
    if (score > 0) {
        func_00137EA0(1, score, 1.5f);
    }
    func_00137BC0();
    Unknown74++;
    return -0.11108152f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136C88__14cAIUnknown5820i);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00136C88(int points)
{
    Unknown7C += points;
    func_00137EA0(6, points, 2.5f);
    if (points == 500) {
        Unknown80++;
    }
    if (points == 2000) {
        Unknown84++;
    }
    if (points == 5000) {
        Unknown88++;
    }
    return 0.04001183f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136D20__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136D20(float value)
{
    func_00137EA0(9, EA::Math::floatToInt(value), 2.5f);
    if (EA::Math::floatToInt(value) == 1) {
        Unknown8C++;
    }
    if (EA::Math::floatToInt(value) == 5) {
        Unknown90++;
    }
    if (EA::Math::floatToInt(value) == 10) {
        Unknown94++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136DC8__14cAIUnknown5820if);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136DC8(int kind, float value)
{
    D_002C56E8->func_001F2050();
    if (kind) {
        func_00137EA0(0xB, EA::Math::floatToInt(value), 2.5f);
    } else {
        func_00137EA0(0xA, EA::Math::floatToInt(-value), 5.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136E58__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136E58(int count)
{
    if (count >= 2) {
        func_00137EA0(0xD, count, 2.5f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136E80__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136E80()
{
    if (func_00138820()) {
        D_002C56E8->func_001F1698();
    }
    func_00137EA0(0xE, -1, 1.5f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136EC8__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136EC8(float multiplier)
{
    ASSERT(multiplier >= 1.0f);
    if (EA::Math::floatToInt(multiplier) == 2) {
        Unknown98++;
    }
    if (EA::Math::floatToInt(multiplier) == 3) {
        Unknown9C++;
    }
    if (EA::Math::floatToInt(multiplier) == 5) {
        UnknownA0++;
    }
    if (Multiplier < multiplier) {
        func_00137EA0(0xC, EA::Math::floatToInt(multiplier), -1.0f);
        Multiplier = multiplier;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136F98__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136F98()
{
    UnknownA4++;
    func_00137EA0(4, 0, 1.5f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136FC0__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136FC0(float value)
{
    UnknownBC += value * 0.036f;
    UnknownC0 += 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00136FF0__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00136FF0(int angle)
{
    Spin = angle;
    int rounded = func_00137D50(angle < 0 ? -angle : angle);
    if (BestSpin < rounded) {
        BestSpin = rounded;
        Unknown20 += 0.07035434f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137050__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00137050(int angle)
{
    Flip = angle;
    int rounded = func_00137D50(angle < 0 ? -angle : angle);
    if (BestFlip < rounded && rounded % 360 == 0) {
        BestFlip = rounded;
        Unknown20 += 0.24898997f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001370C8__14cAIUnknown5820i);
#ifdef SKIP_ASM
// A grab starts: its points by how many the trick already has, and the rate they grow at by the clip.
void cAIUnknown5820::func_001370C8(int clip)
{
    int count;
    for (count = 0; count < 3; count++) {
        if (Grabs[count] == 0) {
            break;
        }
    }
    Unknown34 = 0;
    Unknown20 += (count + 1) * 0.04229752f;
    switch (clip) {
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBD:
    case 0xC1:
    case 0xC7:
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCD:
    case 0xCF:
    case 0xD8:
    case 0xDC:
    case 0xDD:
    case 0xE6:
        Unknown28 = 2.0f;
        break;
    case 0xD2:
    case 0xD3:
    case 0xD4:
    case 0xD7:
    case 0xDB:
    case 0xE1:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE7:
    case 0xE9:
        Unknown28 = 4.0f;
        break;
    case 0xBB:
    case 0xD1:
    case 0xD6:
    case 0xE8:
        Unknown28 = 2.5f;
        break;
    case 0xD5:
    case 0xEB:
        Unknown28 = 5.0f;
        break;
    case 0xBC:
    case 0xCE:
        Unknown28 = 1.25f;
        break;
    case 0xBE:
    case 0xC2:
    case 0xC3:
    case 0xCC:
        Unknown28 = 1.0f;
        break;
    case 0xBF:
    case 0xC0:
    case 0xC5:
    case 0xC6:
    case 0xC8:
        Unknown28 = 1.5f;
        break;
    case 0xD9:
    case 0xDA:
    case 0xDF:
    case 0xE0:
    case 0xE2:
        Unknown28 = 3.0f;
        break;
    case 0xC4:
    case 0xD0:
        Unknown28 = 1.75f;
        break;
    case 0xDE:
    case 0xEA:
        Unknown28 = 3.5f;
        break;
    default:
        ASSERT(0);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001371F0__14cAIUnknown5820i);
#ifdef SKIP_ASM
// The rate a grab's points grow at, by the clip.
void cAIUnknown5820::func_001371F0(int clip)
{
    switch (clip) {
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBD:
    case 0xC1:
    case 0xC7:
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCD:
    case 0xCF:
    case 0xD8:
    case 0xDC:
    case 0xDD:
    case 0xE6:
        Unknown28 = 2.0f;
        break;
    case 0xD2:
    case 0xD3:
    case 0xD4:
    case 0xD7:
    case 0xDB:
    case 0xE1:
    case 0xE3:
    case 0xE4:
    case 0xE5:
    case 0xE7:
    case 0xE9:
        Unknown28 = 4.0f;
        break;
    case 0xBB:
    case 0xD1:
    case 0xD6:
    case 0xE8:
        Unknown28 = 2.5f;
        break;
    case 0xD5:
    case 0xEB:
        Unknown28 = 5.0f;
        break;
    case 0xBC:
    case 0xCE:
        Unknown28 = 1.25f;
        break;
    case 0xBE:
    case 0xC2:
    case 0xC3:
    case 0xCC:
        Unknown28 = 1.0f;
        break;
    case 0xBF:
    case 0xC0:
    case 0xC5:
    case 0xC6:
    case 0xC8:
        Unknown28 = 1.5f;
        break;
    case 0xD9:
    case 0xDA:
    case 0xDF:
    case 0xE0:
    case 0xE2:
        Unknown28 = 3.0f;
        break;
    case 0xC4:
    case 0xD0:
        Unknown28 = 1.75f;
        break;
    case 0xDE:
    case 0xEA:
        Unknown28 = 3.5f;
        break;
    default:
        ASSERT(0);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001372C8__14cAIUnknown5820i);
#ifdef SKIP_ASM
// A grab ends: it goes into the trick, and its time into the run's total.
void cAIUnknown5820::func_001372C8(int clip)
{
    if (Unknown34 >= 0) {
        int id = 0;
        switch (clip) {
        case 0xB8:
            id = 1;
            break;
        case 0xD2:
            id = 2;
            break;
        case 0xB9:
            id = 3;
            break;
        case 0xD3:
            id = 4;
            break;
        case 0xBA:
            id = 5;
            break;
        case 0xD4:
            id = 6;
            break;
        case 0xBB:
            id = 7;
            break;
        case 0xD5:
            id = 8;
            break;
        case 0xD1:
            id = 9;
            break;
        case 0xEB:
            id = 10;
            break;
        case 0xBC:
            id = 11;
            break;
        case 0xD6:
            id = 12;
            break;
        case 0xBD:
            id = 13;
            break;
        case 0xD7:
            id = 14;
            break;
        case 0xBE:
            id = 15;
            break;
        case 0xD8:
            id = 16;
            break;
        case 0xBF:
            id = 17;
            break;
        case 0xD9:
            id = 18;
            break;
        case 0xC0:
            id = 19;
            break;
        case 0xDA:
            id = 20;
            break;
        case 0xC1:
            id = 21;
            break;
        case 0xDB:
            id = 22;
            break;
        case 0xC2:
            id = 23;
            break;
        case 0xDC:
            id = 24;
            break;
        case 0xC3:
            id = 25;
            break;
        case 0xDD:
            id = 26;
            break;
        case 0xC4:
            id = 27;
            break;
        case 0xDE:
            id = 28;
            break;
        case 0xC5:
            id = 29;
            break;
        case 0xDF:
            id = 30;
            break;
        case 0xC6:
            id = 31;
            break;
        case 0xE0:
            id = 32;
            break;
        case 0xC7:
            id = 33;
            break;
        case 0xE1:
            id = 34;
            break;
        case 0xC8:
            id = 35;
            break;
        case 0xE2:
            id = 36;
            break;
        case 0xC9:
            id = 37;
            break;
        case 0xE3:
            id = 38;
            break;
        case 0xCA:
            id = 39;
            break;
        case 0xE4:
            id = 40;
            break;
        case 0xCB:
            id = 41;
            break;
        case 0xE5:
            id = 42;
            break;
        case 0xCE:
            id = 43;
            break;
        case 0xE8:
            id = 44;
            break;
        case 0xCC:
            id = 45;
            break;
        case 0xE6:
            id = 46;
            break;
        case 0xCD:
            id = 47;
            break;
        case 0xE7:
            id = 48;
            break;
        case 0xCF:
            id = 49;
            break;
        case 0xE9:
            id = 50;
            break;
        case 0xD0:
            id = 51;
            break;
        case 0xEA:
            id = 52;
            break;
        }
        func_00137D98(id);
        Unknown60[2]++;
        *reinterpret_cast<float*>(&UnknownAC[1]) += Unknown34 * (1.0f / 60.0f);
        Unknown34 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001374F0__14cAIUnknown5820i);
#ifdef SKIP_ASM
float cAIUnknown5820::func_001374F0(int arg)
{
    tTrickName trick;
    if (func_00137FD0(&trick, 0, arg, 0)) {
        func_00137C30(&trick, func_00137DD8(&trick) > 0);
    }
    Spin = 0;
    Flip = 0;
    BestSpin = 0;
    BestFlip = 0;
    Unknown3C = 0;
    Unknown1C = 0;
    Unknown34 = -1;
    Unknown38 = -1;
    MEM_fill(Grabs, 0, sizeof(Grabs));
    func_001375A0(arg, 0, 0, 1);
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001375A0__14cAIUnknown5820iiii);
#ifdef SKIP_ASM
// A rail starts or ends: the rail left is named and scored, then the new one noted.
float cAIUnknown5820::func_001375A0(int arg, int a, int b, int c)
{
    if (func_00138820()) {
        tRiderVoiceState* voice = reinterpret_cast<tRiderVoiceState*>(D_002C56E8);
        voice->Unknown8BB38 = 0;
        voice->Unknown8BB3C = 1;
    }
    float result = 0.0f;
    if (Unknown1C != 0) {
        Spin = func_00137D50(Spin);
        int halves = __builtin_abs(Spin / 180);
        Unknown60[3]++;
        *reinterpret_cast<float*>(&UnknownAC[2]) += Unknown38 * (1.0f / 60.0f);
        tTrickName name;
        MEM_fill(&name, 0, sizeof(name));
        reinterpret_cast<tTrickNameBits*>(&name)->rail = a;
        reinterpret_cast<tTrickNameBits*>(&name)->railSpin = halves;
        func_00137C30(&name, false);
        func_00138540(this, &name);
        result = func_00136A48();
        int points = func_00136A70();
        if (points > 0) {
            func_00137EA0(2, points, 2.5f);
            UnknownD0 += points;
            if (UnknownC4 < points) {
                UnknownC4 = points;
                *reinterpret_cast<tTrickName*>(UnknownC8) = name;
            }
        }
        func_00137BC0();
        Multiplier = arg ? 1.3f : 1.0f;
    }
    if (Unknown40 < 0) {
        Unknown40 = 0;
    }
    Unknown10 = arg;
    Unknown14 = b;
    Unknown1C = a;
    Unknown18 = c;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001377B8__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_001377B8()
{
    if (!Unknown3C) {
        Unknown3C = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001377D0);
#ifdef SKIP_ASM
// A trick is landed (which: it goes on as a rail or manual): it is named and its points counted, less the more
// often it was done lately; a rider who did not land it (Unknown418 not negative) gets nothing.
float func_001377D0(cAIUnknown5820* scoring, int which, int fakie, int steep)
{
    tTrickName trick;
    int repeats = 0;
    int named = scoring->func_00137FD0(&trick, which, fakie, steep);
    if (named) {
        if (scoring->Unknown1C) {
            scoring->Unknown20 += 0.19987728f;
        }
        if (which) {
            scoring->Unknown20 += 0.18031093f;
        }
        if (scoring->Unknown18 == 0) {
            repeats = scoring->func_00137DD8(&trick);
        }
        scoring->func_00137C30(&trick, repeats > 0);
        func_00138540(scoring, &trick);
    } else {
        repeats = 0;
    }
    if (scoring->Rider->Unknown418 >= 0) {
        scoring->func_00137BC0();
        scoring->Multiplier = 1.0f;
        return 0.0f;
    }
    float result = scoring->func_00136A48() / (repeats + 1);
    scoring->Unknown60[0] += __builtin_abs(scoring->Spin);
    scoring->Unknown60[1] += __builtin_abs(scoring->Flip);
    int points = scoring->func_00136A70() / (repeats + 1);
    if (points > 0) {
        if (repeats > 0) {
            scoring->func_00137EA0(3, points, 2.5f);
        } else {
            scoring->func_00137EA0(2, points, 2.5f);
        }
        scoring->UnknownD0 += points;
        scoring->Unknown60[4]++;
    }
    if (named && scoring->UnknownC4 < points) {
        scoring->UnknownC4 = points;
        *reinterpret_cast<tTrickName*>(scoring->UnknownC8) = trick;
    }
    float time = scoring->Unknown40 * (1.0f / 60.0f);
    if (time > 0.0f) {
        *reinterpret_cast<float*>(&scoring->UnknownAC[0]) += time;
        if (*reinterpret_cast<float*>(&scoring->UnknownAC[3]) < time) {
            *reinterpret_cast<float*>(&scoring->UnknownAC[3]) = time;
        }
    }
    if (which) {
        int count = scoring->Unknown38;
        scoring->func_00137BC0();
        scoring->Unknown38 = count + 1;
    } else {
        scoring->func_00137BC0();
    }
    scoring->Unknown1C = which;
    scoring->Multiplier = 1.0f;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137A48__14cAIUnknown5820b);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00137A48(bool value)
{
    if (value) {
        UnknownA8++;
        func_00137EA0(5, 0, 1.5f);
    } else {
        Unknown78++;
    }
    int score = func_00136A70();
    if (score > 0) {
        func_00137EA0(1, score, 1.5f);
    }
    func_00137BC0();
    return D_002C4308[0];
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137AD8__14cAIUnknown5820);
#ifdef SKIP_ASM
// One frame.
void cAIUnknown5820::func_00137AD8()
{
    if (Unknown40 >= 0) {
        Unknown40++;
    }
    if (Unknown34 >= 0) {
        ASSERT(Unknown28 >= 1.0f);
        Unknown34++;
        Unknown20 += Unknown28 * 0.000766731f;
    }
    if (Unknown38 >= 0) {
        Unknown38++;
        Unknown20 += 0.0021361208f;
    }
    if (Unknown3C > 0) {
        Unknown3C++;
    }
    int flag = Unknown0C;
    tScoreMessage* message = Messages;
    for (int i = 0; i < 10; i++, message++) {
        if (message->Type) {
            if (message->Duration > 0.0f) {
                message->Time += 0.016666668f;
                if (message->Duration <= message->Time) {
                    message->Type = 0;
                }
            }
        }
    }
    if (flag) {
        UnknownD0 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137BC0__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00137BC0()
{
    Spin = 0;
    Flip = 0;
    BestSpin = 0;
    BestFlip = 0;
    Unknown20 = 0.0f;
    Unknown3C = 0;
    Unknown1C = 0;
    Unknown34 = -1;
    Unknown38 = -1;
    Unknown40 = -1;
    Multiplier = 1.0f;
    MEM_fill(Grabs, 0, sizeof(Grabs));
    func_00137E78(0xC);
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137C30__14cAIUnknown5820PC10tTrickNameb);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00137C30(const tTrickName* trick, bool bonus)
{
    Name = *trick;
    func_001367F8(Text, trick);
    if (func_00138820()) {
        if (bonus) {
            D_002C56E8->func_001F1708();
        } else {
            D_002C56E8->func_001F0B28(reinterpret_cast<tSpeechTrick*>(const_cast<tTrickName*>(trick)), func_00136A70());
        }
    }
    if (bonus) {
        func_00137EA0(8, 0, 3.000296f);
    } else {
        func_00137EA0(7, 0, 3.000296f);
    }
    if ((trick->Word1 & 0xF00000) == 0x300000 || (trick->Word1 & 0xF0000) == 0x20000 ||
        (trick->Word1 & 0xF0000) == 0x30000 || (trick->Word1 & 0xC0000000) == 0x40000000) {
        func_00136E80();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137D50__14cAIUnknown5820i);
#ifdef SKIP_ASM
// The angle rounded to a half turn.
int cAIUnknown5820::func_00137D50(int angle)
{
    int rest = angle % 180;
    if (rest < -90) {
        int base = angle - 180;
        angle = base - rest;
    } else if (rest > 90) {
        int base = angle + 180;
        angle = base - rest;
    } else {
        angle -= rest;
    }
    return angle;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137D98__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00137D98(int id)
{
    for (int i = 0; i < 3; i++) {
        if (Grabs[i] == id || Grabs[i] == 0) {
            Grabs[i] = id;
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137DD8__14cAIUnknown5820PC10tTrickName);
#ifdef SKIP_ASM
// 93.2%: retail forms the history pointer at the first word of an entry, ours at the second.
// Counts how often the trick is among the last five, and adds it to them.
int cAIUnknown5820::func_00137DD8(const tTrickName* trick)
{
    int word0 = trick->Word0;
    unsigned int word1 = trick->Word1;
    int count = 0;
    for (int i = 0; i < 5; i++) {
        const tTrickName& entry = History[i];
        if (entry.Word0 == word0 && entry.Word1 == word1 && trick->Bytes[2] != 0x35 && trick->Bytes[0] != 0x5C) {
            count++;
        }
    }
    History[HistoryNext] = *trick;
    HistoryNext = (HistoryNext + 1) % 5;
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137E78__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00137E78(int type)
{
    for (int i = 9; i >= 0; i--) {
        if (Messages[9 - i].Type == type) {
            Messages[9 - i].Type = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137EA0__14cAIUnknown5820iif);
#ifdef SKIP_ASM
// 74.2%: the registers and block order of the first and last searches.
// Adds a message, in the place of one of its kind or of an old one.
void cAIUnknown5820::func_00137EA0(int type, int value, float duration)
{
    int slot = -1;
    if (type == 7 || type == 8) {
        for (int i = 0; i < 10; i++) {
            if (Messages[i].Type == 7) {
                slot = i;
                break;
            }
            if (Messages[i].Type == 8) {
                slot = i;
                break;
            }
        }
    }
    if (type == 0xC) {
        for (int i = 0; i < 10; i++) {
            if (Messages[i].Type == type) {
                slot = i;
                break;
            }
        }
    }
    if (slot < 0) {
        for (int i = 0; i < 10; i++) {
            if (Messages[i].Type == 0) {
                slot = i;
                break;
            }
            if (Messages[i].Time / Messages[i].Duration < 1.0f) {
                slot = i;
            }
        }
    }
    Messages[slot].set(type, value, duration);
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137FD0__14cAIUnknown5820P10tTrickNameiii);
#ifdef SKIP_ASM
// 95.4%: the registers of the flips and half turns (retail runs the loop on them and puts them back).
// Names the trick from what was done in the air or on the rail. True when there is something to score.
int cAIUnknown5820::func_00137FD0(tTrickName* trick, int which, int fakie, int steep)
{
    MEM_fill(trick, 0, sizeof(tTrickName));
    tTrickNameDef* name = reinterpret_cast<tTrickNameDef*>(trick);
    if (Unknown10) {
        Spin = -Spin;
    }
    if (Unknown1C == 4) {
        Flip = -Flip;
    }
    Spin = func_00137D50(Spin);
    Flip = func_00137D50(Flip);
    int flips = __builtin_abs(Flip / 360);
    int halves = __builtin_abs(Spin / 180);
    // how many of the flips have a turn and a half of spin of their own
    int matched = 0;
    int allFlips = flips;
    int allHalves = halves;
    while (flips > 0 && halves >= 3) {
        flips--;
        halves -= 3;
        matched++;
    }
    flips = allFlips;
    halves = allHalves;
    int column = halves;
    if (Spin > 0 || halves >= 11) {
        column = halves + 10;
    }
    int row = flips;
    if (Flip < 0 || flips >= 4) {
        row = flips + 3;
    }
    int grabs;
    for (grabs = 0; grabs < 3; grabs++) {
        if (Grabs[grabs] == 0) {
            break;
        }
    }
    int unknown = 0;
    if (Unknown1C) {
        if (Unknown10) {
            name->takeoff = 3;
        } else {
            name->takeoff = 2;
        }
    } else if (Unknown10) {
        name->takeoff = 1;
    }
    if (column < 21 && row < 7) {
        if (Unknown14 && steep) {
            name->special = D_002792F8[column][row][0];
        } else {
            name->special = D_002790A8[column][row][0];
        }
    } else {
        unknown = 1;
    }
    if (!name->special) {
        if (halves > 0) {
            if (Spin > 0) {
                name->orient = 2;
            } else {
                name->orient = 1;
            }
        }
        if (!flips) {
            name->spin = halves;
        }
        name->reps = flips;
        if (flips > 0) {
            if (matched > 0 && matched == flips) {
                if (Flip > 0) {
                    name->flip = 4;
                } else {
                    name->flip = 3;
                }
            } else if (Flip > 0) {
                name->flip = 1;
            } else {
                name->flip = 2;
            }
        }
    }
    if (flips > 0 && halves != flips * 3 && halves < 11) {
        name->postSpin = halves;
    }
    if (which) {
        name->land = 3;
    } else if (!name->special && (!matched || name->postSpin)) {
        if (fakie && !Unknown10) {
            name->land = 2;
        } else if (!halves && !flips && grabs > 0) {
            name->land = 1;
        }
    }
    if (grabs > 0) {
        name->grab = Grabs[0];
        if (grabs >= 2) {
            name->toLate = 1;
            if (grabs == 2) {
                name->lateGrab = Grabs[1];
            } else {
                name->lateGrab = 0x35;
            }
        }
    }
    if (unknown) {
        MEM_fill(trick, 0, sizeof(tTrickName));
        name->special = 0x5C;
    }
    return flips > 0 || halves > 0 || grabs > 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138460__14cAIUnknown5820P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00138460(cBxReplayFrame* frame)
{
    StateSize = 0x1A0;
    StateMarker = 0xDEADBF20;
    frame->write(reinterpret_cast<const char*>(this), 0x1A0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138488__14cAIUnknown5820P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00138488(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x1A0);
    ASSERT(StateSize == 0x1A0);
    func_001367F8(Text, &Name);
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001384C8);
#ifdef SKIP_ASM
// Whether the rider's animation allows it (descriptive account).
extern "C" int func_001384C8(void* object, int clip)
{
    switch (clip) {
    case 0:
        return 0;
    case 15:
    case 16:
    case 23:
    case 24:
    case 25:
    case 26:
    case 45:
    case 46:
        return 1;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138508);
#ifdef SKIP_ASM
extern "C" int func_00138508(void* object, int clip)
{
    switch (clip) {
    case 0:
    case 15:
    case 16:
    case 23:
    case 24:
    case 25:
    case 26:
    case 45:
    case 46:
        return 0;
    default:
        return 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138540);
#ifdef SKIP_ASM
// 75%: the loop's pointer and registers differ and retail keeps the bit arrays' addresses; the list is
// done[0] the index into D_00284E18, done[1..2] and done[3..4] two sets of bits.
// Ticks the trick off in the track's list of tricks to do, without the parts the list does not look at.
void func_00138540(cAIUnknown5820* scoring, const tTrickName* trick)
{
    tTrickName name = *trick;
    tTrickNameBits* bits = reinterpret_cast<tTrickNameBits*>(&name);
    if ((name.Word1 & 0xF0000) == 0x10000) {
        bits->takeoff = 0;
    }
    bits->toLate = 0;
    bits->orient = 0;
    if ((name.Word1 & 0xF00000) == 0x200000) {
        bits->land = 0;
    }
    if ((name.Word1 & 0xF00000) == 0x100000) {
        bits->land = 0;
    }
    if ((name.Word1 & 0x7000000) == 0x1000000) {
        bits->reps = 0;
    }
    cReplay* replay = D_002852F8.getGame()->Unknown38;
    cBoarder* rider = scoring->Rider;
    if (replay && replay->State && replay->State < 10) {
        return;
    }
    if (D_002852F8.getGame()->LessonMan) {
        return;
    }
    int player = reinterpret_cast<const tScoringRiderEntry*>(rider->Unknown464)->Unknown54;
    if (player < 0) {
        return;
    }
    int* done = D_0027A598.func_00154A38(player);
    int* done2 = D_0027A598.func_00154A70(
        reinterpret_cast<const tScoringRiderEntry*>(scoring->Rider->Unknown464)->Unknown54);
    int first = D_00284E18[done[0]] * 50;
    int found = -1;
    for (int i = first; i < first + 50; i++) {
        if (name.Word0 == D_002780B8[i].Word0 && name.Word1 == D_002780B8[i].Word1) {
            found = i % 50;
            break;
        }
    }
    if (found == -1) {
        return;
    }
    int high = found >= 0x1F;
    if (high) {
        found -= 30;
    }
    int* ticked = done + 3;
    if (!((ticked[high] >> found) & 1) && !(((done + 1)[high] >> found) & 1)) {
        ticked[high] |= 1 << found;
        done2[high] |= 1 << found;
        D_002C56E8->func_00201088();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138820__14cAIUnknown5820);
#ifdef SKIP_ASM
// 50.5%: retail reads the rider before the game and tests the sign with `slti` (the rest is the order of the
// prologue); behaviour_diff is clean.
// Whether the rider is the one followed and not in a replayed part.
bool cAIUnknown5820::func_00138820()
{
    bool result = false;
    cBoarder* rider = Rider;
    if (D_002852F8.getGame()->func_001880F0(rider->Unknown460)) {
        result = Rider->Unknown418 < 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", _GLOBAL_$I$func_001367F8);
