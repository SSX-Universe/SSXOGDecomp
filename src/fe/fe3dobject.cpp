// The front end's 3D objects (fe/fe3dscreen.h: cFE3DObject, cFE3DModelView) and a cursor list. Evidence:
// "3DObj"/"objlink" allocations, vtables 0x2B0290/0x2B02F0. Role of SSX Tricky's fe/fe3danim and fe3dcharacter;
// only trivial accessors pair.
#include "common.h"
#ifdef SKIP_ASM
#include "bxassert.h"
#include "fe/fe3dscreen.h"
#include "render/graphicsman.h"
#include "object/instanceid.h"
#include "object/counternode.h"
#include "realmem.h"
#include "render/2drender.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "world/coursedata.h"
class cCourseData;
extern cCourseData gCourseData;
#include "object/animobject.h"
tInstanceRecord* findCourseInstance(cCourseData* table, tInstanceId id);
extern "C" void playNextAnim(cFE3DObject* object);
// The model record of the instance the object was made from (descriptive names).
static inline tMdrModelFile* modelOf(cFE3DObject* object)
{
    return gCourseData.Models[object->Instance->ModelIndex].Model;
}
// Descriptive name: gives the object its instance's matrix times the frame's. A macro: as an inline function its
// parameters get registers of their own, which retail does not have.
#define POSE_OBJECT(object, frame) \
    ASSERT((reinterpret_cast<int>((object)->Instance) & 0xF) == 0); \
    (object)->Matrix = reinterpret_cast<const tDrawMatrix&>(static_cast<const t4Matrix&>((object)->Instance->m_fmTransform * reinterpret_cast<const t4Matrix&>((frame).FrameMatrix)));
static inline t4Vector positionRow(const tDrawMatrix& m)
{
    return t4Vector(m.M[3][0], m.M[3][1], m.M[3][2], m.M[3][3]);
}
#endif

