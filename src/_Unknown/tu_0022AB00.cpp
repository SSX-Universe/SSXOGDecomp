#include "common.h"

#ifdef SKIP_ASM
#include "snd_platform.h"

extern unsigned int D_0029AC48[6]; // the random generator's state
extern int D_0029AC90[];           // the default module path

static inline int setbend(int handle, int bend)
{
    int voice = SNDVOICEI_get(handle);

    if (voice >= 0) {
        int key = -1;

        while (iSNDpatchkey(voice, &key)) {
            CHANPUB* chan = &D_0029A808.chan[key];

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

INCLUDE_ASM("_Unknown/tu_0022AB00", iSNDrandom);
#ifdef SKIP_ASM
// 84.0%: same logic, checked against the assembly; register choice and instruction order differ
// Adds the words of the state into each other with carry, then counts the state up.
extern "C" unsigned int iSNDrandom(void)
{
    unsigned int a = D_0029AC48[5] + D_0029AC48[4];
    unsigned int carry = a < D_0029AC48[5] || a < D_0029AC48[4];

    D_0029AC48[4] = a;
    a += D_0029AC48[3] + carry;
    carry = a < D_0029AC48[3];
    D_0029AC48[3] = a;
    a += D_0029AC48[2] + carry;
    carry = a < D_0029AC48[2];
    D_0029AC48[2] = a;
    D_0029AC48[5]++;
    a += D_0029AC48[1] + carry;
    carry = a < D_0029AC48[1];
    D_0029AC48[1] = a;
    a += D_0029AC48[0] + carry;
    D_0029AC48[0] = a;
    if (D_0029AC48[5] == 0) {
        if (++D_0029AC48[4] == 0) {
            if (++D_0029AC48[3] == 0) {
                if (++D_0029AC48[2] == 0) {
                    if (++D_0029AC48[1] == 0) {
                        a = D_0029AC48[0] = a + 1;
                    }
                }
            }
        }
    }
    return a;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022AB00", func_0022ABF0);
#ifdef SKIP_ASM
// Bends a sound's pitch.
extern "C" int func_0022ABF0(int handle, int bend)
{
    int result;

    if (!D_0029A808.installed) {
        return -10;
    }
    SNDSYS_entercritical();
    result = setbend(handle, bend);
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022AB00", func_0022ACD8);
#ifdef SKIP_ASM
// The same without the checks and the lock.
extern "C" int func_0022ACD8(int handle, int bend)
{
    return setbend(handle, bend);
}
#endif

INCLUDE_ASM("_Unknown/tu_0022AB00", func_0022AD90);
#ifdef SKIP_ASM
// The software mixer's "voice finished" call: it counts from the first software voice.
extern "C" void func_0022AD90(int voice)
{
    SNDVOICEI_free(voice + platsettings()->hwvoices);
}
#endif

INCLUDE_ASM("_Unknown/tu_0022AB00", SNDPLATFORM_outputcaps);
#ifdef SKIP_ASM
// 85.1%: same logic, checked against the assembly; register choice and instruction order differ
// Fills in what the PS2 can do and the default settings.
extern "C" int SNDPLATFORM_outputcaps(void)
{
    unsigned char* g = reinterpret_cast<unsigned char*>(&D_0029A808);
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
    s->modulepath = reinterpret_cast<const char*>(D_0029AC90[0]);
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

INCLUDE_ASM("_Unknown/tu_0022AB00", SNDPLATFORM_outputset);
#ifdef SKIP_ASM
// 75.4%: same logic, checked against the assembly; register choice and instruction order differ
// Brings the settings within the capabilities, and sets every voice's volume again if the channel count changed.
extern "C" int SNDPLATFORM_outputset(void)
{
    SNDPLATSETTINGS* s = platsettings();
    int i;

    if (s->maxhwvoices < s->hwvoices) {
        s->hwvoices = s->maxhwvoices;
    }
    if (s->maxswvoices < s->swvoices) {
        s->swvoices = s->maxswvoices;
    }
    D_0029A808.voicestotal = s->hwvoices + s->swvoices;
    if (s->outputchannels < s->minchannels) {
        s->outputchannels = s->minchannels;
    }
    if (s->maxchannels < s->outputchannels) {
        s->outputchannels = s->maxchannels;
    }
    s->outputrate = s->outputrate <= 24000 ? 24000 : 48000;
    if (D_0029A808.installed && D_0029AD00.outputchannels != s->outputchannels) {
        for (i = 0; i < D_0029A808.voicestotal; i++) {
            CHANPUB* chan = &D_0029A808.chan[i];

            if (chan->status == 1 && chan->masterchan >= 0) {
                SNDPLATFORM_setvol(i);
            }
        }
    }
    D_0029AD00.outputchannels = s->outputchannels;
    return 0;
}
#endif
