#include "common.h"

#ifdef SKIP_ASM
#include "intersect/tree.h"
#include "realmem.h"

// The buffers and big buffers of the cache, the tree each holds, how many there are and the next to use (SSX 3's
// buffers, bufID, bufNum, bufPtr, bigBuffers, bigBufID, bigBufNum, bigBufPtr and bigBufDepth).
extern unsigned char** _18SphereTreeBufCache$buffers;
extern int* _18SphereTreeBufCache$bufID;
extern int _18SphereTreeBufCache$bufNum;
extern int _18SphereTreeBufCache$bufPtr;
extern unsigned char** _18SphereTreeBufCache$bigBuffers;
extern int* _18SphereTreeBufCache$bigBufID;
extern int _18SphereTreeBufCache$bigBufNum;
extern int _18SphereTreeBufCache$bigBufPtr;
extern int _18SphereTreeBufCache$bigBufDepth;
#endif

INCLUDE_ASM("intersect/spheretreebufcache", initCache__18SphereTreeBufCacheiiii);
#ifdef SKIP_ASM
// Allocates the node buffers shared by the trees: each holds every node of a tree down to the given depth (SSX 3 name).
void SphereTreeBufCache::initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth)
{
    _18SphereTreeBufCache$bigBufDepth = bigDepth;
    int size = 0;
    int bigSize = 0;
    int i;
    int levelSize = 1;
    for (i = 0; i <= depth; i++) {
        size += levelSize;
        levelSize *= 8;
    }
    levelSize = 1;
    for (i = 0; i <= _18SphereTreeBufCache$bigBufDepth; i++) {
        bigSize += levelSize;
        levelSize *= 8;
    }
    _18SphereTreeBufCache$buffers = 0;
    _18SphereTreeBufCache$bufID = 0;
    _18SphereTreeBufCache$bigBuffers = 0;
    _18SphereTreeBufCache$bigBufID = 0;
    if (numBuffers != 0) {
        _18SphereTreeBufCache$buffers = new ("SphereTreeCache", 0) unsigned char*[numBuffers];
        _18SphereTreeBufCache$bufID = new ("SphereTreeCache", 0) int[numBuffers];
    }
    if (numBigBuffers != 0) {
        _18SphereTreeBufCache$bigBuffers = new ("SphereTreeCache", 0) unsigned char*[numBigBuffers];
        _18SphereTreeBufCache$bigBufID = new ("SphereTreeCache", 0) int[numBigBuffers];
    }
    for (i = 0; i < numBuffers; i++) {
        _18SphereTreeBufCache$buffers[i] = new ("SphereTreeCache", 0) unsigned char[size];
        _18SphereTreeBufCache$bufID[i] = -1;
    }
    for (i = 0; i < numBigBuffers; i++) {
        _18SphereTreeBufCache$bigBuffers[i] = new ("SphereTreeCache", 0) unsigned char[bigSize];
        _18SphereTreeBufCache$bigBufID[i] = -1;
    }
    _18SphereTreeBufCache$bufNum = numBuffers;
    _18SphereTreeBufCache$bufPtr = 0;
    _18SphereTreeBufCache$bigBufNum = numBigBuffers;
    _18SphereTreeBufCache$bigBufPtr = 0;
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", purgeCache__18SphereTreeBufCache);
#ifdef SKIP_ASM
// Frees the buffers and the lists of the trees in them.
void SphereTreeBufCache::purgeCache()
{
    if (_18SphereTreeBufCache$buffers) {
        for (int i = 0; i < _18SphereTreeBufCache$bufNum; i++) {
            if (_18SphereTreeBufCache$buffers[i]) {
                delete[] _18SphereTreeBufCache$buffers[i];
            }
        }
        delete[] _18SphereTreeBufCache$buffers;
        _18SphereTreeBufCache$buffers = 0;
    }
    if (_18SphereTreeBufCache$bufID) {
        delete[] _18SphereTreeBufCache$bufID;
        _18SphereTreeBufCache$bufID = 0;
    }
    if (_18SphereTreeBufCache$bigBuffers) {
        for (int i = 0; i < _18SphereTreeBufCache$bigBufNum; i++) {
            if (_18SphereTreeBufCache$bigBuffers[i]) {
                delete[] _18SphereTreeBufCache$bigBuffers[i];
            }
        }
        delete[] _18SphereTreeBufCache$bigBuffers;
        _18SphereTreeBufCache$bigBuffers = 0;
    }
    if (_18SphereTreeBufCache$bigBufID) {
        delete[] _18SphereTreeBufCache$bigBufID;
        _18SphereTreeBufCache$bigBufID = 0;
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
    if (info->depth < _18SphereTreeBufCache$bigBufDepth) {
        ASSERT(*last < _18SphereTreeBufCache$bufNum);
        if (_18SphereTreeBufCache$bufID[*last] == treeID) {
            return _18SphereTreeBufCache$buffers[*last];
        }
        for (int i = 0; i < _18SphereTreeBufCache$bufNum; i++) {
            if (_18SphereTreeBufCache$bufID[i] == treeID) {
                *last = i;
                return _18SphereTreeBufCache$buffers[i];
            }
        }
        sphTreeUnRLE(_18SphereTreeBufCache$buffers[_18SphereTreeBufCache$bufPtr], info->cmpTree);
        _18SphereTreeBufCache$bufID[_18SphereTreeBufCache$bufPtr] = treeID;
        *last = _18SphereTreeBufCache$bufPtr;
        _18SphereTreeBufCache$bufPtr++;
        _18SphereTreeBufCache$bufPtr %= _18SphereTreeBufCache$bufNum;
        return _18SphereTreeBufCache$buffers[*last];
    } else {
        ASSERT(*last < _18SphereTreeBufCache$bigBufNum);
        if (_18SphereTreeBufCache$bigBufID[*last] == treeID) {
            return _18SphereTreeBufCache$bigBuffers[*last];
        }
        for (int i = 0; i < _18SphereTreeBufCache$bigBufNum; i++) {
            if (_18SphereTreeBufCache$bigBufID[i] == treeID) {
                *last = i;
                return _18SphereTreeBufCache$bigBuffers[i];
            }
        }
        sphTreeUnRLE(_18SphereTreeBufCache$bigBuffers[_18SphereTreeBufCache$bigBufPtr], info->cmpTree);
        _18SphereTreeBufCache$bigBufID[_18SphereTreeBufCache$bigBufPtr] = treeID;
        *last = _18SphereTreeBufCache$bigBufPtr;
        _18SphereTreeBufCache$bigBufPtr++;
        _18SphereTreeBufCache$bigBufPtr %= _18SphereTreeBufCache$bigBufNum;
        return _18SphereTreeBufCache$bigBuffers[*last];
    }
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", sphereBufCacheFreeBlock__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool it came from, otherwise to REAL. A copy of an inline function of a header
// (other units end with the same code); nothing in this file calls it.
void sphereBufCacheFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
unsigned char** _18SphereTreeBufCache$buffers = 0;

int* _18SphereTreeBufCache$bufID = 0;

int _18SphereTreeBufCache$bufNum = 0;

int _18SphereTreeBufCache$bufPtr = 0;

unsigned char** _18SphereTreeBufCache$bigBuffers = 0;

int* _18SphereTreeBufCache$bigBufID = 0;

int _18SphereTreeBufCache$bigBufNum = 0;

int _18SphereTreeBufCache$bigBufPtr = 0;

int _18SphereTreeBufCache$bigBufDepth = 0;
#endif
