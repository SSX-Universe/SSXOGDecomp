#include "common.h"

#ifdef SKIP_ASM
#include "snd_platform.h"
#include "snd_patch.h"
#include "string.h"

// A block of SPU2 memory and a transfer waiting for it; both count the state's own tables.
struct SNDSPUBLOCK {
    unsigned short addr; // in units of 64 bytes, as are the sizes
    unsigned short size;
};

struct SNDSPUTRANSFER {
    int id; // 0 for a free slot
    const void* src;
    int dest;
    unsigned short size;
    unsigned short priority;
};

struct SNDSPUSTATE {
    /* 0x0000 */ char Unknown0000[8];
    /* 0x0008 */ unsigned char reverbmode;
    /* 0x0009 */ unsigned char reverbdepth;
    /* 0x000A */ unsigned char reverbparam;
    /* 0x000B */ unsigned char reverblevel;
    /* 0x000C */ char Unknown000C[0x274];
    /* 0x0280 */ volatile int transferid;
    /* 0x0284 */ volatile signed char numtransfers;
    /* 0x0285 */ volatile signed char curtransfer;
    /* 0x0286 */ volatile unsigned char busy;
    /* 0x0287 */ char Unknown0287;
    /* 0x0288 */ volatile SNDSPUTRANSFER queue[8];
    /* 0x0308 */ SNDSIFDMA dma; // to the IOP's buffer
    /* 0x0318 */ char Unknown0318[0x68];
    /* 0x0380 */ char bounce[0x3000]; // for data that is not 16-byte aligned
    /* 0x3380 */ char Unknown3380[0x640];
    /* 0x39C0 */ unsigned short numblocks;
    /* 0x39C2 */ unsigned short start;
    /* 0x39C4 */ unsigned short end;
    /* 0x39C6 */ unsigned short reverbstart;
    /* 0x39C8 */ SNDSPUBLOCK block[128];
    /* 0x3BC8 */ char Unknown3BC8[0x10];
    /* 0x3BD8 */ char* iopbuffer;
};

static inline SNDSPUSTATE* spustate()
{
    return reinterpret_cast<SNDSPUSTATE*>(&SndDrvPs2);
}

extern int sndreverbmemsize[];   // the size of each reverb mode's work area
extern char D_002A1AC8[];  // the software effect's default parameters
extern int sndmix[];   // the software mixer's effect calls

extern "C" {
void SNDI_memcpy(void* dest, const void* src, int size);
int func_00246510(int wait, int command, ...); // sceSdRemote
int func_002649A0(SNDSIFDMA* dma, int count);  // sceSifSetDma
int func_00264980(int id);                     // sceSifDmaStat
void FlushCache(int mode);
void MIX_freereverb(void);
void MIX_initreverb(int rate, const void* params);
void MIXI_clearfx(void);
void MIXI_rundelay(void);
void MIXI_fxsend(void);
int SNDPLATFORM_setfxlevel(int key, int bus);
int SNDPLATFORM_timemult(int key, int value);
void SNDPLATFORM_setclip(int key, int value);
void SNDPLATFORM_lowpass(int key, int frequency);
void SNDPLATFORM_highpass(int key, int value);
void SNDDRV_azimuthgains(int azimuth, signed char* levels);
void MIX_playinit(int voice, int samplerep, int count, const char* data, void* tsdata, int numchan, int frames,
                   int loopstart, int loopend, int channel);
void MIX_play(int voice);
void SNDDRV_reverbmode(int type, int depth, int param);
void SNDDRV_initfx(int flags, int type);
void SNDDRV_mirrorgains(int angle, signed char* x, signed char* y, int dx, int dy);
void SNDDRV_startnexttransfer(void);
int SNDDRV_queuedownload(const void* src, int dest, int size, int priority);
int SNDDRV_transferdone(int id);
void SNDDRV_kicktransfers(void);
int SNDDRV_transferspace(void);
}

