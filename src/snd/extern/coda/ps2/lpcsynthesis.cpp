#include "common.h"

#ifdef SKIP_ASM

#endif

INCLUDE_ASM("snd/extern/coda/ps2/lpcsynthesis", lpcsynthesis);
#ifdef SKIP_ASM
// 8.8%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly. MicroTalk's synthesis filter: 12 taps, all poles, in place over count blocks of 12
// samples (at least one). The history has the newest sample first.
extern "C" void lpcsynthesis(int count, const float* lpc, float* history, float* data)
{
    float past[12];
    int i;
    int k;

    for (k = 0; k < 12; k++) {
        past[k] = history[k];
    }
    do {
        for (i = 0; i < 12; i++) {
            float y = data[i];

            // the order of the sum is retail's: after a block's first sample the newest history comes last
            for (k = i == 0 ? 0 : 1; k < 12; k++) {
                y += lpc[k] * past[k];
            }
            if (i != 0) {
                y += lpc[0] * past[0];
            }
            for (k = 11; k > 0; k--) {
                past[k] = past[k - 1];
            }
            past[0] = y;
            data[i] = y;
        }
        data += 12;
        count--;
    } while (count > 0);
    for (k = 0; k < 12; k++) {
        history[k] = past[k];
    }
}
#endif
