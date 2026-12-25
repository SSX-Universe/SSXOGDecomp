#include "common.h"

#ifdef SKIP_ASM
extern "C" int func_0023B9EC(const void* data, int bytes); // a big-endian number
#endif

INCLUDE_ASM("realcore/codec/cmn/undxt", func_0023F310);
#ifdef SKIP_ASM
// 41.6%: checked against the assembly; the same logic. Ours compiles the interpolation and the palette look-ups differently
// Unpacks DXT1 data to 16-bit colours (bit 15 is the opaque bit) and returns the unpacked size. Without dest it
// only returns the size. The two stored colours are written as they are.
extern "C" int func_0023F310(const void* source, unsigned short* dest, int unpack)
{
    const unsigned char* src = static_cast<const unsigned char*>(source);
    int size = func_0023B9EC(src + 2, 3);
    int width = func_0023B9EC(src + 6, 2);
    unsigned short colour[4];

    // retail tests the third argument, not dest
    if (unpack) {
        src += 8;
        for (int done = 0; done < size; done += width * 8) {
            for (int x = 0; x < width; x += 4) {
                unsigned int c0 = reinterpret_cast<const unsigned short*>(src)[0];
                colour[0] = c0;
                unsigned int c1 = reinterpret_cast<const unsigned short*>(src)[1];
                colour[1] = c1;
                if (c1 < c0) {
                    // the two thirds, per channel (0x5556 and 0xAAAA over 0x10000)
                    unsigned int blue0 = c0 & 0x1F;
                    unsigned int blue1 = c1 & 0x1F;
                    unsigned int green0 = c0 & 0x3E0;
                    unsigned int green1 = c1 & 0x3E0;
                    unsigned int red0 = c0 & 0x7C00;
                    unsigned int red1 = c1 & 0x7C00;
                    colour[2] = (((blue0 * 0xAAAA + blue1 * 0x5556) >> 16) & 0x1F)
                              | (((green0 * 0xAAAA + green1 * 0x5556) >> 16) & 0x3E0)
                              | (((red0 * 0xAAAA + red1 * 0x5556) >> 16) & 0x7C00) | 0x8000;
                    colour[3] = (((blue0 * 0x5556 + blue1 * 0xAAAA) >> 16) & 0x1F)
                              | (((green0 * 0x5556 + green1 * 0xAAAA) >> 16) & 0x3E0)
                              | (((red0 * 0x5556 + red1 * 0xAAAA) >> 16) & 0x7C00) | 0x8000;
                } else {
                    colour[2] = ((((c0 & 0x1F) + (c1 & 0x1F)) >> 1))
                              | ((((c0 & 0x3E0) + (c1 & 0x3E0)) >> 1) & 0x3E0)
                              | ((((c0 & 0x7C00) + (c1 & 0x7C00)) >> 1) & 0x7C00) | 0x8000;
                    colour[3] = 0;
                }
                unsigned short* row = dest;
                for (int y = 0; y < 4; y++) {
                    unsigned int indices = src[4 + y];
                    row[0] = colour[indices & 3];
                    row[1] = colour[(indices >> 2) & 3];
                    row[2] = colour[(indices >> 4) & 3];
                    row[3] = colour[indices >> 6];
                    row += width;
                }
                dest += 4;
                src += 8;
            }
            dest += width * 3;
        }
    }
    return size;
}
#endif
