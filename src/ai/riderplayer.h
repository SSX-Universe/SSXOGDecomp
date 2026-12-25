#ifndef AI_RIDERPLAYER_H
#define AI_RIDERPLAYER_H

// What the rider's controls and motions use of objects that other units declare (descriptive file name).

#include "math/eamath.h"
#include "ai/boarderanim.h"

class cBoarder;


// The word at 0x28 of the rider's roster entry (tRosterEntry), which says which foot is forward.
struct tRiderEntryView {
    char Unknown00[0x28];
    int Unknown28;
};

extern "C" int removeCategory6Clips(void* clips);

#endif
