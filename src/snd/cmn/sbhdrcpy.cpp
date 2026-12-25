#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbhdrcpy", SNDbankheadercopy);
#ifdef SKIP_ASM
// Copies a bank's header to dest and makes the bank use the copy.
extern "C" int SNDbankheadercopy(void* dest, int bank)
{
    if (!D_0029A808.installed) {
        return -10;
    }
    int size = SNDbankheadersize(bank);
    if (size < 0) {
        return size;
    }
    func_0022D7D0(dest, D_0029A808.banklist[bank].phdr, size);
    D_0029A808.banklist[bank].phdr = static_cast<BANKVER5*>(dest);
    return 0;
}
#endif
