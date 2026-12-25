#include "common.h"
#ifdef SKIP_ASM
#include "object/animobject.h"
#include "bx/bxobjnode.h"
#include "bxassert.h"
#include "math/matrix.h"
#include "realmem.h"
#include "string.h"

// One cubic segment of a channel (as Tricky's tAnimFrameSegment). Size 0x20.
struct tAnimFrameSegment {
    /* 0x00 */ float Coefficients[4];
    /* 0x10 */ float Start;
    /* 0x14 */ float End;
    /* 0x18 */ char Unknown18[0x8];

    bool checkTime(float time) const { return time >= Start && time < End; }
    float getValue(float time) const
    {
        return ((Coefficients[0] * time + Coefficients[1]) * time + Coefficients[2]) * time + Coefficients[3];
    }
};

// One channel: its segments. Size 0x8.
struct tAnimFrameChannel {
    /* 0x0 */ int NumSegments;
    /* 0x4 */ tAnimFrameSegment* Segments;
};

// This game's animation record as far as the frame reads it (not Tricky's tAnimRecord).
struct tAnimFrameRecord {
    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ unsigned short ChannelMask; // scale 6-8, angles 3-5, position 0-2
    /* 0x44 */ tAnimFrameChannel* Channels;
};

static inline void setIdentity(t4Matrix& m)
{
    m.Rows[0].Vector.X = 1.0f;
    m.Rows[1].Vector.X = 0.0f;
    m.Rows[2].Vector.X = 0.0f;
    m.Rows[3].Vector.X = 0.0f;
    m.Rows[0].Vector.Y = 0.0f;
    m.Rows[1].Vector.Y = 1.0f;
    m.Rows[2].Vector.Y = 0.0f;
    m.Rows[3].Vector.Y = 0.0f;
    m.Rows[0].Vector.Z = 0.0f;
    m.Rows[1].Vector.Z = 0.0f;
    m.Rows[2].Vector.Z = 1.0f;
    m.Rows[3].Vector.Z = 0.0f;
    m.Rows[0].Vector.W = 0.0f;
    m.Rows[1].Vector.W = 0.0f;
    m.Rows[2].Vector.W = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
}
#endif

INCLUDE_ASM("object/keyframeanim", __14cUnknown1D7DF0PC11tAnimRecordf);
#ifdef SKIP_ASM
cUnknown1D7DF0::cUnknown1D7DF0(const tAnimRecord* record, float time)
{
    init();
    evaluate(record, time);
}
#endif

INCLUDE_ASM("object/keyframeanim", init__14cUnknown1D7DF0);
#ifdef SKIP_ASM
void cUnknown1D7DF0::init()
{
    MEM_fill(Seg, 0, sizeof(Seg));
}
#endif

