#include "common.h"

#ifdef SKIP_ASM
#include "memfill.h"
#include "memmove.h"
#include "realmem.h"
#include "string.h"
#endif

INCLUDE_ASM("realcore/system/cmn/memmove", MEM_move);
#ifdef SKIP_ASM
// Copies c bytes; when the destination overlaps the end of the source it copies backwards.
void MEM_move(void* d, const void* s, int c)
{
    char* dp = static_cast<char*>(d);
    const char* sp = static_cast<const char*>(s);

    if (sp >= dp || dp >= sp + c) {
        MEM_copy(d, s, c);
    } else {
        dp += c;
        sp += c;
        while (c-- != 0) {
            *--dp = *--sp;
        }
    }
}
#endif
