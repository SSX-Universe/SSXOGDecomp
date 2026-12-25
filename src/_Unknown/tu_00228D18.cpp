#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#include "snd_patch.h"
#include "string.h"

extern int gSndHandleCounter[];            // the handle counter, in steps of 0x100
extern short sndvoicereserved[];          // the voices SNDVOICEI_alloc has picked so far
extern unsigned char kDefaultEnvelope[];  // the envelope of a patch that has none
extern unsigned char gLastPatchKey[];  // the last patch key given out
extern signed char gPanLevels[256][2]; // the level of each output channel, by azimuth
extern unsigned char sndcents[256];  // the fractional semitone steps of iSNDdetunetolinear

extern "C" {
int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end);
void SNDVOICEI_free(int voice);
int SNDVOICEI_isreserved(int voice, int count);
void iSNDcalcvol(int key);
void iSNDcalcpitch(int key);
int iSNDdetunetolinear(int detune);
int SNDI_getb(const void* src, int size);
// 87.2%: same calls as retail; how some values are loaded, stored or computed differs, and registers
int SNDBANKI_playtimbre(int bhandle, int patnum, void* bank, SNDPLAYOPTS* options, SNDIPATCHHEADER* patch,
                        int keynum, int velocity, int detune);
int SNDBANKI_findfreekey(void);
int SNDI_curvelevel(int level);
}

// Retail has these inside their callers as well as out of line.
static inline int isreserved(int voice, int count)
{
    for (int i = 0; i < count; i++) {
        if (sndvoicereserved[i] == voice) {
            return 1;
        }
    }
    return 0;
}

static inline int levelcurve(int level)
{
    return level + (level - level * level / 127);
}

static inline int findfreekey(void)
{
    for (;;) {
        int i;

        gLastPatchKey[0]++;
        if (gLastPatchKey[0] == 0) {
            gLastPatchKey[0]++;
        }
        for (i = 0; i < sndgs.voicestotal; i++) {
            CHANPUB* chan = &sndgs.chan[i];

            if (chan->status != 0 && chan->patchkey == gLastPatchKey[0]) {
                break;
            }
        }
        if (i >= sndgs.voicestotal) {
            return gLastPatchKey[0];
        }
    }
}

static inline int detunetolinear(int detune)
{
    int pitch = 0x1000;
    int step;

    while (detune >= 1200) {
        detune -= 1200;
        pitch <<= 1;
    }
    while (detune <= -1200) {
        detune += 1200;
        pitch >>= 1;
    }
    step = (detune * 0x369D) >> 16;
    if (step <= -0x100) {
        step = -0xFF;
    }
    if (step < 0) {
        pitch = (pitch * (sndcents[step + 0x100] + 0x100)) >> 9;
    } else {
        pitch = (pitch * (sndcents[step] + 0x100)) >> 8;
    }
    return pitch;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDVOICEI_alloc);
