// Started from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829). This game's matching functions check
// the members that they use; the others may still be Tricky's.
#ifndef MEMFILL_H
#define MEMFILL_H

// Small memory functions of EA's REAL library (realcore/system/cmn/memfill.cpp and memmove.cpp, plain C).
extern "C" {
// Fills count bytes with zeros (SSX 3's name).
void MEM_clear(void* dest, int count);
// MEM_move (memmove.h) with the source first.
void MEM_bcopy(const void* src, void* dest, int count);
// Allocates size bytes with the library's default name and flags, and frees them.
void* MEM_allocsize(int size);
void MEM_gfree(void* block);
}

#endif /* MEMFILL_H */
