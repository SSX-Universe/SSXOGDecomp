#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern "C" int func_002412A8(VoxDat* bank);
#endif

INCLUDE_ASM("lib/spch/spchrslv", func_00243740);
#ifdef SKIP_ASM
// Adds a bank's event data to the four in use, unless one with the same number is there.
extern "C" int func_00243740(VoxDat* bank, int key)
{
    int result = 0;
    int i;

    if (bank->Format == 0x403) {
        int b8 = func_002412A8(bank);

        for (i = 0; i < 4; i++) {
            if (D_002A4B40[i].bank && D_002A4B40[i].bank->b8 == b8) {
                return result;
            }
        }
        for (i = 0; i < 4; i++) {
            if (D_002A4B40[i].bank == 0) {
                D_002A4B40[i].bank = bank;
                D_002A4B40[i].value = key;
                result = 1;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", func_00243820);
#ifdef SKIP_ASM
int func_00243820(VoxDat* bank, unsigned int key)
{
    int result = 0;
    if (key < 4) {
        result = func_00243740(bank, key);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", func_00243850);
#ifdef SKIP_ASM
int func_00243850(VoxDat* bank)
{
    return func_00243820(bank, 0);
}
#endif
