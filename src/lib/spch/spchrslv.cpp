#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

#endif

INCLUDE_ASM("lib/spch/spchrslv", iSPCH_AddEventDat);
#ifdef SKIP_ASM
// Adds a file of events for a channel, unless four are there already or one with the same datId is.
extern "C" int iSPCH_AddEventDat(VoxDat* dat, int channel)
{
    int result = 0;
    int i;

    if (dat->Format == VOXDAT_FORMAT) {
        int datId = iSPCH_GetBankNumber(dat);

        for (i = 0; i < SPCH_MAXEVENTDATS; i++) {
            if (gEventDats[i].bank && gEventDats[i].bank->datId == datId) {
                return result;
            }
        }
        for (i = 0; i < SPCH_MAXEVENTDATS; i++) {
            if (gEventDats[i].bank == 0) {
                gEventDats[i].bank = dat;
                gEventDats[i].channel = channel;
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
int SPCH_AddEventDB(VoxDat* dat, unsigned int channel)
{
    int result = 0;
    if (channel < SPCH_MAXCHANNELS) {
        result = iSPCH_AddEventDat(dat, channel);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrslv", SPCH_AddDefaultEventDB);
#ifdef SKIP_ASM
int SPCH_AddDefaultEventDB(VoxDat* dat)
{
    return SPCH_AddEventDB(dat, 0);
}
#endif
