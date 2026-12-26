#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"

extern signed char gPanLevels[256][2]; // each output channel's level, by azimuth

// Retail has this inside its callers as well as out of line.
static inline int levelcurve(int level)
{
    return level + (level - level * level / 127);
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_precalcaztospkrvol);
#ifdef SKIP_ASM
// Builds the table of how loud each output channel is for each of 256 azimuths, from where the speakers are.
extern "C" void SNDI_precalcaztospkrvol(void)
{
    int i;

    for (i = 0; i < 256; i++) {
        int azimuth = i << 8;
        int count;
        int ch;
        int near;
        int far;
        int total;

        if (sndgs.sso.set.outputchannels == 1) {
            gPanLevels[i][0] = 127;
            continue;
        }
        for (ch = 0; ch < sndgs.sso.set.outputchannels; ch++) {
            gPanLevels[i][ch] = 0;
        }
        count = sndgs.sso.set.outputchannels;
        const unsigned short* speaker =
            reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&sndgs) + 0x34) + count * 2;
        if (azimuth <= speaker[0]) {
            near = speaker[0] - azimuth;
            int wrap = azimuth + 0x10000;
            far = wrap - speaker[count - 1];
            total = near + far;
            gPanLevels[i][0] = levelcurve(far * 127 / total);
            gPanLevels[i][count - 1] = levelcurve(near * 127 / total);
        } else if (azimuth >= speaker[count - 1]) {
            far = azimuth - speaker[count - 1];
            int wrap = speaker[0] + 0x10000;
            near = wrap - azimuth;
            total = near + far;
            gPanLevels[i][0] = levelcurve(far * 127 / total);
            gPanLevels[i][count - 1] = levelcurve(near * 127 / total);
        } else {
            for (ch = 0; ch < sndgs.sso.set.outputchannels; ch++) {
                if (azimuth >= speaker[ch] && speaker[ch + 1] >= azimuth) {
                    near = azimuth - speaker[ch];
                    far = speaker[ch + 1] - azimuth;
                    total = near + far;

                    gPanLevels[i][ch] = levelcurve(far * 127 / total);
                    gPanLevels[i][ch + 1] = levelcurve(near * 127 / total);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_aztospkrvol);
#ifdef SKIP_ASM
// The level of each output channel for an azimuth.
extern "C" void SNDI_aztospkrvol(int azimuth, signed char* levels)
{
    int index = azimuth >> 8;

    for (int i = 0; i < sndgs.sso.set.outputchannels; i++) {
        levels[i] = gPanLevels[index][i];
    }
}
#endif

INCLUDE_ASM("snd/cmn/satospkr", SNDI_curvelevel);
#ifdef SKIP_ASM
// Curves a 0 to 127 level: near twice the level when low, 127 at the top.
extern "C" int SNDI_curvelevel(int level)
{
    return levelcurve(level);
}
#endif

#ifdef SKIP_ASM
signed char gPanLevels[256][2] = { 0 };
#endif
