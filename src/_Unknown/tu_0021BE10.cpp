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

class cAIUnknown28;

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
#ifdef SKIP_ASM
// A course's settings in this game (0x7C bytes; main/game.h's cAIUnknown2C has the names' meanings).
struct tCourseSettings {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ int Unknown68;
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ float Unknown74;
    /* 0x78 */ int Unknown78;
};

// The settings of the eleven courses (SSX Tricky's func_00257DC0, with this game's values).
// 47%: order of the stores and of the constant loads (every offset and value was read off retail)
extern "C" void func_0021BE10(cAIUnknown28* self)
{
    tCourseSettings* courses = reinterpret_cast<tCourseSettings*>(self);
    for (int i = 0; i < 11; i++) {
        courses[i].Unknown10 = 0.37f;
        courses[i].Unknown14 = 10000.0f;
        courses[i].Unknown24 = 0.45f;
        courses[i].Unknown28 = 153.0f;
        courses[i].Unknown2C = 0.0f;
        courses[i].Unknown30 = 33000.0f;
        courses[i].Unknown34 = 1.739f;
        courses[i].Unknown38 = 1.137f;
        courses[i].Unknown00 = 0;
        courses[i].Unknown04 = 248;
        courses[i].Unknown08 = 125;
        courses[i].Unknown0C = 23;
        courses[i].Unknown3C = 0.151f;
        courses[i].Unknown18 = 248;
        courses[i].Unknown40 = 0.296f;
        courses[i].Unknown44 = 0.525f;
        courses[i].Unknown1C = 103;
        courses[i].Unknown20 = 28;
        courses[i].Unknown54 = 0.0f;
        courses[i].Unknown48 = 0;
        courses[i].Unknown58 = 10.0f;
        courses[i].Unknown4C = 0;
        courses[i].Unknown5C = 10000.0f;
        courses[i].Unknown50 = 0;
        courses[i].Unknown60 = 30000.0f;
        courses[i].Unknown64 = 20000.0f;
        courses[i].Unknown68 = 1;
        courses[i].Unknown6C = 28000.0f;
        courses[i].Unknown70 = 3;
        courses[i].Unknown78 = 2;
        courses[i].Unknown74 = 17000.0f;
    }

    courses[6].Unknown50 = 174;
    courses[6].Unknown10 = 0.23361324f;
    courses[6].Unknown14 = 6739.653f;
    courses[6].Unknown18 = 255;
    courses[6].Unknown1C = 63;
    courses[6].Unknown24 = 0.37280628f;
    courses[6].Unknown28 = 83.74996f;
    courses[6].Unknown2C = 12.63254f;
    courses[6].Unknown30 = 31717.89f;
    courses[6].Unknown00 = 1;
    courses[6].Unknown04 = 255;
    courses[6].Unknown34 = 1.739f;
    courses[6].Unknown08 = 0;
    courses[6].Unknown0C = 0;
    courses[6].Unknown20 = 0;
    courses[6].Unknown38 = 1.1424421f;
    courses[6].Unknown3C = 0.18520367f;
    courses[6].Unknown40 = 0.13057883f;
    courses[6].Unknown44 = 0.4271878f;
    courses[6].Unknown48 = 58;
    courses[6].Unknown4C = 115;
    courses[6].Unknown60 = 17437.762f;
    courses[6].Unknown64 = 15000.585f;
    courses[6].Unknown6C = 14542.3545f;
    courses[6].Unknown74 = 12000.3f;
    courses[6].Unknown58 = 10.0f;
    courses[6].Unknown5C = 10000.0f;
    courses[6].Unknown68 = 1;
    courses[6].Unknown70 = 3;
    courses[6].Unknown78 = 3;
    courses[6].Unknown54 = 0.0f;

    courses[9].Unknown04 = 193;
    courses[9].Unknown08 = 123;
    courses[9].Unknown18 = 98;
    courses[9].Unknown20 = 51;
    courses[9].Unknown48 = 57;
    courses[9].Unknown4C = 94;
    courses[9].Unknown50 = 172;
    courses[9].Unknown0C = 23;
    courses[9].Unknown10 = 0.97190344f;
    courses[9].Unknown14 = 26330.871f;
    courses[9].Unknown1C = 103;
    courses[9].Unknown24 = 1.4146053f;
    courses[9].Unknown2C = 86.55655f;
    courses[9].Unknown30 = 40197.19f;
    courses[9].Unknown34 = 1.739f;
    courses[9].Unknown38 = 1.137f;
    courses[9].Unknown3C = 0.151f;
    courses[9].Unknown40 = 0.296f;
    courses[9].Unknown44 = 0.525f;
    courses[9].Unknown54 = 0.3000387f;
    courses[9].Unknown58 = 10.0f;
    courses[9].Unknown00 = 0;
    courses[9].Unknown28 = 0.0f;
    courses[9].Unknown5C = 10000.0f;
    courses[9].Unknown78 = 3;
    courses[9].Unknown60 = 40000.0f;
    courses[9].Unknown64 = 21002.453f;
    courses[9].Unknown68 = 1;
    courses[9].Unknown6C = 36054.254f;
    courses[9].Unknown74 = 18097.068f;
    courses[9].Unknown70 = 3;

    courses[0].Unknown04 = 56;
    courses[0].Unknown08 = 48;
    courses[0].Unknown10 = 0.14392857f;
    courses[0].Unknown14 = 11440.393f;
    courses[0].Unknown18 = 65;
    courses[0].Unknown20 = 254;
    courses[0].Unknown24 = 0.46683717f;
    courses[0].Unknown28 = 63.46582f;
    courses[0].Unknown2C = 13.016213f;
    courses[0].Unknown30 = 40134.617f;
    courses[0].Unknown34 = 1.5726364f;
    courses[0].Unknown40 = 0.4506637f;
    courses[0].Unknown44 = 0.38074332f;
    courses[0].Unknown54 = 0.25001237f;
    courses[0].Unknown58 = 10.012498f;
    courses[0].Unknown5C = 15063.139f;
    courses[0].Unknown60 = 29001.135f;
    courses[0].Unknown64 = 18006.082f;
    courses[0].Unknown6C = 26000.428f;
    courses[0].Unknown74 = 15003.548f;
    courses[0].Unknown0C = 255;
    courses[0].Unknown1C = 78;
    courses[0].Unknown38 = 1.137f;
    courses[0].Unknown00 = 0;
    courses[0].Unknown3C = 0.0f;
    courses[0].Unknown68 = 1;
    courses[0].Unknown70 = 3;
    courses[0].Unknown78 = 3;
    courses[0].Unknown48 = 0;
    courses[0].Unknown4C = 0;
    courses[0].Unknown50 = 0;

    courses[10].Unknown08 = 125;
    courses[10].Unknown10 = 0.37f;
    courses[10].Unknown18 = 248;
    courses[10].Unknown20 = 28;
    courses[10].Unknown24 = 0.45f;
    courses[10].Unknown28 = 153.0f;
    courses[10].Unknown30 = 33000.0f;
    courses[10].Unknown04 = 248;
    courses[10].Unknown0C = 23;
    courses[10].Unknown00 = 0;
    courses[10].Unknown14 = 10000.0f;
    courses[10].Unknown1C = 103;
    courses[10].Unknown34 = 1.739f;
    courses[10].Unknown38 = 1.137f;
    courses[10].Unknown3C = 0.151f;
    courses[10].Unknown40 = 0.296f;
    courses[10].Unknown44 = 0.525f;
    courses[10].Unknown2C = 0.0f;
    courses[10].Unknown48 = 0;
    courses[10].Unknown4C = 0;
    courses[10].Unknown50 = 0;
    courses[10].Unknown64 = 30000.0f;
    courses[10].Unknown6C = 37001.957f;
    courses[10].Unknown74 = 26978.516f;
    courses[10].Unknown58 = 10.0f;
    courses[10].Unknown5C = 10000.0f;
    courses[10].Unknown60 = 40000.0f;
    courses[10].Unknown68 = 1;
    courses[10].Unknown70 = 3;
    courses[10].Unknown54 = 0.0f;
    courses[10].Unknown78 = 3;

    courses[1].Unknown00 = 1;
    courses[1].Unknown04 = 248;
    courses[1].Unknown08 = 125;
    courses[1].Unknown1C = 103;
    courses[1].Unknown10 = 0.21469174f;
    courses[1].Unknown14 = 7204.5474f;
    courses[1].Unknown24 = 0.5053354f;
    courses[1].Unknown28 = 360.0f;
    courses[1].Unknown2C = 21.171549f;
    courses[1].Unknown30 = 39723.617f;
    courses[1].Unknown48 = 155;
    courses[1].Unknown4C = 78;
    courses[1].Unknown50 = 50;
    courses[1].Unknown60 = 26030.574f;
    courses[1].Unknown64 = 18043.135f;
    courses[1].Unknown6C = 23013.662f;
    courses[1].Unknown74 = 15054.596f;
    courses[1].Unknown0C = 23;
    courses[1].Unknown18 = 248;
    courses[1].Unknown20 = 28;
    courses[1].Unknown34 = 1.739f;
    courses[1].Unknown38 = 1.137f;
    courses[1].Unknown3C = 0.151f;
    courses[1].Unknown40 = 0.296f;
    courses[1].Unknown44 = 0.525f;
    courses[1].Unknown54 = 0.0f;
    courses[1].Unknown58 = 10.0f;
    courses[1].Unknown5C = 10000.0f;
    courses[1].Unknown68 = 1;
    courses[1].Unknown70 = 3;
    courses[1].Unknown78 = 3;

    courses[3].Unknown04 = 248;
    courses[3].Unknown08 = 125;
    courses[3].Unknown0C = 23;
    courses[3].Unknown10 = 0.37f;
    courses[3].Unknown00 = 0;
    courses[3].Unknown14 = 10000.0f;
    courses[3].Unknown1C = 103;
    courses[3].Unknown64 = 20001.838f;
    courses[3].Unknown6C = 37087.836f;
    courses[3].Unknown18 = 248;
    courses[3].Unknown20 = 28;
    courses[3].Unknown24 = 0.45f;
    courses[3].Unknown28 = 153.0f;
    courses[3].Unknown30 = 33000.0f;
    courses[3].Unknown34 = 1.739f;
    courses[3].Unknown38 = 1.137f;
    courses[3].Unknown3C = 0.151f;
    courses[3].Unknown40 = 0.296f;
    courses[3].Unknown44 = 0.525f;
    courses[3].Unknown2C = 0.0f;
    courses[3].Unknown48 = 0;
    courses[3].Unknown4C = 0;
    courses[3].Unknown50 = 0;
    courses[3].Unknown54 = 0.0f;
    courses[3].Unknown58 = 10.0f;
    courses[3].Unknown5C = 10000.0f;
    courses[3].Unknown60 = 40000.0f;
    courses[3].Unknown68 = 1;
    courses[3].Unknown70 = 3;
    courses[3].Unknown74 = 17000.0f;
    courses[3].Unknown78 = 3;

    courses[4].Unknown08 = 13;
    courses[4].Unknown0C = 53;
    courses[4].Unknown14 = 15514.312f;
    courses[4].Unknown18 = 21;
    courses[4].Unknown1C = 33;
    courses[4].Unknown10 = 0.37f;
    courses[4].Unknown00 = 0;
    courses[4].Unknown04 = 0;
    courses[4].Unknown20 = 59;
    courses[4].Unknown24 = 0.34002018f;
    courses[4].Unknown28 = 269.4479f;
    courses[4].Unknown30 = 12528.352f;
    courses[4].Unknown64 = 20005.87f;
    courses[4].Unknown6C = 27027.951f;
    courses[4].Unknown34 = 1.739f;
    courses[4].Unknown38 = 1.137f;
    courses[4].Unknown3C = 0.151f;
    courses[4].Unknown40 = 0.296f;
    courses[4].Unknown44 = 0.525f;
    courses[4].Unknown2C = 0.0f;
    courses[4].Unknown48 = 0;
    courses[4].Unknown4C = 0;
    courses[4].Unknown50 = 0;
    courses[4].Unknown54 = 0.0f;
    courses[4].Unknown58 = 10.0f;
    courses[4].Unknown5C = 10000.0f;
    courses[4].Unknown60 = 30000.0f;
    courses[4].Unknown68 = 1;
    courses[4].Unknown70 = 3;
    courses[4].Unknown74 = 17000.0f;
    courses[4].Unknown78 = 3;

    courses[5].Unknown04 = 235;
    courses[5].Unknown08 = 97;
    courses[5].Unknown10 = 0.17093688f;
    courses[5].Unknown14 = 3390.8699f;
    courses[5].Unknown18 = 116;
    courses[5].Unknown1C = 83;
    courses[5].Unknown24 = 0.3665579f;
    courses[5].Unknown28 = 100.26078f;
    courses[5].Unknown00 = 1;
    courses[5].Unknown0C = 255;
    courses[5].Unknown20 = 255;
    courses[5].Unknown2C = 8.122804f;
    courses[5].Unknown30 = 27121.607f;
    courses[5].Unknown48 = 106;
    courses[5].Unknown4C = 86;
    courses[5].Unknown50 = 192;
    courses[5].Unknown64 = 20003.055f;
    courses[5].Unknown6C = 27001.23f;
    courses[5].Unknown74 = 17000.0f;
    courses[5].Unknown34 = 1.739f;
    courses[5].Unknown38 = 1.137f;
    courses[5].Unknown3C = 0.151f;
    courses[5].Unknown40 = 0.296f;
    courses[5].Unknown44 = 0.525f;
    courses[5].Unknown58 = 10.0f;
    courses[5].Unknown54 = 0.0f;
    courses[5].Unknown5C = 10000.0f;
    courses[5].Unknown60 = 30000.0f;
    courses[5].Unknown68 = 1;
    courses[5].Unknown70 = 3;
    courses[5].Unknown78 = 3;

    courses[8].Unknown34 = 1.8837168f;
    courses[8].Unknown38 = 0.40442967f;
    courses[8].Unknown3C = 0.01296179f;
    courses[8].Unknown40 = 0.21340518f;
    courses[8].Unknown04 = 248;
    courses[8].Unknown00 = 0;
    courses[8].Unknown08 = 125;
    courses[8].Unknown0C = 23;
    courses[8].Unknown10 = 0.37f;
    courses[8].Unknown14 = 10000.0f;
    courses[8].Unknown18 = 248;
    courses[8].Unknown1C = 103;
    courses[8].Unknown20 = 28;
    courses[8].Unknown24 = 0.45f;
    courses[8].Unknown28 = 153.0f;
    courses[8].Unknown30 = 33000.0f;
    courses[8].Unknown2C = 0.0f;
    courses[8].Unknown44 = 0.3202489f;
    courses[8].Unknown54 = 0.2500495f;
    courses[8].Unknown60 = 28506.406f;
    courses[8].Unknown64 = 17012.078f;
    courses[8].Unknown6C = 24518.7f;
    courses[8].Unknown74 = 11502.665f;
    courses[8].Unknown58 = 10.0f;
    courses[8].Unknown5C = 10000.0f;
    courses[8].Unknown68 = 1;
    courses[8].Unknown70 = 3;
    courses[8].Unknown78 = 3;
    courses[8].Unknown48 = 0;
    courses[8].Unknown4C = 0;
    courses[8].Unknown50 = 0;
}
#endif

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
