#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
int SFILTER_ft16(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
void MIXI_convertfloatto16(int count, const float* src, short* dest);
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A10", SFILTER_ft16init);
#ifdef SKIP_ASM
extern "C" void SFILTER_ft16init(SFILTERNODE* node)
{
    node->filterfn = SFILTER_ft16;
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A10", SFILTER_ft16);
#ifdef SKIP_ASM
// Turns the floats of the filter below into 16 bits.
extern "C" int SFILTER_ft16(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
{
    if (node->pfnnext != 0) {
        int result = node->pfnnext->filterfn(node->pfnnext, frames, out, temp, node->requester);

        if (result <= 0) {
            return result;
        }
    }
    MIXI_convertfloatto16(frames, reinterpret_cast<const float*>(temp), out);
    return frames;
}
#endif
