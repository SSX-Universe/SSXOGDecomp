#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/sbadd", SNDbankadd);
#ifdef SKIP_ASM
// 96.8%: same logic, checked against the assembly; register choice and instruction order differ
// Adds a bank: takes a free banklist entry, copies the bank's SPU part into newly allocated memory 0x3000 bytes at a
// time, and sets up each patch for it. Returns 7, or 8 when the bank has no SPU part, -6 when the memory cannot be
// allocated, or -10 when the library isn't installed.
extern "C" int SNDbankadd(int* handle, void* data)
{
    BANKVER5* header = static_cast<BANKVER5*>(data);
    BANKLIST* bank;
    int i; // the byte offset in the copy loop, then the patch index
    int size;
    int transfer;
    int state;

    if (!D_0029A808.installed) {
        return -10;
    }
    D_0029A808.bankremove = SNDbankremove;
    *handle = SNDBANKI_alloc();
    bank = &D_0029A808.banklist[*handle];
    bank->phdr = header;
    if (header->spusize != 0) {
        bank->Unknown04 = static_cast<char*>(SNDPLATFORM_memalloc(header->spusize + 0x30));
        if (bank->Unknown04 == 0) {
            bank->phdr = 0;
            return -6;
        }
    } else {
        bank->Unknown04 = 0;
    }
    for (i = 0; i < header->spusize; i += 0x3000) {
        size = header->spusize - i;
        if (size > 0x3000) {
            size = 0x3000;
        }
        transfer = SNDPLATFORM_download(static_cast<char*>(data) + header->hdrsize + i, bank->Unknown04 + i, size);
        while (SNDPLATFORM_downloadcomplete(transfer) == 0) {
        }
    }
    state = 0;
    for (i = 0; i < header->numpatches; i++) {
        if (header->patch[i] != 0) {
            SNDBANKI_asyncresolvepatch(reinterpret_cast<char*>(&header->patch[i]) + header->patch[i], bank->Unknown04, &state);
        }
    }
    bank->locked = 0;
    return header->spusize != 0 ? 7 : 8;
}
#endif

INCLUDE_ASM("snd/cmn/sbadd", SNDBANKI_userdatacallback);
#ifdef SKIP_ASM
// Hands each of a patch's user data blocks, last first, to every user-data client.
extern "C" void SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int type)
{
    while (patch->numuserdata > 0) {
        SNDUSERDATACBINFO info;
        patch->numuserdata--;
        info.type = type;
        info.pdata = patch->puserdata[patch->numuserdata];
        info.size = patch->userdatasize[patch->numuserdata];
        for (int i = 0; i < D_0029A808.numuserdataclients; i++) {
            D_0029A808.userdataclient[i](&info);
        }
    }
}
#endif
