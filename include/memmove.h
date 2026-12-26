// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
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
