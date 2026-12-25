// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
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
void func_0023A428(void* block);
}

#endif /* MEMFILL_H */
