#include "bxassert.h"
#include "common.h"

#ifdef SKIP_ASM
#include "eeasm.h"
#include "snd_platform.h"

// The PS2 and IOP calls, by address where Sony's library has no names here.
extern "C" {
void SNDI_memcpy(void* dest, const void* src, int size); // copy
void SNDI_memclear(void* dest, int size);                  // clear
int func_00246510(int wait, int command, ...);             // sceSdRemote
void func_002463C8(void);                                  // sceSdRemoteInit
int func_00246720(int);
void func_00266A80(int);                                   // sceSifInitRpc
void func_00268138(void);                                  // sceSifInitIopHeap
int func_00268630(const char* path, int args, const char* argp); // sceSifLoadModule
void* func_002681C8(int size);                             // sceSifAllocIopHeap
void func_00268238(void* mem);                             // sceSifFreeIopHeap
void func_00266668(void* buffer, int size);                // sceSifSetCmdBuffer
void func_00266698(int command, void (*handler)(void*, void*), void* data); // sceSifAddCmdHandler
void func_00266830(int mode, void* packet, int size, void* src, void* dest, int extra); // sceSifSendCmd
int func_002649A0(SNDSIFDMA* dma, int count);              // sceSifSetDma
int func_00264980(int id);                                 // sceSifDmaStat
void func_00264500(void);                                  // SleepThread
void func_00264510(int thread);                            // iWakeupThread
int func_002644D0(void);                                   // GetThreadId
void func_00264470(int thread, int priority);              // ChangeThreadPriority
void func_00264600(int sema);                              // SignalSema
void DeleteSema(int sema);
int CreateSema(void* param);
void WaitSema(int sema);
int CreateThread(void* param);
void StartThread(int thread, void* arg);
void FlushCache(int mode);
void SNDDRV_initfx(int value, int param);
void SNDDRV_queuedownload(void* a, int b, int c, int d);
void SNDDRV_kicktransfers(void);
void MIX_create(void* output);
void MIX_destroy(void);
void MIX_audio(short** mix, int samples); // the software mixer: a block of samples into both channels
void MIX_stop(int voice);
void MIX_setvol(int voice, float* levels, float volume);
void MIX_setfxlevel(int voice, float level);
void MIX_setpitch(int voice, int pitch);
void MIX_settimemult(int voice, int value);
void MIX_setclip(int voice, int value);
void MIX_sethighpass(int voice, int value);
void MIX_setlowpass(int voice, float value);
void SNDI_mixervoicedone(int voice);
int SNDSYSI_timerservice(int ms);
void SNDDRV_sifcmdhandler(void* packet, void* data);
void SNDDRV_thread(void);
int SNDDRV_wakethread(void);
}

extern int gSndPlatformStarted[];      // set once the PS2 side has been started
extern char D_0029AC80[];
extern char D_0029AE90[];
extern unsigned int gSndStartCmd[];
extern unsigned int gSndServeCmd[];
extern char gSndMixBuffer[];
extern int D_0029FAB8[];
extern char snddrvthreadstack[];     // the server thread's stack
extern int snddrvthreadid[];      // the server thread
extern char D_002BE1E0[];     // the IOP modules' names
extern char D_002BE1F0[];
extern char D_002BE220[];
extern char D_002BE230[];
extern char D_002BE260[];
extern char D_002BE270[];
extern char D_002C8FF0[];     // gp
extern int snddrvthreadparam[];      // the thread's parameters
extern SNDSIFDMA gSndMixSifDma;
extern char gSndSifCmdBuffer[];
extern unsigned int snddrvcmdbuffer[];
extern char D_002D0220[];

static inline void append(char* dest, const char* src)
{
    while (*dest != 0) {
        dest++;
    }
    while (*src != 0) {
        *dest++ = *src++;
    }
    *dest = 0;
}

// Loads an IOP module from the module path, or else from the second place.
static inline int loadmodule(const char* name, const char* fallback)
{
    char path[0x80];
    char* d = path;
    const char* s = platsettings()->modulepath;

    while (*s != 0) {
        *d++ = *s++;
    }
    *d = 0;
    append(path, name);
    if (func_00268630(path, 0, 0) >= 0) {
        return 0;
    }
    return func_00268630(fallback, 0, 0) < 0 ? -1 : 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDDRV_sifcmdhandler);
