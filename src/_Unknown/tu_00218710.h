#ifndef _UNKNOWN_TU_00218710_H
#define _UNKNOWN_TU_00218710_H

// SSX Tricky's _Unknown/tu_00251390 in this game: a position on one of the course's splines. Tricky's class is in its
// object/splinepathnode.h; the names with a Tricky address in them (cUnknown2514C0, tUnknown1FA108) are kept so that
// they follow that decomp's renames.

#include "common.h"
#include "ai/airefman.h"
#include "math/vector.h"
#include "object/railmannode.h" // func_00223368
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
tAIUnknownRef80* func_002238B8(cAIUnknownRefMan* man, int* ref);

// The spline with an id: the rail nodes read the same record as a tRailResource (object/railmannode.h), which is
// where func_00223368 is declared. The two structures are one and should be merged.
// Retail makes the table's address before it reads the id, which is the order of an inline function's arguments (a
// real call's are evaluated last to first), so the two look-ups are wrapped. Descriptive names.
inline tAIUnknownRef28* getSpline(cAIUnknownRefMan* man, int index)
{
    return reinterpret_cast<tAIUnknownRef28*>(func_00223368(man, index));
}
inline tAIUnknownRef80* getSegment(cAIUnknownRefMan* man, int* ref) { return func_002238B8(man, ref); }

// A position on one of the course's spline paths (unnamed; Tricky's functions are at 0x2514C0). The first three
// members are what is written to the replay. Size 0x18 (0x14 in Tricky, which has no Unknown10).
class cUnknown2514C0 {
public:
    cUnknown2514C0() { Segment = 0; }
    ~cUnknown2514C0();
    void func_00218840(int index);
    tAIUnknownRef80* func_00218898(); // the spline's first segment
    tAIUnknownRef80* func_002188D8(float distance);
    tAIUnknownRef80* func_00218968(float distance);
    void func_00218A00(t4vect* position, t4vect* direction, float distance);
    int func_00218AD0(); // is its box in view?
    void func_00218B58(const tUnknown1FA108* colour); // draws the path
    float func_00218D68(); // the length of the whole path
    float getLength() const { return Length; }
    void func_00218E00(cBxReplayFrame* data);
    void func_00218E78(cBxReplayFrame* data);

    /* 0x00 */ int StateSize; // 0xC when written
    /* 0x04 */ int StateMarker; // 0xDEADBF1B when written
    /* 0x08 */ int Index;
    /* 0x0C */ tAIUnknownRef80* Segment; // the one last used
    /* 0x10 */ int Unknown10; // the spline's flags when the position was set
    /* 0x14 */ float Length;
};

#endif /* _UNKNOWN_TU_00218710_H */
