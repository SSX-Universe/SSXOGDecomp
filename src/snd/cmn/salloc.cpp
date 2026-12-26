#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"

extern int gSndHandleCounter[]; // the handle counter, in steps of 0x100
extern short sndvoicereserved[]; // the voices SNDVOICEI_alloc has picked so far

// Retail has this inside its callers as well as out of line.
static inline int isreserved(int voice, int count)
{
    for (int i = 0; i < count; i++) {
        if (sndvoicereserved[i] == voice) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_alloc);
#ifdef SKIP_ASM
// Takes numchan voices out of [first, end): free ones first, longest free first, then the lowest priority ones.
// Returns the first voice and its new handle, or -9.
extern "C" int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end)
{
    int i;
    int found = 0;
    int result = SNDERR_NONEFREE;
    CHANPUB* chan;
    int voice;
    int best;
    unsigned int oldest;

    for (i = 0; i < numchan; i++) {
        sndvoicereserved[i] = -1;
    }
    gSndHandleCounter[0] += 0x100;
    if (gSndHandleCounter[0] < 0) {
        gSndHandleCounter[0] = 0;
    }
    // From found (still 0), as only this matches.
    for (i = found; i < numchan; i++) {
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            chan = &sndgs.chan[voice];
            if (chan->status == CHANSTATUS_FREE && !isreserved(voice, found)) {
                if (chan->timestamp < oldest) {
                    oldest = chan->timestamp;
                    best = voice;
                }
            }
        }
        if (best >= 0) {
            sndvoicereserved[found++] = best;
        }
    }
    for (i = found; i < numchan; i++) {
        int lowest = 0x66;

        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            if (!isreserved(voice, found)) {
                chan = &sndgs.chan[voice];
                if (chan->priority <= 100) {
                    if (chan->priority < lowest) {
                        lowest = chan->priority;
                        oldest = chan->timestamp;
                        best = voice;
                    } else if (chan->priority == lowest && chan->timestamp < oldest) {
                        oldest = chan->timestamp;
                        best = voice;
                    }
                }
            }
        }
        if (best >= 0) {
            sndvoicereserved[found++] = best;
            if (found >= numchan) {
                break;
            }
        }
    }
    if (found == numchan) {
        int sorted;

        do {
            sorted = 1;
            for (i = 0; i < found - 1; i++) {
                if (sndvoicereserved[i + 1] < sndvoicereserved[i]) {
                    short temp = sndvoicereserved[i];
                    sndvoicereserved[i] = sndvoicereserved[i + 1];
                    sndvoicereserved[i + 1] = temp;
                    sorted = 0;
                }
            }
        } while (!sorted);
        *handle = gSndHandleCounter[0] | sndvoicereserved[0];
        result = sndvoicereserved[0];
        for (i = 0; i < found; i++) {
            chan = &sndgs.chan[sndvoicereserved[i]];
            int old = chan->handle;

            if (chan->status == CHANSTATUS_PLAYING) {
                if (old < 0) {
                    old = sndgs.chan[chan->masterchan].handle;
                }
                SNDstop(old);
            }
            chan->status = CHANSTATUS_PLAYING;
            chan->timestamp = sndgs.audiotick;
            chan->priority = priority;
        }
        sndgs.chan[sndvoicereserved[0]].handle = *handle;
        sndgs.chan[sndvoicereserved[0]].voices[0] = sndvoicereserved[0];
        sndgs.chan[sndvoicereserved[0]].masterchan = -1;
        for (i = 1; i < found; i++) {
            sndgs.chan[sndvoicereserved[0]].voices[i] = sndvoicereserved[i];
            sndgs.chan[sndvoicereserved[i]].handle = -1;
            sndgs.chan[sndvoicereserved[i]].masterchan = sndvoicereserved[0];
        }
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_free);
#ifdef SKIP_ASM
static inline void freevoice(CHANPUB* chan)
{
    chan->status = CHANSTATUS_FREE;
    chan->patchkey = 0;
    chan->timestamp = sndgs.audiotick;
}

// Frees a voice. The voices of a multi-key patch share a patch key: the master one is kept (status 2) until the
// others have gone.
extern "C" void SNDVOICEI_free(int voice)
{
    CHANPUB* chan = &sndgs.chan[voice];
    int patchkey = chan->patchkey;
    int count = 0;
    int master = -1;

    if (patchkey != 0) {
        for (int i = 0; i < sndgs.voicestotal; i++) {
            CHANPUB* other = &sndgs.chan[i];

            if (other->patchkey == patchkey && other->handle >= 0 && other->status != CHANSTATUS_FREE) {
                count++;
                if (other->ismaster) {
                    master = i;
                }
            }
        }
        chan = &sndgs.chan[voice];
        if (count == 1) {
            freevoice(chan);
        } else if (sndgs.chan[master].status == CHANSTATUS_ENDED && voice != master && count == 2) {
            freevoice(chan);
            sndgs.chan[master].status = CHANSTATUS_FREE;
            sndgs.chan[master].patchkey = 0;
            sndgs.chan[master].timestamp = sndgs.audiotick;
        } else if (sndgs.chan[master].status == CHANSTATUS_PLAYING && voice == master) {
            sndgs.chan[master].status = CHANSTATUS_ENDED;
        } else {
            freevoice(chan);
        }
    } else {
        freevoice(chan);
    }
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_get);
#ifdef SKIP_ASM
// The channel that plays a sound, the low byte of its handle; negative once the sound is over.
extern "C" int SNDVOICEI_get(int handle)
{
    int voice;

    if (handle < 0 || (voice = handle & 0xFF) >= sndgs.voicestotal) {
        return SNDERR_BADPARAM;
    }
    CHANPUB* chan = &sndgs.chan[voice];

    if (chan->status == CHANSTATUS_FREE || chan->handle != handle) {
        voice = SNDERR_BADPARAM;
    }
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/salloc", SNDVOICEI_isreserved);
#ifdef SKIP_ASM
// Whether the voice is among the first count that SNDVOICEI_alloc has picked.
extern "C" int SNDVOICEI_isreserved(int voice, int count)
{
    return isreserved(voice, count);
}
#endif

#ifdef SKIP_ASM
int gSndHandleCounter[2] = { 0 };

short sndvoicereserved[4] = { 0 };
#endif
