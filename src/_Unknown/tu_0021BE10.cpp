#include "common.h"

// The start of SSX Tricky's _Unknown/tu_00257DC0 in this game (not written yet): the settings function of
// cWorldConf (0x21BE10, 0x838 bytes against Tricky's 0x1268) and its empty neighbour, then four of the world
// intersection functions, of which only the last is paired with Tricky (func_0025A160, the rider's lighting from
// the terrain under it). intersect/aifwddiff follows at 0x21DB38, where Tricky's unit goes on, so this game cuts
// these files differently; the first two functions are probably a file of their own, as their counterparts for
// cSurfPropCache at 0x21AA98 are.

#ifdef SKIP_ASM
#include "world/coursedata.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "math/matrix.h"

#include "main/game.h"

extern "C" void keepBrightestLights(float* values, struct tBoarderRenderVector* colours, t4Vector* directions,
                              const t4Vector* direction, const struct tBoarderRenderVector* colour);

float terrainIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint);

struct tBoarderRenderVector {
    tBoarderRenderVector() {}
    tBoarderRenderVector(float a, float b, float c, float d)
    {
        Values[0] = a;
        Values[1] = b;
        Values[2] = c;
        Values[3] = d;
    }
    float Values[4];
};

// A rail's record as the search reads it.
struct tRailSpline {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ unsigned short Flags; // bit 0: the rail is on
    /* 0x26 */ char Unknown26[0xA];
    /* 0x30 */ unsigned short SurfaceType;
};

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

