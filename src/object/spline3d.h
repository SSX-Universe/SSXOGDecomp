#ifndef _UNKNOWN_TU_00218710_H
#define _UNKNOWN_TU_00218710_H

// SSX Tricky's _Unknown/tu_00251390 in this game: a position on one of the course's splines. Tricky's class is in its
// object/splinepathnode.h; the names with a Tricky address in them (cSplineCursor, tUnknown1FA108) are kept so that
// they follow that decomp's renames.

#include "common.h"
#include "ai/airefman.h"
#include "math/vector.h"
#include "object/railmannode.h" // getRailResource
#include "object/objunknown346488.h"

class cBxReplayFrame;

// Four floats a script gives: alpha, then red, green and blue (unnamed).
struct tUnknown1FA108 {
    tUnknown1FA108() {}
    tUnknown1FA108(float a, float b, float c, float d) : Unknown00(a), Unknown04(b), Unknown08(c), Unknown0C(d) {}

    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
};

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

// A position on one of the course's spline paths (unnamed; Tricky's functions are at 0x2514C0). The first three
// members are what is written to the replay. Size 0x18 (0x14 in Tricky, which has no Unknown10).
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
    void draw(const tUnknown1FA108* colour); // draws the path
    float calcLength(); // the length of the whole path
    float getLength() const { return Length; }
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // a tStateMarker, when written
    /* 0x08 */ int Index;
    /* 0x0C */ cSplineSegment* Segment; // the one last used
    /* 0x10 */ int Unknown10; // the spline's flags when the position was set
    /* 0x14 */ float Length;
};

#endif /* _UNKNOWN_TU_00218710_H */
