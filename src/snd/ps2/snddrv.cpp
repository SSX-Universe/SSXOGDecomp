#include "bxassert.h"
#include "common.h"

#ifdef SKIP_ASM
#include "eeasm.h"
#include "snd_platform.h"
#include "snd_patch.h"
#include "snd_mix.h"
#include "string.h"
#include "eekernel.h"
#include "sifrpc.h"
#include "snd2.h"
#include "snd_internal.h"

extern int sndreverbmemsize[];   // the size of each reverb mode's work area
extern char snddrvdefaultfx[];   // the software effect's default parameters
extern int gSndPlatformStarted[]; // set once the PS2 side has been started
extern char gSndSilentBlock[];   // a block of silence that repeats
extern unsigned int gSndServeCmd[];
extern char gSndMixBuffer[];
extern int D_0029FAB8[];
extern char snddrvthreadstack[]; // the server thread's stack
extern int snddrvthreadid[];     // the server thread
extern char gpValue[] asm("_gp"); // an array only to match: its address is taken before the constants
static int snddrvthreadparam[12]; // the thread's ThreadParam, as words: with the struct the pointers are stored in another order
static SNDSIFDMA gSndMixSifDma;
static char gSndSifCmdBuffer[128] __attribute__((aligned(16)));
static unsigned int snddrvcmdbuffer[204] __attribute__((aligned(16)));

// The PS2 and IOP calls.
extern "C" {
int sceSdRemote(int wait, int command, ...);
void sceSdRemoteInit(void);
int sceSdRemoteCallbackInit(int);
void sceSifInitIopHeap(void);
void* sceSifAllocIopHeap(int size);
void sceSifFreeIopHeap(void* mem);
void sceSifSetCmdBuffer(void* buffer, int size);
void sceSifAddCmdHandler(int command, void (*handler)(void*, void*), void* data);
void sceSifSendCmd(int mode, void* packet, int size, void* src, void* dest, int extra);
int sceSifSetDma(SNDSIFDMA* dma, int count);
int sceSifDmaStat(int id);
void WakeupThread(int thread);
void SNDDRV_sifcmdhandler(void* packet, void* data);
void SNDDRV_thread(void);
int SNDDRV_wakethread(void);
void SNDDRV_reverbmode(int type, int depth, int param);
void SNDDRV_initfx(int flags, int type);
void SNDDRV_mirrorgains(int angle, signed char* x, signed char* y, int dx, int dy);
void SNDDRV_startnexttransfer(void);
int SNDDRV_queuedownload(const void* src, int dest, int size, int priority);
int SNDDRV_waittransfer(int id);
void SNDDRV_kicktransfers(void);
int SNDDRV_transferspace(void);
}

static inline void append(void* to, const void* from)
{
    unsigned char* dest = static_cast<unsigned char*>(to);
    const unsigned char* src = static_cast<const unsigned char*>(from);

    while (*dest != 0) {
        dest++;
    }
    while (*src != 0) {
        *dest++ = *src++;
    }
    *dest = 0;
}

// the packet that starts the IOP's side (a SIF command: its size, then its number)
struct SNDSTARTCMD {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void* dest;
    int fcode; // the command number goes here, filled in by the send
    int command;
    int opt;
    void* reply; // a pointer: the order of the sends' stores depends on it
    int Unknown18[2];
};

