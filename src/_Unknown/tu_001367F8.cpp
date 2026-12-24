#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bxassert.h"
#include "main/game.h"
#include "replay/frame.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"

#include <string.h>

extern "C" void func_001367F8(char* text, const tTrickName* trick);
extern cBXAudio* D_002C56E8;
extern float D_002C4308[];
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_001367F8);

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

INCLUDE_ASM("_Unknown/tu_001367F8", func_001371F0__14cAIUnknown5820i);

INCLUDE_ASM("_Unknown/tu_001367F8", func_001372C8__14cAIUnknown5820i);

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
        if (History[i].Word0 == word0 && History[i].Word1 == word1 && trick->Bytes[2] != 0x35 &&
            trick->Bytes[0] != 0x5C) {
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
// 68.6%: the registers of the first search differ, and retail indexes the messages in the last one.
// Adds a message, in the place of one of its kind or of an old one.
void cAIUnknown5820::func_00137EA0(int type, int value, float duration)
{
    int slot = -1;
    if (type == 7 || type == 8) {
        tScoreMessage* message = Messages;
        for (int i = 0; i < 10; i++, message++) {
            if (message->Type == 7) {
                slot = i;
                break;
            }
            if (message->Type == 8) {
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
    tScoreMessage* message = &Messages[slot];
    message->Type = type;
    message->Value = value;
    message->Duration = duration;
    message->Time = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00137FD0__14cAIUnknown5820P10tTrickNameiii);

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

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138508);

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138540);

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138820__14cAIUnknown5820);
#ifdef SKIP_ASM
// 50.5%: retail reads the rider before the game and tests the sign with `slti`.
// Whether the rider is the one followed and not in a replayed part.
bool cAIUnknown5820::func_00138820()
{
    bool result = false;
    if (D_002852F8.getGame()->func_001880F0(Rider->Unknown460)) {
        result = Rider->Unknown418 < 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001367F8", func_00138878);
