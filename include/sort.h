// Started as the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829): what no matching function of
// this game uses is Tricky's and unchecked.
#ifndef SORT_H
#define SORT_H

// EA realcore's sorts (realcore/system/cmn/ssort.cpp, plain C).
extern "C" {
void SORT_shell(int count, int* keys, int* order);
}

extern "C" void SORT_radix(int count, int* values, int* temp);

#endif /* SORT_H */
