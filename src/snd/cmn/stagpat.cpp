#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#include "snd_patch.h"

extern unsigned char gLastPatchKey[]; // the last patch key given out

extern "C" {
int SNDBANKI_playtimbre(int bhandle, int patnum, void* bank, SNDPLAYOPTS* options, SNDIPATCHHEADER* patch,
                        int keynum, int velocity, int detune);
int SNDBANKI_findfreekey(void);
}

// Retail has this inside its callers as well as out of line.
static inline int findfreekey(void)
{
    int i;

again:
    gLastPatchKey[0]++;
    if (gLastPatchKey[0] == 0) {
        gLastPatchKey[0]++;
    }
    for (i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];

        if (chan->status != CHANSTATUS_FREE && chan->patchkey == gLastPatchKey[0]) {
            goto again;
        }
    }
    return gLastPatchKey[0];
}
#endif

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_playtimbre);
#ifdef SKIP_ASM
// Sets a voice up for one timbre and starts it, trying each render mode of the patch until one plays. Returns the
// handle, or -9 (as in retail, the handle is not set when the patch has no render mode at all).
extern "C" int SNDBANKI_playtimbre(int bhandle, int patnum, void* bank, SNDPLAYOPTS* options,
                                   SNDIPATCHHEADER* patch, int keynum, int velocity, int detune)
{
    int first;
    int end;
    int handle;
    int index;
    int vol = options->vol;
    int bend = options->bend;
    int fxlevel = options->fxlevel0;
    int progpan = options->pan;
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
        chan->pvoltable = static_cast<SCALINGTABLE*>(patch->pvoltable);
        chan->pbendtable = static_cast<SCALINGTABLE*>(patch->pbendtable);
        chan->programmedVol = vol << 16;
        chan->fadePer100Hz = 0;
        chan->progpan = progpan;

        // The program's pan, scaled by the patch and added to the patch's own.
        if (chan->panmult != 1) {
            progpan = (progpan - 64) * chan->panmult + 64;
        }
        progpan = pan + progpan - 64;
        if (progpan < 0) {
            progpan = 0;
        } else if (progpan > 127) {
            progpan = 127;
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
        chan->builtinvol = level * velocity / 127;
        chan->builtinpan = pan;
        chan->bendrange = patch->bendrange * 100;
        chan->pitchbend = bend;
        chan->paenvelope = patch->penvelope;
        chan->envvol = patch->initialenvvol << 16;
        chan->curenvelope = 0;
        chan->numenvelopes = patch->numenvelopes;
        chan->releaseenvelope = patch->releaseenvelope;
        chan->envduration = chan->paenvelope->duration;
        if (chan->envduration < 0) {
            chan->envduration = 0x7FFFFFFF;
        }
        chan->envpertick = ((chan->paenvelope->targetvol << 16) - chan->envvol) / chan->envduration;
        chan->pvollfo = static_cast<SCALINGTABLE*>(patch->plfovol);
        chan->ppitchlfo = static_cast<SCALINGTABLE*>(patch->plfopitch);
        chan->vollfolength = patch->lfovollength;
        chan->pitchlfolength = patch->lfopitchlength;
        chan->pitchlfodepth = patch->lfopitchdepth;
        if (patch->lfovolrand != 0) {
            chan->curvollfoentry = iSNDrandom() % patch->lfovolrand;
        } else {
            chan->curvollfoentry = 0;
        }
        if (patch->lfopitchrand != 0) {
            chan->curpitchlfoentry = iSNDrandom() % patch->lfopitchlength;
        } else {
            chan->curpitchlfoentry = 0;
        }
        chan->timemult = options->timemult;
        chan->progpitch = options->pitchmult;
        chan->detunepitch = 0;
        iSNDcalcpitch(voice);
        chan->builtinfxlevel[0] = patch->fxlevel0;
        chan->progfxlevel[0] = fxlevel;
        SNDI_calcfxlevel(0, voice);
        iSNDcalcvol(voice);
        chan->bhandle = bhandle;
        chan->patnum = patnum;

        int azimuth;
        int elevation;
        if (options->use3dpos != 0) {
            azimuth = options->azimuth;
            elevation = options->elevation;
        } else {
            azimuth = ((progpan - 64) << 8) & 0xFFFF;
            elevation = 0;
        }
        chan->azimuth = azimuth;
        chan->elevation = elevation;
        if (SNDPLATFORM_playtimbre(patch, rendermode, bank, voice, options->timemult, options->pad2,
                                   options->lowpasscutoff, options->highpasscutoff) >= 0) {
            return handle;
        }
        for (i = 0; i < patch->numchan; i++) {
            SNDVOICEI_free(sndgs.chan[voice].voices[i]);
        }
        handle = SNDERR_NONEFREE;
    }
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_playpatch);
#ifdef SKIP_ASM
// Plays every timbre of a patch that takes the key and velocity. The ones still playing share a patch key, the last
// being the master. Returns the last handle, or a negative error.
extern "C" int SNDBANKI_playpatch(BANKVER5* bank, void* patchdata, int bhandle, int patnum, SNDPLAYOPTS* options)
{
    SNDIPATCHHEADER header;
    int handles[12];
    int count = 0;
    CHANPUB* chan = 0;
    int result = SNDERR_NONEFREE;
    int randomized = 0;
    int detune = 0;
    int i;
    int more;
    int voice;
    TAGGEDPATCH* patch = static_cast<TAGGEDPATCH*>(patchdata);
    void* base = bank;

    if (patch == 0) {
        return SNDERR_BADPARAM;
    }
    if (base == 0) {
        base = patch;
    }
    patchdata = patch + 1;
    int keynum = options->keynum;
    int velocity = options->velocity;

    SNDSYS_entercritical();
    int patchkey = findfreekey();
    do {
        more = SNDI_parsetimbre(&patchdata, &header);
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
                goto fail;
            }
            handles[count++] = result;
            SNDBANKI_userdatacallback(&header, USERDATA_PATCHPLAYED);
        }
    } while (more);
    if (count != 0) {
        if (count == 1) {
            voice = SNDVOICEI_get(handles[0]);
            if (voice >= 0) {
                chan = &sndgs.chan[voice];
                chan->patchkey = 0;
                chan->ismaster = 0;
            }
        } else {
            for (i = 0; i < count; i++) {
                voice = SNDVOICEI_get(handles[i]);
                if (voice >= 0) {
                    chan = &sndgs.chan[voice];
                    chan->patchkey = patchkey;
                    chan->ismaster = 0;
                }
            }
            chan->ismaster = 1;
        }
        SNDSYS_leavecritical();
        return result;
    }
fail:
    SNDSYS_leavecritical();
    for (i = 0; i < count; i++) {
        SNDstop(handles[i]);
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/stagpat", SNDBANKI_findfreekey);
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

        if (chan->status != CHANSTATUS_FREE && chan->patchkey == gLastPatchKey[0]) {
            return SNDBANKI_findfreekey();
        }
    }
    return gLastPatchKey[0];
}
#endif

#ifdef SKIP_ASM
unsigned char gLastPatchKey[8] = { 0 };
#endif
