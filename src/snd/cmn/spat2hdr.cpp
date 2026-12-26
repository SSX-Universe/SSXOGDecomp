#include "common.h"

#ifdef SKIP_ASM
#include "snd_voice.h"
#include "snd_patch.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/cmn/spat2hdr", SNDI_patchtohdr);
#ifdef SKIP_ASM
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
    modes = OLDRENDERMODE_SPU;
    for (ch = 0; ch < 2; ch++) {
        attr->ptsdata[ch] = 0;
        attr->tsdatasize[ch] = 0;
    }
    SND_attrsetdef(attr);
    format->channels = 1;
    format->samplerep = SAMPLEREP_VAG;
    info.ptag = reinterpret_cast<unsigned char*>(patch + 1);
    format->samplerate = 22050;
    desc->totalframes = 0;
    while (SNDI_gettag(&info)) {
        if (info.tagtype == SNDTAG_SAMPLEREP) {
            format->samplerep = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH0) {
            vals[0] = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH1) {
            vals[1] = info.tagval;
        } else if (info.tagtype == SNDTAG_TSDATA0) {
            attr->ptsdata[0] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[0], info.tagptr, info.tagsize);
            attr->tsdatasize[0] = info.tagsize;
        } else if (info.tagtype == SNDTAG_TSDATA1) {
            attr->ptsdata[1] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[1], info.tagptr, info.tagsize);
            attr->tsdatasize[1] = info.tagsize;
        } else if (info.tagtype == SNDTAG_PLATFORMVER) {
            attr->platformver = info.tagval;
        } else if (info.tagtype == SNDTAG_CHANNELS) {
            format->channels = info.tagval;
        } else if (info.tagtype == SNDTAG_SAMPLERATE) {
            format->samplerate = info.tagval;
        } else if (info.tagtype == SNDTAG_TOTALFRAMES) {
            desc->totalframes = info.tagval;
        } else if (info.tagtype == SNDTAG_FXLEVEL) {
            attr->fxlevel0 = info.tagval;
        } else if (info.tagtype == SNDTAG_BENDRANGE) {
            attr->bendrange = info.tagval;
        } else if (info.tagtype == SNDTAG_PRIORITY) {
            attr->priority = info.tagval;
        } else if (info.tagtype == SNDTAG_RENDERMODE) {
            flags = static_cast<unsigned char>(info.tagval);
        } else if (info.tagtype == SNDTAG_OLDRENDERMODES) {
            modes = static_cast<unsigned char>(info.tagval);
        } else if (info.tagtype == SNDTAG_USERDATA) {
            attr->puserdata[n] = info.tagptr;
            attr->userdatasize[n] = info.tagsize;
            n++;
        }
    }
    if (modes != 1 && flags == 8) {
        flags = 0;
        if (modes & 1) flags |= 8;
        if (modes & 2) flags |= 4;
        if (modes & 0x80) flags |= 0x20;
        if (modes & 0x40) flags |= 0x40;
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
