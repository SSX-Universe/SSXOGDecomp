#include "common.h"

#ifdef SKIP_ASM
#include "snd_mix.h"

// A delay line of the software effect (0x24 bytes).
struct SNDFXDELAY {
    /* 0x00 */ int inpos; // frames left before each position wraps
    /* 0x04 */ int outpos;
    /* 0x08 */ int size;
    /* 0x0C */ char Unknown0C[0x18];
};

extern int D_002A3348[3];         // the delay lines of each stage
extern SNDFXDELAY D_002A31B8[];

extern "C" {
void func_00233CC8(SNDFXDELAY* delay, int frames, const int* src, int* dest);
void func_00233EF8(int frames, const int* src, int* dest); // adds
}
#endif

INCLUDE_ASM("snd/mix/smixer", SNDMIXI_volramp);
#ifdef SKIP_ASM
// 84.9%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Mixes a voice's first frames (32 at most) while ramping its gains to their new values. Returns how many it mixed; with
// none to be had the gains go straight to their targets.
extern "C" int SNDMIXI_volramp(SNDMIXVOICE* psmv, int frames)
{
    int n = frames > 32 ? 32 : frames;
    int i;
    int j;

    if (psmv->filterhead->filterfn(psmv->filterhead, n, D_002A1B30.ptempbuf[0], D_002A1B30.ptempbuf[1], 0) <= 0) {
        psmv->level = psmv->targetlevel;
        for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
            psmv->drybusgainprev[i] = psmv->drybusgain[i];
        }
        return 0;
    }
    float levelstep = (psmv->targetlevel - psmv->level) / n;
    for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        float step = (psmv->drybusgain[i] - psmv->drybusgainprev[i]) / n;

        for (j = 0; j < n; j++) {
            psmv->drybusgainprev[i] += step;
            D_002A1B30.mix(1, D_002A1B30.ptempbuf[1] + j, D_002A1B30.pmixbuf[i] + j, psmv->drybusgainprev[i]);
            if (i == D_002A1B30.mc.numoutputs - 1) {
                psmv->level += levelstep;
                psmv->fxgain = psmv->level * psmv->fxlevel * 1.5f;
                if (D_002A1B30.sendfn != 0) {
                    D_002A1B30.sendfn(psmv, 1, D_002A1B30.ptempbuf[1] + j, j);
                }
            }
        }
        psmv->drybusgainprev[i] = psmv->drybusgain[i];
    }
    psmv->level = psmv->targetlevel;
    return n;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_create);
