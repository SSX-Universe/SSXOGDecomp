#ifndef AI_RIDERPLAYER_H
#define AI_RIDERPLAYER_H

// What the rider's controls and motions use of objects that other units declare (descriptive file name).

#include "math/eamath.h"
#include "ai/boarderanim.h"

class cBoarder;

// What the rider keeps at 0x170 (unnamed). An enum: retail moves the stores past it.
enum eRiderUnknown170 { kRiderUnknown170_0 = 0, kRiderUnknown170_5 = 5, kRiderUnknown170_7 = 7 };

// The word at 0x28 of the rider's roster entry (tRosterEntry), which says which foot is forward.
struct tRiderEntryView {
    char Unknown00[0x28];
    int Unknown28;
};

extern "C" int removeCategory6Clips(void* clips);

#endif