INCLUDE_ASM("_Unknown/tu_0021BE10", initCourseConfigs);
#ifdef SKIP_ASM
// The settings of the eleven courses (SSX Tricky's func_00257DC0, with this game's values).
extern "C" void initCourseConfigs(cWorldConf* self)
{
    for (int i = 0; i < 11; i++) {
        self->Configs[i].SunEnabled = 0;
        self->Configs[i].RayRed = 248;
        self->Configs[i].RayGreen = 125;
        self->Configs[i].RayBlue = 23;
        self->Configs[i].RayAlpha = 0.37f;
        self->Configs[i].SunSize = 10000.0f;
        self->Configs[i].SunRed = 248;
        self->Configs[i].SunGreen = 103;
        self->Configs[i].SunBlue = 28;
        self->Configs[i].SunAlpha = 0.45f;
        self->Configs[i].SunHeading = 153.0f;
        self->Configs[i].SunPitch = 0.0f;
        self->Configs[i].SunDistance = 33000.0f;
        self->Configs[i].HaloSize = 1.739f;
        self->Configs[i].TurnedHaloSize = 1.137f;
        self->Configs[i].HaloAlphas[0] = 0.151f;
        self->Configs[i].HaloAlphas[1] = 0.296f;
        self->Configs[i].HaloAlphas[2] = 0.525f;
        self->Configs[i].ScreenColour[0] = 0;
        self->Configs[i].ScreenColour[1] = 0;
        self->Configs[i].ScreenColour[2] = 0;
        self->Configs[i].SnowChance = 0.0f;
        self->Configs[i].Unknown58 = 10.0f;
        self->Configs[i].HaloDistance = 10000.0f;
        self->Configs[i].FarClip = 30000.0f;
        self->Configs[i].SplitFarClip = 20000.0f;
        self->Configs[i].HasMipSettings = 1;
        self->Configs[i].MipDistance = 28000.0f;
        self->Configs[i].MipShift = 3;
        self->Configs[i].SplitMipDistance = 17000.0f;
        self->Configs[i].SplitMipShift = 2;
    }

    self->Configs[0].SunEnabled = 0;
    self->Configs[0].RayRed = 56;
    self->Configs[0].RayGreen = 48;
    self->Configs[0].RayBlue = 255;
    self->Configs[0].RayAlpha = 0.14392857f;
    self->Configs[0].SunSize = 11440.393f;
    self->Configs[0].SunRed = 65;
    self->Configs[0].SunGreen = 78;
    self->Configs[0].SunBlue = 254;
    self->Configs[0].SunAlpha = 0.46683717f;
    self->Configs[0].SunHeading = 63.46582f;
    self->Configs[0].SunPitch = 13.016213f;
    self->Configs[0].SunDistance = 40134.617f;
    self->Configs[0].HaloSize = 1.5726364f;
    self->Configs[0].TurnedHaloSize = 1.137f;
    self->Configs[0].HaloAlphas[0] = 0.0f;
    self->Configs[0].HaloAlphas[1] = 0.4506637f;
    self->Configs[0].HaloAlphas[2] = 0.38074332f;
    self->Configs[0].ScreenColour[0] = 0;
    self->Configs[0].ScreenColour[1] = 0;
    self->Configs[0].ScreenColour[2] = 0;
    self->Configs[0].SnowChance = 0.25001237f;
    self->Configs[0].Unknown58 = 10.012498f;
    self->Configs[0].HaloDistance = 15063.139f;
    self->Configs[0].FarClip = 29001.135f;
    self->Configs[0].SplitFarClip = 18006.082f;
    self->Configs[0].HasMipSettings = 1;
    self->Configs[0].MipDistance = 26000.428f;
    self->Configs[0].MipShift = 3;
    self->Configs[0].SplitMipDistance = 15003.548f;
    self->Configs[0].SplitMipShift = 3;

    self->Configs[1].SunEnabled = 1;
    self->Configs[1].RayRed = 248;
    self->Configs[1].RayGreen = 125;
    self->Configs[1].RayBlue = 23;
    self->Configs[1].RayAlpha = 0.21469174f;
    self->Configs[1].SunSize = 7204.5474f;
    self->Configs[1].SunRed = 248;
    self->Configs[1].SunGreen = 103;
    self->Configs[1].SunBlue = 28;
    self->Configs[1].SunAlpha = 0.5053354f;
    self->Configs[1].SunHeading = 360.0f;
    self->Configs[1].SunPitch = 21.171549f;
    self->Configs[1].SunDistance = 39723.617f;
    self->Configs[1].HaloSize = 1.739f;
    self->Configs[1].TurnedHaloSize = 1.137f;
    self->Configs[1].HaloAlphas[0] = 0.151f;
    self->Configs[1].HaloAlphas[1] = 0.296f;
    self->Configs[1].HaloAlphas[2] = 0.525f;
    self->Configs[1].ScreenColour[0] = 155;
    self->Configs[1].ScreenColour[1] = 78;
    self->Configs[1].ScreenColour[2] = 50;
    self->Configs[1].SnowChance = 0.0f;
    self->Configs[1].Unknown58 = 10.0f;
    self->Configs[1].HaloDistance = 10000.0f;
    self->Configs[1].FarClip = 26030.574f;
    self->Configs[1].SplitFarClip = 18043.135f;
    self->Configs[1].HasMipSettings = 1;
    self->Configs[1].MipDistance = 23013.662f;
    self->Configs[1].MipShift = 3;
    self->Configs[1].SplitMipDistance = 15054.596f;
    self->Configs[1].SplitMipShift = 3;

    self->Configs[3].SunEnabled = 0;
    self->Configs[3].RayRed = 248;
    self->Configs[3].RayGreen = 125;
    self->Configs[3].RayBlue = 23;
    self->Configs[3].RayAlpha = 0.37f;
    self->Configs[3].SunSize = 10000.0f;
    self->Configs[3].SunRed = 248;
    self->Configs[3].SunGreen = 103;
    self->Configs[3].SunBlue = 28;
    self->Configs[3].SunAlpha = 0.45f;
    self->Configs[3].SunHeading = 153.0f;
    self->Configs[3].SunPitch = 0.0f;
    self->Configs[3].SunDistance = 33000.0f;
    self->Configs[3].HaloSize = 1.739f;
    self->Configs[3].TurnedHaloSize = 1.137f;
    self->Configs[3].HaloAlphas[0] = 0.151f;
    self->Configs[3].HaloAlphas[1] = 0.296f;
    self->Configs[3].HaloAlphas[2] = 0.525f;
    self->Configs[3].ScreenColour[0] = 0;
    self->Configs[3].ScreenColour[1] = 0;
    self->Configs[3].ScreenColour[2] = 0;
    self->Configs[3].SnowChance = 0.0f;
    self->Configs[3].Unknown58 = 10.0f;
    self->Configs[3].HaloDistance = 10000.0f;
    self->Configs[3].FarClip = 40000.0f;
    self->Configs[3].SplitFarClip = 20001.838f;
    self->Configs[3].HasMipSettings = 1;
    self->Configs[3].MipDistance = 37087.836f;
    self->Configs[3].MipShift = 3;
    self->Configs[3].SplitMipDistance = 17000.0f;
    self->Configs[3].SplitMipShift = 3;

    self->Configs[4].SunEnabled = 0;
    self->Configs[4].RayRed = 0;
    self->Configs[4].RayGreen = 13;
    self->Configs[4].RayBlue = 53;
    self->Configs[4].RayAlpha = 0.37f;
    self->Configs[4].SunSize = 15514.312f;
    self->Configs[4].SunRed = 21;
    self->Configs[4].SunGreen = 33;
    self->Configs[4].SunBlue = 59;
    self->Configs[4].SunAlpha = 0.34002018f;
    self->Configs[4].SunHeading = 269.4479f;
    self->Configs[4].SunPitch = 0.0f;
    self->Configs[4].SunDistance = 12528.352f;
    self->Configs[4].HaloSize = 1.739f;
    self->Configs[4].TurnedHaloSize = 1.137f;
    self->Configs[4].HaloAlphas[0] = 0.151f;
    self->Configs[4].HaloAlphas[1] = 0.296f;
    self->Configs[4].HaloAlphas[2] = 0.525f;
    self->Configs[4].ScreenColour[0] = 0;
    self->Configs[4].ScreenColour[1] = 0;
    self->Configs[4].ScreenColour[2] = 0;
    self->Configs[4].SnowChance = 0.0f;
    self->Configs[4].Unknown58 = 10.0f;
    self->Configs[4].HaloDistance = 10000.0f;
    self->Configs[4].FarClip = 30000.0f;
    self->Configs[4].SplitFarClip = 20005.87f;
    self->Configs[4].HasMipSettings = 1;
    self->Configs[4].MipDistance = 27027.951f;
    self->Configs[4].MipShift = 3;
    self->Configs[4].SplitMipDistance = 17000.0f;
    self->Configs[4].SplitMipShift = 3;

    self->Configs[5].SunEnabled = 1;
    self->Configs[5].RayRed = 235;
    self->Configs[5].RayGreen = 97;
    self->Configs[5].RayBlue = 255;
    self->Configs[5].RayAlpha = 0.17093688f;
    self->Configs[5].SunSize = 3390.8699f;
    self->Configs[5].SunRed = 116;
    self->Configs[5].SunGreen = 83;
    self->Configs[5].SunBlue = 255;
    self->Configs[5].SunAlpha = 0.3665579f;
    self->Configs[5].SunHeading = 100.26078f;
    self->Configs[5].SunPitch = 8.122804f;
    self->Configs[5].SunDistance = 27121.607f;
    self->Configs[5].HaloSize = 1.739f;
    self->Configs[5].TurnedHaloSize = 1.137f;
    self->Configs[5].HaloAlphas[0] = 0.151f;
    self->Configs[5].HaloAlphas[1] = 0.296f;
    self->Configs[5].HaloAlphas[2] = 0.525f;
    self->Configs[5].ScreenColour[0] = 106;
    self->Configs[5].ScreenColour[1] = 86;
    self->Configs[5].ScreenColour[2] = 192;
    self->Configs[5].SnowChance = 0.0f;
    self->Configs[5].Unknown58 = 10.0f;
    self->Configs[5].HaloDistance = 10000.0f;
    self->Configs[5].FarClip = 30000.0f;
    self->Configs[5].SplitFarClip = 20003.055f;
    self->Configs[5].HasMipSettings = 1;
    self->Configs[5].MipDistance = 27001.23f;
    self->Configs[5].MipShift = 3;
    self->Configs[5].SplitMipDistance = 17000.0f;
    self->Configs[5].SplitMipShift = 3;

    self->Configs[6].SunEnabled = 1;
    self->Configs[6].RayRed = 255;
    self->Configs[6].RayGreen = 0;
    self->Configs[6].RayBlue = 0;
    self->Configs[6].RayAlpha = 0.23361324f;
    self->Configs[6].SunSize = 6739.653f;
    self->Configs[6].SunRed = 255;
    self->Configs[6].SunGreen = 63;
    self->Configs[6].SunBlue = 0;
    self->Configs[6].SunAlpha = 0.37280628f;
    self->Configs[6].SunHeading = 83.74996f;
    self->Configs[6].SunPitch = 12.63254f;
    self->Configs[6].SunDistance = 31717.89f;
    self->Configs[6].HaloSize = 1.739f;
    self->Configs[6].TurnedHaloSize = 1.1424421f;
    self->Configs[6].HaloAlphas[0] = 0.18520367f;
    self->Configs[6].HaloAlphas[1] = 0.13057883f;
    self->Configs[6].HaloAlphas[2] = 0.4271878f;
    self->Configs[6].ScreenColour[0] = 58;
    self->Configs[6].ScreenColour[1] = 115;
    self->Configs[6].ScreenColour[2] = 174;
    self->Configs[6].SnowChance = 0.0f;
    self->Configs[6].Unknown58 = 10.0f;
    self->Configs[6].HaloDistance = 10000.0f;
    self->Configs[6].FarClip = 17437.762f;
    self->Configs[6].SplitFarClip = 15000.585f;
    self->Configs[6].HasMipSettings = 1;
    self->Configs[6].MipDistance = 14542.3545f;
    self->Configs[6].MipShift = 3;
    self->Configs[6].SplitMipDistance = 12000.3f;
    self->Configs[6].SplitMipShift = 3;

    self->Configs[8].SunEnabled = 0;
    self->Configs[8].RayRed = 248;
    self->Configs[8].RayGreen = 125;
    self->Configs[8].RayBlue = 23;
    self->Configs[8].RayAlpha = 0.37f;
    self->Configs[8].SunSize = 10000.0f;
    self->Configs[8].SunRed = 248;
    self->Configs[8].SunGreen = 103;
    self->Configs[8].SunBlue = 28;
    self->Configs[8].SunAlpha = 0.45f;
    self->Configs[8].SunHeading = 153.0f;
    self->Configs[8].SunPitch = 0.0f;
    self->Configs[8].SunDistance = 33000.0f;
    self->Configs[8].HaloSize = 1.8837168f;
    self->Configs[8].TurnedHaloSize = 0.40442967f;
    self->Configs[8].HaloAlphas[0] = 0.01296179f;
    self->Configs[8].HaloAlphas[1] = 0.21340518f;
    self->Configs[8].HaloAlphas[2] = 0.3202489f;
    self->Configs[8].ScreenColour[0] = 0;
    self->Configs[8].ScreenColour[1] = 0;
    self->Configs[8].ScreenColour[2] = 0;
    self->Configs[8].SnowChance = 0.2500495f;
    self->Configs[8].Unknown58 = 10.0f;
    self->Configs[8].HaloDistance = 10000.0f;
    self->Configs[8].FarClip = 28506.406f;
    self->Configs[8].SplitFarClip = 17012.078f;
    self->Configs[8].HasMipSettings = 1;
    self->Configs[8].MipDistance = 24518.7f;
    self->Configs[8].MipShift = 3;
    self->Configs[8].SplitMipDistance = 11502.665f;
    self->Configs[8].SplitMipShift = 3;

    self->Configs[10].SunEnabled = 0;
    self->Configs[10].RayRed = 248;
    self->Configs[10].RayGreen = 125;
    self->Configs[10].RayBlue = 23;
    self->Configs[10].RayAlpha = 0.37f;
    self->Configs[10].SunSize = 10000.0f;
    self->Configs[10].SunRed = 248;
    self->Configs[10].SunGreen = 103;
    self->Configs[10].SunBlue = 28;
    self->Configs[10].SunAlpha = 0.45f;
    self->Configs[10].SunHeading = 153.0f;
    self->Configs[10].SunPitch = 0.0f;
    self->Configs[10].SunDistance = 33000.0f;
    self->Configs[10].HaloSize = 1.739f;
    self->Configs[10].TurnedHaloSize = 1.137f;
    self->Configs[10].HaloAlphas[0] = 0.151f;
    self->Configs[10].HaloAlphas[1] = 0.296f;
    self->Configs[10].HaloAlphas[2] = 0.525f;
    self->Configs[10].ScreenColour[0] = 0;
    self->Configs[10].ScreenColour[1] = 0;
    self->Configs[10].ScreenColour[2] = 0;
    self->Configs[10].SnowChance = 0.0f;
    self->Configs[10].Unknown58 = 10.0f;
    self->Configs[10].HaloDistance = 10000.0f;
    self->Configs[10].FarClip = 40000.0f;
    self->Configs[10].SplitFarClip = 30000.0f;
    self->Configs[10].HasMipSettings = 1;
    self->Configs[10].MipDistance = 37001.957f;
    self->Configs[10].MipShift = 3;
    self->Configs[10].SplitMipDistance = 26978.516f;
    self->Configs[10].SplitMipShift = 3;

    self->Configs[9].SunEnabled = 0;
    self->Configs[9].RayRed = 193;
    self->Configs[9].RayGreen = 123;
    self->Configs[9].RayBlue = 23;
    self->Configs[9].RayAlpha = 0.97190344f;
    self->Configs[9].SunSize = 26330.871f;
    self->Configs[9].SunRed = 98;
    self->Configs[9].SunGreen = 103;
    self->Configs[9].SunBlue = 51;
    self->Configs[9].SunAlpha = 1.4146053f;
    self->Configs[9].SunHeading = 0.0f;
    self->Configs[9].SunPitch = 86.55655f;
    self->Configs[9].SunDistance = 40197.19f;
    self->Configs[9].HaloSize = 1.739f;
    self->Configs[9].TurnedHaloSize = 1.137f;
    self->Configs[9].HaloAlphas[0] = 0.151f;
    self->Configs[9].HaloAlphas[1] = 0.296f;
    self->Configs[9].HaloAlphas[2] = 0.525f;
    self->Configs[9].ScreenColour[0] = 57;
    self->Configs[9].ScreenColour[1] = 94;
    self->Configs[9].ScreenColour[2] = 172;
    self->Configs[9].SnowChance = 0.3000387f;
    self->Configs[9].Unknown58 = 10.0f;
    self->Configs[9].HaloDistance = 10000.0f;
    self->Configs[9].FarClip = 40000.0f;
    self->Configs[9].SplitFarClip = 21002.453f;
    self->Configs[9].HasMipSettings = 1;
    self->Configs[9].MipDistance = 36054.254f;
    self->Configs[9].MipShift = 3;
    self->Configs[9].SplitMipDistance = 18097.068f;
    self->Configs[9].SplitMipShift = 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_0021BE10", func_0021C648);
#ifdef SKIP_ASM
extern "C" void func_0021C648()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0021BE10", findGroundPoint);
#ifdef SKIP_ASM
// The height, surface type and normal of the terrain at a point, looked for over the groups' whole height
// (Tricky's func_00259030).
extern "C" int findGroundPoint(cCourseData* table, const t4Vector& position, float* height, int* surface,
                             t4Vector* normal)
{
    t4Vector start = position;
    t4Vector end = position;
    int minX = 0x7FFFFFFF;
    int maxX = 0;
    int minY = 0x7FFFFFFF;
    int maxY = 0;
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (!group || !isInside(group->Header->BBoxMin, group->Header->BBoxMax, t3Vector(position.Vector.X, position.Vector.Y, position.Vector.Z))) {
                continue;
            }
            if (start.Vector.Z > group->Header->BBoxMin.Vector.Z) {
                start.Vector.Z = group->Header->BBoxMin.Vector.Z;
            }
            if (end.Vector.Z < group->Header->BBoxMax.Vector.Z) {
                end.Vector.Z = group->Header->BBoxMax.Vector.Z;
            }
        }
    }
    if (end.Vector.Z <= start.Vector.Z) {
        return 0;
    }
    tIntersectInfo info;
    cWorldLine line(start, end, (position.Vector.Z - start.Vector.Z) / (end.Vector.Z - start.Vector.Z),
                    static_cast<tIntPrecision>(0));
    float hit = terrainIntersect(table, &line, &info, 0);
    int found = 0;
    if (hit >= 0.0f) {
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

INCLUDE_ASM("_Unknown/tu_0021BE10", findRailCrossing);
#ifdef SKIP_ASM
// The point at w on a cubic (SSX 3's name).
static inline t4Vector splineEval(const t4Matrix& m, float w)
{
    ASSERT((reinterpret_cast<unsigned int>(&m) & 0xF) == 0);
    t4Vector v;
    float* p = v.elements();
    p[3] = 1.0f;
    p[2] = w;
    p[1] = w * p[2];
    p[0] = w * p[1];
    return m * v;
}
static inline tGroupRef& getRef(tGroupRef* refs, int first, int j)
{
    refs += j;
    return refs[first];
}
// The point of a rail within 300 of a position where the rail crosses the plane through it across a direction:
// the point, the rail's direction and its surface type (in Tricky's func_00259330's place; this game's search).
extern "C" int findRailCrossing(cCourseData* table, const t4Vector& position, const t4Vector& direction,
                             tIntersectInfo* info)
{
    int found = 0;
    float nearest = 0.0f;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    float along = position * direction;
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (!group || !isNear(group->Header->BBoxMin, group->Header->BBoxMax, position, 300.0f)) {
                continue;
            }
            for (int n = 0; n < gCourseData.getNumNodes(); n++) {
                tPS2INode* node = &group->Nodes[n];
                if (node->isEmpty() || !isNear(node->BBoxMin, node->BBoxMax, position, 300.0f)) {
                    continue;
                }
                for (int i = 0; i < *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0xA); i++) {
                    int first = *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0x16);
                    char* segment = reinterpret_cast<char*>(group->Segments) + getRef(group->Refs, i, first).Index * 0x80;
                    const tRailSpline* spline = reinterpret_cast<const tRailSpline*>(getRailResource(
                        reinterpret_cast<cCourseRefMan*>(&gCourseData), *reinterpret_cast<short*>(segment + 0x58)));
                    if (!(spline->Flags & 1) ||
                        !isNear(*reinterpret_cast<const t3Vector*>(segment + 0x5C),
                                *reinterpret_cast<const t3Vector*>(segment + 0x68), position, 300.0f)) {
                        continue;
                    }
                    float lowT = 0.0f;
                    ASSERT((reinterpret_cast<unsigned int>(segment) & 0xF) == 0);
                    const t4Matrix& curve = *reinterpret_cast<const t4Matrix*>(segment);
                    t4Vector low = splineEval(curve, lowT);
                    float lowValue = low * direction - along;
                    for (int k = 0; k < 8; k++) {
                        float highT = lowT + 0.125f;
                        t4Vector high = splineEval(curve, highT);
                        float highValue = high * direction - along;
                        if ((lowValue < 0.1f && 0.0f < highValue) || (highValue < 0.1f && 0.0f < lowValue)) {
                            for (int r = 2; r >= 0; r--) {
                                float midT = (highT + lowT) * 0.5f;
                                t4Vector mid = splineEval(curve, midT);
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

INCLUDE_ASM("_Unknown/tu_0021BE10", keepBrightestLights);
#ifdef SKIP_ASM
// Keeps the three brightest lights (Tricky's func_0025A028): the value is the sum of the colour's parts.
extern "C" void keepBrightestLights(float* values, tBoarderRenderVector* colours, t4Vector* directions,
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

INCLUDE_ASM("_Unknown/tu_0021BE10", getCourseLight__FP11cCourseDataPC6t4vectP20tBoarderRenderVectorT2T2);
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
    ASSERT(kind >= 0);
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
    ASSERT(kind == 0);
    return 1.0f;
}

static inline float dot(const t4Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
static inline t3Vector getMiddle9(const tWorldHeader& h, int column, int row) { return asVector3(t4Vector(column * h.GroupSize + h.GroupSize / 2 + h.OriginX, row * h.GroupSize + h.GroupSize / 2 + h.OriginY, 0.0f, 1.0f)); }
static inline void setVector(t4Vector& v, float x, float y, float z, float w)
{
    v.Vector.X = x;
    v.Vector.Y = y;
    v.Vector.Z = z;
    v.Vector.W = w;
}

// The middle of a cell of the course's grid. Descriptive name (an inline of the original). The two assertions compile
// to nothing, but the first one's two terms keep the vector's address in one register for the rest of the caller.
static inline void getCellMiddle(t4Vector& middle, const tWorldHeader* header, int column, int row)
{
    ASSERT(&middle && row);
    ASSERT(header);
    setVector(middle, column * header->GroupSize + header->GroupSize / 2 + header->OriginX,
              row * header->GroupSize + header->GroupSize / 2 + header->OriginY, 0.0f, 1.0f);
}

// The course's light at a point: the ambient colour, and the colours and directions of the three brightest of the
// node's lights (SSX Tricky's func_0025A160; this game has no tinting lights and a cheaper spot falloff).
void getCourseLight(cCourseData* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions)
{
    *ambient = tBoarderRenderVector(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector* lightDirections = reinterpret_cast<t4Vector*>(directions);
    float values[3];
    for (int i = 0; i < 3; i++) {
        colours[i] = tBoarderRenderVector(0.0f, 0.0f, 0.0f, 0.0f);
        lightDirections[i] = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
        values[i] = 0.0f;
    }
    const t4Vector& point = *static_cast<const t4Vector*>(position);
    const tWorldHeader* header = table->Header;
    float x = point.Vector.X;
    do { // the loop notes keep y's load in its place
    } while (0);
    float y = point.Vector.Y;
    int column = EA::Math::floatToInt((x - header->OriginX + header->GroupSize) / header->GroupSize) - 1;
    int row = EA::Math::floatToInt((y - header->OriginY + header->GroupSize) / header->GroupSize) - 1;
    int index = getGroupIndex(table, column, row);
    ASSERT(index >= 0 && index < table->NumGroups);
    tPS2TGroup* group = table->getSection(index);
    if (!group) {
        return;
    }
    t3Vector middle;
    {
        t4Vector temp;
        getCellMiddle(temp, header, column, row);
        middle = asVector3(temp);
    }
    const tPS2INode* node = table->getINodeInGroup(group, x - middle.Vector.X,
                                                 y - middle.Vector.Y);
    const tGroupRef* refs = group->Refs + *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0x14);
    for (int j = 0; j < *reinterpret_cast<const short*>(reinterpret_cast<const char*>(node) + 0x8); j++) {
        tPS2TGroup* lightGroup = table->getSection(refs[j].Unknown0);
        if (!lightGroup) {
            continue;
        }
        const tCourseLight* light = &reinterpret_cast<const tCourseLight*>(lightGroup->Unknown14)[refs[j].Index];
        switch (light->Type) {
        case 2: {
            t4Vector direction = t4Vector(light->Position, 1.0f) - point;
            float distance = ~direction;
            direction /= distance;
            float intensity = lightFalloff(light->Falloff, distance);
            tBoarderRenderVector colour(0.0f, light->Colour.Vector.X * intensity,
                                                     light->Colour.Vector.Y * intensity,
                                                     light->Colour.Vector.Z * intensity);
            keepBrightestLights(values, colours, lightDirections, &direction, &colour);
            break;
        }
        case 3:
            ASSERT(light->Falloff != 0 || light->Unknown08 == 0.0f);
            ambient->Values[1] += light->Colour.Vector.X;
            ambient->Values[2] += light->Colour.Vector.Y;
            ambient->Values[3] += light->Colour.Vector.Z;
            break;
        case 0: {
            tBoarderRenderVector colour(0.0f, light->Colour.Vector.X, light->Colour.Vector.Y, light->Colour.Vector.Z);
            t4Vector direction = -t4Vector(light->Direction, 0.0f);
            keepBrightestLights(values, colours, lightDirections, &direction, &colour);
            break;
        }
        case 1: {
            t4Vector direction = t4Vector(light->Position, 1.0f) - point;
            float distance = ~direction;
            direction /= distance;
            float cosine = -dot(direction, light->Direction);
            if (light->Cone < cosine) {
                float intensity = lightFalloff(light->Falloff, distance);
                intensity *= cosine / (light->Sharpness + (1.0f - light->Sharpness) * cosine);
                tBoarderRenderVector colour(0.0f, intensity * light->Colour.Vector.X,
                                                         intensity * light->Colour.Vector.Y,
                                                         intensity * light->Colour.Vector.Z);
                keepBrightestLights(values, colours, lightDirections, &direction, &colour);
            }
            break;
        }
        default:
            ASSERT(0);
            break;
        }
    }
}
#endif