#ifdef SKIP_ASM
// 92.7%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Takes numchan voices out of [first, end): free ones first, longest free first, then the lowest priority ones.
// Returns the first voice and its new handle, or -9.
extern "C" int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end)
{
    int i;
    int found = 0;
    int result = -9;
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
    for (i = 0; i < numchan; i++) {
        best = -1;
        oldest = 0xFFFFFFFF;
        for (voice = first; voice < end; voice++) {
            chan = &sndgs.chan[voice];
            if (chan->status == 0 && !isreserved(voice, found)) {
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
        result = sndvoicereserved[0];
        *handle = gSndHandleCounter[0] | result;
        for (i = 0; i < found; i++) {
            chan = &sndgs.chan[sndvoicereserved[i]];
            int old = chan->handle;

            if (chan->status == 1) {
                if (old < 0) {
                    old = sndgs.chan[chan->masterchan].handle;
                }
                SNDstop(old);
            }
            chan->status = 1;
            chan->timestamp = sndgs.audiotick;
            chan->priority = priority;
        }
        sndgs.chan[sndvoicereserved[0]].voices[0] = sndvoicereserved[0];
        sndgs.chan[sndvoicereserved[0]].handle = *handle;
        sndgs.chan[sndvoicereserved[0]].masterchan = -1;
        for (i = 1; i < found; i++) {
            sndgs.chan[sndvoicereserved[0]].voices[i] = sndvoicereserved[i];
            sndgs.chan[sndvoicereserved[i]].masterchan = sndvoicereserved[0];
            sndgs.chan[sndvoicereserved[i]].handle = -1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDVOICEI_free);
#ifdef SKIP_ASM
static inline void freevoice(CHANPUB* chan)
{
    chan->status = 0;
    chan->patchkey = 0;
    chan->timestamp = sndgs.audiotick;
}

// 93.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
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

            if (other->patchkey == patchkey && other->handle >= 0 && other->status != 0) {
                count++;
                if (other->ismaster) {
                    master = i;
                }
            }
        }
        chan = &sndgs.chan[voice];
        if (count == 1) {
            freevoice(chan);
        } else if (sndgs.chan[master].status == 2 && voice != master && count == 2) {
            freevoice(chan);
            freevoice(&sndgs.chan[master]);
        } else if (sndgs.chan[master].status == 1 && voice == master) {
            sndgs.chan[master].status = 2;
        } else {
            freevoice(chan);
        }
    } else {
        freevoice(chan);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDVOICEI_get);
#ifdef SKIP_ASM
extern "C" int SNDVOICEI_get(int handle)
{
    int voice;

    if (handle < 0 || (voice = handle & 0xFF) >= sndgs.voicestotal) {
        return -8;
    }
    CHANPUB* chan = &sndgs.chan[voice];

    if (chan->status == 0 || chan->handle != handle) {
        voice = -8;
    }
    return voice;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDVOICEI_isreserved);
#ifdef SKIP_ASM
extern "C" int SNDVOICEI_isreserved(int voice, int count)
{
    return isreserved(voice, count);
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", iSNDcalcvol);
#ifdef SKIP_ASM
// A voice's volume: the patch, programmed, envelope and master volumes, then the volume LFO and the volume table.
extern "C" void iSNDcalcvol(int key)
{
    CHANPUB* chan = &sndgs.chan[key];

    chan->finalvol = chan->builtinvol * (chan->programmedVol >> 16) * (chan->envvol >> 16) * sndgs.mastervol /
                     (127 * 127 * 127);
    if (chan->pvollfo != 0) {
        chan->finalvol = chan->finalvol * chan->pvollfo[chan->curvollfoentry] / 127;
    }
    if (chan->pvoltable != 0) {
        chan->finalvol = chan->pvoltable[chan->finalvol];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", iSNDcalcpitch);
#ifdef SKIP_ASM
// A voice's pitch: the detune (the initial detune plus the pitch bend and the pitch LFO, each scaled by its range)
// becomes a linear pitch once and is cached; the final pitch is that times the programmed one.
extern "C" void iSNDcalcpitch(int key)
{
    CHANPUB* chan = &sndgs.chan[key];

    if (chan->detunepitch == 0) {
        int detune = chan->initialdetune;

        if (chan->bendrange != 0) {
            signed char bend;

            if (chan->pbendtable != 0) {
                bend = chan->pbendtable[chan->pitchbend];
            } else {
                bend = chan->pitchbend;
            }
            detune += ((bend - 0x40) * chan->bendrange) >> 6;
        }
        if (chan->ppitchlfo != 0) {
            detune += ((chan->ppitchlfo[chan->curpitchlfoentry] - 0x40) * chan->pitchlfodepth) >> 6;
        }
        chan->detunepitch = detunetolinear(detune);
    }
    chan->finalpitch = (chan->detunepitch * chan->progpitch) >> 12;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", iSNDdetunetolinear);
#ifdef SKIP_ASM
// A detune in cents as a 4.12 pitch multiplier.
extern "C" int iSNDdetunetolinear(int detune)
{
    return detunetolinear(detune);
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", iSNDpatchkey);
#ifdef SKIP_ASM
// 97.5%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Steps key over the voices of the patch that voice belongs to; 0 after the last.
extern "C" int iSNDpatchkey(int voice, int* key)
{
    int patchkey = sndgs.chan[voice].patchkey;

    if (patchkey != 0) {
        for (++*key; *key < sndgs.voicestotal; ++*key) {
            CHANPUB* chan = &sndgs.chan[*key];

            if (chan->patchkey == patchkey && chan->status == 1 && chan->handle >= 0) {
                return 1;
            }
        }
    } else if (*key < 0) {
        *key = voice;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDI_getb);
#ifdef SKIP_ASM
// 92.2%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Reads a signed number of up to 4 bytes, the high one first.
extern "C" int SNDI_getb(const void* src, int size)
{
    const unsigned char* p = static_cast<const unsigned char*>(src);
    int value = 0;

    for (int n = size; n != 0; n--) {
        value = (value << 8) + *p++;
    }
    if (size == 1 && value >= 0x80) {
        value -= 0x100;
    } else if (size == 2 && value >= 0x8000) {
        value -= 0x10000;
    } else if (size == 3 && value >= 0x800000) {
        value -= 0x1000000;
    }
    return value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDI_parsetimbre);
#ifdef SKIP_ASM
// 96.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Unpacks the next timbre's tags into patch; returns whether another one follows.
extern "C" int SNDI_parsetimbre(void** cursor, SNDIPATCHHEADER* patch)
{
    int val[38];     // the values of the common tags
    void* ptr[38];   // and where their data is
    int platval[34]; // the same for the platform tags, from 0x80
    void* platptr[34];
    SNDTAGINFO info;
    int i;

    patch->ptimbre = info.ptag = static_cast<unsigned char*>(*cursor);
    for (i = 0; i < 38; i++) {
        ptr[i] = 0;
    }
    for (i = 0; i < 34; i++) {
        platptr[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        patch->ptsdata[i] = 0;
        patch->tsdatasize[i] = 0;
    }
    int more = 0;
    val[1] = 0;
    val[2] = 127;
    val[3] = 0;
    val[4] = 127;
    val[6] = 0;
    val[7] = 60;
    val[8] = -1;
    val[9] = 1;
    val[10] = 0;
    val[12] = 64;
    val[13] = 0;
    val[14] = 127;
    val[15] = 0;
    val[16] = 0;
    val[17] = 0;
    val[18] = 0;
    val[19] = 0;
    patch->numuserdata = 0;
    val[23] = 0;
    val[25] = reinterpret_cast<int>(kDefaultEnvelope);
    val[28] = 127;
    val[29] = 0;
    val[30] = 0;
    val[31] = 0;
    val[32] = 0;
    val[33] = 0;
    val[34] = 0;
    val[35] = 0;
    val[36] = 0;
    val[37] = 1;
    platval[0] = 0;
    platval[2] = 1;
    platval[4] = 22050;
    platval[5] = 0;
    platval[6] = -1;
    platval[7] = -1;
    platval[32] = 5;
    platval[12] = 8;
    platval[33] = 1;
    platval[8] = 0;
    platval[28] = 0;
    platval[9] = 0;
    platval[29] = 0;
    platval[20] = 0;
    platval[21] = 0;
    platval[30] = 0;
    platval[31] = 0;

    while (SNDI_gettag(&info)) {
        if (info.tagtype < 38) {
            val[info.tagtype] = info.tagval;
            ptr[info.tagtype] = info.tagptr;
            if (info.tagtype == 20) {
                patch->puserdata[patch->numuserdata] = info.tagptr;
                patch->userdatasize[patch->numuserdata] = info.tagsize;
                patch->numuserdata++;
            }
        } else if (static_cast<unsigned int>(info.tagtype - 0x80) < 34) {
            platval[info.tagtype - 0x80] = info.tagval;
            platptr[info.tagtype - 0x80] = info.tagptr;
            if (info.tagtype == 0x98) {
                patch->ptsdata[0] = info.tagptr;
                patch->tsdatasize[0] = info.tagsize;
            } else if (info.tagtype == 0x99) {
                patch->ptsdata[1] = info.tagptr;
                patch->tsdatasize[1] = info.tagsize;
            }
        } else if (info.tagtype == 0xFE) {
            more = 1;
            break;
        }
    }

    patch->velmin = val[1];
    patch->keymin = val[3];
    patch->keymax = val[4];
    patch->priority = val[6];
    patch->basekey = val[7];
    patch->releaseenvelope = val[8];
    patch->numenvelopes = val[9];
    patch->bendrange = val[10];
    patch->pan = val[12];
    patch->randpan = val[13];
    patch->vol = val[14];
    patch->randvol = val[15];
    patch->detune = val[16];
    patch->randdetune = val[17];
    patch->velmax = val[2];
    patch->pvoltable = static_cast<signed char*>(ptr[18]) + val[18];
    patch->fxlevel0 = val[19];
    patch->pbendtable = static_cast<signed char*>(ptr[23]) + val[23];
    patch->penvelope = reinterpret_cast<ENVELOPE*>(static_cast<char*>(ptr[25]) + val[25]);
    patch->initialenvvol = val[28];
    patch->plfovol = static_cast<signed char*>(ptr[29]) + val[29];
    patch->lfovollength = val[30];
    patch->lfovolrand = val[31];
    patch->plfopitch = static_cast<signed char*>(ptr[32]) + val[32];
    patch->lfopitchlength = val[33];
    patch->lfopitchdepth = val[34];
    patch->lfopitchrand = val[35];
    patch->masterranddetune = val[36];
    patch->panmult = val[37];
    patch->platformver = platval[0];
    patch->numchan = platval[2];
    patch->samplerep = platval[32];
    patch->rendermode = platval[12];
    patch->samplerate = platval[4];
    patch->totalframes = platval[5];
    patch->sustainstart = platval[6];
    patch->sustainend = platval[7];
    patch->paudioramaddr = static_cast<int*>(platptr[10]);
    patch->sampleoffset[0] = platval[8];
    patch->sampleoffset[1] = platval[9];
    patch->Unknown88[0] = platval[28];
    patch->Unknown88[1] = platval[29];
    int modes = platval[33]; // the render modes as an older bank version gives them
    if (modes != 1 && patch->rendermode == 8) {
        patch->rendermode = 0;
        if (modes & 1) {
            patch->rendermode = 8;
        }
        if (modes & 2) {
            patch->rendermode |= 4;
        }
        if (modes & 0x80) {
            patch->rendermode |= 0x20;
        }
        if (modes & 0x40) {
            patch->rendermode |= 0x40;
        }
    }
    *cursor = info.ptag;
    return more;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDBANKI_playtimbre);
#ifdef SKIP_ASM
// 87.2%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Sets a voice up for one timbre and starts it, trying each render mode of the patch until one plays. Returns the
// handle, or -9.
extern "C" int SNDBANKI_playtimbre(int bhandle, int patnum, void* bank, SNDPLAYOPTS* options,
                                   SNDIPATCHHEADER* patch, int keynum, int velocity, int detune)
{
    int first;
    int end;
    int handle = -9;
    int index;
    int vol = options->vol;
    int bend = options->bend;
    int fxlevel = options->fxlevel0;
    int progpan = options->Unknown04;
    int pan = patch->pan;
    int rendermode;
    int i;

    if (patch->randpan != 0) {
        pan += randrange(patch->randpan);
    }
    if (pan > 127) {
        pan = 127;
    } else if (pan < 0) {
        pan = 0;
    }
    index = 0;
    while ((rendermode = SNDI_validrendermode(&index, patch)) != 0) {
        SNDPLATFORM_getvoicerange(rendermode, &first, &end);
        int voice = SNDVOICEI_alloc(patch->numchan, patch->priority, &handle, first, end);

        if (voice < 0) {
            continue;
        }
        CHANPUB* chan = &sndgs.chan[voice];

        chan->panmult = patch->panmult;
        chan->initialdetune = patch->detune;
        chan->initialdetune -= (patch->basekey - keynum) * 100;
        if (detune != 0) {
            chan->initialdetune += detune;
        }
        if (patch->randdetune != 0) {
            chan->initialdetune += randrange(patch->randdetune);
        }
        chan->pvoltable = patch->pvoltable;
        chan->pbendtable = patch->pbendtable;
        chan->programmedVol = vol << 16;
        chan->fadePer100Hz = 0;
        chan->progpan = progpan;

        int moved = progpan;
        if (chan->panmult != 1) {
            moved = (moved - 64) * chan->panmult + 64;
        }
        int finalpan = pan + moved - 64;
        if (finalpan < 0) {
            finalpan = 0;
        } else if (finalpan > 127) {
            finalpan = 127;
        }
        int level = patch->vol;
        if (patch->randvol != 0) {
            level += randrange(patch->randvol);
        }
        if (level > 127) {
            level = 127;
        }
        if (level < 0) {
            level = 0;
        }
        chan->builtinpan = pan;
        chan->builtinvol = level * velocity / 127;
        chan->pitchbend = bend;
        chan->bendrange = patch->bendrange * 100;
        chan->paenvelope = patch->penvelope;
        chan->curenvelope = 0;
        chan->envvol = patch->initialenvvol << 16;
        chan->numenvelopes = patch->numenvelopes;
        chan->releaseenvelope = patch->releaseenvelope;
        chan->envduration = chan->paenvelope->duration;
        if (chan->envduration < 0) {
            chan->envduration = 0x7FFFFFFF;
        }
        chan->envpertick = ((chan->paenvelope->targetvol << 16) - chan->envvol) / chan->envduration;
        chan->pvollfo = patch->plfovol;
        chan->ppitchlfo = patch->plfopitch;
        chan->vollfolength = patch->lfovollength;
        chan->pitchlfolength = patch->lfopitchlength;
        chan->pitchlfodepth = patch->lfopitchdepth;
        chan->curvollfoentry = 0;
        if (patch->lfovolrand != 0) {
            chan->curvollfoentry = iSNDrandom() % patch->lfovolrand;
        }
        chan->curpitchlfoentry = 0;
        if (patch->lfopitchrand != 0) {
            chan->curpitchlfoentry = iSNDrandom() % patch->lfopitchlength;
        }
        chan->timemult = options->timemult;
        chan->detunepitch = 0;
        chan->progpitch = options->pitchmult;
        iSNDcalcpitch(voice);
        chan->progfxlevel = fxlevel;
        chan->Unknown40 = patch->fxlevel0;
        SNDI_calcfxlevel(0, voice);
        iSNDcalcvol(voice);
        chan->bhandle = bhandle;
        chan->patnum = patnum;

        int azimuth;
        int elevation;
        if (options->Unknown03 != 0) {
            azimuth = options->azimuth;
            elevation = options->elevation;
        } else {
            azimuth = ((finalpan - 64) << 8) & 0xFFFF;
            elevation = 0;
        }
        chan->elevation = elevation;
        chan->azimuth = azimuth;
        if (SNDPLATFORM_playtimbre(patch, rendermode, bank, voice, options->timemult, options->pad2,
                                   options->lowpasscutoff, options->highpasscutoff) >= 0) {
            return handle;
        }
        for (i = 0; i < patch->numchan; i++) {
            SNDVOICEI_free(sndgs.chan[voice].voices[i]);
        }
        handle = -9;
    }
    return handle;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDBANKI_playpatch);
#ifdef SKIP_ASM
// 77.1%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Plays every timbre of a patch that takes the key and velocity. The ones still playing share a patch key, the last
// being the master. Returns the last handle, or a negative error.
extern "C" int SNDBANKI_playpatch(BANKVER5* bank, void* patchdata, int bhandle, int patnum, SNDPLAYOPTS* options)
{
    SNDIPATCHHEADER header;
    int handles[12];
    int count = 0;
    CHANPUB* chan = 0;
    int result = -9;
    int randomized = 0;
    int detune = 0;
    int i;
    int more;
    int voice;
    TAGGEDPATCH* patch = static_cast<TAGGEDPATCH*>(patchdata);
    void* timbres;
    void* base = bank;

    if (patch == 0) {
        return -8;
    }
    if (base == 0) {
        base = patch;
    }
    timbres = patch + 1;
    int keynum = options->keynum;
    int velocity = options->velocity;

    SNDSYS_entercritical();
    int patchkey = findfreekey();
    do {
        more = SNDI_parsetimbre(&timbres, &header);
        if (!randomized) {
            if (header.masterranddetune != 0) {
                detune = randrange(header.masterranddetune);
            }
            randomized = 1;
        }
        if (velocity >= header.velmin && velocity <= header.velmax && keynum >= header.keymin &&
            keynum <= header.keymax) {
            result = SNDBANKI_playtimbre(bhandle, patnum, base, options, &header, keynum, velocity, detune);
            if (result < 0) {
                break;
            }
            handles[count++] = result;
            SNDBANKI_userdatacallback(&header, 1);
        }
    } while (more);
    if (result >= 0 && count != 0) {
        if (count == 1) {
            voice = SNDVOICEI_get(handles[0]);
            if (voice >= 0) {
                chan = &sndgs.chan[voice];
                chan->ismaster = 0;
                chan->patchkey = 0;
            }
        } else {
            for (i = 0; i < count; i++) {
                voice = SNDVOICEI_get(handles[i]);
                if (voice >= 0) {
                    chan = &sndgs.chan[voice];
                    chan->ismaster = 0;
                    chan->patchkey = patchkey;
                }
            }
            chan->ismaster = 1;
        }
        SNDSYS_leavecritical();
        return result;
    }
    SNDSYS_leavecritical();
    for (i = 0; i < count; i++) {
        SNDstop(handles[i]);
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDBANKI_findfreekey);
#ifdef SKIP_ASM
// Steps the patch key to a nonzero one that no playing voice has and returns it.
extern "C" int SNDBANKI_findfreekey(void)
{
    gLastPatchKey[0]++;
    if (gLastPatchKey[0] == 0) {
        gLastPatchKey[0]++;
    }
    for (int i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];

        if (chan->status != 0 && chan->patchkey == gLastPatchKey[0]) {
            return SNDBANKI_findfreekey();
        }
    }
    return gLastPatchKey[0];
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDI_patchtohdr);
#ifdef SKIP_ASM
// 95.3%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Reads a patch's sample format, attributes and description from its tags.
extern "C" void SNDI_patchtohdr(void* data, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDSAMPLEDESC* desc)
{
    TAGGEDPATCH* patch = static_cast<TAGGEDPATCH*>(data);
    SNDTAGINFO info;
    int vals[2];
    int n;
    int flags;
    int modes; // the render modes as an older bank version gives them
    int ch;
    int i;

    memset(vals, 0, sizeof(vals));
    n = 0;
    flags = 8;
    modes = 1;
    for (i = 0; i < 2; i++) {
        attr->ptsdata[i] = 0;
        attr->tsdatasize[i] = 0;
    }
    SND_attrsetdef(attr);
    format->channels = 1;
    format->samplerep = 5;
    info.ptag = reinterpret_cast<unsigned char*>(patch + 1);
    format->samplerate = 22050;
    desc->totalframes = 0;
    while (SNDI_gettag(&info)) {
        if (info.tagtype == 160) {
            format->samplerep = info.tagval;
        } else if (info.tagtype == 156) {
            vals[0] = info.tagval;
        } else if (info.tagtype == 157) {
            vals[1] = info.tagval;
        } else if (info.tagtype == 152) {
            attr->ptsdata[0] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[0], info.tagptr, info.tagsize);
            attr->tsdatasize[0] = info.tagsize;
        } else if (info.tagtype == 153) {
            attr->ptsdata[1] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[1], info.tagptr, info.tagsize);
            attr->tsdatasize[1] = info.tagsize;
        } else if (info.tagtype == 0x80) {
            attr->platformver = info.tagval;
        } else if (info.tagtype == 130) {
            format->channels = info.tagval;
        } else if (info.tagtype == 132) {
            format->samplerate = info.tagval;
        } else if (info.tagtype == 133) {
            desc->totalframes = info.tagval;
        } else if (info.tagtype == 19) {
            attr->fxlevel0 = info.tagval;
        } else if (info.tagtype == 10) {
            attr->bendrange = info.tagval;
        } else if (info.tagtype == 6) {
            attr->priority = info.tagval;
        } else if (info.tagtype == 140) {
            flags = info.tagval;
        } else if (info.tagtype == 161) {
            modes = info.tagval;
        } else if (info.tagtype == 20) {
            attr->puserdata[n] = info.tagptr;
            attr->userdatasize[n] = info.tagsize;
            n++;
        }
    }
    if (modes != 1 && flags == 8) {
        flags = 0;
        if (modes & 1) {
            flags = 8;
        }
        if (modes & 2) {
            flags |= 4;
        }
        if (modes & 0x80) {
            flags |= 0x20;
        }
        if (modes & 0x40) {
            flags |= 0x40;
        }
    }
    attr->rendermode = flags;
    for (ch = 0; ch < format->channels; ch++) {
        attr->azimuth[ch] = vals[ch];
        if (!(format->channels == 2 && sndgs.sso.set.outputchannels == 2)) {
            attr->azimuth[ch] = vals[ch] + sndgs.srcchancfg3d[format->channels - 1][ch];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", func_0022A770);
#ifdef SKIP_ASM
// 76.0%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Builds the table of how loud each output channel is for each of 256 azimuths, from where the speakers are.
extern "C" void func_0022A770(void)
{
    int count;
    int i;

    for (i = 0; i < 256; i++) {
        int azimuth = i << 8;

        if (sndgs.sso.set.outputchannels == 1) {
            gPanLevels[i][0] = 127;
            continue;
        }
        signed char* out = &gPanLevels[i][0];
        int ch;

        for (ch = 0; ch < sndgs.sso.set.outputchannels; ch++) {
            out[ch] = 0;
        }
        count = sndgs.sso.set.outputchannels;
        const unsigned short* speaker =
            reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&sndgs) + 0x34) + count * 2;
        if (azimuth <= speaker[0]) {
            // between the last speaker and the first, below the first
            int near = speaker[0] - azimuth;
            int far = azimuth + 0x10000 - speaker[count - 1];

            out[0] = levelcurve(far * 127 / (near + far));
            out[count - 1] = levelcurve(near * 127 / (near + far));
        } else if (azimuth >= speaker[count - 1]) {
            // the same gap, above the last
            int far = azimuth - speaker[count - 1];
            int near = speaker[0] + 0x10000 - azimuth;

            out[0] = levelcurve(far * 127 / (near + far));
            out[count - 1] = levelcurve(near * 127 / (near + far));
        } else {
            for (ch = 0; ch < count; ch++) {
                if (azimuth >= speaker[ch] && speaker[ch + 1] >= azimuth) {
                    int below = azimuth - speaker[ch];
                    int above = speaker[ch + 1] - azimuth;

                    out[ch] = levelcurve(above * 127 / (below + above));
                    out[ch + 1] = levelcurve(below * 127 / (below + above));
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", func_0022AA80);
#ifdef SKIP_ASM
// The level of each output channel for an azimuth.
extern "C" void func_0022AA80(int azimuth, signed char* levels)
{
    int index = azimuth >> 8;

    for (int i = 0; i < sndgs.sso.set.outputchannels; i++) {
        levels[i] = gPanLevels[index][i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00228D18", SNDI_curvelevel);
#ifdef SKIP_ASM
extern "C" int SNDI_curvelevel(int level)
{
    return levelcurve(level);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int gSndHandleCounter[2] = { 0 };

short sndvoicereserved[4] = { 0 };

unsigned char sndcents[256] = {
    0, 1, 2, 2, 3, 4, 4, 5, 6, 7, 7, 8, 9, 9, 0xA, 0xB, 0xC, 0xC, 0xD, 0xE, 0xE, 0xF, 0x10, 0x11, 0x11, 0x12, 0x13,
    0x14, 0x14, 0x15, 0x16, 0x17, 0x17, 0x18, 0x19, 0x1A, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1E, 0x1F, 0x20, 0x21,
    0x21, 0x22, 0x23, 0x24, 0x25, 0x25, 0x26, 0x27, 0x28, 0x29, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3D, 0x3E,
    0x3F, 0x40, 0x41, 0x42, 0x43, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4B, 0x4C, 0x4D, 0x4E,
    0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6C, 0x6D, 0x6E, 0x6F, 0x70,
    0x71, 0x72, 0x73, 0x74, 0x75, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83,
    0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96,
    0x97, 0x98, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAB,
    0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBF, 0xC0,
    0xC1, 0xC2, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xCA, 0xCB, 0xCC, 0xCD, 0xCF, 0xD0, 0xD1, 0xD2, 0xD4, 0xD5, 0xD6,
    0xD8, 0xD9, 0xDA, 0xDB, 0xDD, 0xDE, 0xDF, 0xE1, 0xE2, 0xE3, 0xE5, 0xE6, 0xE7, 0xE8, 0xEA, 0xEB, 0xEC, 0xEE,
    0xEF, 0xF0, 0xF2, 0xF3, 0xF5, 0xF6, 0xF7, 0xF9, 0xFA, 0xFB, 0xFD, 0xFE, 0xFF,
};

unsigned char kDefaultEnvelope[8] = { 0xFF, 0xFF, 0xFF, 0x7F, 0x7F, 0, 0, 0 };

unsigned char gLastPatchKey[8] = { 0 };

signed char gPanLevels[256][2] = { 0 };
#endif
