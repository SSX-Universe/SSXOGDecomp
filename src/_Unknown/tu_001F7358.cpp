#include "common.h"

// A curve of four points, in rising order of input.
struct tSoundCurve {
    /* 0x0 */ short In[4];
    /* 0x8 */ short Out[4];
};
extern tSoundCurve kSoundCurves[];

INCLUDE_ASM("_Unknown/tu_001F7358", interpolateSoundCurve__Fii);
#ifdef SKIP_ASM
// The curve's output for an input, interpolated between its points and held at the ends.
int interpolateSoundCurve(int curve, int input)
{
    tSoundCurve* points = &kSoundCurves[curve];
    for (int i = 1; i < 4; i++) {
        if (input >= points->In[i - 1] && input < points->In[i]) {
            int range = points->In[i] - points->In[i - 1];
            int height = points->Out[i] - points->Out[i - 1];
            return points->Out[i - 1] + (input - points->In[i - 1]) * height / range;
        }
    }
    if (input < points->In[0]) {
        return points->Out[0];
    }
    if (input > points->In[3]) {
        return points->Out[3];
    }
    return 0;
}
#endif
