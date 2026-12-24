// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef BX_ASYNCBIGFILE_H
#define BX_ASYNCBIGFILE_H

#include "common.h"

// The flags the file library allocates with (SSX 3's mb_default).
extern int D_003BB978;

// A mounted .big archive (SSX 3's cBigFile; Tricky's also keeps the file name). Named by its constructor's address.
// Size 0x8C.
class cUnknown23BB70 {
public:
    cUnknown23BB70();
    ~cUnknown23BB70();
    bool func_0023BC28(const char* path, int flags); // mounts it (SSX 3's open)
    bool func_002192D8(); // SSX 3's close

    void func_0023BBE8(); // clears every member

    /* 0x00 */ bool Mounted;
    /* 0x04 */ char Name[0x81];
    /* 0x88 */ int Handle;
};

#endif /* BX_ASYNCBIGFILE_H */