#ifdef SKIP_ASM
// 75.0%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Commands from the IOP module: its buffer's address, or the state of its voices.
extern "C" void SNDDRV_sifcmdhandler(void* packet, void* data)
{
    int* command = static_cast<int*>(packet);

    switch (command[4]) {
    case 0:
        static_cast<int*>(data)[200] = command[5];
        break;
    case 1:
        SNDI_memcpy(D_0029AE90, reinterpret_cast<void*>(command[1] | 0x20000000), 0xC0);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDDRV_thread);
#ifdef SKIP_ASM
// 56.3%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// The server thread, woken by the SPU2 each time half of the mix buffer has played.
extern "C" void SNDDRV_thread(void)
{
    for (;;) {
        func_00264500();
        SNDI_mutexlock();
        void (*before)(int) = *reinterpret_cast<void (**)(int)>(reinterpret_cast<char*>(&sndgs) + 0x10C);
        if (before != 0) {
            before(0xBB);
        }
        SNDSYSI_timerservice(0xBB);
        if (SndDrvPs2.iopbuffer != 0) {
            if (platsettings()->outputrate != 24000) {
                MIX_audio(SndDrvPs2.mix, 0x100);
            } else {
                // half the samples, each then doubled in place from the end
                MIX_audio(SndDrvPs2.mix, 0x80);
                for (int ch = 0; ch < 2; ch++) {
                    short* src = SndDrvPs2.mix[ch] + 0x7F;
                    short* dest = SndDrvPs2.mix[ch] + 0xFE;

                    for (int i = 0x7F; i >= 0; i--) {
                        dest[0] = *src;
                        dest[1] = *src;
                        src--;
                        dest -= 2;
                    }
                }
            }
            SndDrvPs2.dma.dest = SndDrvPs2.iopbuffer + SndDrvPs2.mixhalf * 0x400;
            func_002649A0(&SndDrvPs2.dma, 1);
            SndDrvPs2.mixhalf = SndDrvPs2.mixhalf != 0 ? 0 : 1;
        }
        void (*after)(void) = *reinterpret_cast<void (**)(void)>(reinterpret_cast<char*>(&sndgs) + 0x110);
        if (after != 0) {
            after();
        }
        SNDI_mutexunlock();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_init);
#ifdef SKIP_ASM
// 63.4%: checked against the assembly; the same calls and stores, and retail's size. Registers, instruction order and
//   // layout differ
// Loads the IOP modules, sets the SPU2 up, starts the server thread, the software mix and the link with the IOP.
extern "C" int SNDPLATFORM_init(void)
{
    SNDPLATSETTINGS* s = platsettings();
    int i;

    SndDrvPs2.Unknown39C4 = 0x8000;
    SndDrvPs2.Unknown39C2 = 0x141;
    if (gSndPlatformStarted[0] == 0) {
        func_00266A80(0);
        func_00268138();
    }
    if (s->loadmodules != 0 && gSndPlatformStarted[0] == 0) {
        if (loadmodule(D_002BE1E0, D_002BE1F0) < 0) {
            return -1;
        }
        if (loadmodule(D_002BE220, D_002BE230) < 0) {
            return -1;
        }
        if (loadmodule(D_002BE260, D_002BE270) < 0) {
            return -1;
        }
    }
    if (gSndPlatformStarted[0] == 0) {
        func_002463C8();
        func_00246510(1, 0x8000, 0);
        for (i = 0; i < 2; i++) {
            func_00246510(1, 0x8010, 0x980 | i, 0x3FFF);
            func_00246510(1, 0x8010, 0xA80 | i, 0x3FFF);
        }
        *reinterpret_cast<void**>(reinterpret_cast<char*>(platstate()) + 0x30C) = func_002681C8(0x3000);
        *reinterpret_cast<int*>(reinterpret_cast<char*>(platstate()) + 0x314) = 0;
        SndDrvPs2.Unknown3BCC = func_00246720(5);
    }

    sndgs.installed = 1;
    SNDSYS_add100hzclient(SNDDRV_kicktransfers);
    sndgs.installed = 0;

    if (gSndPlatformStarted[0] == 0) {
        snddrvthreadparam[1] = reinterpret_cast<int>(SNDDRV_thread);
        snddrvthreadparam[2] = reinterpret_cast<int>(snddrvthreadstack);
        snddrvthreadparam[3] = 0x2000;
        snddrvthreadparam[5] = 10;
        snddrvthreadparam[4] = reinterpret_cast<int>(D_002C8FF0);
        snddrvthreadparam[8] = 0;
        snddrvthreadid[0] = CreateThread(snddrvthreadparam);
        StartThread(snddrvthreadid[0], 0);
        SNDDRV_queuedownload(D_0029AC80, 0x5000, 0x10, 1);
        func_00264470(func_002644D0(), 100);
    }

    SNDDRV_initfx(static_cast<signed char>(SndDrvPs2.Unknown3BD1 | 0x40),
                  *reinterpret_cast<int*>(&sndgs.fxbus[0]));

    for (i = 0; i < s->numoutputs; i++) {
        if (s->outputflags[i] & 4) {
            struct {
                int rate;
                unsigned char voices;
                unsigned char channels;
                unsigned char Unknown06;
                void (*finished)(int);
            } output;
            char* buffer;
            int id;

            output.channels = 2;
            output.voices = s->swvoices;
            output.rate = s->outputrate;
            output.finished = SNDI_mixervoicedone;
            output.Unknown06 = 0;
            MIX_create(&output);
            D_0029FAB8[0] = 0;
            SndDrvPs2.iopbuffer = static_cast<char*>(func_002681C8(0x800));
            SndDrvPs2.dma.size = 0x400;
            SndDrvPs2.dma.attr = 0;
            buffer = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(gSndMixBuffer) & ~0x3F);
            SndDrvPs2.dma.src = reinterpret_cast<void*>(reinterpret_cast<unsigned int>(buffer) | 0x20000000);
            SndDrvPs2.mix[1] =
                reinterpret_cast<short*>(reinterpret_cast<unsigned int>(buffer) | 0x20000000);
            SndDrvPs2.mix[0] =
                reinterpret_cast<short*>(reinterpret_cast<unsigned int>(buffer + 0x200) | 0x20000000);
            SNDI_memclear(buffer, 0x400);
            FlushCache(0);
            gSndMixSifDma.src = buffer;
            gSndMixSifDma.dest = SndDrvPs2.iopbuffer;
            gSndMixSifDma.size = 0x400;
            gSndMixSifDma.attr = 0;
            id = func_002649A0(&gSndMixSifDma, 1);
            if (id != 0) {
                while (func_00264980(id) >= 0) {
                }
            }
            gSndMixSifDma.src = buffer;
            gSndMixSifDma.dest = SndDrvPs2.iopbuffer + 0x400;
            gSndMixSifDma.size = 0x400;
            gSndMixSifDma.attr = 0;
            id = func_002649A0(&gSndMixSifDma, 1);
            if (id != 0) {
                while (func_00264980(id) >= 0) {
                }
            }
            func_00246510(1, 0x8010, 0xF81, 0x7FFF);
            func_00246510(1, 0x8010, 0x1081, 0x7FFF);
            if (gSndPlatformStarted[0] == 0) {
                func_00246510(1, 0x8110, 1, SNDDRV_wakethread);
                func_00246510(1, 0x80E0, 1, 0x10, SndDrvPs2.iopbuffer, 0x800);
            }
            break;
        }
    }

    if (gSndPlatformStarted[0] == 0) {
        unsigned int status;
        do {
            EE_DI();
            EE_SYNC_P();
            EE_READ_STATUS(status);
        } while (status & EE_STATUS_EIE);
        func_00266668(gSndSifCmdBuffer, 0x10);
        func_00266698(1, SNDDRV_sifcmdhandler, snddrvcmdbuffer);
        EE_EI();
        reinterpret_cast<unsigned char*>(gSndStartCmd)[0] = 0x18;
        gSndStartCmd[3] = 0x601;
        gSndStartCmd[4] = 0;
        gSndStartCmd[5] = reinterpret_cast<unsigned int>(snddrvcmdbuffer) + 0x190;
        func_00266830(0, gSndStartCmd, 0x18, 0, 0, 0);
        while (D_002D0220 == 0) {
            FlushCache(0);
        }
    }
    gSndPlatformStarted[0] = 1;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", iSNDserve);
#ifdef SKIP_ASM
// 79.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Sends the hardware voices' state to the IOP, and frees voices the IOP has not reported as playing.
extern "C" void iSNDserve(void)
{
    SNDPLATSETTINGS* s = platsettings();
    int i;
    int ch;

    if (snddrvcmdbuffer[200] != 0) {
        reinterpret_cast<unsigned char*>(gSndServeCmd)[0] = 0x14;
        gSndServeCmd[3] = snddrvcmdbuffer[201];
        snddrvcmdbuffer[201]++;
        gSndServeCmd[4] = 1;
        SNDI_memcpy(reinterpret_cast<void*>(reinterpret_cast<unsigned int>(snddrvcmdbuffer) | 0x20000000),
                      &SndDrvPs2, 0x190);
        func_00266830(0, gSndServeCmd, 0x14, snddrvcmdbuffer, reinterpret_cast<void*>(snddrvcmdbuffer[200]), 0x190);
    }
    for (i = 0; i < s->hwvoices; i++) {
        if (SndDrvPs2.hw[i].active != 0) {
            CHANPUB* chan = &sndgs.chan[i];

            if (chan->masterchan == -1 && SndDrvPs2.Unknown0190[i] == 0 &&
                chan->timestamp + 5 < sndgs.audiotick) {
                for (ch = 0; ch < SndDrvPs2.voice[i].numchan; ch++) {
                    int voice = sndgs.chan[i].voices[ch];

                    SndDrvPs2.hw[voice].active = 0;
                    SNDVOICEI_free(voice);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_stop);
#ifdef SKIP_ASM
// 98.4%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int SNDPLATFORM_stop(int key)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (plat->rendermode & 8) {
        for (i = 0; i < plat->numchan; i++) {
            int voice = chan->voices[i];

            SndDrvPs2.hw[voice].active = 0;
            SNDVOICEI_free(voice);
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            MIX_stop(chan->voices[i] - platsettings()->hwvoices);
            SNDVOICEI_free(chan->voices[i]);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_setpitch);
#ifdef SKIP_ASM
// 96.5%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int SNDPLATFORM_setpitch(int key)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (plat->rendermode & 8) {
        unsigned long pitch = (static_cast<unsigned long>((chan->samplerate << 12) / 48000) * chan->finalpitch) >> 12;

        if (pitch >= 0x4000) {
            pitch = 0x3FFF;
        }
        for (i = 0; i < plat->numchan; i++) {
            SndDrvPs2.hw[chan->voices[i]].pitch = pitch;
        }
    } else {
        unsigned long step = (static_cast<unsigned long>(chan->samplerate) << 16) / platsettings()->outputrate;
        unsigned long pitch = (step * chan->finalpitch) >> 12;

        for (i = 0; i < plat->numchan; i++) {
            MIX_setpitch(chan->voices[i] - platsettings()->hwvoices, pitch);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_setfxlevel);
#ifdef SKIP_ASM
// 96.9%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// The sound library was assembled with -G0 (1/127 built with lui/ori): with `as -G0` this is a match. A
// configure.py setting, not a source change.
// Puts a voice into the effect or takes it out, and for a software voice sets how much goes in.
extern "C" int SNDPLATFORM_setfxlevel(int key)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (plat->rendermode & 8) {
        for (i = 0; i < plat->numchan; i++) {
            if (chan->fxlevel[0] != 0) {
                SndDrvPs2.fxvoices |= 1UL << chan->voices[i];
            } else {
                SndDrvPs2.fxvoices &= ~(1UL << chan->voices[i]);
            }
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            MIX_setfxlevel(chan->voices[i] - platsettings()->hwvoices, chan->drylevel[0] * (1.0f / 127.0f));
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_setvol);
#ifdef SKIP_ASM
// 95.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" void SNDPLATFORM_setvol(int key)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (plat->rendermode & 8) {
        for (i = 0; i < plat->numchan; i++) {
            SndDrvPs2.hw[chan->voices[i]].volleft = SndDrvPs2.voice[chan->voices[i]].left * chan->finalvol / 127;
            SndDrvPs2.hw[chan->voices[i]].volright = SndDrvPs2.voice[chan->voices[i]].right * chan->finalvol / 127;
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            float levels[2];

            levels[0] = SndDrvPs2.voice[chan->voices[i]].left * (1.0f / 127.0f);
            levels[1] = SndDrvPs2.voice[chan->voices[i]].right * (1.0f / 127.0f);
            MIX_setvol(chan->voices[i] - platsettings()->hwvoices, levels, chan->finalvol * (1.0f / 127.0f));
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDI_mutexfree);
#ifdef SKIP_ASM
extern "C" void SNDI_mutexfree(void)
{
    DeleteSema(platstate()->mutex);
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDI_mutexunlock);
#ifdef SKIP_ASM
extern "C" void SNDI_mutexunlock(void)
{
    int thread = func_002644D0();
    if (platstate()->mutexowner == thread) {
        if (--platstate()->mutexcount == 0) {
            platstate()->mutexowner = -1;
        }
    }
    if (platstate()->mutexcount <= 0) {
        func_00264600(platstate()->mutex);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDI_mutexalloc);
#ifdef SKIP_ASM
extern "C" void SNDI_mutexalloc(void)
{
    int param[6];

    platstate()->mutexowner = -1;
    platstate()->mutexcount = 0;
    param[1] = 20;
    param[2] = 1;
    platstate()->mutex = CreateSema(param);
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDI_mutexlock);
#ifdef SKIP_ASM
extern "C" void SNDI_mutexlock(void)
{
    int thread = func_002644D0();
    SNDPLATSTATE* state = platstate();

    if (state->mutexowner != thread) {
        WaitSema(state->mutex);
        state->mutexowner = thread;
    }
    state->mutexcount++;
    // Never fails and compiles to no code; only this gives retail's order of the epilogue.
    ASSERT(state);
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_restore);
#ifdef SKIP_ASM
extern "C" int SNDPLATFORM_restore(void)
{
    if (SndDrvPs2.Unknown3BC8 != 0) {
        SndDrvPs2.Unknown3BC8(0x60, 0);
    }
    sndgs.installed = 0;
    while (sndgs.incritical != 0) {
        SNDSYS_leavecritical();
    }
    func_00246510(1, 0x8010, 0xF81, 0);
    func_00246510(1, 0x8010, 0x1081, 0);
    MIX_destroy();
    if (SndDrvPs2.iopbuffer != 0) {
        func_00268238(SndDrvPs2.iopbuffer);
        SndDrvPs2.iopbuffer = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_getvoicerange);
#ifdef SKIP_ASM
// The voices a render mode can use.
extern "C" void SNDPLATFORM_getvoicerange(int rendermode, int* first, int* end)
{
    if (rendermode & 8) {
        *first = 0;
        *end = platsettings()->hwvoices;
    } else if (rendermode & 4) {
        *first = platsettings()->hwvoices;
        *end = sndgs.voicestotal;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_timemult);
#ifdef SKIP_ASM
// 93.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int SNDPLATFORM_timemult(int key, int value)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & 4) {
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_settimemult(chan->voices[i] - platsettings()->hwvoices, value);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_setclip);
#ifdef SKIP_ASM
// 95.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" void SNDPLATFORM_setclip(int key, int value)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & 4) {
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_setclip(chan->voices[i] - platsettings()->hwvoices, value);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_lowpass);
#ifdef SKIP_ASM
// 96.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// A frequency for the software voice's filter, as a part of the highest one the output rate allows.
extern "C" void SNDPLATFORM_lowpass(int key, int frequency)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & 4) {
        float part = frequency * (1.0f / (platsettings()->outputrate * 0.5f));
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_setlowpass(chan->voices[i] - platsettings()->hwvoices, part);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDPLATFORM_highpass);
#ifdef SKIP_ASM
// 95.6%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" void SNDPLATFORM_highpass(int key, int value)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & 4) {
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_sethighpass(chan->voices[i] - platsettings()->hwvoices, value);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDDRV_doublesamples);
#ifdef SKIP_ASM
// 61.9%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Doubles each sample in place, from the end.
extern "C" void SNDDRV_doublesamples(int count, short* samples)
{
    int i = count - 1;
    short* src = samples + i;
    short* dest = samples + i * 2;

    for (; i >= 0; i--) {
        dest[0] = *src;
        dest[1] = *src;
        src--;
        dest -= 2;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDDRV_wakethread);
#ifdef SKIP_ASM
// 56.4%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int SNDDRV_wakethread(void)
{
    if (sndgs.installed) {
        func_00264510(snddrvthreadid[0]);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0022B020", SNDDRV_strcat);
#ifdef SKIP_ASM
extern "C" void SNDDRV_strcat(unsigned char* dest, const unsigned char* src)
{
    while (*dest) {
        dest++;
    }
    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
char D_0029AC80[16] = { 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

int gSndPlatformStarted[27] = { 0 };

unsigned int gSndStartCmd[8] = { 0 };

unsigned int gSndServeCmd[22] = { 0 };

char gSndMixBuffer[4288] = { 0 };

int D_0029FAB8[2] = { 0 };

// The server thread's stack.
char snddrvthreadstack[8192] = { 0 };

int snddrvthreadid[2] = { 0 };
#endif
