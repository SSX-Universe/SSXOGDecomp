// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef SSORT_H
#define SSORT_H

// EA's realcore/system/cmn/ssort.

#ifdef __cplusplus
extern "C" {
#endif

// Sorts count keys and moves the values along with them (unnamed).
void SORT_shell(int count, int* keys, int* values);

#ifdef __cplusplus
}
#endif

#endif /* SSORT_H */
