#include "common.h"

#ifdef SKIP_ASM
#include "snd_patch.h"
#endif

INCLUDE_ASM("snd/cmn/sresopat", SNDBANKI_asyncresolvepatch);
#ifdef SKIP_ASM
// Sets each timbre of a patch up for the sample memory the bank's samples went to.
extern "C" int SNDBANKI_asyncresolvepatch(void* patch, char* mem, int* state)
{
    void* cursor = static_cast<char*>(patch) + 4;
    SNDIPATCHHEADER header;
    int more;

    do {
        more = SNDI_parsetimbre(&cursor, &header);
        SNDPLATFORM_asyncresolvetimbre(&header, mem, state);
        SNDBANKI_userdatacallback(&header, USERDATA_BANKADDED);
    } while (more);
    return 0;
}
#endif
