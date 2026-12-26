#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "main/game.h"
#include "realmem.h"

// The objects the cameras wake (descriptive names). 0x7C bytes each.
struct tCullObject {
    char Unknown00[0x40];
    int Flags;
    char Unknown44[0x38];
};
struct tCullList {
    int Unknown00;
    int Count;
    int* Ids;
};
struct tCullWorld {
    char Unknown00[0x2C];
    tCullObject* Objects;
};
extern tCullWorld* gCullWorld[];
extern "C" tCullList* findBoxCell(tCullWorld* world, const t3Vector& position);
extern "C" int isPointInVolume(tCullObject* object, const t3Vector& position);

// _Unknown/tu_00164BD0's node, as far as used here.
class cUnknown164BD0 : public cBxObjNode {
public:
    cUnknown164BD0(int bucket);
    virtual ~cUnknown164BD0();
    virtual int setTarget(tCullObject* target);
    virtual void releaseTarget();
    virtual int startTargetSound(tCullObject* target);

    char Unknown0C[0x10];
};
#endif

INCLUDE_ASM("_Unknown/tu_00104978", startNearbyEmitters);
#ifdef SKIP_ASM
// Wakes the objects near the current view's camera: each that is in range gets a node, once.
extern "C" void startNearbyEmitters(cBoarder* rider)
{
    if (rider->AIIndex != 0) {
        return;
    }
    cGame* game = gApplication.getGame();
    tCullWorld* world = gCullWorld[0];
    t3Vector position;
    position = game->parseButtons()->View.Position;
    tCullList* list = findBoxCell(world, rider->StartPos);
    if (list && list->Count) {
        for (int i = 0; i < list->Count; i++) {
            tCullObject* object = &world->Objects[list->Ids[i]];
            if (isPointInVolume(object, position)) {
                object->Flags |= 1;
                if (!(object->Flags & 2)) {
                    cUnknown164BD0* node = new ("ActiveAudio", 0x40000000) cUnknown164BD0(10);
                    if (node) {
                        if (node->setTarget(object)) {
                            if (!node->startTargetSound(object)) {
                                object->Flags &= ~1;
                                delete node;
                            }
                        } else {
                            delete node;
                        }
                    }
                }
            } else {
                object->Flags &= ~1;
            }
        }
    }
    rider->StartPos = position;
}
#endif

INCLUDE_ASM("_Unknown/tu_00104978", _GLOBAL_$I$startNearbyEmitters);

#ifdef SKIP_ASM
#endif
