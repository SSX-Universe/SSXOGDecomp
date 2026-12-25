#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern "C" int iSPCH_GetBankNumber(VoxDat* bank);
#endif

INCLUDE_ASM("lib/spch/spchrslv", iSPCH_AddEventDat);
#ifdef SKIP_ASM
// Adds a bank's event data to the four in use, unless one with the same number is there.
extern "C" int iSPCH_AddEventDat(VoxDat* bank, int key)
{
    int result = 0;
    int i;

    if (bank->Format == 0x403) {
        int b8 = iSPCH_GetBankNumber(bank);

        for (i = 0; i < 4; i++) {
            if (gEventDats[i].bank && gEventDats[i].bank->b8 == b8) {
                return result;
            }
        }
        for (i = 0; i < 4; i++) {
            if (gEventDats[i].bank == 0) {
                gEventDats[i].bank = bank;
                gEventDats[i].value = key;
                result = 1;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", SPCH_AddEventDB);
#ifdef SKIP_ASM
int SPCH_AddEventDB(VoxDat* bank, unsigned int key)
{
    int result = 0;
    if (key < 4) {
        result = iSPCH_AddEventDat(bank, key);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", SPCH_AddDefaultEventDB);
#ifdef SKIP_ASM
int SPCH_AddDefaultEventDB(VoxDat* bank)
{
    return SPCH_AddEventDB(bank, 0);
}
#endif
