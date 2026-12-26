// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "aiworld.h"
#endif
#include "world/coursedata.h"
#include "ai/aiworld.h"
#include "bx/appman.h"
#include "math/eamath.h"
#include "object/counternode.h"
#ifdef SKIP_ASM
#include "main/game.h"
#include "ai/ai.h"
#endif
#include "intersect/aifwddiff.h"

// Descriptive name: a model of the course.
struct tWorldModelView {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Flags;
};

// Descriptive name: an entry of the course's table of models (object/railmannode).
struct tWorldModelEntry {
    /* 0x0 */ tWorldModelView* Model;
    /* 0x4 */ int Unknown4;
};

void startGroupInstances(cCourseData* table, tPS2TGroup* group);
void deactivateGroup(cCourseData* table, tPS2TGroup* group);
char* getSharedShot(char* camera);

static inline cBoarder* getRider(int i)
{
    return gApplication.getGame()->AI->Boarders[i];
}

// Descriptive name.
static inline int getMin(const int& a, const int& b)
{
    return a < b ? a : b;
}

// Descriptive name.
static inline int getMax(const int& a, const int& b)
{
    return a < b ? b : a;
}

INCLUDE_ASM("ai/aiworld", initWorld__FP8cAIWorld);
#ifdef SKIP_ASM
void initWorld(cAIWorld* world)
{
    world->clear();
}
#endif

INCLUDE_ASM("ai/aiworld", resetWorld__FP8cAIWorld);
#ifdef SKIP_ASM
// Starts the course over: no groups are active, and the objects are as at the start.
void resetWorld(cAIWorld* world)
{
    world->clear();
    resetCourseObjects(world);
}
#endif

INCLUDE_ASM("ai/aiworld", shutdownWorld__FP8cAIWorld);
#ifdef SKIP_ASM
void shutdownWorld(cAIWorld* world)
{
    world->clear();
}
#endif

