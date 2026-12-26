#ifndef OBJECT_SPLINE3D_H
#define OBJECT_SPLINE3D_H

// SSX Tricky's _Unknown/tu_00251390 in this game: a position on one of the course's splines. Tricky's class is in its
// object/splinepathnode.h.

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"
#include "world/coursedata.h"
#include "render/bxps2tex.h" // tARGB

class cBxReplayFrame;

// A spline of the course: a rail, a path that objects or riders follow (SSX 3's name; its record is much the same). The
// first segment is a reference that getSplineSegment turns into a pointer on every use.
struct tSplineRecord {
    /* 0x00 */ t3Vector BoundMin; // descriptive names; the box around the spline
    /* 0x0C */ t3Vector BoundMax;
    /* 0x18 */ char Unknown18[0xC];
    /* 0x24 */ unsigned short Flags; // bit 0: the rail is on
    /* 0x26 */ unsigned short SavedFlags; // what a rail node puts back when it goes
    /* 0x28 */ int NumSegments;
    /* 0x2C */ int Segment; // a reference to the first segment
    /* 0x30 */ unsigned short SurfaceType;
    /* 0x32 */ char Unknown32[2];
};
// One segment of a spline. Size 0x80.
struct cSplineSegment {
    void getPos(float distance, t4vect* position, t4vect* direction) const; // the point at a distance
    int isVisible() const; // is its box in view?
    int isLast() const { return SegmentFlags & 1; } // descriptive names
    int isFirst() const { return (SegmentFlags >> 1) & 1; }

    /* 0x00 */ t4Matrix Curve; // descriptive name: the point at t is this * (t^3, t^2, t, 1)
    /* 0x40 */ t4vect DistanceToT; // a cubic from the distance into the segment to the curve's parameter
    /* 0x50 */ int Previous; // a reference
    /* 0x54 */ int Next; // a reference
    /* 0x58 */ short SplineIndex; // the spline it is part of
    /* 0x5A */ unsigned short SegmentFlags; // bit 0: the last, bit 1: the first
    /* 0x5C */ t3Vector BoundMin; // descriptive names, from here on; the box around the segment
    /* 0x68 */ t3Vector BoundMax;
    /* 0x74 */ float Length;
    /* 0x78 */ float Start; // the distance along the spline where the segment starts
    /* 0x7C */ char Unknown7C[4];
};

// Retail makes the table's address before it reads the id, which is the order of an inline function's arguments (a
// real call's are evaluated last to first), so the two look-ups are wrapped. Descriptive names.
inline tSplineRecord* getSpline(cCourseData* course, int index) { return getRailResource(course, index); }
inline cSplineSegment* getSegment(cCourseData* course, int* ref) { return getSplineSegment(course, ref); }

// A position on one of the course's spline paths (Tricky's name). The first three
// members are what is written to the replay. Size 0x18 (0x14 in Tricky, which has no SplineFlags).
class cSplineCursor {
public:
    cSplineCursor() { Segment = 0; }
    ~cSplineCursor();
    void init(int index);
    cSplineSegment* getFirstSegment(); // the spline's first segment
    cSplineSegment* findSegmentForward(float distance);
    cSplineSegment* findSegmentBackward(float distance);
    void getPos(t4vect* position, t4vect* direction, float distance);
    int isVisible(); // is its box in view?
    void draw(const tARGB* colour); // draws the path
    float calcLength(); // the length of the whole path
    float getLength() const { return Length; }
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // a tStateMarker, when written
    /* 0x08 */ int Index;
    /* 0x0C */ cSplineSegment* Segment; // the one last used
    /* 0x10 */ int SplineFlags; // descriptive name; the spline's flags when the position was set
    /* 0x14 */ float Length;
};

#endif /* OBJECT_SPLINE3D_H */
