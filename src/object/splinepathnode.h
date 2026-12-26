// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829), reworked for this game: the layouts and
// offsets are checked against object/splinepathnode's code here. cSplineCursor is in object/spline3d.h.
#ifndef OBJECT_SPLINEPATHNODE_H
#define OBJECT_SPLINEPATHNODE_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "math/vector.h"
#include "object/counternode.h"
#include "object/instanceid.h"
#include "replay/recordheader.h"
#include "object/spline3d.h"

struct tRGB;

// Descriptive names (SSX Tricky's): what happens at the end of the path.
enum tSplinePathEnd {
    kSplinePathEnd_Done = 0,
    kSplinePathEnd_Restart = 1, // anything but the other three
    kSplinePathEnd_TurnBack = 2,
    kSplinePathEnd_Stop = 3
};

// Descriptive names (Tricky's): which angles follow the path.
enum tSplinePathTurn {
    kSplinePathTurn_Both = 0,
    kSplinePathTurn_Heading = 1,
    kSplinePathTurn_Pitch = 2,
    kSplinePathTurn_None = 3
};

// Where a copy of the model is on the path (the allocation is called "SplinePathModelPoses"). Size 0x20.
struct tSplinePathPose {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t3Vector Rotation;
};

// What a spline path node writes to the replay. Size 0x3C.
class cSplinePathNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int NumPoses;
    /* 0x0C */ int EndMode; // a tSplinePathEnd
    /* 0x10 */ int TurnMode; // a tSplinePathTurn
    /* 0x14 */ int ShowsPath;
    /* 0x18 */ int IsDone; // set once it is done
    /* 0x1C */ float HeadingOffset; // added to the heading
    /* 0x20 */ float Spacing; // the distance between two copies
    /* 0x24 */ float Speed;
    /* 0x28 */ float Distance;
    /* 0x2C */ tARGB PathColour;
};

// What a script gives to start one (unnamed). Tricky's members are 4 bytes further on.
struct tSplinePathData {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ tInstanceId Path; // the path's index
    /* 0x0C */ int EndMode; // a tSplinePathEnd
    /* 0x10 */ int TurnMode; // a tSplinePathTurn
    /* 0x14 */ int NumPoses;
    /* 0x18 */ float Speed; // in metres a second
    /* 0x1C */ float HeadingOffset; // added to the heading
    /* 0x20 */ int ShowPath;
    /* 0x24 */ float PathAlpha;
    /* 0x28 */ float PathRed;
    /* 0x2C */ float PathGreen;
    /* 0x30 */ float PathBlue;
};

// Moves an instance, or copies of its model, along a spline path. Size 0xB0.
class cSplinePathNode : public cBxSortObjNode, private cSplinePathNodeState {
public:
    cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data);
    cSplinePathNode(int bucket, cBxReplayFrame* data);
    virtual ~cSplinePathNode();
    virtual void update();
    virtual void render(); // draws it
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    void updatePoses(t4Vector* direction);
    void updatePose(int index, t4Vector* direction, float distance);
    void updateSpeed(t4Vector* direction);
    void setColour(const tRGB& colour); // sets the colour the path is drawn in
    void setSpeed(float speed); // in units a second

    /* 0x64 */ cSplineCursor Path;
    /* 0x7C */ tInstanceRecord* Instance;
    /* 0x80 */ tSplinePathPose* Poses; // NumPoses of them
    /* 0x90 */ t4Vector BoxMin; // the box's corners from the instance's position
    /* 0xA0 */ t4Vector BoxMax;
};

#endif /* OBJECT_SPLINEPATHNODE_H */