#ifdef SKIP_ASM
// 95.2%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Allocates the mixing buffers, aligned to 64 bytes, and the voices.
extern "C" void MIX_create(MIXCONFIG* pmc)
{
    int i;

    D_002A1B30.mc = *pmc;
    for (i = 0; i < 2; i++) {
        D_002A1B30.punalignedtempbuf[i] = SNDMEMI_allocz(0x87E);
        D_002A1B30.ptempbuf[i] = static_cast<short*>(D_002A1B30.punalignedtempbuf[i]) + 2;
        while (reinterpret_cast<unsigned int>(D_002A1B30.ptempbuf[i]) & 0x3F) {
            D_002A1B30.ptempbuf[i]++;
        }
    }
    for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        D_002A1B30.punalignedmixbuf[i] = SNDMEMI_allocz(0x440);
        D_002A1B30.pmixbuf[i] = static_cast<int*>(D_002A1B30.punalignedmixbuf[i]);
        while (reinterpret_cast<unsigned int>(D_002A1B30.pmixbuf[i]) & 0x3F) {
            D_002A1B30.pmixbuf[i]++;
        }
    }
    D_002A1B30.smv = static_cast<SNDMIXVOICE*>(SNDMEMI_allocz(D_002A1B30.mc.numvoices * sizeof(SNDMIXVOICE)));
    memset(D_002A1B30.smv, 0, D_002A1B30.mc.numvoices * sizeof(SNDMIXVOICE));
    func_002300E8();
    func_00230130();
    func_00230240();
    MIX_reset();
    for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        for (int j = 255; j >= 0; j--) {
            D_002A1B30.pmixbuf[i][j] = 0;
        }
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_destroy);
#ifdef SKIP_ASM
extern "C" void MIX_destroy(void)
{
    int i;

    if (D_002A1B30.smv != 0) {
        SNDMEMI_free(D_002A1B30.smv);
        D_002A1B30.smv = 0;
    }
    for (i = 0; i < 2; i++) {
        if (D_002A1B30.punalignedtempbuf[i] != 0) {
            SNDMEMI_free(D_002A1B30.punalignedtempbuf[i]);
            D_002A1B30.punalignedtempbuf[i] = 0;
        }
    }
    for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        if (D_002A1B30.punalignedmixbuf[i] != 0) {
            SNDMEMI_free(D_002A1B30.punalignedmixbuf[i]);
            D_002A1B30.punalignedmixbuf[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022F290);
#ifdef SKIP_ASM
// 91.0%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Mixes one slice: every playing voice into the outputs and the effect send, then the effect, then each output to 16
// bits, clearing its mix buffer for the next slice.
extern "C" void func_0022F290(int frames, short** output)
{
    int voice;
    int i;

    for (voice = 0; voice < D_002A1B30.mc.numvoices; voice++) {
        SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];

        if (psmv->status != 2) {
            continue;
        }
        int ramped = 0;
        int tomix = frames;

        if (psmv->gainchanged != 0) {
            ramped = SNDMIXI_volramp(psmv, frames);
            psmv->gainchanged = 0;
            tomix = frames - ramped;
        }
        if (tomix != 0) {
            int mixed = psmv->filterhead->filterfn(psmv->filterhead, tomix, D_002A1B30.ptempbuf[0],
                                                   D_002A1B30.ptempbuf[1], 0);

            if (mixed < 0) {
                MIX_stop(voice);
                D_002A1B30.mc.stopped(voice);
            } else if (mixed != 0) {
                for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
                    if (psmv->drybusgainprev[i] != 0.0f) {
                        D_002A1B30.mix(mixed, D_002A1B30.ptempbuf[1], D_002A1B30.pmixbuf[i] + ramped,
                                       psmv->drybusgainprev[i]);
                    }
                }
                if (D_002A1B30.sendfn != 0) {
                    D_002A1B30.sendfn(psmv, mixed, D_002A1B30.ptempbuf[1], ramped);
                }
            }
        }
    }
    if (D_002A1B30.fxadd != 0) {
        D_002A1B30.fxadd(frames);
    }
    for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        func_00232B64(frames, D_002A1B30.pmixbuf[i], output[i]);
        func_0022D8C8(D_002A1B30.pmixbuf[i], frames * 4);
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_reset);
#ifdef SKIP_ASM
// 80.0%: registers and instruction order (behaviour_diff.py lists no difference)
extern "C" void MIX_reset(void)
{
    D_002A1B30.mix = func_00233820;
    D_002A1B30.outputframeincr = 0x200;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_setresamplequality);
