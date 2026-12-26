#include "common.h"

#ifdef SKIP_ASM
#include "snd_platform.h"

extern unsigned int SNDIrandseed[6]; // the random generator's state
extern int kDefaultModulePath[];           // the default module path

static inline int setbend(int handle, int bend)
{
    int voice = SNDVOICEI_get(handle);

    if (voice >= 0) {
        int key = -1;

        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &sndgs.chan[key];

            if (chan->pitchbend == bend || chan->bendrange == 0) {
                return 0;
            }
            chan->pitchbend = bend;
            chan->detunepitch = 0;
            iSNDcalcpitch(key);
            SNDPLATFORM_setpitch(key);
        }
    }
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/srandom", iSNDrandom);
#ifdef SKIP_ASM
// Adds the words of the state into each other with carry, then counts the state up.
extern "C" unsigned int iSNDrandom()
{
    unsigned int result;
    unsigned int carry = 0;

    result = SNDIrandseed[5] + SNDIrandseed[4];
    if (result < SNDIrandseed[5] || result < SNDIrandseed[4]) {
        carry = 1;
    }
    SNDIrandseed[4] = result;
    result = result + SNDIrandseed[3] + carry;
    carry = result < SNDIrandseed[3];
    SNDIrandseed[3] = result;
    result = result + SNDIrandseed[2] + carry;
    carry = result < SNDIrandseed[2];
    SNDIrandseed[2] = result;
    result = result + SNDIrandseed[1] + carry;
    carry = result < SNDIrandseed[1];
    SNDIrandseed[1] = result;
    result = result + SNDIrandseed[0] + carry;
    SNDIrandseed[0] = result;
    if (++SNDIrandseed[5] == 0) {
        if (++SNDIrandseed[4] == 0) {
            if (++SNDIrandseed[3] == 0) {
                if (++SNDIrandseed[2] == 0) {
                    if (++SNDIrandseed[1] == 0) {
                        result = ++SNDIrandseed[0];
                    }
                }
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/srandom", SNDpitchbend);
#ifdef SKIP_ASM
// Bends a sound's pitch.
extern "C" int SNDpitchbend(int handle, int bend)
{
    int result;

    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    SNDSYS_entercritical();
    result = setbend(handle, bend);
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/srandom", SNDI_pitchbend);
#ifdef SKIP_ASM
// The same without the checks and the lock.
extern "C" int SNDI_pitchbend(int handle, int bend)
{
    return setbend(handle, bend);
}
#endif

INCLUDE_ASM("snd/cmn/srandom", SNDI_mixervoicedone);
#ifdef SKIP_ASM
// The software mixer's "voice finished" call: it counts from the first software voice.
extern "C" void SNDI_mixervoicedone(int voice)
{
    SNDVOICEI_free(voice + platsettings()->voicesspu);
}
#endif

INCLUDE_ASM("snd/cmn/srandom", SNDPLATFORM_outputcaps);
#ifdef SKIP_ASM
// The order of the stores is worked out from the registers of the constants.
// Fills in what the PS2 can do and the default settings.
extern "C" int SNDPLATFORM_outputcaps(void)
{
    unsigned char* g = reinterpret_cast<unsigned char*>(&sndgs);
    SNDPLATSETTINGS* s = platsettings();
    s->voicesspumax = 48;
    s->voicesmaincpumax = 32;
    s->outputratemin = 24000;
    s->outputratemax = 48000;
    s->outputchannelsmin = 1;
    s->Unknown09 = 0;
    s->outputchannelsmax = 2;
    s->capnumrendermodes = 4;
    s->caprendermode[2] = RENDERMODE_SURROUND | RENDERMODE_SPU;
    s->caprendermode[0] = RENDERMODE_PAN | RENDERMODE_SPU;
    s->caprendermode[1] = RENDERMODE_PAN | RENDERMODE_MAINCPU;
    s->caprendermode[3] = RENDERMODE_SURROUND | RENDERMODE_MAINCPU;
    s->numrendermodes = 2;
    s->rendermode[0] = RENDERMODE_PAN | RENDERMODE_SPU;
    s->voicesmaincpu = 8;
    s->rendermode[1] = RENDERMODE_PAN | RENDERMODE_MAINCPU;
    s->Unknown2D = 0;
    s->Unknown27 = 0;
    s->voicesspu = 48;
    s->outputchannels = 2;
    s->speaker[4] = 0x4000;
    s->speaker[5] = 0xC000;
    s->speaker[7] = 0x8000;
    int eighth = 0x2000; // made before the tenth, stored after it: retail has them in this order
    s->speaker[10] = 0xA000;
    s->speaker[8] = eighth;
    s->outputrate = 48000;
    s->speaker[2] = 0;
    s->loadiopmodules = 1;
    s->iopmodulepath = reinterpret_cast<const char*>(kDefaultModulePath[0]);
    s->speaker[6] = 0;
    s->speaker[9] = s->speaker[11] = 0xE000;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/srandom", SNDPLATFORM_outputset);
#ifdef SKIP_ASM
// Brings the settings within the capabilities, and sets every voice's volume again if the channel count changed.
extern "C" int SNDPLATFORM_outputset(void)
{
    int i;
// Retail works the settings' address out again at each use, not once into a register.
#define s platsettings()

    if (s->voicesspumax < s->voicesspu) {
        s->voicesspu = s->voicesspumax;
    }
    if (s->voicesmaincpumax < s->voicesmaincpu) {
        s->voicesmaincpu = s->voicesmaincpumax;
    }
    sndgs.voicestotal = s->voicesspu + s->voicesmaincpu;
    if (s->outputchannels < s->outputchannelsmin) {
        s->outputchannels = s->outputchannelsmin;
    }
    if (s->outputchannelsmax < s->outputchannels) {
        s->outputchannels = s->outputchannelsmax;
    }
    if (s->outputrate <= 24000) {
        s->outputrate = 24000;
    } else {
        s->outputrate = 48000;
    }
    if (sndgs.installed && SndDrvPs2.outputchannels != s->outputchannels) {
        for (i = 0; i < sndgs.voicestotal; i++) {
            if (sndgs.chan[i].status == CHANSTATUS_PLAYING && sndgs.chan[i].masterchan >= 0) {
                SNDPLATFORM_setvol(i);
            }
        }
    }
    SndDrvPs2.outputchannels = s->outputchannels;
#undef s
    return 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
unsigned int SNDIrandseed[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x0702C49C, 0x9E353F7D, 0x6FDF3B64 };

int kDefaultModulePath[1] = { reinterpret_cast<int>("host0:") };
#endif
