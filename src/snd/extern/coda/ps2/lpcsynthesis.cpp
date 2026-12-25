#include "common.h"

#ifdef SKIP_ASM

#endif

INCLUDE_ASM("snd/extern/coda/ps2/lpcsynthesis", func_00232660);
#ifdef SKIP_ASM
// 7.3%: the original is hand-written assembly; this C++ does the same, checked against the assembly
// The original is assembly. MicroTalk's synthesis filter: 12 taps, all poles, in place over count blocks of 12
// samples (at least one). The history has the newest sample first.
extern "C" void func_00232660(int count, const float* lpc, float* history, float* data)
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

            for (k = 0; k < 12; k++) {
                y += lpc[k] * past[k];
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
