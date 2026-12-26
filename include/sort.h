// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef SORT_H
#define SORT_H

// EA realcore's sorts (realcore/system/cmn/ssort.cpp, plain C).
extern "C" {
void SORT_shell(int count, int* keys, int* order);
}

extern "C" void SORT_radix(int count, int* values, int* temp);

#endif /* SORT_H */