#ifdef SKIP_ASM
extern "C" void MIX_setresamplequality(int quality)
{
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022F4F8);
#ifdef SKIP_ASM
// 99.1%: registers and instruction order (behaviour_diff.py lists no difference)
// Mixes any number of frames, a slice of 256 at a time.
extern "C" void func_0022F4F8(short** poutput, int frames)
{
    short* output[4];
    int i;

    for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        output[i] = poutput[i];
    }
    while (frames > 0) {
        func_0022F290(frames > 256 ? 256 : frames, output);
        for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
            output[i] = reinterpret_cast<short*>(reinterpret_cast<char*>(output[i]) + D_002A1B30.outputframeincr);
        }
        frames -= 256;
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_playinit);
#ifdef SKIP_ASM
// 88.3%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Sets a voice up: clears its filters, picks the unpacker from the sample format and the play type, and makes it the
// head of the voice's chain.
extern "C" void MIX_playinit(int voice, int samplerep, int playtype, const void* psample, void* ptsdata, int numchan,
                             int totalframes, int sustainstart, int sustainend, int requester)
{
    UNPACKINITPARAMS upip;
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];
    int index = 0;

    psmv->filterhead = 0;
    psmv->pups = 0;
    psmv->prss = 0;
    psmv->plps = 0;
    psmv->phps = 0;
    psmv->Unknown40 = 0;
    upip.bits16 = 1;
    upip.unpackgetframe = 0;
    if (samplerep == 8) {
        index = 3;
    } else if (samplerep == 7) {
        index = 3;
    } else if (samplerep == 9) {
        upip.bits16 = 0;
    } else if (samplerep == 10) {
        index = 6;
    } else if (samplerep == 4) {
        index = 9;
    } else if (samplerep == 14) {
        index = 12;
    } else if (samplerep == 15) {
        index = 15;
    } else if (samplerep == 64) {
        index = 18;
    }
    if (playtype == 1) {
        index += sustainend > 0;
    } else if (playtype == 0) {
        index += 2;
    }
    if (D_002A1B30.unpackinit[index] != 0) {
        psmv->pups = static_cast<SFILTERNODE*>(SNDMEMI_allocz(D_002A1B30.unpacksize[index]));
        upip.psample = psample;
        upip.numchan = numchan;
        upip.totalframes = totalframes;
        upip.sustainstart = sustainstart;
        upip.sustainend = sustainend;
        upip.voice = voice;
        upip.cpu = reinterpret_cast<unsigned char*>(&D_0029A808)[0x87];
        psmv->pups->priority = 5;
        psmv->pups->restorefn = 0;
        psmv->pups->requester = requester;
        D_002A1B30.unpackinit[index](psmv->pups, &upip);
        psmv->unpackgetframe = upip.unpackgetframe;
        SFILTER_add(&psmv->filterhead, psmv->pups);
    }
    psmv->status = 1;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_play);
#ifdef SKIP_ASM
// Starts a voice at its target levels.
extern "C" void MIX_play(int voice)
{
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];

    for (int i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        psmv->drybusgainprev[i] = psmv->drybusgain[i];
    }
    psmv->level = psmv->targetlevel;
    psmv->status = 2;
    psmv->gainchanged = 0;
    psmv->fxgain = psmv->level * psmv->fxlevel * 1.5f;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIX_stop);
