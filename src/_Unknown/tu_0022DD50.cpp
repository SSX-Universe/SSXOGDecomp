#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("_Unknown/tu_0022DD50", SNDBANKI_alloc);
#ifdef SKIP_ASM
// 57.8%: same calls as retail; how some values are loaded, stored or computed differs, and registers
// The first free bank slot, -9 when there is none.
extern "C" int SNDBANKI_alloc(void)
{
    int count = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(&D_0029A808) + 0x1C);

    for (int i = 0; i < count; i++) {
        if (D_0029A808.banklist[i].phdr == 0) {
            return i;
        }
    }
    return -9;
}
#endif
