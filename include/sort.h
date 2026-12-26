// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied for EA's
// libraries. Layouts, offsets and placeholder names are Tricky's: only what a matching function of
// this game uses has been checked here.
#ifndef SORT_H
#define SORT_H

// EA realcore's sorts (realcore/system/cmn/ssort.cpp, plain C).
extern "C" {
void SORT_shell(int count, int* keys, int* order);
}

extern "C" void SORT_radix(int count, int* values, int* temp);

#endif /* SORT_H */
