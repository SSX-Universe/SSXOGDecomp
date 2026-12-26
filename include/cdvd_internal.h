// Started as the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829): what no matching function of
// this game uses is Tricky's and unchecked.
#ifndef CDVD_INTERNAL_H
#define CDVD_INTERNAL_H

// Sony's disc library (libcdvd), as util/discfilesys calls it. The type's name is descriptive.

struct tCdReadMode {
    /* 0x0 */ unsigned char TryCount;
    /* 0x1 */ unsigned char SpindleControl;
    /* 0x2 */ unsigned char DataPattern;
    /* 0x3 */ unsigned char Unknown3;
};

extern "C" {
int sceCdInit(int mode);
int sceCdRead(unsigned int sector, unsigned int sectors, void* buffer, tCdReadMode* mode);
int sceCdSync(int mode);
int sceCdGetError(void);
int sceCdGetToc(unsigned char* toc);
}

#endif /* CDVD_INTERNAL_H */
