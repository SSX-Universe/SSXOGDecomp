// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef AI_AIREFMAN_H
#define AI_AIREFMAN_H

#include "math/matrix.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"

// The inline accessors of cCourseRefMan have out-of-line copies in main/courseresolve_common.
#pragma interface

// The tables of a header (unnamed): patches, particle instances, materials, lights, splines and spline segments, by
// the course resolver's debug strings.
struct tAIUnknownRef1C0 {
    /* 0x000 */ char Unknown000[0x1AC];
    /* 0x1AC */ int Unknown1AC; // the kind of each entry of Unknown1B0, three bits each
    /* 0x1B0 */ short Unknown1B0[4]; // texture indices, -1 for none
    /* 0x1B8 */ char Unknown1B8[8];
};
// A counted list of texture indices (unnamed).
struct tAIUnknownRefTextures {
    /* 0x0 */ int Count;
    /* 0x4 */ int Textures[1];
};
struct tPS2ParticleModel;
struct tParticleInstanceRecord { // SSX 3's tParticleInstanceRecord
    /* 0x00 */ t4Matrix m_fmTransform;
    /* 0x40 */ union {
        int ParticleModelIndex; // resolved to a pointer
        tPS2ParticleModel* ParticleModel;
    };
    /* 0x44 */ t3Vector m_fvMin; // the bounds, in the world
    /* 0x50 */ t3Vector m_fvMax;
    /* 0x5C */ char Unknown5C[8];
    /* 0x64 */ int Unknown64;
    /* 0x68 */ char Unknown68[8];
};
struct tAIUnknownRef5C {
    /* 0x00 */ int Unknown00; // the kind of light: 0 directional, 1 a spotlight, 2 a point light, 3 ambient
    /* 0x04 */ int Unknown04; // flags; 0x100: it tints the other lights, 0x200: it isn't tinted
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ t3Vector Unknown10; // the colour
    /* 0x1C */ t3Vector Unknown1C; // the direction
    /* 0x28 */ t3Vector Unknown28; // the position
    /* 0x34 */ char Unknown34[0x18];
    /* 0x4C */ float Unknown4C; // the cosine of a spotlight's angle
    /* 0x50 */ int Unknown50; // how it falls off with the distance: 1 linear, 2 with its square, 3 with its cube
    /* 0x54 */ float Unknown54; // the power of the cosine a spotlight falls off with
    /* 0x58 */ char Unknown58[4];
};
struct tAIUnknownRef48 {
    /* 0x00 */ short Unknown00[4]; // texture indices, -1 for none
    /* 0x08 */ char Unknown08[0x3C];
    /* 0x44 */ union {
        int Unknown44; // an offset, resolved to a pointer or 0
        tAIUnknownRefTextures* Unknown44Textures;
    };
};
struct cSplineSegment;
// A spline of the course (unnamed). This game's layout, checked against object/spline3d: the first segment is a
// reference that getSplineSegment turns into a pointer on every use. object/railmannode.h's tRailResource is the same
// record.
struct tSplineRecord {
    /* 0x00 */ t3Vector BoundMin; // descriptive names; the box around the spline
    /* 0x0C */ t3Vector BoundMax;
    /* 0x18 */ char Unknown18[0xC];
    /* 0x24 */ unsigned short Flags; // bit 0: the rail is on
    /* 0x26 */ unsigned short SavedFlags; // what a rail node puts back when it goes (tRailResource)
    /* 0x28 */ int NumSegments;
    /* 0x2C */ int Segment; // a reference to the first segment
};
// One segment of a spline (unnamed). This game's layout, checked against object/spline3d.
struct cSplineSegment {
    void getPos(float distance, t4vect* position, t4vect* direction) const; // the point at a distance
    int isVisible() const; // is its box in view?
    int isLast() const { return SegmentFlags & 1; } // descriptive names
    int isFirst() const { return (SegmentFlags >> 1) & 1; }

    /* 0x00 */ t4Matrix Curve; // descriptive name: the point at t is this * (t^3, t^2, t, 1)
    /* 0x40 */ t4vect DistanceToT; // a cubic from the distance into the segment to the curve's parameter
    /* 0x50 */ int Previous; // a reference to the segment before
    /* 0x54 */ int Next; // a reference to the segment after
    /* 0x58 */ unsigned short Unknown58;
    /* 0x5A */ unsigned short SegmentFlags; // flags; the walks forward and back stop at bits 0 and 1
    /* 0x5C */ t3Vector BoundMin; // descriptive names, from here on; the box around the segment
    /* 0x68 */ t3Vector BoundMax;
    /* 0x74 */ float Length;
    /* 0x78 */ float Start; // the distance along the spline where the segment starts
    /* 0x7C */ char Unknown7C[4];
};

// A sorted table of hash and value pairs (unnamed).
struct tCourseHashEntry {
    /* 0x00 */ unsigned int Key;
    /* 0x04 */ int Value;
};

// The block at 0x80 of the header: the counts and sorted hash tables of its lookups (unnamed).
struct tCourseHashTable {
    /* 0x00 */ int Length;
    /* 0x04 */ int Count04;
    /* 0x08 */ union {
        int Offset08; // resolved to a pointer
        tCourseHashEntry* Hashes08;
    };
    /* 0x0C */ int Count0C;
    /* 0x10 */ union {
        int Offset10; // resolved to a pointer
        tCourseHashEntry* Hashes10;
    };
    /* 0x14 */ int Count14;
    /* 0x18 */ union {
        int Offset18; // resolved to a pointer
        tCourseHashEntry* Hashes18;
    };
    /* 0x1C */ int Count1C;
    /* 0x20 */ union {
        int Offset20; // resolved to a pointer
        tCourseHashEntry* Hashes20;
    };
    /* 0x24 */ int Count24;
    /* 0x28 */ union {
        int Offset28; // resolved to a pointer
        tCourseHashEntry* Hashes28;
    };
    /* 0x2C */ int Count2C;
    /* 0x30 */ union {
        int Offset30; // resolved to a pointer
        tCourseHashEntry* Hashes30;
    };
};

class cCourseRefMan {
public:
    /* 0x00 */ void* Table; // the texture groups
    /* 0x04 */ void* Header; // the rest of the course
    /* 0x08 */ void** Unknown08; // the course resolver fills it from the entries of the header at 0x54
    /* 0x0C */ void** Unknown0C; // the same, from the entries at 0x64
};

#endif /* AI_AIREFMAN_H */
