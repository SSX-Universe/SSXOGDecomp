// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "aiworld.h"
#endif
#include "_Unknown/tu_00221A08.h"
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

void func_00109D28(cBoarder* rider);
void func_00222A90(cCourseData* table, tPS2TGroup* group);
void deactivateGroup(cCourseData* table, tPS2TGroup* group);
float* getSharedShot(void* camera);

static inline cBoarder* getRider(int i)
{
    return D_002852F8.getGame()->Unknown14->Boarders[i];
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
void resetWorld(cAIWorld* world)
{
    world->clear();
    func_00104210(world);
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
// 75.9%: the rider loop's exit test is copied in front of the loop (retail jumps to one test) and s-registers differ
void cAIWorld::update()
{
    gCourseData.FwdDiffCache.ageHits();
    int i;
    for (i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        func_00109D28(D_002852F8.getGame()->Unknown14->Boarders[i]);
    }
    int count = D_002852F8.getGame()->Unknown14->getNumRiders();
    int useCamera = 0;
    int j;
    for (j = 0; j < count; j++) {
        if (getRider(j)->Unknown42C != getRider(j)->Unknown16C) {
            break;
        }
        if (D_002852F8.getGame()->Unknown14->CurrentAIState < 2) {
            useCamera = 1;
            break;
        }
    }
    if (j < count) {
        func_001045A0();
        for (i = 0; i < count; i++) {
            requestGroupsAround(getRider(i)->Unknown140);
        }
        if (useCamera) {
            float* position = getSharedShot(D_002852F8.getGame()->Views[0].Unknown10);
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

INCLUDE_ASM("ai/aiworld", func_00104210__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00104210(cAIWorld* world)
{
    for (int i = 0; i < D_002852F8.getGame()->Unknown14->getNumRiders(); i++) {
        getRider(i)->Unknown42C = -1;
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
                            reinterpret_cast<tWorldModelEntry*>(gCourseData.Unknown018)[inst->UnknownCC].Model->Flags |= 1;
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
// 77.3%: the clamps of the cell range compile to other movz/movn sequences and the loads are ordered differently
void cAIWorld::requestGroupsAround(const t4vect& position)
{
    int maxX = 0;
    int maxY = 0;
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    tWorldHeader* header = gCourseData.Header;
    int x = EA::Math::floatToInt((position.Vector.X - header->OriginX + header->GroupSize) / header->GroupSize);
    int y = EA::Math::floatToInt((position.Vector.Y - header->OriginY + header->GroupSize) / header->GroupSize);
    maxX = getMax(maxX, x);
    minX = getMin(minX, x - 2);
    maxY = getMax(maxY, y);
    minY = getMin(minY, y - 2);
    if (header->GroupsWide - 1 < maxX) {
        maxX = header->GroupsWide - 1;
    }
    if (minX < 0) {
        minX = 0;
    }
    if (header->GroupsHigh - 1 < maxY) {
        maxY = header->GroupsHigh - 1;
    }
    if (minY < 0) {
        minY = 0;
    }
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            int section = gCourseData.Header->GroupsWide * j + i;
            ASSERT(section >= 0 && section < gCourseData.NumGroups);
            request(section);
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", func_001045A0__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::func_001045A0()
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
                func_00222A90(&gCourseData, static_cast<tPS2TGroup*>(object));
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
void cAIWorld::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Slots), 0x1B0);
}
#endif

INCLUDE_ASM("ai/aiworld", readFromReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIWorld::readFromReplayFrame(cBxReplayFrame* data)
{
    dropAll();
    func_00104210(this);
    data->read(reinterpret_cast<char*>(Slots), sizeof(Slots));
    int* slot = Slots;
    tAIWorldEntry* entry = Entries;
    for (int i = 0; i < 0x6C; i++) {
        if (*slot != -1) {
            tPS2TGroup* object = gCourseData.getSection(*slot);
            entry->Object = object;
            entry->Count = 1;
            func_00222C40(&gCourseData, object);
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
#endif

INCLUDE_ASM("ai/aiworld", restartWorld__FP8cAIWorld);
#ifdef SKIP_ASM
void restartWorld(cAIWorld* world)
{
    resetWorld(world);
}
#endif

// The destructor and the constructor are inline in ai/aiworld.h.

INCLUDE_ASM("ai/aiworld", _$_8cAIWorld);


INCLUDE_ASM("ai/aiworld", __8cAIWorldi);
