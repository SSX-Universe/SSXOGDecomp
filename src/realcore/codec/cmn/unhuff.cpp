#include "common.h"

#ifdef SKIP_ASM
// EA's Huffman decoder.

// The bit reader: `bits` holds 16 + bitsleft unread bits from the top.
struct HUFF_BITS {
    const unsigned char* source;
    unsigned int bits;
    unsigned int bytes;
    int bitsleft;

    void readword()
    {
        bytes = (bytes << 8) | source[0];
        bytes = (bytes << 8) | source[1];
        source += 2;
    }

    void consume(int n)
    {
        bitsleft -= n;
        if (bitsleft >= 0) {
            bits <<= n;
        } else {
            readword();
            bits = bytes << -bitsleft;
            bitsleft += 16;
        }
    }

    unsigned int get(int n)
    {
        unsigned int value = bits >> (32 - n);
        consume(n);
        return value;
    }

    // A variable-length number.
    unsigned int getnumber()
    {
        if (static_cast<int>(bits) < 0) {
            return get(3) - 4;
        }
        int n = 2;
        if (bits >> 16) {
            do {
                bits <<= 1;
                n++;
            } while (static_cast<int>(bits) >= 0);
            bitsleft -= n - 1;
            bits <<= 1;
            if (bitsleft < 0) {
                readword();
                bits = bytes << -bitsleft;
                bitsleft += 16;
            }
        } else {
            unsigned int bit;
            do {
                n++;
                bit = get(1);
            } while (!bit);
        }
        unsigned int value;
        if (n <= 16) {
            value = get(n);
        } else {
            value = get(n - 16) << 16;
            value |= get(16);
        }
        return value + (1 << n) - 4;
    }
};

extern "C" int func_0023B9EC(const void* data, int bytes); // a big-endian number
#endif

INCLUDE_ASM("realcore/codec/cmn/unhuff", func_0023F658);
#ifdef SKIP_ASM
// The unpacked size of Huffman data.
extern "C" int func_0023F658(const void* data)
{
    return func_0023B9EC(static_cast<const char*>(data) + 2, 3);
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unhuff", func_0023F678);
#ifdef SKIP_ASM
// 16.8%: checked against the assembly; the same logic. Registers, instruction order or layout differ
// Unpacks Huffman data into dest and returns the unpacked size. build is nonzero in the usual call: with 0 the
// tables are not read (they are then whatever the stack holds).
extern "C" int func_0023F678(const void* source, void* dest, int build)
{
    int bitnumtbl[16];
    int deltatbl[16];
    unsigned int cmptbl[16];
    unsigned char codetbl[256];
    unsigned char quickcodetbl[256];
    unsigned char quicklentbl[256];
    char leaptbl[256];
    HUFF_BITS s;
    unsigned int ulen = 0;
    int cluelen = 0;
    int clue = -1;
    unsigned char* out = static_cast<unsigned char*>(dest);
    int i;

    if (source == 0) {
        return 0;
    }
    s.source = static_cast<const unsigned char*>(source);
    s.bytes = 0;
    s.readword();
    unsigned int type = s.bytes;
    s.readword();
    if (type & 0x100) {
        // a 4-byte size precedes this one
        s.readword();
        s.readword();
        s.bits = s.bytes << 8;
        s.bitsleft = 8;
    } else {
        s.bits = s.bytes << 16;
        s.bitsleft = 0;
    }
    type &= ~0x100;
    unsigned int high = s.get(8);
    ulen = s.get(16) | (high << 16);

    if (build) {
        clue = s.get(8);

        int numbits = 1;
        int numchars = 0;
        unsigned int basecmp = 0;
        unsigned int bitnum;
        unsigned int cmp;
        do {
            basecmp <<= 1;
            deltatbl[numbits] = basecmp - numchars;
            bitnum = s.getnumber();
            numchars += bitnum;
            bitnumtbl[numbits] = bitnum;
            basecmp += bitnum;
            cmp = 0;
            if (bitnum) {
                cmp = (basecmp << (16 - numbits)) & 0xFFFF;
            }
            cmptbl[numbits] = cmp;
            numbits++;
        } while (bitnum == 0 || cmp != 0);
        int maxbits = numbits - 1;
        cmptbl[maxbits] = 0xFFFFFFFF;

        for (i = 0; i < 256; i++) {
            leaptbl[i] = 0;
        }
        unsigned int nextchar = 0xFF;
        for (i = 0; i < numchars; i++) {
            int leap = s.getnumber() + 1;
            do {
                nextchar = (nextchar + 1) & 0xFF;
                if (!leaptbl[nextchar]) {
                    leap--;
                }
            } while (leap != 0);
            leaptbl[nextchar] = 1;
            codetbl[i] = nextchar;
        }

        for (i = 0; i < 256; i++) {
            quicklentbl[i] = 0x40; // too long for the quick tables
        }
        const unsigned char* code = codetbl;
        unsigned char* quickcode = quickcodetbl;
        unsigned char* quicklen = quicklentbl;
        for (int bits = 1; bits <= maxbits && bits <= 8; bits++) {
            int entries = 1 << (8 - bits);
            for (int left = bitnumtbl[bits]; left != 0; left--) {
                int value = *code++;
                int length = bits;
                if (value == clue) {
                    cluelen = bits;
                    length = 0x60; // the escape code
                }
                for (i = 0; i < entries; i++) {
                    *quickcode++ = value;
                    *quicklen++ = length;
                }
            }
        }
    }

    for (;;) {
        unsigned int top = s.bits >> 24;
        int length = quicklentbl[top];
        if (length <= 8) {
            *out++ = quickcodetbl[top];
            s.consume(length);
            continue;
        }
        if (length != 0x60) {
            length = 8;
            do {
                length++;
            } while ((s.bits >> 16) >= cmptbl[length]);
        } else {
            length = cluelen;
        }
        int index = (s.bits >> (32 - length)) - deltatbl[length];
        s.consume(length);
        int value = codetbl[index];
        if (value != clue) {
            *out++ = value;
            continue;
        }
        // the escape: a run of the last byte, a literal byte, or the end
        unsigned int run = s.getnumber();
        if (run != 0) {
            unsigned char last = out[-1];
            unsigned char* end = out + run;
            do {
                *out++ = last;
            } while (out < end);
        } else if (s.get(1) == 0) {
            *out++ = s.get(8);
        } else {
            break;
        }
    }

    unsigned char* p = static_cast<unsigned char*>(dest);
    unsigned char* end = p + ulen;
    if (type == 0x32FB) {
        // delta coded
        int sum = 0;
        while (p < end) {
            sum += *p;
            *p++ = sum;
        }
    } else if (type == 0x34FB) {
        // twice delta coded
        int sum = 0;
        int total = 0;
        while (p < end) {
            sum += *p;
            total += sum;
            *p++ = total;
        }
    }
    return ulen;
}
#endif
