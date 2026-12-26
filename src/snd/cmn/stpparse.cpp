#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"

extern unsigned char kDefaultEnvelope[]; // the envelope of a patch that has none
#endif

INCLUDE_ASM("snd/cmn/stpparse", SNDI_parsetimbre);
#ifdef SKIP_ASM
// Unpacks the next timbre's tags into patch; returns whether another one follows.
extern "C" int SNDI_parsetimbre(void** cursor, SNDIPATCHHEADER* patch)
{
    int val[NUMCOMMONTAGS];     // the values of the common tags
    void* ptr[NUMCOMMONTAGS];   // and where their data is
    int platval[164]; // the same for the platform tags, from 0x80; 164 entries is what gives the frame
    void* platptr[NUMPLATFORMTAGS];
    SNDTAGINFO info;
    int i;

    patch->ptimbre = info.ptag = static_cast<unsigned char*>(*cursor);
    for (i = 0; i < NUMCOMMONTAGS; i++) {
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
    val[SNDTAG_VELMIN] = 0;
    val[SNDTAG_VELMAX] = 127;
    val[SNDTAG_KEYMIN] = 0;
    val[SNDTAG_KEYMAX] = 127;
    val[SNDTAG_PRIORITY] = 0;
    val[SNDTAG_BASEKEY] = 60;
    val[SNDTAG_RELEASEENVELOPE] = -1;
    val[SNDTAG_NUMENVELOPES] = 1;
    val[SNDTAG_BENDRANGE] = 0;
    val[SNDTAG_PAN] = 64;
    val[SNDTAG_RANDPAN] = 0;
    val[SNDTAG_VOL] = 127;
    val[SNDTAG_RANDVOL] = 0;
    val[SNDTAG_DETUNE] = 0;
    val[SNDTAG_RANDDETUNE] = 0;
    val[SNDTAG_VOLTABLE] = 0;
    val[SNDTAG_FXLEVEL] = 0;
    patch->numuserdata = 0;
    val[SNDTAG_BENDTABLE] = 0;
    val[25] = reinterpret_cast<int>(kDefaultEnvelope);
    val[SNDTAG_INITIALENVVOL] = 127;
    val[SNDTAG_LFOVOL] = 0;
    val[SNDTAG_LFOVOLLENGTH] = 0;
    val[SNDTAG_LFOVOLRAND] = 0;
    val[SNDTAG_LFOPITCH] = 0;
    val[SNDTAG_LFOPITCHLENGTH] = 0;
    val[SNDTAG_LFOPITCHDEPTH] = 0;
    val[SNDTAG_LFOPITCHRAND] = 0;
    val[SNDTAG_MASTERRANDDETUNE] = 0;
    val[SNDTAG_PANMULT] = 1;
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
    platval[9] = 0;
    platval[20] = 0;
    platval[21] = 0;
    platval[28] = 0;
    platval[29] = 0;
    platval[30] = 0;
    platval[31] = 0;

    while (SNDI_gettag(&info)) {
        if (info.tagtype < NUMCOMMONTAGS) {
            val[info.tagtype] = info.tagval;
            ptr[info.tagtype] = info.tagptr;
            if (info.tagtype == SNDTAG_USERDATA) {
                patch->puserdata[patch->numuserdata] = info.tagptr;
                patch->userdatasize[patch->numuserdata] = info.tagsize;
                patch->numuserdata++;
            }
        } else if (static_cast<unsigned int>(info.tagtype - 0x80) < 34) {
            platval[info.tagtype - SNDTAG_PLATFORM] = info.tagval;
            platptr[info.tagtype - SNDTAG_PLATFORM] = info.tagptr;
            if (info.tagtype == 0x98) {
                patch->ptsdata[0] = info.tagptr;
                patch->tsdatasize[0] = info.tagsize;
            } else if (info.tagtype == 0x99) {
                patch->ptsdata[1] = info.tagptr;
                patch->tsdatasize[1] = info.tagsize;
            }
        } else if (info.tagtype == SNDTAG_NEXTTIMBRE) {
            more = 1;
            break;
        }
    }

    patch->velmin = val[SNDTAG_VELMIN];
    patch->velmax = val[SNDTAG_VELMAX];
    patch->keymin = val[SNDTAG_KEYMIN];
    patch->keymax = val[SNDTAG_KEYMAX];
    patch->priority = val[SNDTAG_PRIORITY];
    patch->basekey = val[SNDTAG_BASEKEY];
    patch->releaseenvelope = val[SNDTAG_RELEASEENVELOPE];
    patch->numenvelopes = val[SNDTAG_NUMENVELOPES];
    patch->bendrange = val[SNDTAG_BENDRANGE];
    patch->pan = val[SNDTAG_PAN];
    patch->randpan = val[SNDTAG_RANDPAN];
    patch->vol = val[SNDTAG_VOL];
    patch->randvol = val[SNDTAG_RANDVOL];
    patch->detune = val[SNDTAG_DETUNE];
    patch->randdetune = val[SNDTAG_RANDDETUNE];

    patch->pvoltable = static_cast<signed char*>(ptr[SNDTAG_VOLTABLE]) + val[SNDTAG_VOLTABLE];
    patch->fxlevel0 = val[SNDTAG_FXLEVEL];
    patch->pbendtable = static_cast<signed char*>(ptr[SNDTAG_BENDTABLE]) + val[SNDTAG_BENDTABLE];
    patch->penvelope = reinterpret_cast<ENVELOPE*>(static_cast<char*>(ptr[SNDTAG_ENVELOPE]) + val[SNDTAG_ENVELOPE]);
    patch->initialenvvol = val[SNDTAG_INITIALENVVOL];
    patch->plfovol = static_cast<signed char*>(ptr[SNDTAG_LFOVOL]) + val[SNDTAG_LFOVOL];
    patch->lfovollength = val[SNDTAG_LFOVOLLENGTH];
    patch->lfovolrand = val[SNDTAG_LFOVOLRAND];
    patch->plfopitch = static_cast<signed char*>(ptr[SNDTAG_LFOPITCH]) + val[SNDTAG_LFOPITCH];
    patch->lfopitchlength = val[SNDTAG_LFOPITCHLENGTH];
    patch->lfopitchdepth = val[SNDTAG_LFOPITCHDEPTH];
    patch->lfopitchrand = val[SNDTAG_LFOPITCHRAND];
    patch->masterranddetune = val[SNDTAG_MASTERRANDDETUNE];
    patch->panmult = val[SNDTAG_PANMULT];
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
    patch->azimuth[0] = platval[28];
    patch->azimuth[1] = platval[29];
    int modes = platval[33]; // the render modes as an older bank version gives them
    if (modes != OLDRENDERMODE_SPU && patch->rendermode == RENDERMODE_SPU) {
        patch->rendermode = 0;
        if (modes & OLDRENDERMODE_SPU) {
            patch->rendermode = RENDERMODE_SPU;
        }
        if (modes & OLDRENDERMODE_MAINCPU) {
            patch->rendermode |= RENDERMODE_MAINCPU;
        }
        if (modes & OLDRENDERMODE_PAN) {
            patch->rendermode |= RENDERMODE_PAN;
        }
        if (modes & OLDRENDERMODE_SURROUND) {
            patch->rendermode |= RENDERMODE_SURROUND;
        }
    }
    *cursor = info.ptag;
    return more;
}
#endif

#ifdef SKIP_ASM
unsigned char kDefaultEnvelope[8] = { 0xFF, 0xFF, 0xFF, 0x7F, 0x7F, 0, 0, 0 };
#endif
