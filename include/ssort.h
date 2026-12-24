// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// intersect/tree compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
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
