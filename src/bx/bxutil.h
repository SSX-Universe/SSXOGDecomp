// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef BX_BXUTIL_H
#define BX_BXUTIL_H

// Pseudo-random number generator: a 192-bit add-with-carry state, as in the SSX 3 decomp's bx/bxutil.h. The
// game keeps one per stream (BXrandom, AIrandom, GMrandom) so replays and network games can save and restore
// each one.
class cBxReplayFrame;

class cRandom {
public:
    cRandom() { init(); }

    void init();
    void seed(unsigned int seed);
    unsigned int random();
    // Save the state to a replay frame and restore it.
    void func_00213410(cBxReplayFrame* data);
    void func_00213428(cBxReplayFrame* data);

    /* 0x00 */ unsigned int Seed[6];
};

extern cRandom BXrandom; // 0x00345E58
extern cRandom D_002985B8; // SSX 3's AIrandom

void BXsrand(unsigned int seed);
unsigned int BXrand();
void func_002109D0(unsigned int seed); // seeds the AI stream
unsigned int func_002109E0(); // SSX 3's _AIrand
float AIfrand(float lo, float hi);
float AIrangernd(float c, float r);
// Save the AI stream's state to a replay frame and restore it.
void func_00210AB8(cBxReplayFrame* data);
void func_00210AC8(cBxReplayFrame* data);

// A random float in [0, range), from the mantissa of a BXrand value (as in SSX 3's bx/bxutil.h).
inline float frand(float range)
{
    union {
        unsigned int i;
        float f;
    } value;
    value.i = (BXrand() & 0x7FFFFF) | 0x3F800000;
    return (value.f - 1.0f) * range;
}

// A random float in [lo, hi).
inline float frand(float lo, float hi)
{
    union {
        unsigned int i;
        float f;
    } value;
    value.i = (BXrand() & 0x7FFFFF) | 0x3F800000;
    return lo + (hi - lo) * (value.f - 1.0f);
}

#endif /* BX_BXUTIL_H */