extern SNDSTARTCMD gSndStartCmd;
// Puts a transfer into a free slot and returns its id, 0 when there is none (the library then stays locked).
static inline int queuetransfer(const void* src, int dest, int size, int priority)
{
    int i;

    SNDSYS_entercritical();
    if (++platstate()->transferid == 0) {
        platstate()->transferid = 1;
    }
    for (i = 0; i < 8; i++) {
        volatile SNDSPUTRANSFER* entry = &platstate()->queue[i];

        if (entry->id == 0) {
            platstate()->numtransfers++;
            entry->src = src;
            entry->id = platstate()->transferid;
            entry->dest = dest;
            entry->size = size;
            entry->priority = priority;
            SNDSYS_leavecritical();
            return platstate()->transferid;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sifcmdhandler);
#ifdef SKIP_ASM
// Commands from the IOP module: its buffer's address, or the state of its voices.
extern "C" void SNDDRV_sifcmdhandler(void* packet, void* data)
{
    int* command = static_cast<int*>(packet);

    switch (command[4]) {
    case 0:
        static_cast<int*>(data)[200] = command[5];
        break;
    case 1:
        {
            int source = command[1] | 0x20000000;
            SNDI_memcpy(SndDrvPs2.curaddr, reinterpret_cast<void*>(source), sizeof(SndDrvPs2.curaddr));
        }
        break;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_thread);
#ifdef SKIP_ASM
// SNDDRV_doublesamples, as retail inlines it here
inline void doublesamples(int count, short* samples)
{
    for (int i = count - 1; i >= 0; i--) {
        samples[i * 2] = samples[i];
        samples[i * 2 + 1] = samples[i];
    }
}

// The server thread, woken by the SPU2 each time half of the mix buffer has played.
extern "C" void SNDDRV_thread(void)
{
    for (;;) {
        SleepThread();
        SNDI_mutexlock();
        if (sndgs.profileenter != 0) {
            sndgs.profileenter();
        }
        SNDSYSI_timerservice(0xBB);
        if (SndDrvPs2.iopbuffer != 0) {
            if (platsettings()->outputrate == 24000) {
                // half the samples, each then doubled in place from the end
                MIX_audio(SndDrvPs2.mix, 0x80);
                doublesamples(0x80, SndDrvPs2.mix[0]);
                doublesamples(0x80, SndDrvPs2.mix[1]);
            } else {
                MIX_audio(SndDrvPs2.mix, 0x100);
            }
            SndDrvPs2.dma.dest = SndDrvPs2.iopbuffer + SndDrvPs2.mixhalf * 0x400;
            sceSifSetDma(&SndDrvPs2.dma, 1);
            if (SndDrvPs2.mixhalf == 0) {
                SndDrvPs2.mixhalf = 1;
            } else {
                SndDrvPs2.mixhalf = 0;
            }
        }
        if (sndgs.profileleave != 0) {
            sndgs.profileleave();
        }
        SNDI_mutexunlock();
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_init);
#ifdef SKIP_ASM
// Loads the IOP modules, sets the SPU2 up, starts the server thread, the software mix and the link with the IOP.
extern "C" int SNDPLATFORM_init(void)
{
    MIXCONFIG output;
    char path[0x80];
    int i;

    SndDrvPs2.start = 0x141;
    SndDrvPs2.end = 0x8000;
    if (gSndPlatformStarted[0] == 0) {
        sceSifInitRpc(0);
        sceSifInitIopHeap();
    }
    if (platsettings()->loadiopmodules != 0 && gSndPlatformStarted[0] == 0) {
        path[0] = 0;
        append(path, platsettings()->iopmodulepath);
        append(path, "libsd.irx");
        if (sceSifLoadModule(path, 0, 0) < 0 &&
            sceSifLoadModule("host0:/usr/local/sce/iop/modules/libsd.irx", 0, 0) < 0) {
            return -1;
        }
        path[0] = 0;
        append(path, platsettings()->iopmodulepath);
        append(path, "sdrdrv.irx");
        if (sceSifLoadModule(path, 0, 0) < 0 &&
            sceSifLoadModule("host0:/usr/local/sce/iop/modules/sdrdrv.irx", 0, 0) < 0) {
            return -1;
        }
        path[0] = 0;
        append(path, platsettings()->iopmodulepath);
        append(path, "snddrv.irx");
        if (sceSifLoadModule(path, 0, 0) < 0 && sceSifLoadModule("host0:snddrv.irx", 0, 0) < 0) {
            return -1;
        }
    }
    if (gSndPlatformStarted[0] == 0) {
        sceSdRemoteInit();
        sceSdRemote(1, 0x8000, 0);
        for (i = 0; i < 2; i++) {
            sceSdRemote(1, 0x8010, 0x980 | i, 0x3FFF);
            sceSdRemote(1, 0x8010, 0xA80 | i, 0x3FFF);
        }
        platstate()->transferdma.dest = sceSifAllocIopHeap(0x3000);
        platstate()->transferdma.attr = 0;
        SndDrvPs2.callbackid = sceSdRemoteCallbackInit(5);
    }

    sndgs.installed = 1;
    SNDSYS_add100hzclient(SNDDRV_kicktransfers);
    sndgs.installed = 0;

    if (gSndPlatformStarted[0] == 0) {
        snddrvthreadparam[1] = reinterpret_cast<int>(SNDDRV_thread);
        snddrvthreadparam[2] = reinterpret_cast<int>(snddrvthreadstack);
        snddrvthreadparam[3] = 0x2000;
        snddrvthreadparam[5] = 10;
        snddrvthreadparam[4] = reinterpret_cast<int>(gpValue);
        snddrvthreadparam[8] = 0;
        snddrvthreadid[0] = CreateThread(reinterpret_cast<ThreadParam*>(snddrvthreadparam));
        StartThread(snddrvthreadid[0], 0);
        SNDDRV_queuedownload(gSndSilentBlock, 0x5000, 0x10, 1);
        ChangeThreadPriority(GetThreadId(), 100);
    }

    SNDDRV_initfx(static_cast<signed char>(SndDrvPs2.fxflags[0] | 0x40),
                  sndgs.fxbus[0].type);

    for (i = 0; i < platsettings()->numrendermodes; i++) {
        if (platsettings()->rendermode[i] & RENDERMODE_MAINCPU) {
            char* buffer;
            int id;

            output.numoutputs = 2;
            output.numvoices = platsettings()->voicesmaincpu;
            output.outputrate = platsettings()->outputrate;
            output.stopped = SNDI_mixervoicedone;
            output.Unknown6[0] = 0;
            MIX_create(&output);
            D_0029FAB8[0] = 0;
            SndDrvPs2.iopbuffer = static_cast<char*>(sceSifAllocIopHeap(0x800));
            buffer = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(gSndMixBuffer) & ~0x3F);
            SndDrvPs2.dma.src = reinterpret_cast<void*>(reinterpret_cast<unsigned int>(buffer) | 0x20000000);
            SndDrvPs2.dma.size = 0x400;
            SndDrvPs2.dma.attr = 0;
            SndDrvPs2.mix[1] =
                reinterpret_cast<short*>(reinterpret_cast<unsigned int>(buffer) | 0x20000000);
            SndDrvPs2.mix[0] = reinterpret_cast<short*>(
                (reinterpret_cast<unsigned int>(buffer) | 0x20000000) + 0x200 | 0x20000000);
            SNDI_memclear(buffer, 0x400);
            FlushCache(0);
            gSndMixSifDma.src = buffer;
            gSndMixSifDma.dest = SndDrvPs2.iopbuffer;
            gSndMixSifDma.size = 0x400;
            gSndMixSifDma.attr = 0;
            id = sceSifSetDma(&gSndMixSifDma, 1);
            if (id != 0) {
                while (sceSifDmaStat(id) >= 0) {
                }
            }
            gSndMixSifDma.src = buffer;
            gSndMixSifDma.dest = SndDrvPs2.iopbuffer + 0x400;
            gSndMixSifDma.size = 0x400;
            gSndMixSifDma.attr = 0;
            id = sceSifSetDma(&gSndMixSifDma, 1);
            if (id != 0) {
                while (sceSifDmaStat(id) >= 0) {
                }
            }
            sceSdRemote(1, 0x8010, 0xF81, 0x7FFF);
            sceSdRemote(1, 0x8010, 0x1081, 0x7FFF);
            if (gSndPlatformStarted[0] == 0) {
                sceSdRemote(1, 0x8110, 1, SNDDRV_wakethread);
                sceSdRemote(1, 0x80E0, 1, 0x10, SndDrvPs2.iopbuffer, 0x800);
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
        sceSifSetCmdBuffer(gSndSifCmdBuffer, 0x10);
        sceSifAddCmdHandler(1, SNDDRV_sifcmdhandler, snddrvcmdbuffer);
        EE_EI();
        gSndStartCmd.psize = 0x18;
        gSndStartCmd.command = 0x601;
        gSndStartCmd.opt = 0;
        gSndStartCmd.reply = snddrvcmdbuffer + 100;
        sceSifSendCmd(0, &gSndStartCmd, 0x18, 0, 0, 0);
        // the address is tested, not the reply at it
        while (snddrvcmdbuffer + 100 == 0) {
            FlushCache(0);
        }
    }
    gSndPlatformStarted[0] = 1;
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", iSNDserve);
#ifdef SKIP_ASM
// Sends the hardware voices' state to the IOP, and frees voices the IOP has not reported as playing.
extern "C" void iSNDserve(void)
{
    int i;
    int ch;

    if (snddrvcmdbuffer[200] != 0) {
        reinterpret_cast<unsigned char*>(gSndServeCmd)[0] = 0x14;
        gSndServeCmd[3] = snddrvcmdbuffer[201]++;
        gSndServeCmd[4] = 1;
        SNDI_memcpy(reinterpret_cast<void*>(reinterpret_cast<unsigned int>(snddrvcmdbuffer) | 0x20000000),
                      &SndDrvPs2, 0x190);
        sceSifSendCmd(0, gSndServeCmd, 0x14, snddrvcmdbuffer, reinterpret_cast<void*>(snddrvcmdbuffer[200]), 0x190);
    }
    for (i = 0; i < platsettings()->voicesspu; i++) {
        if (SndDrvPs2.hw[i].active != 0) {
            // (the address is summed this way round in retail)
            CHANPUB* chan = reinterpret_cast<CHANPUB*>(i * sizeof(CHANPUB) + reinterpret_cast<int>(sndgs.chan));

            if (chan->masterchan == -1 && SndDrvPs2.curaddr[i] == 0 &&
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

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_stop);
#ifdef SKIP_ASM
// Stops and frees a channel's voices. Returns 0.
extern "C" int SNDPLATFORM_stop(int key)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (plat->rendermode & RENDERMODE_SPU) {
        for (i = 0; i < plat->numchan; i++) {
            int voice = chan->voices[i];

            SndDrvPs2.hw[voice].active = 0;
            SNDVOICEI_free(voice);
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            MIX_stop(chan->voices[i] - platsettings()->voicesspu);
            SNDVOICEI_free(chan->voices[i]);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setpitch);
#ifdef SKIP_ASM
// Applies a channel's pitch to each of its voices: the sample rate over the output rate (4096 = 1.0 for the SPU,
// 65536 for the mixer) times finalpitch. Returns 0.
extern "C" int SNDPLATFORM_setpitch(int key)
{
    unsigned long pitch;
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (plat->rendermode & RENDERMODE_SPU) {
        pitch = (static_cast<unsigned long>((chan->samplerate << 12) / 48000) * chan->finalpitch) >> 12;

        if (pitch >= 0x4000) {
            pitch = 0x3FFF;
        }
        for (i = 0; i < plat->numchan; i++) {
            SndDrvPs2.hw[chan->voices[i]].pitch = pitch;
        }
    } else {
        pitch = (static_cast<unsigned long>(chan->samplerate) << 16) / platsettings()->outputrate;
        pitch = (pitch * chan->finalpitch) >> 12;

        for (i = 0; i < plat->numchan; i++) {
            MIX_setpitch(chan->voices[i] - platsettings()->voicesspu, pitch);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setfxlevel);
#ifdef SKIP_ASM
// Puts a voice into the effect or takes it out, and for a software voice sets how much goes in.
extern "C" int SNDPLATFORM_setfxlevel(int key, int bus)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    CHANPUB* chan = &sndgs.chan[key];
    int i;

    if (plat->rendermode & RENDERMODE_SPU) {
        for (i = 0; i < plat->numchan; i++) {
            if (chan->spufxlevel[0] != 0) {
                SndDrvPs2.fxvoices |= 1UL << chan->voices[i];
            } else {
                SndDrvPs2.fxvoices &= ~(1UL << chan->voices[i]);
            }
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            MIX_setfxlevel(chan->voices[i] - platsettings()->voicesspu, chan->maincpufxlevel[0] * (1.0f / 127.0f));
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setvol);
#ifdef SKIP_ASM
// Applies a channel's volume and its left and right gains to each of its voices.
extern "C" void SNDPLATFORM_setvol(int key)
{
    CHANPUB* chan = &sndgs.chan[key];
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    int i;

    if (plat->rendermode & RENDERMODE_SPU) {
        for (i = 0; i < plat->numchan; i++) {
            SndDrvPs2.hw[chan->voices[i]].volleft = SndDrvPs2.voice[chan->voices[i]].left * chan->finalvol / 127;
            SndDrvPs2.hw[chan->voices[i]].volright = SndDrvPs2.voice[chan->voices[i]].right * chan->finalvol / 127;
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            float levels[2];

            levels[0] = SndDrvPs2.voice[chan->voices[i]].left * (1.0f / 127.0f);
            levels[1] = SndDrvPs2.voice[chan->voices[i]].right * (1.0f / 127.0f);
            MIX_setvol(chan->voices[i] - platsettings()->voicesspu, chan->finalvol * (1.0f / 127.0f), levels);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexfree);
#ifdef SKIP_ASM
extern "C" void SNDI_mutexfree(void)
{
    DeleteSema(platstate()->mutex);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexunlock);
#ifdef SKIP_ASM
// Lets go of the mutex once, and frees it after as many calls as SNDI_mutexlock had.
extern "C" void SNDI_mutexunlock(void)
{
    int thread = GetThreadId();
    if (platstate()->mutexowner == thread) {
        if (--platstate()->mutexcount == 0) {
            platstate()->mutexowner = -1;
        }
    }
    if (platstate()->mutexcount <= 0) {
        SignalSema(platstate()->mutex);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexalloc);
#ifdef SKIP_ASM
// Creates the sound library's mutex, unowned.
extern "C" void SNDI_mutexalloc(void)
{
    SemaParam param;

    platstate()->mutexowner = -1;
    platstate()->mutexcount = 0;
    param.maxCount = 20;
    param.initCount = 1;
    platstate()->mutex = CreateSema(&param);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexlock);
#ifdef SKIP_ASM
// Waits for the mutex. The thread that has it may take it again.
extern "C" void SNDI_mutexlock(void)
{
    int thread = GetThreadId();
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

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_restore);
#ifdef SKIP_ASM
// Shuts the driver down: turns the effect off, leaves the critical section, silences the second core's input and
// frees the mixer and the buffer on the IOP. Returns 0.
extern "C" int SNDPLATFORM_restore(void)
{
    if (SndDrvPs2.initfx != 0) {
        SndDrvPs2.initfx(0x60, 0);
    }
    sndgs.installed = 0;
    while (sndgs.incritical != 0) {
        SNDSYS_leavecritical();
    }
    sceSdRemote(1, 0x8010, 0xF81, 0);
    sceSdRemote(1, 0x8010, 0x1081, 0);
    MIX_destroy();
    if (SndDrvPs2.iopbuffer != 0) {
        sceSifFreeIopHeap(SndDrvPs2.iopbuffer);
        SndDrvPs2.iopbuffer = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_getvoicerange);
#ifdef SKIP_ASM
// The voices a render mode can use.
extern "C" void SNDPLATFORM_getvoicerange(int rendermode, int* first, int* end)
{
    if (rendermode & RENDERMODE_SPU) {
        *first = 0;
        *end = platsettings()->voicesspu;
    } else if (rendermode & RENDERMODE_MAINCPU) {
        *first = platsettings()->voicesspu;
        *end = sndgs.voicestotal;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_timemult);
#ifdef SKIP_ASM
extern "C" int SNDPLATFORM_timemult(int key, int value)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & RENDERMODE_MAINCPU) {
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_settimemult(chan->voices[i] - platsettings()->voicesspu, value);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setcliplevel);
#ifdef SKIP_ASM
// Sets the clip level of a channel's software mixer voices.
extern "C" void SNDDRV_setcliplevel(int key, int value)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & RENDERMODE_MAINCPU) {
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_setclip(chan->voices[i] - platsettings()->voicesspu, value);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_lowpass);
#ifdef SKIP_ASM
// A frequency for the software voice's filter, as a part of the highest one the output rate allows.
extern "C" void SNDPLATFORM_lowpass(int key, int frequency)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & RENDERMODE_MAINCPU) {
        float part = frequency * (1.0f / (platsettings()->outputrate * 0.5f));
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_setlowpass(chan->voices[i] - platsettings()->voicesspu, part);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_highpass);
#ifdef SKIP_ASM
// Sets the high-pass cutoff of a channel's software mixer voices.
extern "C" void SNDPLATFORM_highpass(int key, int value)
{
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];

    if (plat->rendermode & RENDERMODE_MAINCPU) {
        CHANPUB* chan = &sndgs.chan[key];

        for (int i = 0; i < plat->numchan; i++) {
            MIX_sethighpass(chan->voices[i] - platsettings()->voicesspu, value);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_doublesamples);
#ifdef SKIP_ASM
// Turns a buffer of mono samples into stereo in place, from the end on.
extern "C" void SNDDRV_doublesamples(int count, short* samples)
{
    int i;

    for (i = count - 1; i >= 0; i--) {
        samples[i * 2] = samples[i];
        samples[i * 2 + 1] = samples[i];
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_wakethread);
#ifdef SKIP_ASM
extern "C" int SNDDRV_wakethread(void)
{
    if (!sndgs.installed) {
        return 0;
    }
    WakeupThread(snddrvthreadid[0]);
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_strcat);
#ifdef SKIP_ASM
// strcat without a return value.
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

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_reverbmode);
#ifdef SKIP_ASM
// Records the reverb asked for; its mode takes the top of SPU2 memory.
extern "C" void SNDDRV_reverbmode(int type, int depth, int param)
{
    if (static_cast<unsigned int>(type) < 2) {
        type = 0;
    } else if (type == 5) {
        type = 1;
    } else if (type == 10) {
        type = 2;
    } else if (type == 20) {
        type = 3;
    } else if (type == 30) {
        type = 4;
    } else if (type == 40) {
        type = 5;
    } else if (type == 50) {
        type = 6;
    } else if (type == 100) {
        type = 9;
    } else if (type == 110) {
        type = 8;
    } else if (type == 120) {
        type = 7;
    }
    platstate()->reverbstart = (0x200000 - sndreverbmemsize[type]) >> 6;
    platstate()->reverbmode = type;
    platstate()->reverbdepth = depth;
    platstate()->reverbparam = param;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_initfx);
#ifdef SKIP_ASM
// Sets an effect bus up: bit 6 of flags for the SPU2's reverb, bit 5 for the software mixer's effect.
extern "C" void SNDDRV_initfx(int flags, int type)
{
    SNDFXBUS* fx = &sndgs.fxbus[0];

    SNDSYS_entercritical();
    if (flags & FXFLAG_SPU) {
        SNDDRV_reverbmode(type, fx->param1, fx->param2);
    }
    if (flags & FXFLAG_MAINCPU) {
        if (type == FXTYPE_NONE) {
            sndmix.fxclear = 0;
            sndmix.sendfn = 0;
            sndmix.fxadd = 0;
            MIX_restorereverb();
        } else {
            const void* params;

            if (type == FXTYPE_CUSTOM) {
                params = reinterpret_cast<const void*>(fx->param1);
            } else {
                params = snddrvdefaultfx;
            }
            MIX_initreverb(platsettings()->outputrate, params);
            sndmix.fxclear = MIXI_clearfx;
            sndmix.sendfn = MIXI_fxsend;
            sndmix.fxadd = MIXI_rundelay;
        }
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_resetfx);
#ifdef SKIP_ASM
// Sets an effect bus's flags (the bus number is in the low bits) and applies its settings once the library is
// running. Returns 0.
extern "C" int SNDDRV_resetfx(int flags)
{
    int bus = flags & ~FXFLAG_ALL;

    platstate()->fxflags[bus] = flags;
    SndDrvPs2.initfx = SNDDRV_initfx;
    if (sndgs.installed) {
        SNDDRV_initfx(flags, sndgs.fxbus[bus].type);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setfxbuslevel);
#ifdef SKIP_ASM
extern "C" int SNDDRV_setfxbuslevel(int flags, int level)
{
    platstate()->reverblevel = level;
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_mirrorgains);
#ifdef SKIP_ASM
// Mirrors a pair of speaker levels into the quadrant of a direction: the direction (dx, dy) falls into one of four
// regions by its signs and larger part, and the levels into another by the azimuth's half and which level is larger;
// x is negated for a negative dx and y for a negative dy, then one more when the two regions disagree.
extern "C" void SNDDRV_mirrorgains(int angle, signed char* x, signed char* y, int dx, int dy)
{
    int deltaregion;
    int pointregion;
    int flip;

    if (dx < 0 && dy < 0) {
        deltaregion = dx < dy ? 1 : 2;
    } else if (dx >= 0 && dy >= 0) {
        deltaregion = dx < dy ? 2 : 1;
    } else {
        int ax = dx > -1 ? dx : -dx;

        if (dy < 0 ? -dy < ax : dy < ax) {
            deltaregion = 4;
        } else {
            deltaregion = 3;
        }
    }
    flip = 0;
    if (static_cast<unsigned int>(angle - 0x4000) < 0x8000) {
        pointregion = 4;
        if (*x < *y) {
            pointregion = 3;
        }
        if (deltaregion < 3) {
            flip = (pointregion == 3 && deltaregion == 2) ? 1 : 2;
        }
    } else {
        pointregion = 1;
        if (*x < *y) {
            pointregion = 2;
        }
        if (deltaregion >= 3) {
            flip = (pointregion == 2 && deltaregion == 3) ? 1 : 2;
        }
    }
    if (dx < 0) {
        *x *= -1;
    }
    if (dy < 0) {
        *y *= -1;
    }
    if (flip == 1) {
        *x *= -1;
    } else if (flip == 2) {
        *y *= -1;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_set3dpos);
#ifdef SKIP_ASM
// Works out each voice's speaker levels from the sound's azimuth, then sets the volume.
extern "C" void SNDPLATFORM_set3dpos(int key)
{
    CHANPUB* chan = &sndgs.chan[key];
    SNDPLATVOICE* plat = &SndDrvPs2.voice[key];
    int i;

    if (platsettings()->outputchannels == 1) {
        for (i = 0; i < plat->numchan; i++) {
            SndDrvPs2.voice[chan->voices[i]].left = 0x5F;
            SndDrvPs2.voice[chan->voices[i]].right = 0x5F;
        }
        SNDPLATFORM_setvol(key);
        return;
    }
    if (plat->numchan == 1) {
        SNDI_aztospkrvol(chan->azimuth, &plat->left);
        if (plat->rendermode & RENDERMODE_SURROUND) {
            SNDDRV_mirrorgains(chan->azimuth, &plat->right, &plat->left, plat->prevright, plat->prevleft);
            plat->prevright = plat->right;
            plat->prevleft = plat->left;
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            if (plat->numchan == 2 && platsettings()->outputchannels == 2) {
                plat->azimuth[i] = 0;
            }
            SNDI_aztospkrvol(sndgs.srcchancfg3d[plat->numchan - 1][i] + plat->azimuth[i],
                          &SndDrvPs2.voice[chan->voices[i]].left);
        }
    }
    SNDPLATFORM_setvol(key);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_asyncresolvetimbre);
#ifdef SKIP_ASM
// Gives a timbre in SPU2 memory its sample address within the block just allocated for the bank's samples.
extern "C" int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* state)
{
    if (patch->rendermode & RENDERMODE_SPU) {
        if (*state == 0) {
            *state = patch->sampleoffset[0];
        }
        *patch->paudioramaddr = reinterpret_cast<int>(mem + (patch->sampleoffset[0] - *state));
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_playtimbre);
#ifdef SKIP_ASM
// Starts a timbre's voices on a channel, on the SPU or in the mixer. Returns 0.
extern "C" int SNDPLATFORM_playtimbre(SNDIPATCHHEADER* patch, int rendermode, void* bank, int voice, int timemult,
                                      int pad2, int lowpass, int highpass)
{
    CHANPUB* chan = &sndgs.chan[voice];
    SNDPLATVOICE* plat = &SndDrvPs2.voice[voice];
    int i;

    chan->samplerate = patch->samplerate;
    chan->frames = patch->totalframes;
    plat->numchan = patch->numchan;
    plat->rendermode = rendermode;
    for (i = 0; i < 2; i++) {
        plat->azimuth[i] = patch->azimuth[i];
    }
    if (plat->rendermode & RENDERMODE_SPU) {
        SNDPLATFORM_setpitch(voice);
        SNDPLATFORM_set3dpos(voice);
        SNDPLATFORM_setfxlevel(voice, 0);
        for (i = 0; i < plat->numchan; i++) {
            SndDrvPs2.voice[chan->voices[i]].spuaddr = patch->paudioramaddr[0];
            if (i == 1) {
                SndDrvPs2.voice[chan->voices[1]].spuaddr += (chan->frames << 4) / 28u;
            }
            SndDrvPs2.keyoncount += 0x200000;
            SndDrvPs2.hw[chan->voices[i]].active = SndDrvPs2.voice[chan->voices[i]].spuaddr | SndDrvPs2.keyoncount;
            SndDrvPs2.curaddr[chan->voices[i]] = SndDrvPs2.voice[chan->voices[i]].spuaddr;
        }
    } else if (SndDrvPs2.iopbuffer == 0) {
        return SNDERR_NONEFREE;
    } else {
        for (i = 0; i < plat->numchan; i++) {
            MIX_playinit(chan->voices[i] - platsettings()->voicesspu, patch->samplerep, 1,
                          static_cast<char*>(bank) + patch->sampleoffset[i], patch->ptsdata[i], plat->numchan,
                          chan->frames, patch->sustainstart, patch->sustainend, i);
        }
        SNDPLATFORM_setpitch(chan->voices[0]);
        SNDPLATFORM_set3dpos(chan->voices[0]);
        SNDPLATFORM_setfxlevel(chan->voices[0], 0);
        SNDPLATFORM_timemult(chan->voices[0], timemult);
        SNDDRV_setcliplevel(chan->voices[0], pad2);
        SNDPLATFORM_lowpass(chan->voices[0], lowpass);
        SNDPLATFORM_highpass(chan->voices[0], highpass);
        for (i = 0; i < plat->numchan; i++) {
            MIX_play(chan->voices[i] - platsettings()->voicesspu);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_download);
#ifdef SKIP_ASM
extern "C" int SNDPLATFORM_download(const void* src, void* dest, int size)
{
    return SNDDRV_queuedownload(src, reinterpret_cast<int>(dest), size, 1);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_downloadcomplete);
#ifdef SKIP_ASM
extern "C" int SNDPLATFORM_downloadcomplete(int transfer)
{
    return SNDDRV_waittransfer(transfer);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_startnexttransfer);
#ifdef SKIP_ASM
// Starts the waiting transfer of highest priority, the oldest among equals: to the IOP, and from there to the SPU2.
extern "C" void SNDDRV_startnexttransfer(void)
{
    unsigned int oldest = 0xFFFFFFFF;
    unsigned short priority = 0;
    int i;

    platstate()->busy = 1;
    for (i = 0; i < 8; i++) {
        volatile SNDSPUTRANSFER* entry = &platstate()->queue[i];
        if (entry->id != 0) {
            if (entry->priority > priority) {
                platstate()->curtransfer = i;
                oldest = entry->id;
                priority = entry->priority;
            } else if (entry->priority == priority &&
                       static_cast<unsigned int>(entry->id) < oldest) {
                platstate()->curtransfer = i;
                oldest = entry->id;
            }
        }
    }
    volatile SNDSPUTRANSFER* queue = platstate()->queue;
    volatile SNDSPUTRANSFER* transfer = &queue[platstate()->curtransfer];
    const void* src = transfer->src;

    if (reinterpret_cast<int>(src) & 0xF) {
        SNDI_memcpy(platstate()->bounce, src, transfer->size);
        platstate()->transferdma.src = platstate()->bounce;
    } else {
        platstate()->transferdma.src = src;
    }
    platstate()->transferdma.size = transfer->size;
    FlushCache(0);
    int id = sceSifSetDma(&platstate()->transferdma, 1);
    if (id != 0) {
        while (sceSifDmaStat(id) >= 0) {
        }
    }
    sceSdRemote(0, 0x80D0, 0, 0, platstate()->transferdma.dest, transfer->dest, transfer->size);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_queuedownload);
#ifdef SKIP_ASM
// Queues a transfer to sound memory, rounded up to 64 bytes.
extern "C" int SNDDRV_queuedownload(const void* src, int dest, int size, int priority)
{
    if (size & 0x3F) {
        size += 0x40;
        size &= ~0x3Fu;
    }
    return queuetransfer(src, dest, size, priority);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_queuelongtransfer);
#ifdef SKIP_ASM
// Queues a long transfer in pieces, leaving at least four slots free. Returns the last piece's id.
extern "C" int SNDDRV_queuelongtransfer(const char* src, int dest, int size, int priority)
{
    int id = 0;

    while (size > 0) {
        int piece = 0x3000;
        if (size <= 0x2FFF) {
            piece = size;
        }
        int rest = size - piece;
        int odd = piece & 0x3F;
        const char* nextsrc = src + piece;
        int nextdest = dest + piece;

        while (8 - platstate()->numtransfers < 5) {
        }
        int length = piece;
        if (odd) {
            length += 0x40;
            length &= ~0x3Fu;
        }
        id = queuetransfer(src, dest, length, priority);
        src = nextsrc;
        dest = nextdest;
        size = rest;
    }
    return id;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_waittransfer);
#ifdef SKIP_ASM
// Whether a transfer has finished.
extern "C" int SNDDRV_waittransfer(int id)
{
    if (platstate()->numtransfers <= 0) {
        return 1;
    }
    for (int i = 0; i < 8; i++) {
        if (platstate()->queue[i].id == id) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_kicktransfers);
#ifdef SKIP_ASM
// The transfers' 100 Hz client.
extern "C" void SNDDRV_kicktransfers(void)
{
    SNDPLATSTATE* state = platstate();

    if (state->busy) {
        if (sceSdRemote(1, 0x80F0, 0, 0) == 0) {
            return;
        }
        state->busy = 0;
        state->queue[state->curtransfer].id = 0;
        state->numtransfers--;
    }
    if (state->numtransfers > 0) {
        SNDDRV_startnexttransfer();
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_transferspace);
#ifdef SKIP_ASM
extern "C" int SNDDRV_transferspace(void)
{
    return 8 - platstate()->numtransfers;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memalloc);
#ifdef SKIP_ASM
// The block addresses only come out like retail's from the plain address, not from platstate().
#define SPU (&SndDrvPs2)
// Keeps a gap inside the sound memory and below the reverb's work area.
static inline void clipsegment(int* start, int* length)
{
    if (*start < platstate()->start) {
        int d = platstate()->start - *start;

        *start += d;
        *length -= d;
    }
    if (*start + *length > platstate()->end) {
        *length = platstate()->end - *start;
    }
    if (*start + *length > platstate()->reverbstart) {
        *length = platstate()->reverbstart - *start;
    }
}

extern "C" void* SNDPLATFORM_memalloc(int size)
{
    int start;
    int length;
    int i = 0;
    int j;
    SNDSPUBLOCK* segment;
    SNDSPUBLOCK* previous;

    if (platstate()->numblocks >= 128) {
        return 0;
    }
    size += 63;
    size >>= 6;
    if (platstate()->numblocks == 0) {
        start = platstate()->start;
        length = platstate()->end - start;
        clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    } else {
        for (i = 0; i < platstate()->numblocks; i++) {
            segment = &SPU->block[i];
            if (i == 0) {
                start = platstate()->start;
                length = segment->addr - start;
            } else {
                previous = &SPU->block[i - 1];
                start = previous->addr + previous->size;
                length = segment->addr - start;
            }
            clipsegment(&start, &length);
            if (length >= size) {
                for (j = platstate()->numblocks; i < j; j--) {
                    platstate()->block[j] = platstate()->block[j - 1];
                }
                goto insert;
            }
        }
        previous = reinterpret_cast<SNDSPUBLOCK*>(&SPU->end) + i; // the block before number i
        start = previous->addr + previous->size;
        length = platstate()->end - start;
        clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    }
insert:
    segment = &SPU->block[i];
    segment->size = size;
    segment->addr = start;
    platstate()->numblocks++;
    return reinterpret_cast<void*>(start << 6);
}
#undef SPU
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memfree);
#ifdef SKIP_ASM
// Frees the block of sound memory that starts at the address. Returns 0, or SNDERR_BADPARAM when none does.
extern "C" int SNDPLATFORM_memfree(void* data)
{
// Retail addresses the members off the symbol itself, which the inline accessor hides.
#define SPU (&SndDrvPs2)
    int mem = reinterpret_cast<int>(data) >> 6;
    int i;

    for (i = 0; i < SPU->numblocks; i++) {
        SNDSPUBLOCK* block = &SPU->block[i];

        if (block->addr == mem) {
            SPU->numblocks--;
            for (; i < SPU->numblocks; i++) {
                platstate()->block[i] = platstate()->block[i + 1];
            }
            return 0;
        }
    }
    return SNDERR_BADPARAM;
#undef SPU
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_clipsegment);
#ifdef SKIP_ASM
// Keeps a piece of SPU2 memory within the part that may be used.
extern "C" void SNDDRV_clipsegment(int* addr, int* size)
{
    SNDPLATSTATE* state = platstate();

    if (*addr < state->start) {
        int below = state->start - *addr;

        *addr = state->start;
        *size -= below;
    }
    if (*addr + *size > state->end) {
        *size = state->end - *addr;
    }
    if (*addr + *size > state->reverbstart) {
        *size = state->reverbstart - *addr;
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The size of each reverb mode's work area.
int sndreverbmemsize[10] = { 0x10, 0x226C0, 0x21F40, 0x24840, 0x26FE0, 0x2ADE0, 0x2F6C0, 0x38040, 0x38040, 0x23C00 };

SNDPLATSTATE SndDrvPs2 __attribute__((aligned(64))) = { 0 };

char snddrvdefaultfx[24] = { 70, 88, 0, 0, 4, 0, 0, -6, 0, 100, 64, 0, 0, 70, 64, 95, 0, 49, 76, 0, 0, 34, 76, 95 };

char gSndSilentBlock[16] __attribute__((aligned(64))) = { 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

int gSndPlatformStarted[27] = { 0 };

SNDSTARTCMD gSndStartCmd = { 0 };

unsigned int gSndServeCmd[22] = { 0 };

char gSndMixBuffer[4288] = { 0 };

int D_0029FAB8[2] = { 0 };

// The server thread's stack.
char snddrvthreadstack[8192] = { 0 };

int snddrvthreadid[2] = { 0 };
#endif