#ifdef SKIP_ASM
// 67.3%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Ramps a voice down to silence, frees its filters (running each one's restore function first) and marks it unused.
extern "C" void MIX_stop(int voice)
{
    float gains[4];

    memset(gains, 0, sizeof(gains));
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];
    func_0022F8C8(voice, 0.0f, gains);
    SNDMIXI_volramp(psmv, 0x100);
    do {
        if (psmv->filterhead->restorefn != 0) {
            psmv->filterhead->restorefn(psmv->filterhead);
        }
        SFILTERNODE* node = psmv->filterhead;

        psmv->filterhead = node->pfnnext;
        SNDMEMI_free(node);
    } while (psmv->filterhead != 0);
    psmv->status = 0;
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022F8C8);
#ifdef SKIP_ASM
// 78.1%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Sets the level a voice ramps to, and with it its gain on each output; inaudible gains are made 0.
extern "C" void func_0022F8C8(int voice, float level, const float* gains)
{
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];

    psmv->gainchanged = 1;
    psmv->targetlevel = level;
    for (int i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        float gain = gains[i] * level;

        psmv->drybusgain[i] = gain;
        if (gain < 0.005f && gain > -0.005f) {
            psmv->drybusgain[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022F970);
#ifdef SKIP_ASM
extern "C" void func_0022F970(SNDMIXVOICE* psmv)
{
    psmv->fxgain = psmv->level * psmv->fxlevel * 1.5f;
}
#endif

INCLUDE_ASM("snd/mix/smixer", MIXI_stop);
#ifdef SKIP_ASM
extern "C" void MIXI_stop(int voice)
{
    MIX_stop(voice);
    D_002A1B30.mc.stopped(voice);
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022F9C8);
#ifdef SKIP_ASM
// 73.3%: registers and instruction order (behaviour_diff.py lists no difference)
// Clears the effect send.
extern "C" void func_0022F9C8(void)
{
    D_002A1CC0.idle = 2000;
    func_0022D8C8(D_002A1CC0.bus[0], sizeof(D_002A1CC0.bus[0]));
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022F9E0);
#ifdef SKIP_ASM
// 95.2%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// Runs the effect send through the delay lines, in three stages, and adds the result to the outputs; after 2000 slices
// without input it does nothing.
extern "C" void func_0022F9E0(int frames)
{
    int* src = D_002A1CC0.bus[0];
    int* dest = D_002A1CC0.bus[0];
    int stage;
    int i;
    int line = 0;

    if (++D_002A1CC0.idle >= 2000) {
        return;
    }
    for (stage = 0; stage < 3; stage++) {
        for (i = 0; i < D_002A3348[stage]; i++, line++) {
            if (stage == 1) {
                if (i == 0) {
                    dest = D_002A1CC0.bus[1];
                } else if (i == 1) {
                    src = D_002A1CC0.bus[1];
                }
            } else if (stage == 2) {
                if (i == 0) {
                    src = D_002A1CC0.bus[0];
                    dest = D_002A1CC0.bus[2];
                } else if (i == 1) {
                    src = D_002A1CC0.bus[2];
                }
            }
            SNDFXDELAY* delay = &D_002A31B8[line];
            int left = frames;

            while (left > 0) {
                if (delay->inpos <= 0) {
                    delay->inpos = delay->size;
                }
                if (delay->outpos <= 0) {
                    delay->outpos = delay->size;
                }
                int n = delay->inpos < left ? delay->inpos : left;

                if (delay->outpos < n) {
                    n = delay->outpos;
                }
                func_00233CC8(delay, n, src + (frames - left), dest + (frames - left));
                delay->inpos -= n;
                delay->outpos -= n;
                left -= n;
            }
        }
    }
    for (i = 0; i < D_002A1B30.mc.numoutputs; i++) {
        if ((i & 1) && D_002A3348[1] != 0) {
            func_00233EF8(frames, D_002A1CC0.bus[2], D_002A1B30.pmixbuf[i]);
        } else if (D_002A3348[2] != 0) {
            func_00233EF8(frames, D_002A1CC0.bus[1], D_002A1B30.pmixbuf[i]);
        } else {
            func_00233EF8(frames, D_002A1CC0.bus[0], D_002A1B30.pmixbuf[i]);
        }
    }
    func_0022D8C8(D_002A1CC0.bus[0], frames * 4);
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022FCE0);
#ifdef SKIP_ASM
// Adds a voice's frames to the effect send.
extern "C" void func_0022FCE0(SNDMIXVOICE* psmv, int frames, short* src, int offset)
{
    if (psmv->fxgain != 0.0f) {
        D_002A1B30.mix(frames, src, &D_002A1CC0.bus[0][offset], psmv->fxgain);
        D_002A1CC0.idle = 0;
    }
}
#endif

INCLUDE_ASM("snd/mix/smixer", func_0022FD38);
#ifdef SKIP_ASM
// Sets the level a voice sends to the effect.
extern "C" void func_0022FD38(int voice, float level)
{
    SNDMIXVOICE* psmv = &D_002A1B30.smv[voice];

    psmv->fxlevel = level;
    func_0022F970(psmv);
}
#endif
