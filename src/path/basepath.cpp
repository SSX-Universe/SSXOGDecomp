#include "common.h"
#include "path/pathsys.h"
#include "math/eamath.h"
#include "string.h"
#include "bxassert.h"

// In this game the file holds cPath and both classes derived from it; SSX Tricky has cAIPath in path/aipath and
// cEventPath in a third file. There is no static initialiser and no populateNode or populateEvent: the nodes and
// events stay in the loaded data.

// The events getEventsInRange() found (SSX Tricky's D_00337EF0).
extern tPathEventNode* gEventsInRange[];

// Copies a vector out of path data (SSX 3's name; a real function in Tricky's path/pathsys, in line here). The three
// floats go through plain float pointers: with t3Vector's members on either side the compiler keeps the loads and
// stores in another order.
inline void pathREAD_t3Vector(t3Vector* dest, const char* src)
{
    const float* f = reinterpret_cast<const float*>(src);
    float* d = reinterpret_cast<float*>(dest);
    d[0] = f[0];
    d[1] = f[1];
    d[2] = f[2];
}

INCLUDE_ASM("path/basepath", initPath__5cPathPc);
#ifdef SKIP_ASM
// The data starts with the counts, the start point and bounds; the nodes and the events follow.
int cPath::initPath(char* data)
{
    char* start = data;
    // No instruction is left of this assertion, but without it the arguments stay in $a0 and $a1.
    ASSERT(data);
    int value;
    value = *reinterpret_cast<int*>(data);
    data += 4;
    NumNodes = value;
    value = *reinterpret_cast<int*>(data);
    data += 4;
    int nodeBytes = NumNodes * sizeof(tPathNode);
    int eventBytes = value * sizeof(tPathEventNode);
    NumEvents = value;
    pathREAD_t3Vector(&Start, data);
    data += sizeof(t3Vector);
    pathREAD_t3Vector(&MinBound, data);
    data += sizeof(t3Vector);
    pathREAD_t3Vector(&MaxBound, data);
    data += sizeof(t3Vector);
    Nodes = reinterpret_cast<tPathNode*>(data);
    data += nodeBytes;
    Events = reinterpret_cast<tPathEventNode*>(data);
    data += eventBytes;
    return data - start;
}
#endif

INCLUDE_ASM("path/basepath", intersectPath__5cPathRC6t4vectP6t4vectPf);
#ifdef SKIP_ASM
// SSX 3's intersectPath, always measured in x and y only.
float cPath::intersectPath(const t4vect& position, t4vect* nearest, float* distance)
{
    t4Vector cur(Start, 1.0f);
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    float total = 0.0f;
    for (int i = 0; i < NumNodes; i++) {
        t4Vector dir(Nodes[i].Dir, 0.0f);
        float len = Nodes[i].Len;
        t4Vector diff = static_cast<const t4Vector&>(position) - cur;
        float along = diff.Vector.X * dir.Vector.X + diff.Vector.Y * dir.Vector.Y;
        float t = bracket(0.0f, along, len);
        t4Vector point = cur + t * dir;
        diff = static_cast<const t4Vector&>(position) - point;
        float sq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
        if (sq < bestDistSq) {
            bestDistSq = sq;
            distSq = sq;
            param = total + t;
            *nearest = point;
        }
        total += len;
        cur += len * dir;
    }
    *distance = EA::Math::fSqrt(distSq);
    return param;
}
#endif

INCLUDE_ASM("path/basepath", intersectPath__5cPathRC6t4vectP6t4vectPfP18tPathIntersectInfo);
#ifdef SKIP_ASM
// As intersectPath, but resumes from the last result when it holds a segment, and stores the segment the nearest
// point is on back into it. A resumed search stops at the first segment whose nearest point is inside it, or once
// it is more than 3000 units past where it started.
float cPath::intersectPath(const t4vect& position, t4vect* nearest, float* distance, tPathIntersectInfo* last)
{
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    bool resume = last->NodeID >= 0;
    t4Vector cur;
    float total;
    float limit;
    int i;
    if (resume) {
        total = last->Param;
        i = last->NodeID;
        cur = last->Pos;
        limit = total + 3000.0f;
    } else {
        i = 0;
        total = 0.0f;
        limit = 1e37f;
        cur = t4Vector(Start, 1.0f);
    }
    for (; i < NumNodes; i++) {
        t4Vector dir(Nodes[i].Dir, 0.0f);
        float len = Nodes[i].Len;
        t4Vector diff = static_cast<const t4Vector&>(position) - cur;
        float along = diff.Vector.X * dir.Vector.X + diff.Vector.Y * dir.Vector.Y;
        float t = bracket(0.0f, along, len);
        t4Vector point = cur + t * dir;
        diff = static_cast<const t4Vector&>(position) - point;
        float sq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
        if (sq < bestDistSq) {
            bestDistSq = sq;
            distSq = sq;
            param = total + t;
            *nearest = point;
            last->Pos = cur;
            last->Param = total;
            last->NodeID = i;
            if (resume && t == along) {
                break;
            }
        }
        if (total > limit) {
            break;
        }
        total += len;
        cur += len * dir;
    }
    *distance = EA::Math::fSqrt(distSq);
    return param;
}
#endif

