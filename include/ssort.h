// Started as the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829): what no matching function of
// this game uses is Tricky's and unchecked.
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
