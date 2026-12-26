#ifndef CODEC_H
#define CODEC_H

extern "C" int UNDXT_decode(const void* source, void* dest, int unpack);
extern "C" int UNHUFF_decode(const void* src, void* dest, int tables);
extern "C" int UNBTREE_decode(const unsigned char* src, unsigned char* dest);

#endif /* CODEC_H */
