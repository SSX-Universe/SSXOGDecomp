// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef UNKNOWN_TU_001F8C98_H
#define UNKNOWN_TU_001F8C98_H

#include "common.h"
#include "ui/overlayrecord.h"

// The pictures of the menus and the race display (unnamed; the application keeps it at 0x728, allocated as "shpMngr"). The
// texture files hold several shapes each, looked up by four-letter names. Only the members used are declared.
class cPictureMan {
public:
    cPictureMan() : Unknown0004(0)
    {
        Unknown1610 = 0;
    }
    ~cPictureMan() {}





    /* 0x0000 */ int Unknown0000; // which of the functions above gets the file being loaded
    /* 0x0004 */ int Unknown0004; // the handle of the file being loaded, 0 for none
    /* 0x0008 */ tOverlayRecord Unknown0008[200];
    /* 0x15E8 */ int Unknown15E8[10]; // texture ids of the current file
    /* 0x1610 */ tOverlayRecord* Unknown1610;
};

#endif /* UNKNOWN_TU_001F8C98_H */
