#include "common.h"

#ifdef SKIP_ASM
extern "C" int getm(const void* data, int bytes); // a big-endian number
#endif

INCLUDE_ASM("realcore/codec/cmn/undxt", UNDXT_decode);
#ifdef SKIP_ASM
// 94.8%: red and green trade registers in the four-colour branch, the first row's first two pixels are read in
// the other order, one instruction short
extern "C" int UNDXT_decode(const void* source, unsigned int dest, int unpack)
{
    const unsigned char* src = static_cast<const unsigned char*>(source);
    int size = getm(src + 2, 3);
    int width = getm(src + 6, 2);
    unsigned short colour[4];
    // the pixels' address is held as a number: retail reads each colour back after every store, as if the
    // store could change it

    // retail tests the third argument, not dest
    if (unpack) {
        src += 8;
        for (int done = 0; done < size; done += width * 8) {
            for (int x = 0; x < width; x += 4) {
                unsigned int c0;
                unsigned int c1;
                colour[0] = c0 = reinterpret_cast<const unsigned short*>(src)[0];
                colour[1] = c1 = reinterpret_cast<const unsigned short*>(src)[1];
                if (c1 < c0) {
                    // the two thirds, per channel (0x5556 and 0xAAAA over 0x10000)
                    int green0 = c0 & 0x3E0;
                    int green1 = c1 & 0x3E0;
                    int blue0 = c0 & 0x1F;
                    int blue1 = c1 & 0x1F;
                    int red0 = c0 & 0x7C00;
                    int red1 = c1 & 0x7C00;
                    colour[2] = (((green0 * 0xAAAA + green1 * 0x5556) >> 16) & 0x3E0) | (((red0 * 0xAAAA + red1 * 0x5556) >> 16) & 0x7C00) | (((blue0 * 0xAAAA + blue1 * 0x5556) >> 16) & 0x1F) | 0x8000;
                    colour[3] = (((green0 * 0x5556 + green1 * 0xAAAA) >> 16) & 0x3E0) | (((red0 * 0x5556 + red1 * 0xAAAA) >> 16) & 0x7C00) | (((blue0 * 0x5556 + blue1 * 0xAAAA) >> 16) & 0x1F) | 0x8000;
                } else {
                    int green = (((c0 & 0x3E0) + (c1 & 0x3E0)) >> 1) & 0x3E0;
                    int blue = ((c0 & 0x1F) + (c1 & 0x1F)) >> 1;
                    int red = (((c0 & 0x7C00) + (c1 & 0x7C00)) >> 1) & 0x7C00;
                    colour[2] = red | green | blue | 0x8000;
                    colour[3] = 0;
                }
                unsigned short* row;
                unsigned int indices;
                indices = src[4];
                reinterpret_cast<unsigned short*>(dest)[0] = *(colour + (indices & 3));
                reinterpret_cast<unsigned short*>(dest)[1] = *(colour + ((indices >> 2) & 3));
                reinterpret_cast<unsigned short*>(dest)[2] = *(colour + ((indices >> 4) & 3));
                reinterpret_cast<unsigned short*>(dest)[3] = *(colour + (indices >> 6));
                row = reinterpret_cast<unsigned short*>(dest) + width;
                dest += 8;
                indices = src[5];
                row[0] = colour[indices & 3];
                row[1] = colour[(indices >> 2) & 3];
                row[2] = colour[(indices >> 4) & 3];
                row[3] = colour[indices >> 6];
                row += width;
                indices = src[6];
                row[0] = colour[indices & 3];
                row[1] = colour[(indices >> 2) & 3];
                row[2] = colour[(indices >> 4) & 3];
                row[3] = colour[indices >> 6];
                row += width;
                indices = src[7];
                row[0] = colour[indices & 3];
                row[1] = colour[(indices >> 2) & 3];
                row[2] = colour[(indices >> 4) & 3];
                row[3] = colour[indices >> 6];
                src += 8;
            }
            dest += width * 6;
        }
    }
    return size;
}
#endif
