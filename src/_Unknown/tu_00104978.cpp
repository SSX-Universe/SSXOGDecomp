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
extern tCullWorld* D_0029A7B0[];
extern "C" tCullList* func_00165780(tCullWorld* world, const t3Vector& position);
extern "C" int func_00165150(tCullObject* object, const t3Vector& position);

// _Unknown/tu_00164BD0's node, as far as used here.
class cUnknown164BD0 : public cBxObjNode {
public:
    cUnknown164BD0(int bucket);
    virtual ~cUnknown164BD0();
    virtual int func_00164C50(tCullObject* target);
    virtual void func_00164C88();
    virtual int func_00164DA8(tCullObject* target);

    char Unknown0C[0x10];
};
#endif

INCLUDE_ASM("_Unknown/tu_00104978", func_00104978);
#ifdef SKIP_ASM
// Wakes the objects near the current view's camera: each that is in range gets a node, once.
extern "C" void func_00104978(cBoarder* rider)
{
    if (rider->AIIndex != 0) {
        return;
    }
    cGame* game = D_002852F8.getGame();
    tCullWorld* world = D_0029A7B0[0];
    t3Vector position;
    position = game->parseButtons()->View.Position;
    tCullList* list = func_00165780(world, rider->StartPos);
    if (list && list->Count) {
        for (int i = 0; i < list->Count; i++) {
            tCullObject* object = &world->Objects[list->Ids[i]];
            if (func_00165150(object, position)) {
                object->Flags |= 1;
                if (!(object->Flags & 2)) {
                    cUnknown164BD0* node = new ("ActiveAudio", 0x40000000) cUnknown164BD0(10);
                    if (node) {
                        if (node->func_00164C50(object)) {
                            if (!node->func_00164DA8(object)) {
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

INCLUDE_ASM("_Unknown/tu_00104978", _GLOBAL_$I$func_00104978);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
tCullWorld* D_0029A7B0[1] = { 0 };
#endif
