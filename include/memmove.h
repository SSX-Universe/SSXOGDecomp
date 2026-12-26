// Started as the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829): what no matching function of
// this game uses is Tricky's and unchecked.
#ifndef MEMMOVE_H
#define MEMMOVE_H

#ifdef __cplusplus
extern "C" {
#endif

void MEM_move(void* dest, const void* src, int size); // EA realcore (memmove)

#ifdef __cplusplus
}
#endif

#endif /* MEMMOVE_H */
