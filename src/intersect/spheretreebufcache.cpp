#include "common.h"

#ifdef SKIP_ASM
#include "intersect/tree.h"
#include "realmem.h"

// The buffers and big buffers of the cache, the tree each holds, how many there are and the next to use (SSX 3's
// buffers, bufID, bufNum, bufPtr, bigBuffers, bigBufID, bigBufNum, bigBufPtr and bigBufDepth).
extern unsigned char** D_002C57C8;
extern int* D_002C57CC;
extern int D_002C57D0;
extern int D_002C57D4;
extern unsigned char** D_002C57D8;
extern int* D_002C57DC;
extern int D_002C57E0;
extern int D_002C57E4;
extern int D_002C57E8;
#endif

INCLUDE_ASM("intersect/spheretreebufcache", initCache__18SphereTreeBufCacheiiii);
#ifdef SKIP_ASM
// Allocates the node buffers shared by the trees: each holds every node of a tree down to the given depth (SSX 3 name).
void SphereTreeBufCache::initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth)
{
    D_002C57E8 = bigDepth;
    int size = 0;
    int bigSize = 0;
    int i;
    int levelSize = 1;
    for (i = 0; i <= depth; i++) {
        size += levelSize;
        levelSize *= 8;
    }
    levelSize = 1;
    for (i = 0; i <= D_002C57E8; i++) {
        bigSize += levelSize;
        levelSize *= 8;
    }
    D_002C57C8 = 0;
    D_002C57CC = 0;
    D_002C57D8 = 0;
    D_002C57DC = 0;
    if (numBuffers != 0) {
        D_002C57C8 = new ("SphereTreeCache", 0) unsigned char*[numBuffers];
        D_002C57CC = new ("SphereTreeCache", 0) int[numBuffers];
    }
    if (numBigBuffers != 0) {
        D_002C57D8 = new ("SphereTreeCache", 0) unsigned char*[numBigBuffers];
        D_002C57DC = new ("SphereTreeCache", 0) int[numBigBuffers];
    }
    for (i = 0; i < numBuffers; i++) {
        D_002C57C8[i] = new ("SphereTreeCache", 0) unsigned char[size];
        D_002C57CC[i] = -1;
    }
    for (i = 0; i < numBigBuffers; i++) {
        D_002C57D8[i] = new ("SphereTreeCache", 0) unsigned char[bigSize];
        D_002C57DC[i] = -1;
    }
    D_002C57D0 = numBuffers;
    D_002C57D4 = 0;
    D_002C57E0 = numBigBuffers;
    D_002C57E4 = 0;
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", purgeCache__18SphereTreeBufCache);
#ifdef SKIP_ASM
void SphereTreeBufCache::purgeCache()
{
    if (D_002C57C8) {
        for (int i = 0; i < D_002C57D0; i++) {
            if (D_002C57C8[i]) {
                delete[] D_002C57C8[i];
            }
        }
        delete[] D_002C57C8;
        D_002C57C8 = 0;
    }
    if (D_002C57CC) {
        delete[] D_002C57CC;
        D_002C57CC = 0;
    }
    if (D_002C57D8) {
        for (int i = 0; i < D_002C57E0; i++) {
            if (D_002C57D8[i]) {
                delete[] D_002C57D8[i];
            }
        }
        delete[] D_002C57D8;
        D_002C57D8 = 0;
    }
    if (D_002C57DC) {
        delete[] D_002C57DC;
        D_002C57DC = 0;
    }
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", AllocBuf__18SphereTreeBufCacheP12tSphTreeInfo);
#ifdef SKIP_ASM
// Returns the tree's unpacked bits from the cache (the small one, or the big one for deep trees), unpacking it into the
// next buffer round-robin when its last buffer has been reused.
unsigned char* SphereTreeBufCache::AllocBuf(tSphTreeInfo* info)
{
    int treeID = info->treeID;
    int* last = &info->lastBufID;
    if (info->depth < D_002C57E8) {
        ASSERT(*last < D_002C57D0);
        if (D_002C57CC[*last] == treeID) {
            return D_002C57C8[*last];
        }
        for (int i = 0; i < D_002C57D0; i++) {
            if (D_002C57CC[i] == treeID) {
                *last = i;
                return D_002C57C8[i];
            }
        }
        sphTreeUnRLE(D_002C57C8[D_002C57D4], info->cmpTree);
        D_002C57CC[D_002C57D4] = treeID;
        *last = D_002C57D4;
        D_002C57D4++;
        D_002C57D4 %= D_002C57D0;
        return D_002C57C8[*last];
    } else {
        ASSERT(*last < D_002C57E0);
        if (D_002C57DC[*last] == treeID) {
            return D_002C57D8[*last];
        }
        for (int i = 0; i < D_002C57E0; i++) {
            if (D_002C57DC[i] == treeID) {
                *last = i;
                return D_002C57D8[i];
            }
        }
        sphTreeUnRLE(D_002C57D8[D_002C57E4], info->cmpTree);
        D_002C57DC[D_002C57E4] = treeID;
        *last = D_002C57E4;
        D_002C57E4++;
        D_002C57E4 %= D_002C57E0;
        return D_002C57D8[*last];
    }
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", func_0020DC90__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool it came from, otherwise to REAL. A copy of an inline function of a header
// (other units end with the same code); nothing in this file calls it.
void func_0020DC90(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
unsigned char** D_002C57C8 = 0;

int* D_002C57CC = 0;

int D_002C57D0 = 0;

int D_002C57D4 = 0;

unsigned char** D_002C57D8 = 0;

int* D_002C57DC = 0;

int D_002C57E0 = 0;

int D_002C57E4 = 0;

int D_002C57E8 = 0;
#endif
