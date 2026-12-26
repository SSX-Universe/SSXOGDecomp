#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "main/game.h"
#include "realmem.h"
#include "_Unknown/tu_00164BD0.h"
#include "_Unknown/tu_001650F8.h"
#endif

INCLUDE_ASM("_Unknown/tu_00104978", startNearbyEmitters);
#ifdef SKIP_ASM
// For the first rider: starts the sounds of the sound boxes that the current view's camera is in.
extern "C" void startNearbyEmitters(cBoarder* rider)
{
    if (rider->AIIndex != 0) {
        return;
    }
    cGame* game = gApplication.getGame();
    tSoundBoxGrid* world = gCourseSoundBoxes[0];
    t3Vector position;
    position = game->parseButtons()->View.Position;
    tSoundBoxCell* list = reinterpret_cast<tSoundBoxCell*>(
        findBoxCell(world, reinterpret_cast<const float*>(&rider->StartPos)));
    if (list && list->Count) {
        for (int i = 0; i < list->Count; i++) {
            tSoundBox* object = &world->Boxes[list->Items[i]];
            if (isPointInVolume(&object->Volume, reinterpret_cast<const float*>(&position))) {
                object->Flags |= kSoundBox_RiderInside;
                if (!(object->Flags & kSoundBox_Active)) {
                    cActiveAudio* node = new ("ActiveAudio", 0x40000000) cActiveAudio(10);
                    if (node) {
                        if (node->setTarget(object)) {
                            if (!node->startTargetSound(object)) {
                                object->Flags &= ~kSoundBox_RiderInside;
                                delete node;
                            }
                        } else {
                            delete node;
                        }
                    }
                }
            } else {
                object->Flags &= ~kSoundBox_RiderInside;
            }
        }
    }
    rider->StartPos = position;
}
#endif

INCLUDE_ASM("_Unknown/tu_00104978", _GLOBAL_$I$startNearbyEmitters);

#ifdef SKIP_ASM
#endif
