#include "common.h"
#include "bxassert.h"
#include "object/spline3d.h"
#include "math/matrix.h"
#include "object/nodereplay.h"
#include "render/unknown295e90.h"

// SSX Tricky's _Unknown/tu_00251390. In this game a segment's neighbours and a spline's first segment are references
// that getSplineSegment turns into pointers on every use, and a segment says with two flags whether it is the last or
// the first; Tricky's file holds pointers. There is no static initialiser.

INCLUDE_ASM("object/spline3d", getPos__C14cSplineSegmentfP6t4vectT2);
#ifdef SKIP_ASM
// The point at a distance along the spline and the direction there, a unit vector. The distance goes through a cubic
// that gives the curve's parameter, and that through the segment's curve and its derivative.
void cSplineSegment::getPos(float distance, t4vect* position, t4vect* direction) const
{
    float x = distance - Start;
    float t = ((Unknown40.Vector.X * x + Unknown40.Vector.Y) * x + Unknown40.Vector.Z) * x + Unknown40.Vector.W;
    t4Vector powers;
    powers.Vector.W = 1.0f;
    powers.Vector.Z = t;
    powers.Vector.Y = t * t;
    powers.Vector.X = t * t * t;
    ASSERT((reinterpret_cast<int>(&Curve) & 0xF) == 0);
    *position = Curve * powers;
    t4Vector derivative;
    derivative.Vector.Z = 1.0f;
    derivative.Vector.Y = t + t;
    derivative.Vector.X = t * t * 3.0f;
    derivative.Vector.W = 0.0f;
    ASSERT((reinterpret_cast<int>(&Curve) & 0xF) == 0);
    *direction = Curve * derivative;
    *direction = !static_cast<t4Vector&>(*direction);
}
#endif

INCLUDE_ASM("object/spline3d", init__13cSplineCursori);
#ifdef SKIP_ASM
void cSplineCursor::init(int index)
{
    Index = index;
    Unknown10 = getSpline(&gCourseData.Resolver.RefMan, index)->Unknown24;
    Length = calcLength();
    Segment = getFirstSegment();
}
#endif

INCLUDE_ASM("object/spline3d", getFirstSegment__13cSplineCursor);
#ifdef SKIP_ASM
cSplineSegment* cSplineCursor::getFirstSegment()
{
    cCourseRefMan* man = &gCourseData.Resolver.RefMan;
    tSplineRecord* spline = reinterpret_cast<tSplineRecord*>(getRailResource(man, Index));
    ASSERT(spline != 0);
    return getSplineSegment(man, &spline->Segment);
}
#endif

INCLUDE_ASM("object/spline3d", findSegmentForward__13cSplineCursorf);
#ifdef SKIP_ASM
// Goes forward to the segment that holds the distance, or to the last one.
cSplineSegment* cSplineCursor::findSegmentForward(float distance)
{
    do {
        if (Segment->Start <= distance && distance < Segment->Start + Segment->Length) {
            return Segment;
        }
        Segment = getSegment(&gCourseData.Resolver.RefMan, &Segment->Unknown54);
    } while (!Segment->isLast());
    return Segment;
}
#endif

INCLUDE_ASM("object/spline3d", findSegmentBackward__13cSplineCursorf);
#ifdef SKIP_ASM
// Goes back to the segment that holds the distance, or to the first one.
cSplineSegment* cSplineCursor::findSegmentBackward(float distance)
{
    do {
        if (Segment->Start <= distance && distance < Segment->Start + Segment->Length) {
            return Segment;
        }
        Segment = getSegment(&gCourseData.Resolver.RefMan, &Segment->Unknown50);
    } while (!Segment->isFirst());
    return Segment;
}
#endif

INCLUDE_ASM("object/spline3d", getPos__13cSplineCursorP6t4vectT1f);
#ifdef SKIP_ASM
// The point and direction at a distance along the whole path, which starts again at its end.
void cSplineCursor::getPos(t4vect* position, t4vect* direction, float distance)
{
    while (Length <= distance) {
        distance -= Length;
    }
    if (distance < Segment->Start) {
        Segment = findSegmentBackward(distance);
    } else if (Segment->Start + Segment->Length < distance) {
        Segment = findSegmentForward(distance);
    }
    Segment->getPos(distance, position, direction);
}
#endif

