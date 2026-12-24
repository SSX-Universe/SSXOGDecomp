// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829), reworked for this game: the layouts and
// offsets are checked against object/splinepathnode's code here. cUnknown2514C0 is in _Unknown/tu_00218710.h.
#ifndef OBJECT_SPLINEPATHNODE_H
#define OBJECT_SPLINEPATHNODE_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "math/vector.h"
#include "object/counternode.h"
#include "object/instanceid.h"
#include "replay/recordheader.h"
#include "_Unknown/tu_00218710.h"

struct tRGB;

// Where a copy of the model is on the path (the allocation is called "SplinePathModelPoses"). Size 0x20.
struct tSplinePathPose {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t3Vector Rotation;
};

// What a spline path node writes to the replay. Size 0x3C.
class cSplinePathNodeState : public cReplayRecordHeader {
public:
    // StateSize is 0x3C and StateMarker 0xDEADBF1D when written.
    /* 0x08 */ int NumPoses;
    /* 0x0C */ int Unknown34; // at the path's end: 0 is done, 2 turns back, 3 stops, anything else starts again
    /* 0x10 */ int Unknown38; // which angles follow the path: 0 both, 1 the heading, 2 the pitch, 3 none
    /* 0x14 */ int Unknown3C;
    /* 0x18 */ int Unknown40; // set once it is done
    /* 0x1C */ float Unknown44; // added to the heading
    /* 0x20 */ float Spacing; // the distance between two copies
    /* 0x24 */ float Speed;
    /* 0x28 */ float Distance;
    /* 0x2C */ tUnknown1FA108 Unknown54;
};

// What a script gives to start one (unnamed). Tricky's members are 4 bytes further on.
struct tSplinePathData {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ tInstanceId Path; // the path's index
    /* 0x0C */ int Unknown10; // goes to Unknown34 of the node
    /* 0x10 */ int Unknown14; // to Unknown38
    /* 0x14 */ int NumPoses;
    /* 0x18 */ float Speed; // in metres a second
    /* 0x1C */ float Unknown20; // added to the heading
    /* 0x20 */ int Unknown24; // to Unknown3C
    /* 0x24 */ float Unknown28;
    /* 0x28 */ float Unknown2C;
    /* 0x2C */ float Unknown30;
    /* 0x30 */ float Unknown34;
};

// Moves an instance, or copies of its model, along a spline path. Size 0xB0.
class cSplinePathNode : public cBxSortObjNode, private cSplinePathNodeState {
public:
    cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data);
    cSplinePathNode(int bucket, cBxReplayFrame* data);
    virtual ~cSplinePathNode();
    virtual void update();
    virtual void func_00186DC8(); // draws it (Tricky's func_0017DF00)
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    void func_001E72D0(t4Vector* direction);
    void func_001E7370(int index, t4Vector* direction, float distance);
    void func_001E7538(t4Vector* direction);
    void func_001E7EC0(const tRGB& colour); // sets the colour the path is drawn in
    void func_001E7F10(float speed); // in units a second

    /* 0x64 */ cUnknown2514C0 Path;
    /* 0x7C */ tInstanceRecord* Instance;
    /* 0x80 */ tSplinePathPose* Poses; // NumPoses of them
    /* 0x90 */ t4Vector Unknown80; // the box's corners from the instance's position
    /* 0xA0 */ t4Vector Unknown90;
};

#endif /* OBJECT_SPLINEPATHNODE_H */
