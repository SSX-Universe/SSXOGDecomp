#include "common.h"

#ifdef SKIP_ASM
#include "snd_unpack.h"

extern "C" {
int func_00232A20(SFILTERNODE* node, int frames, short* temp, short* out, int offset);
void MIXI_convertfloatto16(int count, const float* src, short* dest);
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A10", func_00232A10);
#ifdef SKIP_ASM
extern "C" void func_00232A10(SFILTERNODE* node)
{
    node->filterfn = func_00232A20;
}
#endif

INCLUDE_ASM("_Unknown/tu_00232A10", func_00232A20);
#ifdef SKIP_ASM
// Turns the floats of the filter below into 16 bits.
extern "C" int func_00232A20(SFILTERNODE* node, int frames, short* temp, short* out, int offset)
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
