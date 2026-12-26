#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbhdrcpy", SNDbankheadercopy);
#ifdef SKIP_ASM
// Copies a bank's header to dest and makes the bank use the copy.
extern "C" int SNDbankheadercopy(void* dest, int bank)
{
    if (!sndgs.installed) {
        return SNDERR_NOTINSTALLED;
    }
    int size = SNDbankheadersize(bank);
    if (size < 0) {
        return size;
    }
    SNDI_memcpy(dest, sndgs.banklist[bank].phdr, size);
    sndgs.banklist[bank].phdr = static_cast<BANKVER5*>(dest);
    return 0;
}
#endif
