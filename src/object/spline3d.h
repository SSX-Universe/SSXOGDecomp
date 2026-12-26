#ifndef _UNKNOWN_TU_00218710_H
#define _UNKNOWN_TU_00218710_H

// SSX Tricky's _Unknown/tu_00251390 in this game: a position on one of the course's splines. Tricky's class is in its
// object/splinepathnode.h.

#include "common.h"
#include "ai/airefman.h"
#include "math/vector.h"
#include "object/railmannode.h" // getRailResource
#include "object/objunknown346488.h"
#include "render/bxps2tex.h" // tARGB

class cBxReplayFrame;

// Turns a reference held in the course data into the segment's address.
cSplineSegment* getSplineSegment(cCourseRefMan* man, int* ref);

// The spline with an id: the rail nodes read the same record as a tRailResource (object/railmannode.h), which is
// where getRailResource is declared. The two structures are one and should be merged.
// Retail makes the table's address before it reads the id, which is the order of an inline function's arguments (a
// real call's are evaluated last to first), so the two look-ups are wrapped. Descriptive names.
inline tSplineRecord* getSpline(cCourseRefMan* man, int index)
{
    return reinterpret_cast<tSplineRecord*>(getRailResource(man, index));
}
inline cSplineSegment* getSegment(cCourseRefMan* man, int* ref) { return getSplineSegment(man, ref); }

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

#endif /* _UNKNOWN_TU_00218710_H */
