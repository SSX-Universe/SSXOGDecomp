#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#endif

INCLUDE_ASM("snd/cmn/s3dlow", SND3dpos);
#ifdef SKIP_ASM
// 99.6%: same logic, checked against the assembly; register choice and instruction order differ
// Moves a sound: every channel gets the azimuth and the elevation, at most a quarter turn.
extern "C" int SND3dpos(int handle, int azimuth, int elevation)
{
    int voice;
    int key;

    if (!D_0029A808.installed) {
        return -10;
    }
    azimuth &= 0xFFFF;
    if (elevation >= 0x4000) {
        elevation = 0x3FFF;
    } else if (elevation < -0x4000) {
        elevation = -0x4000;
    }
    SNDSYS_entercritical();
    voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &D_0029A808.chan[key];

            chan->elevation = elevation;
            chan->azimuth = azimuth;
            SNDPLATFORM_set3dpos(key);
        }
    }
    SNDSYS_leavecritical();
    return voice;
}
#endif