INCLUDE_ASM("path/basepath", getPathHeading__5cPathf);
#ifdef SKIP_ASM
// The direction of the segment that holds the distance (SSX 3's getPathHeading).
t4Vector cPath::getPathHeading(float distance)
{
    for (int i = 0;; i++) {
        tPathNode* node = &Nodes[i];
        if (i == NumNodes - 1 || distance <= node->Len) {
            return t4Vector(node->Dir, 0.0f);
        }
        distance -= node->Len;
    }
}
#endif

INCLUDE_ASM("path/basepath", findEvent__5cPathii);
#ifdef SKIP_ASM
// The first event of a type with an argument, or 0.
tPathEventNode* cPath::findEvent(int type, int arg)
{
    tPathEventNode* event = Events;
    for (int i = 0; i < NumEvents; i++, event++) {
        if (event->Type == type && event->Arg == arg) {
            return event;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("path/basepath", findEvent__5cPathi);
#ifdef SKIP_ASM
// The first event of a type, or 0.
tPathEventNode* cPath::findEvent(int type)
{
    tPathEventNode* event = Events;
    for (int i = 0; i < NumEvents; i++, event++) {
        if (event->Type == type) {
            return event;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("path/basepath", getProximity__C5cPathRC6t4vect);
#ifdef SKIP_ASM
// How far a position is outside the path's bounds, seen from above; 0 inside them. Tricky's measures z as well.
float cPath::getProximity(const t4vect& position) const
{
    float dx = 0.0f;
    float dy = 0.0f;
    if (position.Vector.X < MinBound.Vector.X) {
        dx = MinBound.Vector.X - position.Vector.X;
    } else if (position.Vector.X > MaxBound.Vector.X) {
        dx = position.Vector.X - MaxBound.Vector.X;
    }
    if (position.Vector.Y < MinBound.Vector.Y) {
        dy = MinBound.Vector.Y - position.Vector.Y;
    } else if (position.Vector.Y > MaxBound.Vector.Y) {
        dy = position.Vector.Y - MaxBound.Vector.Y;
    }
    if (dx > dy) {
        return dx;
    }
    return dy;
}
#endif

INCLUDE_ASM("path/basepath", getEventsInRange__5cPathffPPP14tPathEventNodePii);
#ifdef SKIP_ASM
// Puts the events that touch the range l to h into gEventsInRange, from index on, and returns how many it added; list
// is set to the start of the array. typeMask gets the types of those that start inside the range or go on past its end.
int cPath::getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index)
{
    if (h < l) {
        return 0;
    }
    *list = &gEventsInRange[index];
    int n = 0;
    for (int i = 0; i < NumEvents; i++) {
        if (h < Events[i].ParamStart || Events[i].ParamEnd < l) {
            continue;
        }
        if (l < Events[i].ParamStart || h < Events[i].ParamEnd) {
            *typeMask |= 1 << Events[i].Type;
        }
        (*list)[n++] = &Events[i];
    }
    *list = gEventsInRange;
    return n;
}
#endif

INCLUDE_ASM("path/basepath", getPathPos__C5cPathfPb);
#ifdef SKIP_ASM
// The position at a distance along the path. Past the end it is the end, and onPath is cleared.
t4Vector cPath::getPathPos(float distance, bool* onPath) const
{
    t4Vector pos(Start, 1.0f);
    if (onPath) {
        *onPath = true;
    }
    for (int i = 0;; i++) {
        const tPathNode* node = &Nodes[i];
        if (i == NumNodes) {
            if (onPath) {
                *onPath = false;
            }
            return pos;
        }
        float len = node->Len;
        if (distance < len) {
            return pos + distance * t4Vector(node->Dir, 0.0f);
        }
        distance -= len;
        pos += len * t4Vector(node->Dir, 0.0f);
    }
}
#endif

INCLUDE_ASM("path/basepath", getLength__C5cPath);
#ifdef SKIP_ASM
float cPath::getLength() const
{
    float len = 0.0f;
    for (int i = 0; i < NumNodes; i++) {
        len += Nodes[i].Len;
    }
    return len;
}
#endif

INCLUDE_ASM("path/basepath", isForkInPath__5cPathff);
#ifdef SKIP_ASM
// Whether a fork touches the range l to h.
bool cPath::isForkInPath(float l, float h)
{
    for (int i = 0; i < NumEvents; i++) {
        if (!(h < Events[i].ParamStart) && !(Events[i].ParamEnd < l)) {
            if (Events[i].Type == PE_Fork) {
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("path/basepath", isPathInBox__C5cPathRC8t3VectorT1);
#ifdef SKIP_ASM
// Whether the path's bounds and the box overlap, seen from above.
bool cPath::isPathInBox(const t3Vector& boxMin, const t3Vector& boxMax) const
{
    if (boxMax.Vector.X < MinBound.Vector.X) {
        return false;
    }
    if (boxMax.Vector.Y < MinBound.Vector.Y) {
        return false;
    }
    if (boxMin.Vector.X > MaxBound.Vector.X) {
        return false;
    }
    if (boxMin.Vector.Y > MaxBound.Vector.Y) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("path/basepath", getEventsInRange__10cEventPathffPPP14tPathEventNodePii);
#ifdef SKIP_ASM
// An event path's distances count down to the end of the course.
int cEventPath::getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index)
{
    return cPath::getEventsInRange(BaseDistanceLeft - l, BaseDistanceLeft - h, list, typeMask, index);
}
#endif

INCLUDE_ASM("path/basepath", isForkInPath__10cEventPathff);
#ifdef SKIP_ASM
// A negative distance stands for that end of the path.
bool cEventPath::isForkInPath(float l, float h)
{
    float low;
    float high;
    if (l < 0.0f) {
        low = 0.0f;
    } else {
        low = BaseDistanceLeft - l;
    }
    if (h < 0.0f) {
        high = getLength();
    } else {
        high = BaseDistanceLeft - h;
    }
    return cPath::isForkInPath(low, high);
}
#endif

INCLUDE_ASM("path/basepath", initPath__10cEventPathPc);
#ifdef SKIP_ASM
// The data has the distance left at the path's start in front of the path; returns the bytes used.
int cEventPath::initPath(char* data)
{
    char* start = data;
    ASSERT(data);
    MEM_copy(&BaseDistanceLeft, data, 4);
    data += 4;
    data += cPath::initPath(data);
    return data - start;
}
#endif

INCLUDE_ASM("path/basepath", initPath__7cAIPathPc);
#ifdef SKIP_ASM
// The data has the attributes in front of the path; returns the bytes used.
int cAIPath::initPath(char* data)
{
    char* start = data;
    ASSERT(data);
    int value;
    MEM_copy(&value, data, 4);
    data += 4;
    PathAttributes = value;
    data += cPath::initPath(data);
    return data - start;
}
#endif

INCLUDE_ASM("path/basepath", getResetPos__C7cAIPathRf);
#ifdef SKIP_ASM
// Where a rider who falls at dist is put back: past a jump that covers dist, or out of a reset zone around it, at the
// zone's end when its argument is 0 and at its start otherwise.
t4Vector cAIPath::getResetPos(float& dist) const
{
    for (int i = 0; i < NumEvents; i++) {
        if (dist < Events[i].ParamStart || Events[i].ParamEnd < dist) {
            continue;
        }
        if (Events[i].Type == PE_Jump) {
            dist = Events[i].ParamEnd < dist ? dist : Events[i].ParamEnd;
        } else if (Events[i].Type == PE_ResetZone) {
            if (Events[i].Arg == 0) {
                dist = Events[i].ParamEnd < dist ? dist : Events[i].ParamEnd;
            } else {
                dist = dist < Events[i].ParamStart ? dist : Events[i].ParamStart;
            }
        }
    }
    return getPathPos(dist, 0);
}
#endif

INCLUDE_ASM("path/basepath", canResetAt__7cAIPathf);
#ifdef SKIP_ASM
// Whether a fallen rider may be put back at dist: not in a reset zone whose argument is 0x45.
bool cAIPath::canResetAt(float dist)
{
    for (int i = 0; i < NumEvents; i++) {
        if (dist < Events[i].ParamStart || Events[i].ParamEnd < dist) {
            continue;
        }
        if (Events[i].Type == PE_ResetZone && Events[i].Arg == 0x45) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("path/basepath", getBaseDistanceLeft__C10cEventPath);
#ifdef SKIP_ASM
float cEventPath::getBaseDistanceLeft() const
{
    return BaseDistanceLeft;
}
#endif

INCLUDE_ASM("path/basepath", getNumEvents__C5cPath);
#ifdef SKIP_ASM
int cPath::getNumEvents() const
{
    return NumEvents;
}
#endif

INCLUDE_ASM("path/basepath", getAllEvents__5cPath);
#ifdef SKIP_ASM
tPathEventNode* cPath::getAllEvents()
{
    return Events;
}
#endif

INCLUDE_ASM("path/basepath", getStart__C5cPath);
#ifdef SKIP_ASM
t4Vector cPath::getStart() const
{
    return t4Vector(Start, 1.0f);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tPathEventNode* gEventsInRange[50] = { 0 };
#endif
