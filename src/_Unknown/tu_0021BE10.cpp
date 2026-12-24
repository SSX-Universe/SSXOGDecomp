#include "common.h"

// The start of SSX Tricky's _Unknown/tu_00257DC0 in this game (not written yet): the settings function of
// cAIUnknown28 (0x21BE10, 0x838 bytes against Tricky's 0x1268) and its empty neighbour, then four of the world
// intersection functions, of which only the last is paired with Tricky (func_0025A160, the rider's lighting from
// the terrain under it). intersect/aifwddiff follows at 0x21DB38, where Tricky's unit goes on, so this game cuts
// these files differently; the first two functions are probably a file of their own, as their counterparts for
// cAIUnknown24 at 0x21AA98 are.

#ifdef SKIP_ASM
#include "_Unknown/tu_00221A08.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "math/matrix.h"

extern "C" void func_0021D2D0(float* values, struct tBoarderRenderVector* colours, t4Vector* directions,
                              const t4Vector* direction, const struct tBoarderRenderVector* colour);

float func_0021E000(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint);

struct tBoarderRenderVector {
    float Values[4];
};

static inline tBoarderRenderVector makeColour(float a, float b, float c, float d)
{
    tBoarderRenderVector colour;
    colour.Values[0] = a;
    colour.Values[1] = b;
    colour.Values[2] = c;
    colour.Values[3] = d;
    return colour;
}

// A rail's record as the search reads it.
struct tRailSpline {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ unsigned short Flags; // bit 0: the rail is on
    /* 0x26 */ char Unknown26[0xA];
    /* 0x30 */ unsigned short SurfaceType;
};

// Widens a range of the grid's columns and rows by the cells beside the point's.
inline void addToCellRange(float x, float y, int& minX, int& minY, int& maxX, int& maxY)
{
    tWorldHeader* header = D_00299CC8.Header;
    int column = EA::Math::floatToInt((x - header->OriginX + header->GroupSize) / header->GroupSize) - 1;
    int row = EA::Math::floatToInt((y - header->OriginY + header->GroupSize) / header->GroupSize) - 1;
    minX = minX <? column - 1;
    maxX = maxX >? column + 1;
    minY = minY <? row - 1;
    maxY = maxY >? row + 1;
    minX = minX >? 0;
    minY = minY >? 0;
    maxX = maxX <? header->GroupsWide - 1;
    maxY = maxY <? header->GroupsHigh - 1;
}

// Whether a point is inside a box, seen from above.
inline bool isInside(const t3Vector& boxMin, const t3Vector& boxMax, t3Vector p)
{
    bool inside = false;
    if (boxMin.Vector.X <= p.Vector.X && p.Vector.X <= boxMax.Vector.X &&
        boxMin.Vector.Y <= p.Vector.Y && p.Vector.Y <= boxMax.Vector.Y) {
        inside = true;
    }
    return inside;
}