// Puts a transfer into a free slot and returns its id, 0 when there is none (the library then stays locked).
static inline int queuetransfer(const void* src, int dest, int size, int priority)
{
    SNDSPUSTATE* state;
    int i;

    SNDSYS_entercritical();
    state = spustate();
    if (++spustate()->transferid == 0) {
        spustate()->transferid = 1;
    }
    for (i = 0; i < 8; i++) {
        volatile SNDSPUTRANSFER* entry = &state->queue[i];

        if (entry->id == 0) {
            state->numtransfers++;
            entry->src = src;
            entry->id = state->transferid;
            entry->dest = dest;
            entry->size = size;
            entry->priority = priority;
            SNDSYS_leavecritical();
            return state->transferid;
        }
    }
    return 0;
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
    spustate()->reverbstart = (0x200000 - sndreverbmemsize[type]) >> 6;
    spustate()->reverbmode = type;
    spustate()->reverbdepth = depth;
    spustate()->reverbparam = param;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_initfx);
#ifdef SKIP_ASM
// 78.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Sets an effect bus up: bit 6 of flags for the SPU2's reverb, bit 5 for the software mixer's effect.
extern "C" void SNDDRV_initfx(int flags, int type)
{
    SNDFXBUS* fx = &sndgs.fxbus[0];

    SNDSYS_entercritical();
    if (flags & 0x40) {
        SNDDRV_reverbmode(type, fx->Unknown08, fx->Unknown0C);
    }
    if (flags & 0x20) {
        if (type == 0) {
            sndmix[4] = 0;
            sndmix[5] = 0;
            sndmix[6] = 0;
            MIX_freereverb();
        } else {
            const void* params;

            if (type == 1) {
                params = reinterpret_cast<const void*>(fx->Unknown08);
            } else {
                params = D_002A1AC8;
            }
            MIX_initreverb(platsettings()->outputrate, params);
            sndmix[4] = reinterpret_cast<int>(MIXI_clearfx);
            sndmix[5] = reinterpret_cast<int>(MIXI_fxsend);
            sndmix[6] = reinterpret_cast<int>(MIXI_rundelay);
        }
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_selectfx);
#ifdef SKIP_ASM
// 95.3%: checked against the assembly; the same logic. Registers, instruction order or layout differ
extern "C" int SNDDRV_selectfx(int flags)
{
    int bus = flags & ~0xE0;

    reinterpret_cast<unsigned char*>(&SndDrvPs2)[0x3BD1 + bus] = flags;
    SndDrvPs2.Unknown3BC8 = SNDDRV_initfx;
    if (sndgs.installed) {
        SNDDRV_initfx(flags, sndgs.fxbus[bus].Unknown00);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setfxbuslevel);
#ifdef SKIP_ASM
extern "C" int SNDDRV_setfxbuslevel(int flags, int level)
{
    spustate()->reverblevel = level;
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
// 82.1%: the loop over several voices keeps the channel count in other registers, and retail extends the two old
// levels after loading them unsigned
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
        SNDDRV_azimuthgains(chan->azimuth, &plat->left);
        if (plat->rendermode & 0x40) {
            SNDDRV_mirrorgains(chan->azimuth, &plat->right, &plat->left, plat->prevright, plat->prevleft);
            plat->prevright = plat->right;
            plat->prevleft = plat->left;
        }
    } else {
        for (i = 0; i < plat->numchan; i++) {
            if (plat->numchan == 2 && platsettings()->outputchannels == 2) {
                plat->azimuth[i] = 0;
            }
            SNDDRV_azimuthgains(plat->azimuth[i] + sndgs.srcchancfg3d[plat->numchan - 1][i],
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
    if (patch->rendermode & 8) {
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
// 92.1%: checked against the assembly; the same logic. Registers, instruction order or layout differ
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
        plat->azimuth[i] = patch->Unknown88[i];
    }
    if (plat->rendermode & 8) {
        int* counter = reinterpret_cast<int*>(reinterpret_cast<char*>(&SndDrvPs2) + 0x3BD4);

        SNDPLATFORM_setpitch(voice);
        SNDPLATFORM_set3dpos(voice);
        SNDPLATFORM_setfxlevel(voice, 0);
        for (i = 0; i < plat->numchan; i++) {
            SndDrvPs2.voice[chan->voices[i]].spuaddr = patch->paudioramaddr[0];
            if (i == 1) {
                SndDrvPs2.voice[chan->voices[1]].spuaddr += (chan->frames << 4) / 28u;
            }
            *counter += 0x200000;
            SndDrvPs2.hw[chan->voices[i]].active = SndDrvPs2.voice[chan->voices[i]].spuaddr | *counter;
            SndDrvPs2.Unknown0190[chan->voices[i]] = SndDrvPs2.voice[chan->voices[i]].spuaddr;
        }
    } else {
        if (SndDrvPs2.iopbuffer == 0) {
            return -9;
        }
        for (i = 0; i < plat->numchan; i++) {
            MIX_playinit(chan->voices[i] - platsettings()->hwvoices, patch->samplerep, 1,
                          static_cast<char*>(bank) + patch->sampleoffset[i], patch->ptsdata[i], plat->numchan,
                          chan->frames, patch->sustainstart, patch->sustainend, i);
        }
        SNDPLATFORM_setpitch(chan->voices[0]);
        SNDPLATFORM_set3dpos(chan->voices[0]);
        SNDPLATFORM_setfxlevel(chan->voices[0], 0);
        SNDPLATFORM_timemult(chan->voices[0], timemult);
        SNDPLATFORM_setclip(chan->voices[0], pad2);
        SNDPLATFORM_lowpass(chan->voices[0], lowpass);
        SNDPLATFORM_highpass(chan->voices[0], highpass);
        for (i = 0; i < plat->numchan; i++) {
            MIX_play(chan->voices[i] - platsettings()->hwvoices);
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
    return SNDDRV_transferdone(transfer);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_startnexttransfer);
#ifdef SKIP_ASM
// 90.0%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Starts the waiting transfer of highest priority, the oldest among equals: to the IOP, and from there to the SPU2.
extern "C" void SNDDRV_startnexttransfer(void)
{
    unsigned int oldest = 0xFFFFFFFF;
    int priority = 0;
    int i;

    spustate()->busy = 1;
    for (i = 0; i < 8; i++) {
        if (spustate()->queue[i].id != 0) {
            if (spustate()->queue[i].priority > priority) {
                spustate()->curtransfer = i;
                oldest = spustate()->queue[i].id;
                priority = spustate()->queue[i].priority;
            } else if (spustate()->queue[i].priority == priority &&
                       static_cast<unsigned int>(spustate()->queue[i].id) < oldest) {
                spustate()->curtransfer = i;
                oldest = spustate()->queue[i].id;
            }
        }
    }
    volatile SNDSPUTRANSFER* transfer = &spustate()->queue[spustate()->curtransfer];
    const void* src = transfer->src;

    if (reinterpret_cast<int>(src) & 0xF) {
        SNDI_memcpy(spustate()->bounce, src, transfer->size);
        spustate()->dma.src = spustate()->bounce;
    } else {
        spustate()->dma.src = src;
    }
    spustate()->dma.size = transfer->size;
    FlushCache(0);
    int id = func_002649A0(&spustate()->dma, 1);
    if (id != 0) {
        while (func_00264980(id) >= 0) {
        }
    }
    func_00246510(0, 0x80D0, 0, 0, spustate()->dma.dest, transfer->dest, transfer->size);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_queuedownload);
#ifdef SKIP_ASM
// 94.4%: the address of the state is one register here, two in retail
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
// 94.2%: as SNDDRV_queuedownload, and the order of the piece's three sums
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
        const char* nextsrc = src + piece;
        int odd = piece & 0x3F;
        int nextdest = dest + piece;

        while (8 - spustate()->numtransfers < 5) {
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

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_transferdone);
#ifdef SKIP_ASM
// Whether a transfer has finished.
extern "C" int SNDDRV_transferdone(int id)
{
    if (spustate()->numtransfers <= 0) {
        return 1;
    }
    for (int i = 0; i < 8; i++) {
        if (spustate()->queue[i].id == id) {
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
    SNDSPUSTATE* state = spustate();

    if (state->busy) {
        if (func_00246510(1, 0x80F0, 0, 0) == 0) {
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
    return 8 - spustate()->numtransfers;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memalloc);
#ifdef SKIP_ASM
// keeps a gap inside the sound memory and below the reverb's work area
inline void clipsegment(int* start, int* length)
{
    if (*start < spustate()->start) {
        *length -= spustate()->start - *start;
        *start = spustate()->start;
    }
    if (*start + *length > spustate()->end) {
        *length = spustate()->end - *start;
    }
    if (*start + *length > spustate()->reverbstart) {
        *length = spustate()->reverbstart - *start;
    }
}

// 67.1%: the same searches and clips; retail holds the block table and the lengths in other registers
extern "C" void* SNDPLATFORM_memalloc(int size)
{
    int start;
    int length;
    int i = 0;
    int j;

    if (spustate()->numblocks >= 128) {
        return 0;
    }
    size += 63;
    size >>= 6;
    if (spustate()->numblocks == 0) {
        start = spustate()->start;
        length = spustate()->end - start;
        clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    } else {
        for (i = 0; i < spustate()->numblocks; i++) {
            if (i == 0) {
                start = spustate()->start;
            } else {
                start = spustate()->block[i - 1].addr + spustate()->block[i - 1].size;
            }
            length = spustate()->block[i].addr - start;
            clipsegment(&start, &length);
            if (length >= size) {
                for (j = spustate()->numblocks; i < j; j--) {
                    spustate()->block[j] = spustate()->block[j - 1];
                }
                spustate()->block[i].size = size;
    spustate()->block[i].addr = start;
                spustate()->numblocks++;
                return reinterpret_cast<void*>(start << 6);
            }
        }
        start = spustate()->block[i - 1].addr + spustate()->block[i - 1].size;
        length = spustate()->end - start;
        clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    }
    spustate()->block[i].size = size;
    spustate()->block[i].addr = start;
    spustate()->numblocks++;
    return reinterpret_cast<void*>(start << 6);
}

#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memfree);
#ifdef SKIP_ASM
// 95.6%: the move loop reuses the address of the block found; retail works it out again
extern "C" int SNDPLATFORM_memfree(void* data)
{
// Retail addresses the members off the symbol itself, which the inline accessor hides.
#define SPU (reinterpret_cast<SNDSPUSTATE*>(&SndDrvPs2))
    int mem = reinterpret_cast<int>(data) >> 6;
    int i;

    for (i = 0; i < SPU->numblocks; i++) {
        SNDSPUBLOCK* block = &SPU->block[i];

        if (block->addr == mem) {
            SPU->numblocks--;
            for (; i < SPU->numblocks; i++) {
                SPU->block[i] = SPU->block[i + 1];
            }
            return 0;
        }
    }
    return -8;
#undef SPU
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_clipsegment);
#ifdef SKIP_ASM
// Keeps a piece of SPU2 memory within the part that may be used.
extern "C" void SNDDRV_clipsegment(int* addr, int* size)
{
    SNDSPUSTATE* state = spustate();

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

SNDPLATSTATE SndDrvPs2 = { 0 };

char D_002A1AC8[24] = { 70, 88, 0, 0, 4, 0, 0, -6, 0, 100, 64, 0, 0, 70, 64, 95, 0, 49, 76, 0, 0, 34, 76, 95 };
#endif