INCLUDE_ASM("fe/fe3dobject", setColour__9c2DRenderfff);
#ifdef SKIP_ASM
void c2DRender::setColour(float r, float g, float b)
{
    ASSERT(r <= 1.0f && g <= 1.0f && b <= 1.0f);
    Colour.A = 1.0f;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

INCLUDE_ASM("fe/fe3dobject", __11cFE3DObject);
#ifdef SKIP_ASM
// Shown, white, at its own size, with no animation and no callbacks.
cFE3DObject::cFE3DObject()
    : BoundsMax(0.0f, 0.0f, 0.0f, 0.0f), BoundsMin(0.0f, 0.0f, 0.0f, 0.0f)
{
    Colour.set(1.0f, 1.0f, 1.0f, 1.0f);
    GainFocusCallback.Target = 0;
    GainFocusCallback.Func = 0;
    LoseFocusCallback.Target = 0;
    LoseFocusCallback.Func = 0;
    ThirdCallback.Target = 0;
    ThirdCallback.Func = 0;
    Children.init();
    UnknownD8 = 0;
    UnknownD4 = 0;
    UnknownE8 = 0;
    UnknownE4 = 0;
    UnknownE0 = 0;
    UnknownDC = 0;
    Down = 0;
    Up = 0;
    Right = 0;
    Left = 0;
    SelectFlags = 0;
    Flags = kObject_Shown;
    HasColour = 0;
    NumQueued = 0;
    Alpha = 1.0f;
    AnimSpeed = 1.0f;
    ScaleZ = 1.0f;
    ScaleY = 1.0f;
    ScaleX = 1.0f;
    AnimTime = 1.0f;
    AnimFrame = gApplication.TimerTick;
    PlayFlags = 0;
    StartedQueued = 0;
    UnknownEC = 0;
    Unknown108 = 0;
    NumSwapInstances = 0;
    SwapIndex = 0;
    AcceptsAnims = 1;
    Unknown110 = OffsetX = OffsetY = 0.0f;
    MaxSwapInstances = 10;
    reset();
}
#endif

INCLUDE_ASM("fe/fe3dobject", draw__11cFE3DObject);
#ifdef SKIP_ASM
// Draws the object if it is to be drawn.
void cFE3DObject::draw()
{
    if (DrawEnabled) {
        onDraw();
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", pushScreenView__Fv);
#ifdef SKIP_ASM
// Pushes the matrix, sets up a flat view of the whole screen and makes the matrix the view's.
void pushScreenView()
{
    float width = gPS2GraphicsMan.FrameWidth;
    float height = gPS2GraphicsMan.FrameHeight;
    gGraphicsMan.pushMatrix();
    gGraphicsMan.SetViewportWindow(0.0f, 0.0f, width, height);
    gGraphicsMan.setOrtho(-width * 0.5f, -height * 0.5f, width, height, 0.0f, 100000.0f);
    gGraphicsMan.CurrentView->identity();
    gPS2GraphicsMan.setView(*gGraphicsMan.CurrentView);
    gShapeRenderer.Depth = 0.01f;
}
#endif

INCLUDE_ASM("fe/fe3dobject", popScreenView__Fv);
#ifdef SKIP_ASM
void popScreenView()
{
    gGraphicsMan.popMatrix();
}
#endif

INCLUDE_ASM("fe/fe3dobject", reset__11cFE3DObject);
#ifdef SKIP_ASM
// Without the focus and not drawn.
void cFE3DObject::reset()
{
    Focused = 0;
    Unknown40 = 0;
    DrawEnabled = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", addInstance__11cFE3DObjectii);
#ifdef SKIP_ASM
// Adds an instance of the world to the object's children, under a number; returns 1 if there is none.
int cFE3DObject::addInstance(int id, int value)
{
    tInstanceId ref;
    ref.Section = id >> 8;
    ref.Index = id & 0xFF;
    tInstanceRecord* inst = findCourseInstance(&gCourseData, ref);
    if (inst) {
        if (!Children.Owner) {
            Children.Owner = this;
        }
        Children.addNode(inst, value);
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", findInstance__11cFE3DObjecti);
#ifdef SKIP_ASM
// An instance of the world by its number: the section above the low byte.
tInstanceRecord* cFE3DObject::findInstance(int id)
{
    tInstanceId ref;
    ref.Section = id >> 8;
    ref.Index = id & 0xFF;
    return findCourseInstance(&gCourseData, ref);
}
#endif

INCLUDE_ASM("fe/fe3dobject", playRange__11cFE3DObjectfff);
#ifdef SKIP_ASM
// Poses the model for a part of its animation: from `start` to `end` (the whole for -1).
void cFE3DObject::playRange(float start, float end, float speed)
{
    tMdrModelFile* model = modelOf(this);
    if (model->AnimLength != 0.0f) {
        AnimSpeed = speed;
        AnimStart = start;
        AnimTime = start;
        AnimFrame = 0.0f;
        if (end == -1.0f) {
            AnimEnd = model->AnimLength - 0.01f;
        } else {
            AnimEnd = end;
        }
        cMeshAnimFrame frame(model->Meshes[0]->getAnim(), AnimTime);
        POSE_OBJECT(this, frame);
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", advanceAnim__11cFE3DObjectf);
#ifdef SKIP_ASM
// Moves the animation on by `step`, then stops, loops, turns back or starts the next one.
void cFE3DObject::advanceAnim(float step)
{
    tMdrModelFile* model = modelOf(this);
    if (model->AnimLength > 0.0f) {
        if (!PlayFlags) {
            playNextAnim(this);
        }
        int flags = PlayFlags;
        if (flags & kPlay_Stopped) {
            playNextAnim(this);
            return;
        } else if (flags & kPlay_Paused) {
            AnimFrame = gApplication.TimerTick;
        } else if (flags & kPlay_LoopForward) {
            AnimTime += step;
            if (AnimEnd <= AnimTime) {
                do {
                    AnimTime = AnimStart;
                    if (NumQueued) {
                        playNextAnim(this);
                    }
                } while (AnimTime >= AnimEnd);
            }
        } else if (flags & kPlay_LoopBackward) {
            float time = AnimTime - step;
            AnimTime = time;
            if (time < AnimStart) {
                AnimTime = time + AnimEnd;
                if (NumQueued) {
                    playNextAnim(this);
                }
            }
        } else if (flags & kPlay_PingPong) {
            if (flags & kPlay_Forward) {
                AnimTime += step;
                if (AnimTime >= AnimEnd) {
                    if (NumQueued) {
                        AnimTime = AnimStart;
                        playNextAnim(this);
                    } else {
                        AnimTime = AnimEnd;
                        PlayFlags = kPlay_PingPong | kPlay_Backward;
                    }
                }
            } else {
                AnimTime -= step;
                if (AnimTime <= AnimStart) {
                    AnimTime = AnimStart;
                    if (NumQueued) {
                        playNextAnim(this);
                    } else {
                        ASSERT(this);
                    }
                }
            }
        } else if (flags & kPlay_Forward) {
            AnimTime += step;
            if (AnimTime >= AnimEnd) {
                if (NumQueued) {
                    AnimTime = AnimStart;
                    playNextAnim(this);
                } else {
                    AnimTime = AnimEnd;
                    PlayFlags = kPlay_Stopped;
                }
            }
        } else if (flags & kPlay_Backward) {
            AnimTime -= step;
            if (AnimTime <= AnimStart) {
                if (NumQueued) {
                    AnimTime = AnimStart;
                    playNextAnim(this);
                } else {
                    AnimTime = AnimStart;
                    PlayFlags = kPlay_Stopped;
                }
            }
        }
    }
    int done;
    done = 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", queueAnim__11cFE3DObjectiii);
#ifdef SKIP_ASM
// Starts an animation of the object's model, or queues it behind the one playing (20 at most). type is a tQueueAnim.
int cFE3DObject::queueAnim(int id, int speed, int type)
{
    if (!AcceptsAnims
        || modelOf(this)->AnimLength == 0.0f) {
        return 0;
    }
    int flags;
    switch (type) {
    case kQueueAnim_Stopped:
        flags = kPlay_Stopped;
        break;
    case kQueueAnim_Backward:
        flags = kPlay_Backward;
        break;
    case kQueueAnim_LoopForward:
        flags = kPlay_LoopForward | kPlay_Forward;
        break;
    case kQueueAnim_LoopBackward:
        flags = kPlay_LoopBackward | kPlay_Backward;
        break;
    case kQueueAnim_PingPongForward:
        flags = kPlay_PingPong | kPlay_Forward;
        break;
    case kQueueAnim_PingPongBackward:
        flags = kPlay_PingPong | kPlay_Backward;
        break;
    default: // kQueueAnim_Forward
        flags = kPlay_Forward;
        break;
    }
    if (!PlayFlags) {
        Instance = findInstance(id);
        playRange(0.0f, -1.0f, speed);
        PlayFlags = flags;
        AnimFrame = gApplication.TimerTick;
        return 1;
    } else {
        if (++NumQueued >= 0x15) {
            NumQueued = 0x14;
            return 0;
        }
        AnimQueue[NumQueued - 1].Id = id;
        AnimQueue[NumQueued - 1].Speed = speed;
        AnimQueue[NumQueued - 1].PlayFlags = flags;
        return 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", clearAnimQueue__11cFE3DObject);
#ifdef SKIP_ASM
// Forgets the animations waiting.
void cFE3DObject::clearAnimQueue()
{
    int value = -1;
    for (int i = 19; i >= 0; i--) {
        AnimQueue[i].Id = value;
    }
    NumQueued = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", playNextAnim);
#ifdef SKIP_ASM
// Starts the next of the queued animations.
extern "C" void playNextAnim(cFE3DObject* object)
{
    if (object->NumQueued) {
        object->Instance = object->findInstance(object->AnimQueue[0].Id);
        object->playRange(0.0f, -1.0f, object->AnimQueue[0].Speed);
        int flags = object->AnimQueue[0].PlayFlags;
        object->PlayFlags = flags;
        if (flags & kPlay_Forward) {
            object->AnimTime = 1.0f;
        } else if (flags & kPlay_Backward) {
            object->AnimTime = object->AnimEnd;
        }
        object->StartedQueued = 1;
        for (int i = 0; i < object->NumQueued; i++) {
            object->AnimQueue[i] = object->AnimQueue[i + 1];
        }
        if (--object->NumQueued != 0) {
            return;
        }
    }
    object->AcceptsAnims = 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", render__11cFE3DObjectPC10tLightMats);
#ifdef SKIP_ASM
// Draws the object under the lights given, its own colour in place of the ambient one when it has one.
void cFE3DObject::render(const tLightMats* source)
{
    if (Flags & kObject_Shown) {
        tLightMats lights;
        lights.Matrix0 = source->Matrix0;
        lights.Matrix1 = source->Matrix1;
        if (HasColour) {
            float red = Colour.R;
            float green = Colour.G;
            float blue = Colour.B;
            float alpha = Colour.A;
            lights.Matrix1.Rows[3].Vector.X = red;
            lights.Matrix1.Rows[3].Vector.Y = green;
            lights.Matrix1.Rows[3].Vector.Z = blue;
            lights.Matrix1.Rows[3].Vector.W = alpha;
        }
        lights.Matrix1.Rows[3].Vector.W *= Alpha;
        if (Flags & kObject_Dimmed) {
            lights.Matrix1.Rows[3].Vector.W *= 0.35f;
        }
        if (NumSwapInstances) {
            nextSwapInstance();
            renderInstance(&gCourseData, reinterpret_cast<tInstanceRecord*>(&SwapInstances[SwapIndex]),
                          reinterpret_cast<const t4Matrix*>(&Matrix), &lights);
        } else {
            renderInstance(&gCourseData,
                          reinterpret_cast<tInstanceRecord*>(&Instance->Id),
                          reinterpret_cast<const t4Matrix*>(&Matrix), &lights);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", isAnimFinished__11cFE3DObject);
#ifdef SKIP_ASM
// Whether the animation has stopped and none is waiting.
int cFE3DObject::isAnimFinished()
{
    if (PlayFlags & kPlay_Stopped) {
        if (NumQueued == 0) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", func_00169738__9cFE3DList);
#ifdef SKIP_ASM
// Always 0; nothing calls it.
int cFE3DList::func_00169738()
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", addSwapInstance__11cFE3DObjecti);
#ifdef SKIP_ASM
// Adds an instance that is drawn by turns in place of the object's own.
int cFE3DObject::addSwapInstance(int id)
{
    if (NumSwapInstances < MaxSwapInstances) {
        SwapInstances[NumSwapInstances].Section = id >> 8;
        SwapInstances[NumSwapInstances].Index = id & 0xFF;
        NumSwapInstances++;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", nextSwapInstance__11cFE3DObject);
#ifdef SKIP_ASM
// The next of the instances that are drawn by turns.
void cFE3DObject::nextSwapInstance()
{
    if (NumSwapInstances) {
        if (++SwapIndex >= NumSwapInstances) {
            SwapIndex = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", init__9cFE3DLink);
#ifdef SKIP_ASM
// Empty: the node has nothing to set up.
void cFE3DLink::init()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", purge__9cFE3DLink);
#ifdef SKIP_ASM
void cFE3DLink::purge()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", init__9cFE3DList);
#ifdef SKIP_ASM
// Empties the list without freeing anything.
cFE3DList* cFE3DList::init()
{
    Tail = 0;
    IsEmpty = 1;
    Head = 0;
    Owner = 0;
    return this;
}
#endif

INCLUDE_ASM("fe/fe3dobject", _$_9cFE3DList);
#ifdef SKIP_ASM
cFE3DList::~cFE3DList()
{
    remAll();
}
#endif

INCLUDE_ASM("fe/fe3dobject", addNode__9cFE3DListP15tInstanceRecordi);
#ifdef SKIP_ASM
// Adds a node holding a new object for the instance.
void cFE3DList::addNode(tInstanceRecord* inst, int value)
{
    Current = new ("objlink", 0x80000010) cFE3DLink;
    Current->Object = new ("3DObj", 0x80000010) cFE3DObject;
    Current->Object->Instance = inst;
    Current->Next = 0;
    Current->Previous = 0;
    ASSERT((reinterpret_cast<int>(inst) & 0xF) == 0);
    Current->Object->Matrix = *reinterpret_cast<const tDrawMatrix*>(inst);
    Current->Object->Id = value;
    Current->init();
    cFE3DObject* object = Current->Object;
    object->List = this;
    tMdrModelFile* model = modelOf(object);
    if (model->AnimLength != 0.0f) {
        cMeshAnimFrame frame(model->Meshes[0]->getAnim(), object->AnimTime);
        POSE_OBJECT(Current->Object, frame);
    } else {
        ASSERT((reinterpret_cast<int>(object->Instance) & 0xF) == 0);
        object->Matrix = *reinterpret_cast<const tDrawMatrix*>(object->Instance);
    }
    if (!Head && !Tail) {
        Tail = Current;
        Head = Current;
        Current->Next = Current->Previous = 0;
    } else {
        Tail->Next = Current;
        Current->Next = 0;
        Current->Previous = Tail;
        Tail = Current;
    }
    IsEmpty = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", add__9cFE3DListi);
#ifdef SKIP_ASM
// Adds an instance of the world to the list, under the number given; the high byte tells copies apart.
int cFE3DList::add(int id)
{
    tInstanceId ref;
    ref.Section = (id & 0xFFFFFFF) >> 8;
    ref.Index = id & 0xFF;
    tInstanceRecord* inst = findCourseInstance(&gCourseData, ref);
    if (!inst) {
        return 1;
    }
    addNode(inst, id);
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", remAll__9cFE3DList);
#ifdef SKIP_ASM
// Empties the list: deletes each node with the object it holds.
void cFE3DList::remAll()
{
    while (Head) {
        Current = Head;
        Head = Current->Next;
        Tail->Previous = 0;
        if (Current) {
            Current->purge();
            cFE3DObject* object = Current->Object;
            if (object) {
                delete object;
            }
            delete Current;
        }
    }
    Current = 0;
    IsEmpty = 1;
    Tail = 0;
    Head = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", toHead__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::toHead()
{
    Current = Head;
}
#endif

INCLUDE_ASM("fe/fe3dobject", toTail__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::toTail()
{
    Current = Tail;
}
#endif

INCLUDE_ASM("fe/fe3dobject", toNext__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::toNext()
{
    if (Current) {
        Current = Current->Next;
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", toPrev__9cFE3DList);
#ifdef SKIP_ASM
void cFE3DList::toPrev()
{
    if (Current) {
        Current = Current->Previous;
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", isAtTail__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::isAtTail()
{
    return Current == Tail;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isAtHead__9cFE3DList);
#ifdef SKIP_ASM
int cFE3DList::isAtHead()
{
    return Current == Head;
}
#endif

INCLUDE_ASM("fe/fe3dobject", find__9cFE3DListi);
#ifdef SKIP_ASM
// The node of an object by its number; the list's current one from then on.
cFE3DLink* cFE3DList::find(int id)
{
    toHead();
    while (Current) {
        if (id == Current->Object->Id) {
            return Current;
        }
        toNext();
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", findSelected__9cFE3DList);
#ifdef SKIP_ASM
// The first node a cursor is on.
cFE3DLink* cFE3DList::findSelected()
{
    toHead();
    while (Current) {
        if (Current->Object->SelectFlags & 1) {
            return Current;
        }
        toNext();
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", setCursor__9cFE3DListii);
#ifdef SKIP_ASM
// Puts one of the three cursors on an object.
void cFE3DList::setCursor(int id, int list)
{
    cFE3DLink* node = find(id);
    Selected[list] = node;
    if (node) {
        node->Object->SelectFlags |= 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", renderObjectList);
#ifdef SKIP_ASM
// Draws every object of the list, each in its own layer.
extern "C" void renderObjectList(cFE3DList* list, const tLightMats* lights)
{
    list->toHead();
    while (list->Current) {
        int layer = gGraphicsMan.getDrawLayer();
        gGraphicsMan.SetDrawLayer(list->Current->Layer);
        list->Current->Object->render(lights);
        gGraphicsMan.SetDrawLayer(layer);
        list->toNext();
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", updateAnims__9cFE3DList);
#ifdef SKIP_ASM
// Moves the animation of every object on.
void cFE3DList::updateAnims()
{
    float time = gApplication.TimerTick;
    toHead();
    while (Current) {
        Current->Object->advanceAnim(0.1f);
        Current->Object->AnimFrame = time;
        toNext();
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", poseAll__9cFE3DList);
#ifdef SKIP_ASM
// Poses every object of the list at its animation's time.
// 99%: the matrix copies use other registers
void cFE3DList::poseAll()
{
    toHead();
    while (Current) {
        tMdrModelFile* model = modelOf(Current->Object);
        if (model->AnimLength != 0.0f) {
            cMeshAnimFrame frame(model->Meshes[0]->getAnim(), Current->Object->AnimTime);
            t4Matrix pose = reinterpret_cast<const t4Matrix&>(frame.FrameMatrix);
            ASSERT((reinterpret_cast<int>(Current->Object->Instance) & 0xF) == 0);
            t4Matrix instance = Current->Object->Instance->m_fmTransform;
            t4Matrix result = instance * pose;
            Current->Object->Matrix = reinterpret_cast<const tDrawMatrix&>(result);
            cFE3DObject* object = Current->Object;
            object->Matrix.M[3][2] += object->OffsetX;
            object->Matrix.M[3][1] += object->OffsetY;
        }
        toNext();
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", __14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DModelView::cFE3DModelView()
{
    NumEntries = 0;
    remAllEntries();
}
#endif

INCLUDE_ASM("fe/fe3dobject", _$_14cFE3DModelView);
#ifdef SKIP_ASM
cFE3DModelView::~cFE3DModelView()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", addEntry__14cFE3DModelViewP11cFE3DObject);
#ifdef SKIP_ASM
// Adds an object at the first free place.
void cFE3DModelView::addEntry(cFE3DObject* object)
{
    ASSERT(NumEntries < 16);
    for (int i = 0; i < 16; i++) {
        if (!Entries[i]) {
            Entries[i] = object;
            NumEntries++;
            return;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", remEntry__14cFE3DModelViewP11cFE3DObject);
#ifdef SKIP_ASM
// Takes an object out.
void cFE3DModelView::remEntry(cFE3DObject* object)
{
    for (int i = 0; i < 16; i++) {
        if (Entries[i] == object) {
            int count = NumEntries;
            Entries[i] = 0;
            NumEntries = count - 1;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", remAllEntries__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::remAllEntries()
{
    NumEntries = 0;
    MEM_fill(Entries, 0, sizeof(Entries));
}
#endif

INCLUDE_ASM("fe/fe3dobject", update__14cFE3DModelView);
#ifdef SKIP_ASM
// Updates its entries.
void cFE3DModelView::update()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = Entries[i];
        if (object) {
            object->update();
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", getFocusedEntry__14cFE3DModelView);
#ifdef SKIP_ASM
// The object that has the focus, 0 for none.
cFE3DObject* cFE3DModelView::getFocusedEntry()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = Entries[i];
        if (object && object->Focused) {
            return object;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getFocusedIndex__14cFE3DModelView);
#ifdef SKIP_ASM
// The number of the entry with the focus, -1 for none.
int cFE3DModelView::getFocusedIndex()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = Entries[i];
        if (object && object->Focused) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", inputEntries__14cFE3DModelViewi);
#ifdef SKIP_ASM
// Gives the input to every object; returns whether one took it.
int cFE3DModelView::inputEntries(int buttons)
{
    int any = 0;
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = Entries[i];
        if (object && object->input(buttons)) {
            any = 1;
        }
    }
    return any;
}
#endif

INCLUDE_ASM("fe/fe3dobject", input__14cFE3DModelViewi);
#ifdef SKIP_ASM
// Gives the buttons to its entries while it has the focus itself.
int cFE3DModelView::input(int buttons)
{
    if (Focused) {
        inputEntries(buttons);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", draw__14cFE3DModelView);
#ifdef SKIP_ASM
// Draws its entries twice: once through the vtable, once by name, which is the same function here.
void cFE3DModelView::draw()
{
    if (DrawEnabled) {
        onDraw();
        cFE3DModelView::onDraw();
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", onDraw__14cFE3DModelView);
#ifdef SKIP_ASM
void cFE3DModelView::onDraw()
{
    for (int i = 0; i < 16; i++) {
        cFE3DObject* object = Entries[i];
        if (object) {
            object->draw();
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", reset__14cFE3DModelView);
#ifdef SKIP_ASM
// Without the focus, not drawn and with no entries.
void cFE3DModelView::reset()
{
    cFE3DObject::reset();
    remAllEntries();
}
#endif

INCLUDE_ASM("fe/fe3dobject", setDrawLayer__11cFE3DObjecti);
#ifdef SKIP_ASM
void cFE3DObject::setDrawLayer(int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("fe/fe3dobject", ObjectSetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
void cGraphicsMan::ObjectSetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("fe/fe3dobject", _$_14cMeshAnimFrame);
#ifdef SKIP_ASM
cMeshAnimFrame::~cMeshAnimFrame()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", func_0016A578__14cFE3DModelView);
#ifdef SKIP_ASM
// Empty: the last slot of the vtable.
void cFE3DModelView::func_0016A578()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", getNumEntries__14cFE3DModelView);
#ifdef SKIP_ASM
int cFE3DModelView::getNumEntries()
{
    return NumEntries;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getEntry__14cFE3DModelViewi);
#ifdef SKIP_ASM
cFE3DObject* cFE3DModelView::getEntry(int index)
{
    ASSERT(index < NumEntries);
    return Entries[index];
}
#endif

INCLUDE_ASM("fe/fe3dobject", _$_9cFE3DLink);
#ifdef SKIP_ASM
cFE3DLink::~cFE3DLink()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", setAnimTime__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::setAnimTime(float value)
{
    AnimTime = value;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getAnimEnd__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::getAnimEnd()
{
    return AnimEnd;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getAnimStart__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::getAnimStart()
{
    return AnimStart;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getAnimTime__11cFE3DObject);
#ifdef SKIP_ASM
float cFE3DObject::getAnimTime()
{
    return AnimTime;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isAnimating__11cFE3DObject);
#ifdef SKIP_ASM
// Whether it is not stopped; it may be paused.
int cFE3DObject::isAnimating()
{
    return (PlayFlags & kPlay_Stopped) ^ 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", loopBackward__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::loopBackward()
{
    PlayFlags = kPlay_LoopBackward | kPlay_Backward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", loopForward__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::loopForward()
{
    PlayFlags = kPlay_LoopForward | kPlay_Forward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", playBackward__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::playBackward()
{
    PlayFlags = kPlay_Backward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", playForward__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::playForward()
{
    PlayFlags = kPlay_Forward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", pauseAnim__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::pauseAnim()
{
    PlayFlags = kPlay_Paused;
}
#endif

INCLUDE_ASM("fe/fe3dobject", stopAnim__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::stopAnim()
{
    PlayFlags = kPlay_Stopped;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isPingPong__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isPingPong()
{
    return PlayFlags & kPlay_PingPong;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isLoopingBackward__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isLoopingBackward()
{
    return PlayFlags & kPlay_LoopBackward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isLoopingForward__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isLoopingForward()
{
    return PlayFlags & kPlay_LoopForward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isPlayingBackward__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isPlayingBackward()
{
    return PlayFlags & kPlay_Backward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isPlayingForward__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isPlayingForward()
{
    return PlayFlags & kPlay_Forward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isAnimPaused__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isAnimPaused()
{
    return PlayFlags & kPlay_Paused;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isAnimStopped__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isAnimStopped()
{
    return PlayFlags & kPlay_Stopped;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getPingPongBackwardFlags__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::getPingPongBackwardFlags()
{
    return kPlay_PingPong | kPlay_Backward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getPingPongForwardFlags__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::getPingPongForwardFlags()
{
    return kPlay_PingPong | kPlay_Forward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getLoopBackwardFlags__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::getLoopBackwardFlags()
{
    return kPlay_LoopBackward | kPlay_Backward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getLoopForwardFlags__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::getLoopForwardFlags()
{
    return kPlay_LoopForward | kPlay_Forward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getPlayBackwardFlags__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::getPlayBackwardFlags()
{
    return kPlay_Backward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getPlayForwardFlags__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::getPlayForwardFlags()
{
    return kPlay_Forward;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getPauseFlags__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::getPauseFlags()
{
    return kPlay_Paused;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getStopFlags__11cFE3DObject);
#ifdef SKIP_ASM
// What PlayFlags is when stopped; the ones above are for the other ways to play.
int cFE3DObject::getStopFlags()
{
    return kPlay_Stopped;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isSelected__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isSelected()
{
    return SelectFlags & 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", deselect__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::deselect()
{
    SelectFlags &= ~1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", select__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::select()
{
    SelectFlags |= 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", clearColour__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::clearColour()
{
    HasColour = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", setColour__11cFE3DObjectRC11tFE3DColour);
#ifdef SKIP_ASM
// Its own colour, in place of the one of the instance; 1 is 128 for the hardware.
void cFE3DObject::setColour(const tFE3DColour& colour)
{
    Colour = colour;
    HasColour = 1;
    Colour.scale(128.0f);
}
#endif

INCLUDE_ASM("fe/fe3dobject", setAlpha__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::setAlpha(float value)
{
    Alpha = value;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isDisabled__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isDisabled()
{
    return Flags & kObject_Disabled;
}
#endif

INCLUDE_ASM("fe/fe3dobject", enable__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::enable()
{
    Flags &= ~kObject_Disabled;
}
#endif

INCLUDE_ASM("fe/fe3dobject", disable__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::disable()
{
    Flags |= kObject_Disabled;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isDimmed__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isDimmed()
{
    return Flags & kObject_Dimmed;
}
#endif

INCLUDE_ASM("fe/fe3dobject", undim__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::undim()
{
    Flags &= ~kObject_Dimmed;
}
#endif

INCLUDE_ASM("fe/fe3dobject", dim__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::dim()
{
    Flags |= kObject_Dimmed;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isShown__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isShown()
{
    return Flags & kObject_Shown;
}
#endif

INCLUDE_ASM("fe/fe3dobject", hide__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::hide()
{
    Flags &= ~kObject_Shown;
}
#endif

INCLUDE_ASM("fe/fe3dobject", show__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::show()
{
    Flags |= kObject_Shown;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getFlags__11cFE3DObject);
#ifdef SKIP_ASM
// The flags, tObjectFlags.
int cFE3DObject::getFlags()
{
    return Flags;
}
#endif

INCLUDE_ASM("fe/fe3dobject", clearFlags__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::clearFlags()
{
    Flags = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getPosition__11cFE3DObject);
#ifdef SKIP_ASM
// The object's position: its matrix's last row.
t3Vector cFE3DObject::getPosition()
{
    return t3Vector(positionRow(Matrix).Vector.X, positionRow(Matrix).Vector.Y,
                    positionRow(Matrix).Vector.Z);
}
#endif

INCLUDE_ASM("fe/fe3dobject", func_0016A8E8__11cFE3DObjectiif);
#ifdef SKIP_ASM
// Nothing calls it, and nothing reads what it sets.
void cFE3DObject::func_0016A8E8(int value, int value2, float time)
{
    Unknown108 = value;
    Unknown10C = value2;
    Unknown110 = time;
}
#endif

INCLUDE_ASM("fe/fe3dobject", setScale__11cFE3DObjectf);
#ifdef SKIP_ASM
void cFE3DObject::setScale(float scale)
{
    ScaleZ = scale;
    ScaleY = scale;
    ScaleX = scale;
}
#endif

INCLUDE_ASM("fe/fe3dobject", setNeighbours__11cFE3DObjectiiiiiiiiii);
#ifdef SKIP_ASM
// Where the cursor goes from here: left, right, up and down. The other six are kept, but not used.
void cFE3DObject::setNeighbours(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    HasNeighbours = 1;
    Left = a;
    Right = b;
    Up = c;
    Down = d;
    UnknownDC = e;
    UnknownE0 = f;
    UnknownE4 = g;
    UnknownE8 = h;
    UnknownD4 = i;
    UnknownD8 = j;
    ASSERT(this);
}
#endif

INCLUDE_ASM("fe/fe3dobject", enableDraw__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::enableDraw()
{
    DrawEnabled = 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", disableDraw__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::disableDraw()
{
    DrawEnabled = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", isDrawEnabled__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::isDrawEnabled()
{
    return DrawEnabled;
}
#endif

INCLUDE_ASM("fe/fe3dobject", func_0016A968__11cFE3DObject);
#ifdef SKIP_ASM
// Empty: the last slot of the vtable.
void cFE3DObject::func_0016A968()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", func_0016A970__11cFE3DObject);
#ifdef SKIP_ASM
// These three belong to a flag that nothing uses.
void cFE3DObject::func_0016A970()
{
    Unknown40 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dobject", func_0016A980__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::func_0016A980()
{
    Unknown40 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", func_0016A988__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::func_0016A988()
{
    return Unknown40;
}
#endif

INCLUDE_ASM("fe/fe3dobject", onDraw__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::onDraw()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", setBoundsMin__11cFE3DObjectRC6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::setBoundsMin(const t4vect& value)
{
    BoundsMin.copyQuad(value);
}
#endif

INCLUDE_ASM("fe/fe3dobject", setBoundsMax__11cFE3DObjectRC6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::setBoundsMax(const t4vect& value)
{
    BoundsMax.copyQuad(value);
}
#endif

INCLUDE_ASM("fe/fe3dobject", getBoundsMin__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::getBoundsMin(t4vect& value)
{
    value.copyQuad(BoundsMin);
}
#endif

INCLUDE_ASM("fe/fe3dobject", getBoundsMax__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
void cFE3DObject::getBoundsMax(t4vect& value)
{
    value.copyQuad(BoundsMax);
}
#endif

INCLUDE_ASM("fe/fe3dobject", getBoundsSize__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
// The size of the box around it.
void cFE3DObject::getBoundsSize(t4vect& out)
{
    out = BoundsMax - BoundsMin;
}
#endif

INCLUDE_ASM("fe/fe3dobject", getBoundsCentre__11cFE3DObjectR6t4vect);
#ifdef SKIP_ASM
// The middle of the box around it.
void cFE3DObject::getBoundsCentre(t4vect& out)
{
    out = (BoundsMax + BoundsMin) / 2.0f;
}
#endif

INCLUDE_ASM("fe/fe3dobject", input__11cFE3DObjecti);
#ifdef SKIP_ASM
// Hands the buttons to onInput while it has the focus.
int cFE3DObject::input(int buttons)
{
    if (Focused) {
        return onInput(buttons);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", onInput__11cFE3DObjecti);
#ifdef SKIP_ASM
int cFE3DObject::onInput(int buttons)
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", onLoseFocus__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::onLoseFocus()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", onGainFocus__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::onGainFocus()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", loseFocus__11cFE3DObject);
#ifdef SKIP_ASM
// Takes the focus from the object, and tells who asked to know.
void cFE3DObject::loseFocus()
{
    ASSERT(Focused);
    Focused = 0;
    LoseFocusCallback.call(this);
    onLoseFocus();
}
#endif

INCLUDE_ASM("fe/fe3dobject", gainFocus__11cFE3DObject);
#ifdef SKIP_ASM
// Gives the object the focus, and tells who asked to know.
void cFE3DObject::gainFocus()
{
    ASSERT(!Focused);
    Focused = 1;
    if (GainFocusCallback.Target && GainFocusCallback.Func) {
        GainFocusCallback.Func(this, &GainFocusCallback);
    }
    onGainFocus();
}
#endif

INCLUDE_ASM("fe/fe3dobject", hasFocus__11cFE3DObject);
#ifdef SKIP_ASM
int cFE3DObject::hasFocus()
{
    return Focused;
}
#endif

INCLUDE_ASM("fe/fe3dobject", clearFocus__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::clearFocus()
{
    Focused = 0;
}
#endif

INCLUDE_ASM("fe/fe3dobject", setThirdCallback__11cFE3DObjectiPFP11cFE3DObjectPQ211cFE3DObject9tCallback_v);
#ifdef SKIP_ASM
// The third callback, which nothing uses.
void cFE3DObject::setThirdCallback(int target, tCallbackFunc func)
{
    ThirdCallback.Target = target;
    ThirdCallback.Func = func;
}
#endif

INCLUDE_ASM("fe/fe3dobject", callThirdCallback__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::callThirdCallback()
{
    tCallback* callback = &ThirdCallback;
    if (callback->Target && callback->Func) {
        callback->Func(this, callback);
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", setLoseFocusCallback__11cFE3DObjectiPFP11cFE3DObjectPQ211cFE3DObject9tCallback_v);
#ifdef SKIP_ASM
// What to call when the object loses the focus: func(object, callback), with target in the callback.
void cFE3DObject::setLoseFocusCallback(int target, tCallbackFunc func)
{
    LoseFocusCallback.Target = target;
    LoseFocusCallback.Func = func;
}
#endif

INCLUDE_ASM("fe/fe3dobject", callLoseFocusCallback__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::callLoseFocusCallback()
{
    tCallback* callback = &LoseFocusCallback;
    if (callback->Target && callback->Func) {
        callback->Func(this, callback);
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", setGainFocusCallback__11cFE3DObjectiPFP11cFE3DObjectPQ211cFE3DObject9tCallback_v);
#ifdef SKIP_ASM
void cFE3DObject::setGainFocusCallback(int target, tCallbackFunc func)
{
    GainFocusCallback.Target = target;
    GainFocusCallback.Func = func;
}
#endif

INCLUDE_ASM("fe/fe3dobject", callGainFocusCallback__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::callGainFocusCallback()
{
    if (GainFocusCallback.Target && GainFocusCallback.Func) {
        GainFocusCallback.Func(this, &GainFocusCallback);
    }
}
#endif

INCLUDE_ASM("fe/fe3dobject", update__11cFE3DObject);
#ifdef SKIP_ASM
void cFE3DObject::update()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", _$_11cFE3DObject);
#ifdef SKIP_ASM
cFE3DObject::~cFE3DObject()
{
}
#endif

INCLUDE_ASM("fe/fe3dobject", objectFreeBlock__FPv);
#ifdef SKIP_ASM
// Frees a block to the pool it came from.
void objectFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