INCLUDE_ASM("object/spline3d", isVisible__13cSplineCursor);
#ifdef SKIP_ASM
// Is any of the path's box in view?
int cSplineCursor::isVisible()
{
    cCourseRefMan* man = &gCourseData.Resolver.RefMan;
    tSplineRecord* spline = reinterpret_cast<tSplineRecord*>(getRailResource(man, Index));
    t4Vector min(spline->BoundMin, 1.0f);
    t4Vector max(spline->BoundMax, 1.0f);
    return D_00295E90.ClipBoxToView(min, max) != 1;
}
#endif

INCLUDE_ASM("object/spline3d", draw__13cSplineCursorPC14tUnknown1FA108);
#ifdef SKIP_ASM
// Draws each segment in view as a strip of ten points.
void cSplineCursor::draw(const tUnknown1FA108* colour)
{
    cSplineSegment* segment = getFirstSegment();
    int numSegments = getSpline(&gCourseData.Resolver.RefMan, Index)->NumSegments;
    D_00295E90.BoarderRenderSetTexture(-1, 1);
    D_00295E90.SetBlendMode(0);
    for (int i = 0; i < numSegments; i++) {
        if (segment->isVisible()) {
            t4Vector position;
            t4Vector direction;
            float step = segment->Length / 9.0f;
            float distance = segment->Start;
            tBxVertex vertices[10];
            for (int j = 0; j < 10; j++) {
                segment->getPos(distance, &position, &direction);
                distance += step;
                vertices[j].U = 0.0f;
                vertices[j].V = 0.0f;
                vertices[j].Q = 1.0f;
                vertices[j].R = static_cast<int>(colour->Unknown04 * 128.0f);
                vertices[j].G = static_cast<int>(colour->Unknown08 * 128.0f);
                vertices[j].B = static_cast<int>(colour->Unknown0C * 128.0f);
                vertices[j].A = static_cast<int>(colour->Unknown00 * 128.0f);
                vertices[j].Position = position;
            }
            D_00295E90.RenderLineStrip(10, vertices, 0);
        }
        segment = getSegment(&gCourseData.Resolver.RefMan, &segment->Unknown54);
    }
}
#endif

INCLUDE_ASM("object/spline3d", calcLength__13cSplineCursor);
#ifdef SKIP_ASM
// The length of the whole path.
float cSplineCursor::calcLength()
{
    cSplineSegment* segment = getFirstSegment();
    float length = 0.0f;
    int numSegments = getSpline(&gCourseData.Resolver.RefMan, Index)->NumSegments;
    for (int i = 0; i < numSegments; i++) {
        length += segment->Length;
        segment = getSegment(&gCourseData.Resolver.RefMan, &segment->Unknown54);
    }
    return length;
}
#endif

INCLUDE_ASM("object/spline3d", writeToReplayFrame__13cSplineCursorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplineCursor::writeToReplayFrame(cBxReplayFrame* data)
{
    StateMarker = 0xDEADBF1B;
    StateSize = 0xC;
    data->write(reinterpret_cast<const char*>(this), 0xC);
    // The segment is saved as its offset from the course data.
    int offset = reinterpret_cast<int>(Segment) - reinterpret_cast<int>(gCourseData.Resolver.RefMan.Header);
    data->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
}
#endif

INCLUDE_ASM("object/spline3d", readFromReplayFrame__13cSplineCursorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplineCursor::readFromReplayFrame(cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(this), 0xC);
    ASSERT(StateSize == 0xC);
    data->read(reinterpret_cast<char*>(&offset), sizeof(offset));
    Segment = reinterpret_cast<cSplineSegment*>(reinterpret_cast<int>(gCourseData.Resolver.RefMan.Header) + offset);
    Unknown10 = getSpline(&gCourseData.Resolver.RefMan, Index)->Unknown24;
    Length = calcLength();
}
#endif

INCLUDE_ASM("object/spline3d", isVisible__C14cSplineSegment);
#ifdef SKIP_ASM
// Is any of the segment's box in view?
int cSplineSegment::isVisible() const
{
    t4Vector min(BoundMin, 1.0f);
    t4Vector max(BoundMax, 1.0f);
    return D_00295E90.ClipBoxToView(min, max) != 1;
}
#endif

// This file's copies of three of the graphics manager's inline functions.
INCLUDE_ASM("object/spline3d", spline3dSetTexture__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::spline3dSetTexture(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.SetTexture(-1, context);
    } else {
        D_002913B0.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("object/spline3d", spline3dSetBlendMode__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::spline3dSetBlendMode(int value)
{
    D_002913B0.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("object/spline3d", spline3dRenderLineStrip__14cUnknown295E90iPC9tBxVertexi);
#ifdef SKIP_ASM
void cUnknown295E90::spline3dRenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    D_002913B0.RenderLineStrip(numVertices, vertices, unknown);
}
#endif