inline bool isNear(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& position, float radius)
{
    bool near = false;
    if (boxMin.Vector.X <= position.Vector.X + radius && position.Vector.X - radius <= boxMax.Vector.X &&
        boxMin.Vector.Y <= position.Vector.Y + radius && position.Vector.Y - radius <= boxMax.Vector.Y &&
        boxMin.Vector.Z <= position.Vector.Z + radius && position.Vector.Z - radius <= boxMax.Vector.Z) {
        near = true;
    }
    return near;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021BE10);

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021C648);
#ifdef SKIP_ASM
extern "C" void func_0021C648()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021C650);
#ifdef SKIP_ASM
// The height, surface type and normal of the terrain at a point, looked for over the groups' whole height
// (Tricky's func_00259030).
// 75.5%: registers, the cell range's set-up and the vector copies
extern "C" int func_0021C650(cObjUnknown346488* table, const t4Vector& position, float* height, int* surface,
                             t4Vector* normal)
{
    t4Vector start = position;
    t4Vector end = position;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = table->findGroup(y * table->Header->GroupsWide + x);
            if (group && isInside(group->Header->BBoxMin, group->Header->BBoxMax, t3Vector(position.Vector.X, position.Vector.Y, position.Vector.Z))) {
                if (group->Header->BBoxMin.Vector.Z < start.Vector.Z) {
                    start.Vector.Z = group->Header->BBoxMin.Vector.Z;
                }
                if (end.Vector.Z < group->Header->BBoxMax.Vector.Z) {
                    end.Vector.Z = group->Header->BBoxMax.Vector.Z;
                }
            }
        }
    }
    if (end.Vector.Z <= start.Vector.Z) {
        return 0;
    }
    tIntersectInfo info;
    cWorldLine line(start, end, (position.Vector.Z - start.Vector.Z) / (end.Vector.Z - start.Vector.Z),
                    static_cast<tIntPrecision>(0));
    int found = 0;
    if (func_0021E000(table, &line, &info, 0) >= 0.0f) {
        *height = info.Ipos.Vector.Z;
        *surface = info.HitType == 0 ? info.Stype : 1;
        if (normal) {
            *normal = info.Inorm;
        }
        found = 1;
    }
    return found;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021C970);
#ifdef SKIP_ASM
// The point of a rail within 300 of a position where the rail crosses the plane through it across a direction:
// the point, the rail's direction and its surface type (in Tricky's func_00259330's place; this game's search).
// 80.1%: registers, spills and the vector temporaries
extern "C" int func_0021C970(cObjUnknown346488* table, const t4Vector& position, const t4Vector& direction,
                             tIntersectInfo* info)
{
    float along = position * direction;
    int found = 0;
    float nearest = 0.0f;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = table->findGroup(y * table->Header->GroupsWide + x);
            if (!group || !isNear(group->Header->BBoxMin, group->Header->BBoxMax, position, 300.0f)) {
                continue;
            }
            for (int n = 0; n < D_00299CC8.getNumNodes(); n++) {
                tPS2INode* node = &group->Nodes[n];
                if (node->isEmpty() || !isNear(node->BBoxMin, node->BBoxMax, position, 300.0f)) {
                    continue;
                }
                for (int i = 0; i < *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0xA); i++) {
                    int first = *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0x16);
                    char* segment = reinterpret_cast<char*>(group->Segments) + group->Refs[first + i].Index * 0x80;
                    const tRailSpline* spline = reinterpret_cast<const tRailSpline*>(func_00223368(
                        reinterpret_cast<cAIUnknownRefMan*>(&D_00299CC8), *reinterpret_cast<short*>(segment + 0x58)));
                    if (!(spline->Flags & 1) ||
                        !isNear(*reinterpret_cast<const t3Vector*>(segment + 0x5C),
                                *reinterpret_cast<const t3Vector*>(segment + 0x68), position, 300.0f)) {
                        continue;
                    }
                    ASSERT((reinterpret_cast<unsigned int>(segment) & 0xF) == 0);
                    const t4Matrix& curve = *reinterpret_cast<const t4Matrix*>(segment);
                    t4Vector low = curve * t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
                    float lowValue = low * direction - along;
                    float lowT = 0.0f;
                    for (int k = 0; k < 8; k++) {
                        float highT = lowT + 0.125f;
                        t4Vector high = curve * t4Vector(highT * (highT * highT), highT * highT, highT, 1.0f);
                        float highValue = high * direction - along;
                        if ((lowValue < 0.1f && 0.0f < highValue) || (highValue < 0.1f && 0.0f < lowValue)) {
                            for (int r = 2; r >= 0; r--) {
                                float midT = (highT + lowT) * 0.5f;
                                t4Vector mid = curve * t4Vector(midT * (midT * midT), midT * midT, midT, 1.0f);
                                float midValue = mid * direction - along;
                                if ((midValue < 0.1f && 0.0f < highValue) || (highValue < 0.1f && 0.0f < midValue)) {
                                    lowValue = midValue;
                                    lowT = midT;
                                    low = mid;
                                } else {
                                    ASSERT((midValue < 0.1f && 0.0f < lowValue) ||
                                           (lowValue < 0.1f && 0.0f < midValue));
                                    highValue = midValue;
                                    highT = midT;
                                    high = mid;
                                }
                            }
                            t4Vector point = low + (high - low) * (lowValue / (lowValue - highValue));
                            ASSERT(EA::Math::fAbs(point * direction - along) < 5.0f);
                            float distance = ~(point - position);
                            if (!found || distance < nearest) {
                                info->Ipos = point;
                                nearest = distance;
                                found = 1;
                                info->Inorm = !(high - low);
                                info->Stype = spline ? spline->SurfaceType : 0xD;
                            }
                            break;
                        }
                        lowValue = highValue;
                        lowT = highT;
                        low = high;
                    }
                }
            }
        }
    }
    return found;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021D2D0);
