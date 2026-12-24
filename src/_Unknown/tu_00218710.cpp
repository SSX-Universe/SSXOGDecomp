#include "common.h"
#include "bxassert.h"
#include "_Unknown/tu_00218710.h"
#include "math/matrix.h"
#include "object/nodereplay.h"
#include "render/unknown295e90.h"

// SSX Tricky's _Unknown/tu_00251390. In this game a segment's neighbours and a spline's first segment are references
// that func_002238B8 turns into pointers on every use, and a segment says with two flags whether it is the last or
// the first; Tricky's file holds pointers. There is no static initialiser.

INCLUDE_ASM("_Unknown/tu_00218710", func_00218710__C15tAIUnknownRef80fP6t4vectT2);
#ifdef SKIP_ASM
// The point at a distance along the spline and the direction there, a unit vector. The distance goes through a cubic
// that gives the curve's parameter, and that through the segment's curve and its derivative.
void tAIUnknownRef80::func_00218710(float distance, t4vect* position, t4vect* direction) const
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

INCLUDE_ASM("_Unknown/tu_00218710", func_00218840__14cUnknown2514C0i);
#ifdef SKIP_ASM
void cUnknown2514C0::func_00218840(int index)
{
    Index = index;
    Unknown10 = getSpline(&D_00299CC8.Resolver.RefMan, index)->Unknown24;
    Length = func_00218D68();
    Segment = func_00218898();
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218898__14cUnknown2514C0);
#ifdef SKIP_ASM
tAIUnknownRef80* cUnknown2514C0::func_00218898()
{
    cAIUnknownRefMan* man = &D_00299CC8.Resolver.RefMan;
    tAIUnknownRef28* spline = reinterpret_cast<tAIUnknownRef28*>(func_00223368(man, Index));
    ASSERT(spline != 0);
    return func_002238B8(man, &spline->Segment);
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_002188D8__14cUnknown2514C0f);
#ifdef SKIP_ASM
// Goes forward to the segment that holds the distance, or to the last one.
tAIUnknownRef80* cUnknown2514C0::func_002188D8(float distance)
{
    do {
        if (Segment->Start <= distance && distance < Segment->Start + Segment->Length) {
            return Segment;
        }
        Segment = getSegment(&D_00299CC8.Resolver.RefMan, &Segment->Unknown54);
    } while (!Segment->isLast());
    return Segment;
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218968__14cUnknown2514C0f);
#ifdef SKIP_ASM
// Goes back to the segment that holds the distance, or to the first one.
tAIUnknownRef80* cUnknown2514C0::func_00218968(float distance)
{
    do {
        if (Segment->Start <= distance && distance < Segment->Start + Segment->Length) {
            return Segment;
        }
        Segment = getSegment(&D_00299CC8.Resolver.RefMan, &Segment->Unknown50);
    } while (!Segment->isFirst());
    return Segment;
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218A00__14cUnknown2514C0P6t4vectT1f);
#ifdef SKIP_ASM
// The point and direction at a distance along the whole path, which starts again at its end.
void cUnknown2514C0::func_00218A00(t4vect* position, t4vect* direction, float distance)
{
    while (Length <= distance) {
        distance -= Length;
    }
    if (distance < Segment->Start) {
        Segment = func_00218968(distance);
    } else if (Segment->Start + Segment->Length < distance) {
        Segment = func_002188D8(distance);
    }
    Segment->func_00218710(distance, position, direction);
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218AD0__14cUnknown2514C0);
#ifdef SKIP_ASM
// Is any of the path's box in view?
int cUnknown2514C0::func_00218AD0()
{
    cAIUnknownRefMan* man = &D_00299CC8.Resolver.RefMan;
    tAIUnknownRef28* spline = reinterpret_cast<tAIUnknownRef28*>(func_00223368(man, Index));
    t4Vector min(spline->BoundMin, 1.0f);
    t4Vector max(spline->BoundMax, 1.0f);
    return D_00295E90.func_001BE110(min, max) != 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218B58__14cUnknown2514C0PC14tUnknown1FA108);
