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
        return -10;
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
    SNDVOICEI_free(voice + platsettings()->hwvoices);
}
#endif

INCLUDE_ASM("snd/cmn/srandom", SNDPLATFORM_outputcaps);
#ifdef SKIP_ASM
// 85.1%: same logic, checked against the assembly; register choice and instruction order differ
// Fills in what the PS2 can do and the default settings.
extern "C" int SNDPLATFORM_outputcaps(void)
{
    unsigned char* g = reinterpret_cast<unsigned char*>(&sndgs);
    SNDPLATSETTINGS* s = platsettings();

    s->minrate = 24000;
    s->maxrate = 48000;
    s->minchannels = 1;
    s->maxchannels = 2;
    s->maxswvoices = 32;
    s->maxhwvoices = 48;
    g[0x9] = 0;
    g[0xA] = 4;
    g[0xB] = 40;
    g[0xC] = 36;
    g[0xD] = 72;
    g[0xE] = 68;
    s->outputrate = 48000;
    s->outputchannels = 2;
    s->swvoices = 8;
    s->hwvoices = 48;
    s->Unknown27 = 0;
    s->modulepath = reinterpret_cast<const char*>(kDefaultModulePath[0]);
    s->loadmodules = 1;
    s->Unknown2D = 0;
    s->numoutputs = 2;
    s->outputflags[0] = 40;
    s->outputflags[1] = 36;
    *reinterpret_cast<unsigned short*>(g + 0x38) = 0;
    *reinterpret_cast<unsigned short*>(g + 0x3C) = 0x4000;
    *reinterpret_cast<unsigned short*>(g + 0x3E) = 0xC000;
    *reinterpret_cast<unsigned short*>(g + 0x40) = 0;
    *reinterpret_cast<unsigned short*>(g + 0x42) = 0x8000;
    *reinterpret_cast<unsigned short*>(g + 0x44) = 0x2000;
    *reinterpret_cast<unsigned short*>(g + 0x46) = 0xE000;
    *reinterpret_cast<unsigned short*>(g + 0x48) = 0xA000;
    *reinterpret_cast<unsigned short*>(g + 0x4A) = 0xE000;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/srandom", SNDPLATFORM_outputset);
#ifdef SKIP_ASM
// 98.8%: same logic, checked against the assembly; register choice and instruction order differ
// Brings the settings within the capabilities, and sets every voice's volume again if the channel count changed.
extern "C" int SNDPLATFORM_outputset(void)
{
    int i;
#define s platsettings()

    if (s->maxhwvoices < s->hwvoices) {
        s->hwvoices = s->maxhwvoices;
    }
    if (s->maxswvoices < s->swvoices) {
        s->swvoices = s->maxswvoices;
    }
    sndgs.voicestotal = s->hwvoices + s->swvoices;
    if (s->outputchannels < s->minchannels) {
        s->outputchannels = s->minchannels;
    }
    if (s->maxchannels < s->outputchannels) {
        s->outputchannels = s->maxchannels;
    }
    if (s->outputrate <= 24000) {
        s->outputrate = 24000;
    } else {
        s->outputrate = 48000;
    }
    if (sndgs.installed && SndDrvPs2.outputchannels != s->outputchannels) {
        for (i = 0; i < sndgs.voicestotal; i++) {
            CHANPUB* chan = &sndgs.chan[i];

            if (chan->status == 1 && chan->masterchan >= 0) {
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
