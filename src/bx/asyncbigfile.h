// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef BX_ASYNCBIGFILE_H
#define BX_ASYNCBIGFILE_H

#include "common.h"

// The flags the file library allocates with (SSX 3's mb_default).

// A mounted .big archive (SSX 3's cBigFile; Tricky's also keeps the file name). Named by its constructor's address.
// Size 0x8C.
class cBigFile {
public:
    cBigFile();
    ~cBigFile();
    bool open(const char* path, int flags); // mounts it (SSX 3's open)
    bool close(); // SSX 3's close

    void reset(); // clears every member

    /* 0x00 */ bool Mounted;
    /* 0x04 */ char Name[0x81];
    /* 0x88 */ int Handle;
};

void clearAsyncBigFileRequests();

#endif /* BX_ASYNCBIGFILE_H */
