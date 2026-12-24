#ifndef AI_RIDERPLAYER_H
#define AI_RIDERPLAYER_H

// What the rider's controls and motions use of objects that other units declare (descriptive file name).

#include "math/eamath.h"

class cBoarder;

// What the rider keeps at 0x170 (unnamed). An enum: retail moves the stores past it.
enum eRiderUnknown170 { kRiderUnknown170_0 = 0, kRiderUnknown170_5 = 5, kRiderUnknown170_7 = 7 };

// The animation player at 0x6CF4 of the rider, as far as the controls use it (_Unknown/tu_001493F0 declares the
// whole class).
class cUnknown151980 {
public:
    int func_00150F10(); // whether the clip has ended
    float func_00150E78();
    void setHeadingOffset(float angle) { Unknown18 = minradian(angle); } // descriptive name

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // the clip's id
    /* 0x0C */ int Unknown0C; // mirrored
    /* 0x10 */ int Unknown10;
    /* 0x14 */ unsigned int Unknown14; // the joints a new clip is grafted on (SSX Tricky's grafting mask), -1 for all
    /* 0x18 */ float Unknown18; // the heading offset
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ char Unknown20[0x3D4 - 0x20];
    // The vtable pointer is at 0x3D4.
    virtual void func_slot0();
    virtual void func_slot1();
};

// The word at 0x28 of the rider's roster entry (tAIUnknownEntry), which says which foot is forward.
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
void func_0014CD18(int player, int anim, int arg, int layer);

// The rider's functions of the units at 0x1110F0 to 0x112008, unnamed: they are members of cBoarder by their
// first argument.
extern "C" {
void func_001110F0(cBoarder* rider, float turn);
void func_00111248(cBoarder* rider, float first, float second);
void func_001125E8(cBoarder* rider);
void func_001112F8(cBoarder* rider, float value);
void func_00111360(cBoarder* rider, float value);
void func_00111500(cBoarder* rider);
void func_00111AF8(cBoarder* rider, int first, int second);
void func_00111C18(cBoarder* rider);
void func_00112008(cBoarder* rider, float value);
void func_001129E8(cBoarder* rider, const t4Vector& axis, float angle);
}

#endif