INCLUDE_ASM("ai/aiworld", clear__8cAIWorld);
#ifdef SKIP_ASM
// Forgets every group.
void cAIWorld::clear()
{
    tAIWorldEntry* entry = Entries;
    int* slot = Slots;
    for (int i = 0; i < 0x6C; i++) {
        entry->Object = 0;
        entry->Count = 0;
        entry->Flag = 0;
        *slot = -1;
        entry++;
        slot++;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", update__8cAIWorld);
#ifdef SKIP_ASM
// Keeps the groups around the riders active. It looks for them only when a rider has come into another cell of the
// grid; before the start gate it also looks around the first camera.
void cAIWorld::update()
{
    gCourseData.FwdDiffCache.ageHits();
    int i;
    for (i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        gApplication.getGame()->AI->Boarders[i]->updateGridCell();
    }
    int count = gApplication.getGame()->AI->getNumRiders();
    int useCamera = 0;
    int j;
    for (j = 0;; j++) {
        if (j >= count) {
            return;
        }
        cBoarder* rider = getRider(j);
        if (rider->PrevGridCell != rider->GridCell) {
            break;
        }
        if (gApplication.getGame()->AI->CurrentAIState < 2) {
            useCamera = 1;
            break;
        }
    }
    if (j < count) {
        ageEntries();
        for (i = 0; i < count; i++) {
            requestGroupsAround(getRider(i)->Position);
        }
        if (useCamera) {
            float* position = reinterpret_cast<float*>(getSharedShot(reinterpret_cast<char*>(gApplication.getGame()->Views[0].Camera)));
            t4vect point;
            point.Vector.X = position[0];
            point.Vector.Y = position[1];
            point.Vector.Z = position[2];
            point.Vector.W = 1.0f;
            requestGroupsAround(point);
        }
        updateGroups();
    }
}
#endif

INCLUDE_ASM("ai/aiworld", resetCourseObjects__FP8cAIWorld);
#ifdef SKIP_ASM
// Puts the course's objects back as they were loaded: their first flags again, and no nodes that move them. No rider
// is in a cell of the grid any more.
void resetCourseObjects(cAIWorld* world)
{
    for (int i = 0; i < gApplication.getGame()->AI->getNumRiders(); i++) {
        getRider(i)->PrevGridCell = -1;
    }
    for (int section = 0; section < gCourseData.NumGroups; section++) {
        tPS2TGroup* group = gCourseData.getSection(section);
        if (group) {
            for (int n = 0; n < gCourseData.getNumNodes(); n++) {
                tPS2INode* node = &group->Nodes[n];
                if (node) {
                    tGroupRef* ref = &group->Refs[node->FirstModel];
                    for (int m = 0; m < node->NumModelsAndGems; m++) {
                        tInstanceRecord* inst = &group->Instances[ref[m].Index];
                        int flags = inst->m_iFlags & 0xFFFF0000;
                        flags |= flags >> 16;
                        flags |= 2;
                        inst->m_iFlags = flags;
                        if (!(flags & 1)) {
                            reinterpret_cast<tWorldModelEntry*>(gCourseData.Models)[inst->ModelIndex].Model->Flags |= 1;
                        }
                        if (inst->m_pActiveNode) {
                            delete inst->m_pActiveNode;
                            inst->m_pActiveNode = 0;
                        }
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", requestGroupsAround__8cAIWorldRC6t4vect);
#ifdef SKIP_ASM
// Asks for the groups in the cells around a place.
void cAIWorld::requestGroupsAround(const t4vect& position)
{
    int minX = 0x7FFFFFFF;
    int maxX = 0;
    int minY = 0x7FFFFFFF;
    int maxY = 0;
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            int section = getGroupIndex(&gCourseData, i, j);
            ASSERT(section >= 0 && section < gCourseData.NumGroups);
            request(section);
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", ageEntries__8cAIWorld);
#ifdef SKIP_ASM
// Counts a frame down on each group; request sets it again.
void cAIWorld::ageEntries()
{
    tAIWorldEntry* e = Entries;
    int n = 0x6B;
    do {
        n--;
        if (e->Object) {
            ASSERT(e->Count);
            e->Count--;
        }
        e++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", updateGroups__8cAIWorld);
#ifdef SKIP_ASM
// Starts the groups that are new, and puts those to rest that nobody has asked for.
void cAIWorld::updateGroups()
{
    tAIWorldEntry* e = Entries;
    int* slot = Slots;
    int n = 0x6B;
    do {
        void* object = e->Object;
        n--;
        if (object) {
            if (e->Flag) {
                startGroupInstances(&gCourseData, static_cast<tPS2TGroup*>(object));
                e->Flag = 0;
            } else if (e->Count <= 0) {
                deactivateGroup(&gCourseData, static_cast<tPS2TGroup*>(object));
                e->Object = 0;
                *slot = -1;
            }
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", dropAll__8cAIWorld);
#ifdef SKIP_ASM
// Puts every group to rest.
void cAIWorld::dropAll()
{
    tAIWorldEntry* e = Entries;
    int* slot = Slots;
    int n = 0x6B;
    do {
        void* object = e->Object;
        n--;
        if (object) {
            deactivateGroup(&gCourseData, static_cast<tPS2TGroup*>(object));
            e->Object = 0;
            *slot = -1;
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", request__8cAIWorldi);
#ifdef SKIP_ASM
// Keeps a group active, or takes it up in a free entry.
void cAIWorld::request(int id)
{
    tPS2TGroup* object = gCourseData.getSection(id);
    if (object) {
        tAIWorldEntry* freeEntry = 0;
        tAIWorldEntry* entry = Entries;
        int* freeSlot = 0;
        int* slot = Slots;
        for (int i = 0; i < 0x6C; i++) {
            if (entry->Object == object) {
                entry->Count = 1;
                return;
            }
            if (!freeEntry && !entry->Object) {
                freeEntry = entry;
                freeSlot = slot;
            }
            entry++;
            slot++;
        }
        ASSERT(freeSlot);
        *freeSlot = id;
        freeEntry->Object = object;
        freeEntry->Count = 1;
        freeEntry->Flag = 1;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", writeToReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes its state to a frame of the replay.
void cAIWorld::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Slots), 0x1B0);
}
#endif

INCLUDE_ASM("ai/aiworld", readFromReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads its state back from a frame of the replay.
void cAIWorld::readFromReplayFrame(cBxReplayFrame* data)
{
    dropAll();
    resetCourseObjects(this);
    data->read(reinterpret_cast<char*>(Slots), sizeof(Slots));
    int* slot = Slots;
    tAIWorldEntry* entry = Entries;
    for (int i = 0; i < 0x6C; i++) {
        if (*slot != -1) {
            tPS2TGroup* object = gCourseData.getSection(*slot);
            entry->Object = object;
            entry->Count = 1;
            markGroupInstances(&gCourseData, object);
            entry->Flag = 0;
        } else {
            entry->Object = 0;
            entry->Count = 0;
            entry->Flag = 0;
        }
        slot++;
        entry++;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", _GLOBAL_$I$_$_8cAIWorld);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "sound/asyncsys.h"
#endif

INCLUDE_ASM("ai/aiworld", restartWorld__FP8cAIWorld);
#ifdef SKIP_ASM
// The same as resetWorld.
void restartWorld(cAIWorld* world)
{
    resetWorld(world);
}
#endif

// The destructor and the constructor are inline in ai/aiworld.h.

INCLUDE_ASM("ai/aiworld", _$_8cAIWorld);


INCLUDE_ASM("ai/aiworld", __8cAIWorldi);
