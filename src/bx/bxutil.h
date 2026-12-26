// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef BX_BXUTIL_H
#define BX_BXUTIL_H

// The bits of a float: random mantissa bits with the exponent of 1.0 give a value in [1, 2). Descriptive names.
#define FLOAT_MANTISSA_MASK 0x7FFFFF
#define FLOAT_ONE_BITS 0x3F800000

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
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x00 */ unsigned int Seed[6];
};

extern cRandom BXrandom; // 0x00345E58
extern cRandom AIrandom; // SSX 3's AIrandom

void BXsrand(unsigned int seed);
unsigned int BXrand();
void seedAIRandom(unsigned int seed); // seeds the AI stream
unsigned int _AIrand(); // SSX 3's _AIrand
float AIfrand(float lo, float hi);
float AIrangernd(float c, float r);
// Save the AI stream's state to a replay frame and restore it.
void saveAIRandom(cBxReplayFrame* data);
void restoreAIRandom(cBxReplayFrame* data);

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