#ifdef SKIP_ASM
// Keeps the three brightest lights (Tricky's func_0025A028): the value is the sum of the colour's parts.
extern "C" void func_0021D2D0(float* values, tBoarderRenderVector* colours, t4Vector* directions,
                              const t4Vector* direction, const tBoarderRenderVector* colour)
{
    float value = colour->Values[1] + colour->Values[2] + colour->Values[3];
    if (values[0] < value) {
        if (values[1] < value) {
            values[0] = values[1];
            colours[0] = colours[1];
            directions[0] = directions[1];
            if (values[2] < value) {
                values[1] = values[2];
                colours[1] = colours[2];
                directions[1] = directions[2];
                values[2] = value;
                colours[2] = *colour;
                directions[2] = *direction;
            } else {
                values[1] = value;
                colours[1] = *colour;
                directions[1] = *direction;
            }
        } else {
            values[0] = value;
            colours[0] = *colour;
            directions[0] = *direction;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021D410__FP17cObjUnknown346488PC6t4vectP20tBoarderRenderVectorT2T2);
#ifdef SKIP_ASM
// A light of the course, as this function reads it (descriptive names; SSX Tricky's tAIUnknownRef5C).
struct tCourseLight {
    /* 0x00 */ int Type; // 0: from a direction, 1: a spot, 2: from a point, 3: ambient
    /* 0x04 */ int Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ t3Vector Colour;
    /* 0x18 */ t3Vector Direction;
    /* 0x24 */ t3Vector Position;
    /* 0x30 */ char Unknown30[0x18];
    /* 0x48 */ float Cone; // the cosine of a spot's edge
    /* 0x4C */ int Falloff; // 0: none, 1 to 3: by the distance, its square or its cube
    /* 0x50 */ float Sharpness; // of a spot
    /* 0x54 */ char Unknown54[0x4];
};

static inline t4Vector asVector(const t3Vector& v, float w)
{
    t4Vector r;
    r.Vector.X = v.Vector.X;
    r.Vector.Y = v.Vector.Y;
    r.Vector.Z = v.Vector.Z;
    r.Vector.W = w;
    return r;
}

// How much of a light arrives at a distance.
static inline float lightFalloff(int kind, float distance)
{
    switch (kind) {
    case 1:
        if (distance < 100.0f) {
            return 1.0f;
        }
        return 100.0f / distance;
    case 2:
        if (!(distance < 100.0f)) {
            return 10000.0f / (distance * distance);
        }
        break;
    case 3:
        if (!(distance < 100.0f)) {
            return 1000000.0f / (distance * distance * distance);
        }
        break;
    }
    return 1.0f;
}

// The course's light at a point: the ambient colour, and the colours and directions of the three brightest of the
// node's lights (SSX Tricky's func_0025A160; this game has no tinting lights and a cheaper spot falloff).
// 73.90%: registers and the vector temporaries
void func_0021D410(cObjUnknown346488* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions)
{
    *ambient = makeColour(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector* lightDirections = reinterpret_cast<t4Vector*>(directions);
    float values[3];
    for (int i = 0; i < 3; i++) {
        colours[i] = makeColour(0.0f, 0.0f, 0.0f, 0.0f);
        lightDirections[i] = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
        values[i] = 0.0f;
    }
    const t4Vector& point = *static_cast<const t4Vector*>(position);
    tWorldHeader* header = table->Header;
    int column = EA::Math::floatToInt((point.Vector.X - header->OriginX + header->GroupSize) / header->GroupSize) - 1;
    int row = EA::Math::floatToInt((point.Vector.Y - header->OriginY + header->GroupSize) / header->GroupSize) - 1;
    tPS2TGroup* group = table->getSection(row * header->GroupsWide + column);
    if (!group) {
        return;
    }
    t4Vector centre(column * header->GroupSize + header->GroupSize / 2 + header->OriginX,
                    row * header->GroupSize + header->GroupSize / 2 + header->OriginY, 0.0f, 1.0f);
    t3Vector middle;
    middle.Vector.X = centre.Vector.X;
    middle.Vector.Y = centre.Vector.Y;
    middle.Vector.Z = centre.Vector.Z;
    const tPS2INode* node = table->func_00223900(group, point.Vector.X - middle.Vector.X,
                                                 point.Vector.Y - middle.Vector.Y);
    const tGroupRef* refs = group->Refs + *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0x14);
    for (int j = 0; j < *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0x8); j++, refs++) {
        tPS2TGroup* lightGroup = table->getSection(refs->Unknown0);
        if (!lightGroup) {
            continue;
        }
        const tCourseLight* light = &reinterpret_cast<const tCourseLight*>(lightGroup->Unknown14)[refs->Index];
        switch (light->Type) {
        case 2: {
            t4Vector direction = asVector(light->Position, 1.0f) - point;
            float distance = ~direction;
            direction /= distance;
            float intensity = lightFalloff(light->Falloff, distance);
            tBoarderRenderVector colour = makeColour(0.0f, light->Colour.Vector.X * intensity,
                                                     light->Colour.Vector.Y * intensity,
                                                     light->Colour.Vector.Z * intensity);
            func_0021D2D0(values, colours, lightDirections, &direction, &colour);
            break;
        }
        case 3:
            ASSERT(light->Falloff != 0 || light->Unknown08 == 0.0f);
            ambient->Values[1] += light->Colour.Vector.X;
            ambient->Values[2] += light->Colour.Vector.Y;
            ambient->Values[3] += light->Colour.Vector.Z;
            break;
        case 0: {
            tBoarderRenderVector colour =
                makeColour(0.0f, light->Colour.Vector.X, light->Colour.Vector.Y, light->Colour.Vector.Z);
            t4Vector direction = -asVector(light->Direction, 0.0f);
            func_0021D2D0(values, colours, lightDirections, &direction, &colour);
            break;
        }
        case 1: {
            t4Vector direction = asVector(light->Position, 1.0f) - point;
            float distance = ~direction;
            direction /= distance;
            float cosine = -(direction.Vector.X * light->Direction.Vector.X +
                             direction.Vector.Y * light->Direction.Vector.Y +
                             direction.Vector.Z * light->Direction.Vector.Z);
            if (light->Cone < cosine) {
                float intensity = lightFalloff(light->Falloff, distance);
                intensity *= cosine / (light->Sharpness + (1.0f - light->Sharpness) * cosine);
                tBoarderRenderVector colour = makeColour(0.0f, intensity * light->Colour.Vector.X,
                                                         intensity * light->Colour.Vector.Y,
                                                         intensity * light->Colour.Vector.Z);
                func_0021D2D0(values, colours, lightDirections, &direction, &colour);
            }
            break;
        }
        }
    }
}
#endif