#ifdef SKIP_ASM
// Descriptive names: whether a record has a channel, and a row set from a vector element by element.
static inline int hasChannel(const tAnimFrameRecord* record, short bit) { return static_cast<short>(record->ChannelMask) & bit; }
static inline void putPosition(t4Matrix& m, const t4Vector& v)
{
    m.Rows[3].Vector.X = v.Vector.X;
    m.Rows[3].Vector.Y = v.Vector.Y;
    m.Rows[3].Vector.Z = v.Vector.Z;
    m.Rows[3].Vector.W = v.Vector.W;
}
static inline void putRow(t4vect& row, const t4vect& v)
{
    row.Vector.X = v.Vector.X;
    row.Vector.Y = v.Vector.Y;
    row.Vector.Z = v.Vector.Z;
    row.Vector.W = v.Vector.W;
}
#endif
INCLUDE_ASM("object/keyframeanim", evaluate__14cUnknown1D7DF0PC11tAnimRecordf);
#ifdef SKIP_ASM
// 97.90%: checked against the assembly; the behaviour is the same; the channel mask is sign-extended once more after
// the loop, and two statements of the loop's end are ordered differently.
// Evaluates the animation at time into the frame matrix: scale, then turns about z, y and x, then position.
void cUnknown1D7DF0::evaluate(const tAnimRecord* animRecord, float time)
{
    ASSERT(time >= 0.5f);
    const tAnimFrameRecord* record = reinterpret_cast<const tAnimFrameRecord*>(animRecord);
    const tAnimFrameChannel* channel = record->Channels;
    unsigned short bit = 1;
    int* seg = Seg;
    t4Matrix& matrix = reinterpret_cast<t4Matrix&>(FrameMatrix);
    float values[9];
    short mask;
    float* value = values;
    for (int i = 0; i < 9; i++, bit <<= 1, value++) {
        if (static_cast<short>(mask = record->ChannelMask) & bit) {
            tAnimFrameSegment* segment = &channel->Segments[*seg];
            if (!segment->checkTime(time)) {
                segment = nextSegment(*seg, channel, time);
            }
            values[i] = segment->getValue(time);
            channel++;
            seg++;
        } else {
            values[i] = 0.0f;
        }
    }
    short scales = record->ChannelMask;
    setIdentity(reinterpret_cast<t4Matrix&>(FrameMatrix));
    if (scales & 0x40) {
        FrameMatrix.M[0][0] = values[6];
    }
    if (scales & 0x80) {
        FrameMatrix.M[1][1] = values[7];
    }
    if (scales & 0x100) {
        FrameMatrix.M[2][2] = values[8];
    }
    if (values[5] != 0.0f) {
        reinterpret_cast<t4Matrix&>(FrameMatrix).rotate(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), values[5]);
    }
    if (values[4] != 0.0f) {
        reinterpret_cast<t4Matrix&>(FrameMatrix).rotate(t4Vector(0.0f, 1.0f, 0.0f, 0.0f), values[4]);
    }
    if (values[3] != 0.0f) {
        reinterpret_cast<t4Matrix&>(FrameMatrix).rotate(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), values[3]);
    }
    t4Vector position(values[0], values[1], values[2], 1.0f);
    putPosition(reinterpret_cast<t4Matrix&>(FrameMatrix), position);
}
#endif

INCLUDE_ASM("object/keyframeanim", transform__14cUnknown1D7DF0PC12tFrameMatrix);
#ifdef SKIP_ASM
void cUnknown1D7DF0::transform(const tFrameMatrix* transform)
{
    t4Matrix result = *reinterpret_cast<const t4Matrix*>(transform) * reinterpret_cast<t4Matrix&>(FrameMatrix);
    FrameMatrix = *reinterpret_cast<const tFrameMatrix*>(&result);
}
#endif

INCLUDE_ASM("object/keyframeanim", nextSegment__14cUnknown1D7DF0RiPC17tAnimFrameChannelf);
#ifdef SKIP_ASM
// Steps seg to the segment holding time (the next one, else a search from the start); returns it.
tAnimFrameSegment* cUnknown1D7DF0::nextSegment(int& seg, const tAnimFrameChannel* channel, float time)
{
    tAnimFrameSegment* segment;
    seg++;
    if (seg < channel->NumSegments) {
        segment = &channel->Segments[seg];
        if (segment->checkTime(time)) {
            return segment;
        }
    }
    segment = &channel->Segments[0];
    for (seg = 0; seg < channel->NumSegments - 1; seg++, segment++) {
        if (segment->checkTime(time)) {
            return segment;
        }
    }
    return segment;
}
#endif

INCLUDE_ASM("object/keyframeanim", writeToReplayFrame__14cUnknown1D7DF0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown1D7DF0::writeToReplayFrame(cBxReplayFrame* data)
{
    StateMarker = 0xDEADBEF2;
    StateSize = 0x2C;
    data->write(reinterpret_cast<const char*>(this), 0x2C);
}
#endif

INCLUDE_ASM("object/keyframeanim", readFromReplayFrame__14cUnknown1D7DF0P14cBxReplayFrame);
#ifdef SKIP_ASM
void cUnknown1D7DF0::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), 0x2C);
    ASSERT(StateSize == 0x2C);
}
#endif
