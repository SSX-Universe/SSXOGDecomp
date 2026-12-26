#include "common.h"
#ifdef SKIP_ASM
#include "object/keyframeanim.h"
#include "object/animobject.h"
#include "bx/bxobjnode.h"
#include "bxassert.h"
#include "math/matrix.h"
#include "realmem.h"
#include "string.h"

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

INCLUDE_ASM("object/keyframeanim", __14cMeshAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
// A frame at a time of an animation.
cMeshAnimFrame::cMeshAnimFrame(const tAnimRecord* record, float time)
{
    init();
    evaluate(record, time);
}
#endif

INCLUDE_ASM("object/keyframeanim", init__14cMeshAnimFrame);
#ifdef SKIP_ASM
// Each channel starts at its first segment.
void cMeshAnimFrame::init()
{
    MEM_fill(Seg, 0, sizeof(Seg));
}
#endif

#ifdef SKIP_ASM
// Descriptive names: whether a record has a channel, and a row set from a vector element by element.
static inline int hasChannel(const tAnimRecord* record,
                             short bit) { return static_cast<short>(record->ChannelMask) & bit; }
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
INCLUDE_ASM("object/keyframeanim", evaluate__14cMeshAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
// Evaluates the animation at time into the frame matrix, which turns the mesh about x, y and then z, scales it and
// moves it to its position.
void cMeshAnimFrame::evaluate(const tAnimRecord* record, float time)
{
    ASSERT(time >= 0.5f);
    const tAnimFrameChannel* channel = record->Channels;
    unsigned short bit = 1;
    int* seg = Seg;
    t4Matrix& matrix = reinterpret_cast<t4Matrix&>(FrameMatrix);
    float values[9];
    int mask;
    float* value = values;
    for (int i = 0; i < 9; i++, bit <<= 1) {
        if (static_cast<short>(mask = record->ChannelMask) & bit) {
            tAnimFrameSegment* segment = &channel->Segments[*seg];
            if (!segment->checkTime(time)) {
                segment = nextSegment(*seg, channel, time);
            }
            *value++ = segment->getValue(time);
            channel++;
            seg++;
        } else {
            *value++ = 0.0f;
        }
    }
    int scales = record->ChannelMask;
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

INCLUDE_ASM("object/keyframeanim", transform__14cMeshAnimFramePC12tFrameMatrix);
#ifdef SKIP_ASM
// Puts another transform, such as the parent mesh's, in front of the frame's.
void cMeshAnimFrame::transform(const tFrameMatrix* transform)
{
    t4Matrix result = *reinterpret_cast<const t4Matrix*>(transform) * reinterpret_cast<t4Matrix&>(FrameMatrix);
    FrameMatrix = *reinterpret_cast<const tFrameMatrix*>(&result);
}
#endif

INCLUDE_ASM("object/keyframeanim", nextSegment__14cMeshAnimFrameRiPC17tAnimFrameChannelf);
#ifdef SKIP_ASM
// Steps seg to the segment holding time (the next one, else a search from the start); returns it.
tAnimFrameSegment* cMeshAnimFrame::nextSegment(int& seg, const tAnimFrameChannel* channel, float time)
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

INCLUDE_ASM("object/keyframeanim", writeToReplayFrame__14cMeshAnimFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the header and the segment numbers.
void cMeshAnimFrame::writeToReplayFrame(cBxReplayFrame* data)
{
    StateMarker = kStateMarker_AnimFrame;
    StateSize = 0x2C;
    data->write(reinterpret_cast<const char*>(this), 0x2C);
}
#endif

INCLUDE_ASM("object/keyframeanim", readFromReplayFrame__14cMeshAnimFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads them back.
void cMeshAnimFrame::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), 0x2C);
    ASSERT(StateSize == 0x2C);
}
#endif
