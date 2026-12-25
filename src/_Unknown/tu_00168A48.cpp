// The front end's 3D objects (fe/fe3dscreen.h: cFE3DObject, cFE3DModelView) and a cursor list. Evidence:
// "3DObj"/"objlink" allocations, vtables 0x2B0290/0x2B02F0. Role of SSX Tricky's fe/fe3danim and fe3dcharacter;
// only trivial accessors pair.
#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "render/unknown295e90.h"
#include "object/instanceid.h"
#include "realmem.h"
#include "render/unknown337fe8.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "object/objunknown346488.h"
class cCourseData;
extern cCourseData gCourseData;
struct tInstanceRecord;
#include "object/animobject.h"
tInstanceRecord* findCourseInstance(cCourseData* table, tInstanceId id);
extern float D_0028AD40[];
extern "C" void func_00169508(cFE3DObject* object);
// A list node: an object, the nodes before and after it, and its layer. Descriptive name.
struct tFE3DListNode {
    int Object;
    int Previous;
    int Next;
    int Layer;
    tFE3DListNode()
    {
        Next = 0;
        Previous = 0;
    }
};
// The model record of the instance the object was made from (descriptive names).
static inline char* modelOf(cFE3DObject* object)
{
    return *reinterpret_cast<char**>(reinterpret_cast<char*>(gCourseData.SphereTrees)
                                     + reinterpret_cast<int*>(object->Unknown4C)[0x33] * 8);
}
static inline void poseObject(cFE3DObject* object, const cUnknown1D7DF0& frame)
{
    ASSERT((reinterpret_cast<int>(object->Unknown4C) & 0xF) == 0);
    t4Matrix base = *object->Unknown4C;
    t4Matrix pose = *reinterpret_cast<const t4Matrix*>(&frame.FrameMatrix);
    t4Matrix result = pose * base;
    object->Unknown50.set(result);
}
static inline t4Vector positionRow(const tDrawMatrix& m)
{
    return t4Vector(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168A48__9c2DRenderfff);
#ifdef SKIP_ASM
void c2DRender::func_00168A48(float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = 1.0f;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", __11cFE3DObject);
#ifdef SKIP_ASM
// 74.59%: checked against the assembly; the behaviour is the same; retail stores the three zero floats through a
// float register, and the order
cFE3DObject::cFE3DObject()
    : Unknown20(0.0f, 0.0f, 0.0f, 0.0f), Unknown30(0.0f, 0.0f, 0.0f, 0.0f)
{
    UnknownA0.set(1.0f, 1.0f, 1.0f, 1.0f);
    UnknownCallback0.Unknown0 = 0;
    UnknownCallback0.Func = 0;
    UnknownCallback8.Unknown0 = 0;
    UnknownCallback8.Func = 0;
    UnknownCallback10.Unknown0 = 0;
    UnknownCallback10.Func = 0;
    reinterpret_cast<cFE3DLink*>(&Unknown118)->func_001697D0();
    UnknownD8 = 0;
    UnknownD4 = 0;
    UnknownE8 = 0;
    UnknownE4 = 0;
    UnknownE0 = 0;
    UnknownDC = 0;
    UnknownD0 = 0;
    UnknownCC = 0;
    UnknownC8 = 0;
    UnknownC4 = 0;
    Unknown13C = 0;
    Unknown98 = 1;
    UnknownB0 = 0;
    Unknown154 = 0;
    Unknown144 = 1.0f;
    Unknown9C = 1.0f;
    UnknownB8 = 1.0f;
    UnknownF8 = 1.0f;
    UnknownF4 = 1.0f;
    UnknownF0 = 1.0f;
    Unknown140 = 0;
    Unknown280 = 0;
    UnknownEC = 0;
    Unknown108 = 0;
    Unknown24C = 0;
    Unknown278 = 0;
    UnknownB4 = D_002852F8.Unknown6DC;
    Unknown27C = 1;
    Unknown110 = 0.0f;
    Unknown248 = 10;
    Unknown94 = 0.0f;
    Unknown90 = 0.0f;
    func_00168E78();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168BD8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_00168BD8()
{
    if (Unknown44) {
        func_0016A990();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168C10__Fv);
#ifdef SKIP_ASM
// Pushes the matrix, sets up a flat view of the whole screen and makes the matrix the view's.
void func_00168C10()
{
    float width = D_002913B0.Unknown240;
    float height = D_002913B0.Unknown244;
    ASSERT(D_00295E90.Unknown3D0 < 12);
    D_00295E90.Unknown3D4[1] = D_00295E90.Unknown3D4[0];
    D_00295E90.Unknown3D4++;
    D_00295E90.Unknown3D0++;
    D_00295E90.SetViewportWindow(0.0f, 0.0f, width, height);
    D_00295E90.setOrtho(-width * 0.5f, -height * 0.5f, width, height, 0.0f, 100000.0f);
    D_00295E90.Unknown3D4->identity();
    D_002913B0.setView(*D_00295E90.Unknown3D4);
    D_0028AD40[0] = 0.01f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E08__Fv);
#ifdef SKIP_ASM
// 71.42%: checked against the assembly; the behaviour is the same; the two global addresses get other registers
void func_00168E08()
{
    cUnknown295E90& graphics = D_00295E90;
    graphics.Unknown3D0--;
    D_002913B0.setView(*--graphics.Unknown3D4);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E78__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_00168E78()
{
    Unknown18 = 0;
    Unknown40 = 0;
    Unknown44 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E88__11cFE3DObjectii);
#ifdef SKIP_ASM
// 99%: the same calls; retail sets the default result before reading the list's field.
int cFE3DObject::func_00168E88(int id, int value)
{
    tInstanceId ref;
    ref.Section = id >> 8;
    ref.Index = id & 0xFF;
    tInstanceRecord* inst = findCourseInstance(&gCourseData, ref);
    if (inst) {
        if (!Unknown118.UnknownC) {
            Unknown118.UnknownC = reinterpret_cast<int>(this);
        }
        reinterpret_cast<cFE3DList*>(&Unknown118)->func_00169840(inst, value);
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168F18__11cFE3DObjecti);
#ifdef SKIP_ASM
int cFE3DObject::func_00168F18(int id)
{
    tInstanceId ref;
    ref.Section = id >> 8;
    ref.Index = id & 0xFF;
    return reinterpret_cast<int>(findCourseInstance(&gCourseData, ref));
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168F68__11cFE3DObjectfff);
#ifdef SKIP_ASM
// 58.38%: checked against the assembly; the behaviour is the same; the VU0 pose code: the frame and how the
// matrices are copied
// Poses the model for a part of its animation: from `start` to `end` (the whole for -1).
void cFE3DObject::func_00168F68(float start, float end, float speed)
{
    char* model = modelOf(this);
    if (*reinterpret_cast<float*>(model + 0xC) != 0.0f) {
        UnknownB8 = speed;
        Unknown144 = start;
        UnknownB4 = 0.0f;
        Unknown14C = start;
        if (end == -1.0f) {
            Unknown150 = *reinterpret_cast<float*>(model + 0xC) - 0.01f;
        } else {
            Unknown150 = end;
        }
        cUnknown1D7DF0 frame((*reinterpret_cast<tAnimMesh**>(model + 0x24))->Anim, Unknown144);
        poseObject(this, frame);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001690F8__11cFE3DObjectf);
#ifdef SKIP_ASM
// 79.55%: checked against the assembly; the behaviour is the same; retail shares the calls that restart the
// animation
// Moves the animation on by `step`, then stops, loops, turns back or starts the next one.
void cFE3DObject::func_001690F8(float step)
{
    char* model = modelOf(this);
    if (*reinterpret_cast<float*>(model + 0xC) > 0.0f) {
        if (!Unknown140) {
            func_00169508(this);
        }
        int flags = Unknown140;
        if (flags & 1) {
            func_00169508(this);
        } else if (flags & 2) {
            UnknownB4 = D_002852F8.Unknown6DC;
        } else if (flags & 0x10) {
            Unknown144 += step;
            if (Unknown150 <= Unknown144) {
                do {
                    Unknown144 = Unknown14C;
                    if (Unknown154) {
                        func_00169508(this);
                    }
                } while (Unknown150 <= Unknown144);
            }
        } else if (flags & 0x20) {
            float time = Unknown144 - step;
            Unknown144 = time;
            if (time < Unknown14C) {
                Unknown144 = time + Unknown150;
                if (Unknown154) {
                    func_00169508(this);
                }
            }
        } else if (flags & 0x40) {
            if (flags & 4) {
                Unknown144 += step;
                if (Unknown150 <= Unknown144) {
                    if (Unknown154) {
                        Unknown144 = Unknown14C;
                        func_00169508(this);
                    } else {
                        Unknown144 = Unknown150;
                        Unknown140 = 0x48;
                    }
                }
            } else {
                Unknown144 -= step;
                if (Unknown144 <= Unknown14C) {
                    Unknown144 = Unknown14C;
                    if (Unknown154) {
                        func_00169508(this);
                    }
                }
            }
        } else if (flags & 4) {
            Unknown144 += step;
            if (Unknown150 <= Unknown144) {
                if (Unknown154) {
                    Unknown144 = Unknown14C;
                    func_00169508(this);
                } else {
                    Unknown144 = Unknown150;
                    Unknown140 = 1;
                }
            }
        } else if (flags & 8) {
            Unknown144 -= step;
            if (Unknown144 <= Unknown14C) {
                if (Unknown154) {
                    Unknown144 = Unknown14C;
                    func_00169508(this);
                } else {
                    Unknown144 = Unknown14C;
                    Unknown140 = 1;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169348__11cFE3DObjectiii);
#ifdef SKIP_ASM
// Starts an animation of the object's model, or queues it behind the one playing (20 at most).
int cFE3DObject::func_00169348(int id, int frames, int type)
{
    if (!Unknown27C
        || *reinterpret_cast<float*>(*reinterpret_cast<char**>(
               reinterpret_cast<char*>(gCourseData.SphereTrees) + reinterpret_cast<int*>(Unknown4C)[0x33] * 8) + 0xC)
               == 0.0f) {
        return 0;
    }
    int flags;
    switch (type) {
    case 0:
        flags = 1;
        break;
    case 2:
        flags = 8;
        break;
    case 3:
        flags = 0x14;
        break;
    case 4:
        flags = 0x28;
        break;
    case 5:
        flags = 0x44;
        break;
    case 6:
        flags = 0x48;
        break;
    default:
        flags = 4;
        break;
    }
    if (!Unknown140) {
        Unknown4C = reinterpret_cast<t4Matrix*>(func_00168F18(id));
        func_00168F68(0.0f, -1.0f, frames);
        Unknown140 = flags;
        UnknownB4 = D_002852F8.Unknown6DC;
        return 1;
    } else {
        if (++Unknown154 >= 0x15) {
            Unknown154 = 0x14;
            return 0;
        }
        Unknown154Entries[Unknown154 - 1].Unknown0 = id;
        Unknown154Entries[Unknown154 - 1].Unknown8 = frames;
        Unknown154Entries[Unknown154 - 1].Unknown4 = flags;
        return 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001694D0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_001694D0()
{
    int value = -1;
    for (int i = 19; i >= 0; i--) {
        Unknown154Entries[i].Unknown0 = value;
    }
    Unknown154 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169508);
#ifdef SKIP_ASM
// Starts the next of the queued animations.
extern "C" void func_00169508(cFE3DObject* object)
{
    if (object->Unknown154) {
        object->Unknown4C = reinterpret_cast<t4Matrix*>(object->func_00168F18(object->Unknown154Entries[0].Unknown0));
        object->func_00168F68(0.0f, -1.0f, object->Unknown154Entries[0].Unknown8);
        int flags = object->Unknown154Entries[0].Unknown4;
        object->Unknown140 = flags;
        if (flags & 4) {
            object->Unknown144 = 1.0f;
        } else if (flags & 8) {
            object->Unknown144 = object->Unknown150;
        }
        object->Unknown280 = 1;
        for (int i = 0; i < object->Unknown154; i++) {
            object->Unknown154Entries[i] = object->Unknown154Entries[i + 1];
        }
        if (--object->Unknown154 != 0) {
            return;
        }
    }
    object->Unknown27C = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001695F0__11cFE3DObjecti);
#ifdef SKIP_ASM
// 75.24%: checked against the assembly; the behaviour is the same; how the two light matrices are copied, and
// registers
// Draws the object under the lights given, its own colour in place of the ambient one when it has one.
void cFE3DObject::func_001695F0(int value)
{
    if (Unknown98 & 1) {
        tLightMats lights = *reinterpret_cast<const tLightMats*>(value);
        float* ambient = reinterpret_cast<float*>(&lights) + 0x70 / 4;
        if (UnknownB0) {
            const float* colour = reinterpret_cast<const float*>(&UnknownA0);
            ambient[0] = colour[1];
            ambient[1] = colour[2];
            ambient[2] = colour[3];
            ambient[3] = colour[0];
        }
        ambient[3] *= Unknown9C;
        if (Unknown98 & 8) {
            ambient[3] *= 0.35f;
        }
        if (Unknown24C) {
            func_00169790();
            func_001E8420(&gCourseData, reinterpret_cast<tInstanceRecord*>(&Unknown250[Unknown278]),
                          reinterpret_cast<const t4Matrix*>(&Unknown50), &lights);
        } else {
            func_001E8420(&gCourseData,
                          reinterpret_cast<tInstanceRecord*>(reinterpret_cast<char*>(Unknown4C) + 0xC0),
                          reinterpret_cast<const t4Matrix*>(&Unknown50), &lights);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169718__11cFE3DObject);
#ifdef SKIP_ASM
// 88.75%: checked against the assembly; the behaviour is the same; register choice
int cFE3DObject::func_00169718()
{
    int result = 0;
    if (Unknown140 & 1) {
        result = Unknown154 == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169738__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::func_00169738()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169740__11cFE3DObjecti);
#ifdef SKIP_ASM
int cFE3DObject::func_00169740(int id)
{
    if (Unknown24C < Unknown248) {
        Unknown250[Unknown24C].Section = id >> 8;
        Unknown250[Unknown24C].Index = id & 0xFF;
        Unknown24C++;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169790__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_00169790()
{
    if (Unknown24C) {
        if (++Unknown278 >= Unknown24C) {
            Unknown278 = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001697C0__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_001697C0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001697C8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_001697C8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_001697D0__9cFE3DLink);
#ifdef SKIP_ASM
cFE3DLink* cFE3DLink::func_001697D0()
{
    Unknown4 = 0;
    Unknown8 = 1;
    Unknown0 = 0;
    UnknownC = 0;
    return this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_21cFE3DObjectUnknown118);
#ifdef SKIP_ASM
cFE3DObjectUnknown118::~cFE3DObjectUnknown118()
{
    reinterpret_cast<cFE3DList*>(this)->func_00169BE8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169840__9cFE3DListP15tInstanceRecordi);
#ifdef SKIP_ASM
// 76.59%: checked against the assembly; the behaviour is the same; the VU0 pose code's matrix copies, the frame and
// the order of the list's stores
// Adds a node holding a new object for the instance.
void cFE3DList::func_00169840(tInstanceRecord* inst, int value)
{
    Current = reinterpret_cast<int*>(new ("objlink", 0x80000010) tFE3DListNode);
    Current[0] = reinterpret_cast<int>(new ("3DObj", 0x80000010) cFE3DObject);
    Current[2] = 0;
    reinterpret_cast<cFE3DObject*>(Current[0])->Unknown4C = reinterpret_cast<t4Matrix*>(inst);
    Current[1] = 0;
    reinterpret_cast<cFE3DObject*>(Current[0])->Unknown50 = *reinterpret_cast<const tDrawMatrix*>(inst);
    reinterpret_cast<cFE3DObject*>(Current[0])->Unknown48 = value;
    reinterpret_cast<cFE3DList*>(Current)->func_001697C0();
    cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Current[0]);
    object->Unknown114 = this;
    char* model = modelOf(object);
    if (*reinterpret_cast<float*>(model + 0xC) != 0.0f) {
        cUnknown1D7DF0 frame((*reinterpret_cast<tAnimMesh**>(model + 0x24))->Anim, object->Unknown144);
        poseObject(reinterpret_cast<cFE3DObject*>(Current[0]), frame);
    } else {
        ASSERT((reinterpret_cast<int>(object->Unknown4C) & 0xF) == 0);
        object->Unknown50 = *reinterpret_cast<const tDrawMatrix*>(object->Unknown4C);
    }
    if (!Head && !Tail) {
        Tail = Current;
        Head = Current;
        Current[2] = 0;
        Current[1] = 0;
    } else {
        static_cast<int**>(Tail)[2] = Current;
        Current[2] = 0;
        Current[1] = reinterpret_cast<int>(Tail);
        Tail = Current;
    }
    Unknown8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169B50__9cFE3DListi);
#ifdef SKIP_ASM
// 97%: the same steps; retail keeps the id and list in registers in another order.
int cFE3DList::func_00169B50(int id)
{
    tInstanceId ref;
    ref.Section = (id & 0xFFFFFFF) >> 8;
    ref.Index = id & 0xFF;
    tInstanceRecord* inst = findCourseInstance(&gCourseData, ref);
    if (!inst) {
        return 1;
    }
    func_00169840(inst, id);
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169BE8__9cFE3DList);
#ifdef SKIP_ASM
// 97.22%: checked against the assembly; the behaviour is the same; retail stores Head before it clears the tail
// node's link
// Empties the list: deletes each node with the object it holds.
void cFE3DList::func_00169BE8()
{
    while (Head) {
        Current = static_cast<int*>(Head);
        Head = reinterpret_cast<int**>(Current)[2];
        static_cast<int**>(Tail)[1] = 0;
        if (Current) {
            reinterpret_cast<cFE3DList*>(Current)->func_001697C8();
            cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Current[0]);
            if (object) {
                delete object;
            }
            delete reinterpret_cast<cFE3DLink*>(Current);
        }
    }
    Current = 0;
    Unknown8 = 1;
    Tail = 0;
    Head = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169C98__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169C98()
{
    Current = static_cast<int*>(Head);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CA8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169CA8()
{
    Current = static_cast<int*>(Tail);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CB8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169CB8()
{
    if (Current) {
        Current = reinterpret_cast<int*>(Current[2]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CD8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169CD8()
{
    if (Current) {
        Current = reinterpret_cast<int*>(Current[1]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169CF8__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::func_00169CF8()
{
    return Current == Tail;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169D10__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::func_00169D10()
{
    return Current == Head;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169D28__9cFE3DListi);
#ifdef SKIP_ASM
int cFE3DList::func_00169D28(int id)
{
    func_00169C98();
    while (Current) {
        if (id == reinterpret_cast<cFE3DObject*>(*Current)->Unknown48) {
            return reinterpret_cast<int>(Current);
        }
        func_00169CB8();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169D98__9cFE3DList);
#ifdef SKIP_ASM
int* cFE3DList::func_00169D98()
{
    func_00169C98();
    while (Current) {
        if (reinterpret_cast<cFE3DObject*>(*Current)->Unknown13C & 1) {
            return Current;
        }
        func_00169CB8();
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169E00__9cFE3DListii);
#ifdef SKIP_ASM
void cFE3DList::func_00169E00(int id, int list)
{
    int* node = reinterpret_cast<int*>(func_00169D28(id));
    Unknown14[list] = node;
    if (node) {
        reinterpret_cast<cFE3DObject*>(*node)->Unknown13C |= 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169E50);
#ifdef SKIP_ASM
// Draws every object of the list, each in its own layer.
extern "C" void func_00169E50(cFE3DList* list, int lights)
{
    list->func_00169C98();
    while (list->Current) {
        int layer = D_002913B0.Unknown14;
        D_00295E90.SetDrawLayer(list->Current[3]);
        reinterpret_cast<cFE3DObject*>(*list->Current)->func_001695F0(lights);
        D_00295E90.SetDrawLayer(layer);
        list->func_00169CB8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169EF8__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::func_00169EF8()
{
    float time = D_002852F8.Unknown6DC;
    func_00169C98();
    while (Current) {
        reinterpret_cast<cFE3DObject*>(*Current)->func_001690F8(0.1f);
        reinterpret_cast<cFE3DObject*>(*Current)->UnknownB4 = time;
        func_00169CB8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00169F70__9cFE3DList);
#ifdef SKIP_ASM
// 77.42%: checked against the assembly; the behaviour is the same; the VU0 pose code's matrix copies, the frame and
// registers
// Poses every object of the list at its animation's time.
void cFE3DList::func_00169F70()
{
    func_00169C98();
    while (Current) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Current[0]);
        char* model = modelOf(object);
        if (*reinterpret_cast<float*>(model + 0xC) != 0.0f) {
            cUnknown1D7DF0 frame((*reinterpret_cast<tAnimMesh**>(model + 0x24))->Anim, object->Unknown144);
            poseObject(reinterpret_cast<cFE3DObject*>(Current[0]), frame);
            object = reinterpret_cast<cFE3DObject*>(Current[0]);
            float y = object->Unknown50.M[3][1] + object->Unknown94;
            object->Unknown50.M[3][2] += object->Unknown90;
            object->Unknown50.M[3][1] = y;
        }
        func_00169CB8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", __14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DModelView::cFE3DModelView()
{
    Unknown2D0 = 0;
    func_0016A270();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DModelView::~cFE3DModelView()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A1F0__14cFE3DModelViewi);
#ifdef SKIP_ASM
// 83.33%: checked against the assembly; the behaviour is the same; the store of the new entry is scheduled before
// the reload of the count
void cFE3DModelView::func_0016A1F0(int value)
{
    ASSERT(Unknown2D0 < 16);
    for (int i = 0; i < 16; i++) {
        if (!Unknown290[i]) {
            Unknown290[i] = value;
            Unknown2D0++;
            return;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A238__14cFE3DModelViewi);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A238(int value)
{
    for (int i = 0; i < 16; i++) {
        if (Unknown290[i] == value) {
            int count = Unknown2D0;
            Unknown290[i] = 0;
            Unknown2D0 = count - 1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A270__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A270()
{
    Unknown2D0 = 0;
    MEM_fill(Unknown290, 0, sizeof(Unknown290));
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A288__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A288()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Unknown290[i]);
        if (object) {
            object->func_0016AC58();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A2E8__14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DObject* cFE3DModelView::func_0016A2E8()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Unknown290[i]);
        if (object && object->Unknown18) {
            return object;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A328__14cFE3DModelView);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016A328()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Unknown290[i]);
        if (object && object->Unknown18) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A368__14cFE3DModelViewi);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016A368(int buttons)
{
    int any = 0;
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Unknown290[i]);
        if (object && object->func_0016AA60(buttons)) {
            any = 1;
        }
    }
    return any;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AA60__14cFE3DModelViewi);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016AA60(int buttons)
{
    if (Unknown18) {
        func_0016A368(buttons);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A420__14cFE3DModelView);
#ifdef SKIP_ASM
// Stands in the vtable slot of func_00168BD8.
void cFE3DModelView::func_0016A420()
{
    if (Unknown44) {
        func_0016A990();
        func_0016A470();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A470__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A470()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = reinterpret_cast<cFE3DObject*>(Unknown290[i]);
        if (object) {
            object->func_00168BD8();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_00168E78__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_00168E78()
{
    cFE3DObject::func_00168E78();
    func_0016A270();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A4F8__11cFE3DObjecti);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A4F8(int layer)
{
    D_002913B0.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A508__14cUnknown295E90ffff);
#ifdef SKIP_ASM
void cUnknown295E90::func_0016A508(float x, float y, float w, float h)
{
    Views[View].X = x;
    Views[View].Y = y;
    Views[View].W = w;
    Views[View].H = h;
    D_002913B0.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_14cUnknown1D7DF0);
#ifdef SKIP_ASM
cUnknown1D7DF0::~cUnknown1D7DF0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A578__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::func_0016A578()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A580__14cFE3DModelView);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016A580()
{
    return Unknown2D0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A588__14cFE3DModelViewi);
#ifdef SKIP_ASM
int cFE3DModelView::func_0016A588(int index)
{
    ASSERT(index < Unknown2D0);
    return Unknown290[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_9cFE3DLink);
#ifdef SKIP_ASM
cFE3DLink::~cFE3DLink()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5C0__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A5C0(float value)
{
    Unknown144 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5C8__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::func_0016A5C8()
{
    return Unknown150;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5D0__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::func_0016A5D0()
{
    return Unknown14C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5D8__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::func_0016A5D8()
{
    return Unknown144;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5E0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A5E0()
{
    return (Unknown140 & 1) ^ 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A5F0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A5F0()
{
    Unknown140 = 0x28;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A600__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A600()
{
    Unknown140 = 0x14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A610__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A610()
{
    Unknown140 = 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A620__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A620()
{
    Unknown140 = 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A630__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A630()
{
    Unknown140 = 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A640__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A640()
{
    Unknown140 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A650__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A650()
{
    return Unknown140 & 0x40;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A660__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A660()
{
    return Unknown140 & 0x20;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A670__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A670()
{
    return Unknown140 & 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A680__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A680()
{
    return Unknown140 & 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A690__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A690()
{
    return Unknown140 & 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6A0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6A0()
{
    return Unknown140 & 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6B0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6B0()
{
    return Unknown140 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6C0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6C0()
{
    return 0x48;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6C8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6C8()
{
    return 0x44;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6D0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6D0()
{
    return 0x28;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6D8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6D8()
{
    return 0x14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6E0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6E0()
{
    return 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6E8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6E8()
{
    return 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6F0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6F0()
{
    return 2;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A6F8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A6F8()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A700__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A700()
{
    return Unknown13C & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A710__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A710()
{
    Unknown13C &= ~1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A728__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A728()
{
    Unknown13C |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A738__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A738()
{
    UnknownB0 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A740__11cFE3DObjectRC11tFE3DColour);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A740(const tFE3DColour& colour)
{
    UnknownA0 = colour;
    UnknownB0 = 1;
    UnknownA0.scale(128.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7A8__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7A8(float value)
{
    Unknown9C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7B0__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A7B0()
{
    return Unknown98 & 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7C0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7C0()
{
    Unknown98 &= ~0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7D8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7D8()
{
    Unknown98 |= 0x10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7E8__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A7E8()
{
    return Unknown98 & 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A7F8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A7F8()
{
    Unknown98 &= ~8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A810__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A810()
{
    Unknown98 |= 8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A820__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A820()
{
    return Unknown98 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A830__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A830()
{
    Unknown98 &= ~1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A848__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A848()
{
    Unknown98 |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A858__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A858()
{
    return Unknown98;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A860__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A860()
{
    Unknown98 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A868__11cFE3DObject);
#ifdef SKIP_ASM
// The object's position: its matrix's last row.
t3Vector cFE3DObject::func_0016A868()
{
    return t3Vector(positionRow(Unknown50).Vector.X, positionRow(Unknown50).Vector.Y,
                    positionRow(Unknown50).Vector.Z);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A8E8__11cFE3DObjectiif);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A8E8(int value, int value2, float time)
{
    Unknown108 = value;
    Unknown10C = value2;
    Unknown110 = time;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A8F8__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A8F8(float scale)
{
    UnknownF8 = scale;
    UnknownF4 = scale;
    UnknownF0 = scale;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A908__11cFE3DObjectiiiiiiiiii);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A908(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    UnknownBC = 1;
    UnknownC4 = a;
    UnknownC8 = b;
    UnknownCC = c;
    UnknownD0 = d;
    UnknownDC = e;
    UnknownE0 = f;
    UnknownE4 = g;
    UnknownE8 = h;
    UnknownD4 = i;
    UnknownD8 = j;
    ASSERT(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A948__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A948()
{
    Unknown44 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A958__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A958()
{
    Unknown44 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A960__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A960()
{
    return Unknown44;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A968__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A968()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A970__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A970()
{
    Unknown40 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A980__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A980()
{
    Unknown40 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A988__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A988()
{
    return Unknown40;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A990__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A990()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A998__11cFE3DObjectRC6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A998(const t4vect& value)
{
    Unknown30.copyQuad(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9A8__11cFE3DObjectRC6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A9A8(const t4vect& value)
{
    Unknown20.copyQuad(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9B8__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A9B8(t4vect& value)
{
    value.copyQuad(Unknown30);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9C8__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A9C8(t4vect& value)
{
    value.copyQuad(Unknown20);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016A9D8__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A9D8(t4vect& out)
{
    out = Unknown20 - Unknown30;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AA08__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AA08(t4vect& out)
{
    out = (Unknown20 + Unknown30) / 2.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AA60__11cFE3DObjecti);
#ifdef SKIP_ASM
int cFE3DObject::func_0016AA60(int buttons)
{
    if (Unknown18) {
        return func_0016AAA0(buttons);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAA0__11cFE3DObjecti);
#ifdef SKIP_ASM
int cFE3DObject::func_0016AAA0(int buttons)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAA8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AAA8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAB0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AAB0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AAB8__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AAB8()
{
    ASSERT(Unknown18);
    Unknown18 = 0;
    UnknownCallback8.call(this);
    func_0016AAA8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB18__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AB18()
{
    ASSERT(!Unknown18);
    Unknown18 = 1;
    if (UnknownCallback0.Unknown0 && UnknownCallback0.Func) {
        UnknownCallback0.Func(this, &UnknownCallback0);
    }
    func_0016AAB0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB78__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016AB78()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB80__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AB80()
{
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB88__11cFE3DObjectii);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AB88(int a, int b)
{
    UnknownCallback10.Unknown0 = a;
    UnknownCallback10.Func = reinterpret_cast<tCallbackFunc>(b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AB98__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AB98()
{
    tCallback* callback = &UnknownCallback10;
    if (callback->Unknown0 && callback->Func) {
        callback->Func(this, callback);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016ABD0__11cFE3DObjectii);
#ifdef SKIP_ASM
void cFE3DObject::func_0016ABD0(int a, int b)
{
    UnknownCallback8.Unknown0 = a;
    UnknownCallback8.Func = reinterpret_cast<tCallbackFunc>(b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016ABE0__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016ABE0()
{
    tCallback* callback = &UnknownCallback8;
    if (callback->Unknown0 && callback->Func) {
        callback->Func(this, callback);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AC18__11cFE3DObjectii);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AC18(int a, int b)
{
    UnknownCallback0.Unknown0 = a;
    UnknownCallback0.Func = reinterpret_cast<tCallbackFunc>(b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AC28__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AC28()
{
    if (UnknownCallback0.Unknown0 && UnknownCallback0.Func) {
        UnknownCallback0.Func(this, &UnknownCallback0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016AC58__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016AC58()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", _$_11cFE3DObject);
#ifdef SKIP_ASM
cFE3DObject::~cFE3DObject()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168A48", func_0016ACC0__FPv);
#ifdef SKIP_ASM
void func_0016ACC0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
