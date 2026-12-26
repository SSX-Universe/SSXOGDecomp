#ifndef CODEC_H
#define CODEC_H

extern "C" int UNDXT_decode(const void* source, void* dest, int unpack);
extern "C" int UNHUFF_decode(const void* src, void* dest, int tables);
extern "C" int UNBTREE_decode(const unsigned char* src, unsigned char* dest);

// Decompresses RefPack data (in bx/appman, not in the library). Gives the unpacked size; unpack 0: only that.
int unpackRefPack(const unsigned char* source, char* dest, int unpack);
#endif /* CODEC_H */
