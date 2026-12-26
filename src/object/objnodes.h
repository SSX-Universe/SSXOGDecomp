#ifndef OBJECT_OBJNODES_H
#define OBJECT_OBJNODES_H

#include "common.h"
#include "math/vector.h"
#include "render/mdrmodel.h"

// A column of a fence mesh's points, as its packet takes them (descriptive name). Size 0xC.
struct tFenceColumn {
    void setBase(short x, short y, short z)
    {
        Base[0] = x;
        Base[1] = y;
        Base[2] = z;
    }
    void setTop(short x, short y, short z)
    {
        Top[0] = x;
        Top[1] = y;
        Top[2] = z;
    }

    /* 0x0 */ short Base[3];
    /* 0x6 */ short Top[3];
};

// What a fence or a flag draws in this game (descriptive name): a copy of its mesh with more columns. Size 0x60.
struct tFenceMesh : public cMdrModel {
    void init(tInstanceRecord* inst, t4Vector* top, t4Vector* base); // takes the instance's mesh apart: sixteen points along each edge
    tFenceMesh();
    virtual ~tFenceMesh();
    tFenceColumn* getColumns(); // the seventeen columns to fill in
    void render(const tInstanceRecord* inst, const t4Matrix* matrix);

    /* 0x30 */ tBool Used;
    /* 0x34 */ int Material; // of the instance's mesh
    /* 0x38 */ int Unknown38; // the same mesh's Unknown28
    /* 0x3C */ int Unknown3C; // nothing uses it
    /* 0x40 */ t4Vector Normal; // the mesh's: a hit's direction is dotted with it
};

// The pool of those meshes (cGame::FlexPanelMan; the class is named after its allocation).
class cFlexPanelMan {
public:
    cFlexPanelMan(int count);
    ~cFlexPanelMan();
    tFenceMesh* allocMesh(); // gives one, or 0
    void freeMesh(tFenceMesh* mesh);

    /* 0x00 */ int Count;
    /* 0x04 */ tFenceMesh* Meshes;
};

class cGame;
void renderGame(cGame* game);

#endif /* OBJECT_OBJNODES_H */