#ifdef SKIP_ASM
// Draws each segment in view as a strip of ten points.
void cUnknown2514C0::func_00218B58(const tUnknown1FA108* colour)
{
    tAIUnknownRef80* segment = func_00218898();
    int numSegments = getSpline(&D_00299CC8.Resolver.RefMan, Index)->NumSegments;
    D_00295E90.func_0011ECD8(-1, 1);
    D_00295E90.func_0011ED48(0);
    for (int i = 0; i < numSegments; i++) {
        if (segment->func_00218F00()) {
            t4Vector position;
            t4Vector direction;
            float step = segment->Length / 9.0f;
            float distance = segment->Start;
            tBxVertex vertices[10];
            for (int j = 0; j < 10; j++) {
                segment->func_00218710(distance, &position, &direction);
                distance += step;
                vertices[j].U = 0.0f;
                vertices[j].V = 0.0f;
                vertices[j].Unknown08 = 1.0f;
                vertices[j].R = static_cast<int>(colour->Unknown04 * 128.0f);
                vertices[j].G = static_cast<int>(colour->Unknown08 * 128.0f);
                vertices[j].B = static_cast<int>(colour->Unknown0C * 128.0f);
                vertices[j].A = static_cast<int>(colour->Unknown00 * 128.0f);
                vertices[j].Position = position;
            }
            D_00295E90.func_001A0390(10, vertices, 0);
        }
        segment = getSegment(&D_00299CC8.Resolver.RefMan, &segment->Unknown54);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218D68__14cUnknown2514C0);
#ifdef SKIP_ASM
// The length of the whole path.
float cUnknown2514C0::func_00218D68()
{
    tAIUnknownRef80* segment = func_00218898();
    float length = 0.0f;
    int numSegments = getSpline(&D_00299CC8.Resolver.RefMan, Index)->NumSegments;
    for (int i = 0; i < numSegments; i++) {
        length += segment->Length;
        segment = getSegment(&D_00299CC8.Resolver.RefMan, &segment->Unknown54);
    }
    return length;
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218E00__14cUnknown2514C0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown2514C0::func_00218E00(cBxReplayFrame* data)
{
    StateMarker = 0xDEADBF1B;
    StateSize = 0xC;
    data->write(reinterpret_cast<const char*>(this), 0xC);
    // The segment is saved as its offset from the course data.
    int offset = reinterpret_cast<int>(Segment) - reinterpret_cast<int>(D_00299CC8.Resolver.RefMan.Header);
    data->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218E78__14cUnknown2514C0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown2514C0::func_00218E78(cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(this), 0xC);
    ASSERT(StateSize == 0xC);
    data->read(reinterpret_cast<char*>(&offset), sizeof(offset));
    Segment = reinterpret_cast<tAIUnknownRef80*>(reinterpret_cast<int>(D_00299CC8.Resolver.RefMan.Header) + offset);
    Unknown10 = getSpline(&D_00299CC8.Resolver.RefMan, Index)->Unknown24;
    Length = func_00218D68();
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218F00__C15tAIUnknownRef80);
#ifdef SKIP_ASM
// Is any of the segment's box in view?
int tAIUnknownRef80::func_00218F00() const
{
    t4Vector min(BoundMin, 1.0f);
    t4Vector max(BoundMax, 1.0f);
    return D_00295E90.func_001BE110(min, max) != 1;
}
#endif

// This file's copies of three of the graphics manager's inline functions.
INCLUDE_ASM("_Unknown/tu_00218710", func_00218F80__14cUnknown295E90ii);
#ifdef SKIP_ASM
void cUnknown295E90::func_00218F80(int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218FA0__14cUnknown295E90i);
#ifdef SKIP_ASM
void cUnknown295E90::func_00218FA0(int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00218710", func_00218FB0__14cUnknown295E90iPC9tBxVertexi);
#ifdef SKIP_ASM
void cUnknown295E90::func_00218FB0(int numVertices, const tBxVertex* vertices, int unknown)
{
    D_002913B0.func_001C8688(numVertices, vertices, unknown);
}
#endif
