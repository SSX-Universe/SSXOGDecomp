// The layout and most names follow the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp); the members that this game's
// matching functions use are checked by them.
#ifndef INTERSECT_BXTREE_H
#define INTERSECT_BXTREE_H

// A header of its own so that intersect/tree's #pragma implementation doesn't write bxSphereTree's vtable and type
// info: retail has them in intersect/bxtree.

#include "intersect/tree.h"

// A sphere tree with its own copy of the tree's information. Size 0x150.
class bxSphereTree : public SphereTree {
public:
    bxSphereTree() {}
    virtual ~bxSphereTree();
    bxSphereTree& operator=(const bxSphereTree& other);
    // Reads the tree from data; returns the number of bytes read (0 if data is null).
    int Load(unsigned char* data, int treeID);
    // Whether a boarder's collision spheres touch the tree.
    bool IsRiderTreeCollision(const cBoarderSphereTree* rider, t4Vector& overlap, t4Vector& ipos);
    bool Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                              t4Vector& overlap, t4Vector& ipos);
    void Draw();
    void drawLeaves(int depth, const t4Vector& center, int level, int node);

    /* 0xD0 */ tSphTreeInfo staticInfo;
};

void assertTrue(bool);

#endif /* INTERSECT_BXTREE_H */
