// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef HUFF_H
#define HUFF_H

// EA Canada's Huffman codec (util/huffread, util/huffwrite): the C entry points, under SSX 3's names.

#ifdef __cplusplus
extern "C" {
#endif

// Compresses sourcesize bytes of source into compresseddata and returns the compressed size.
int HUFF_encode(const void* source, int sourcesize, void* compresseddata, int* opts);

struct CODEXABOUT;
struct CODEXABOUT* HUFF_about(void);
int HUFF_is(const void* compresseddata);
int HUFF_size(const void* compresseddata);
// Decompresses src into dst and returns the size; the second argument is not read (SSX 3's name and arguments).
int HUFF_decode(const void* src, int unused, void* dst);
// Compresses size bytes of source into dest and returns the packed size (SSX 3's name and arguments).
int HUFF_encode(const void* source, int size, void* dest, int* options);

#ifdef __cplusplus
}
#endif

#endif /* HUFF_H */
