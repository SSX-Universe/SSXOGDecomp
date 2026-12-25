#ifndef AI_RIDERPLAYER_H
#define AI_RIDERPLAYER_H

// What the rider's controls and motions use of objects that other units declare (descriptive file name).

#include "math/eamath.h"

class cBoarder;

// What the rider keeps at 0x170 (unnamed). An enum: retail moves the stores past it.
enum eRiderUnknown170 { kRiderUnknown170_0 = 0, kRiderUnknown170_5 = 5, kRiderUnknown170_7 = 7 };

// The animation player at 0x6CF4 of the rider, as far as the controls use it (ai/boarderanim declares the
// whole class).
class cUnknown151980 {
public:
    int func_00150EE0();
    int isClipFinished(); // whether the clip has ended
    float getClipProgress();
    void changeHeadingOffset(float value); // passed on to the clip mixer at 0x20
    void clearHoldFrame(int value);
    void func_00115420(float value);
    void setHeadingOffset(float angle) { Unknown18 = minradian(angle); } // descriptive name

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // the clip's id
    /* 0x0C */ int Unknown0C; // mirrored
    /* 0x10 */ union {
        int Unknown10;
        float Unknown10Rate; // the speed the clip is played at (descriptive name)
    };
    /* 0x14 */ unsigned int Unknown14; // the joints a new clip is grafted on (SSX Tricky's grafting mask), -1 for all
    /* 0x18 */ float Unknown18; // the heading offset
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ char Unknown20[0x3D4 - 0x20];
    // The vtable pointer is at 0x3D4.
    virtual void func_slot0();
    virtual void func_slot1();
};

// The word at 0x28 of the rider's roster entry (tRosterEntry), which says which foot is forward.
struct tRiderEntryView {
    char Unknown00[0x28];
    int Unknown28;
};

// One record for each clip.
struct tUnknown2AC2C0 {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    bool isTurn() const { return Unknown04 == 1; } // descriptive name
};
extern tUnknown2AC2C0 D_002AC2C0[];

extern "C" int func_001486C8(void* clips);
extern "C" void func_001504A8(cUnknown151980* player);
int playBoarderClip(int player, int anim, int arg, int layer); // returns the clip started, 0x1A6 for none

#endif
