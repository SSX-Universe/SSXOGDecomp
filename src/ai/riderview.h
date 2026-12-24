// Descriptive file name. What this game's AI files read of a rider (cBoarder): src/ai/boarder.h still has SSX
// Tricky's layout, which this game's rider does not have. A member is added here when a function proves its offset;
// the names are Tricky's where the use is the same, otherwise Unknown<offset>.
#ifndef AI_RIDERVIEW_H
#define AI_RIDERVIEW_H

#include "math/vector.h"

struct tRiderView {
    void func_001148C8(float time, t4Vector& position, t4Vector& velocity); // moves them on by a time

    /* 0x000 */ char Unknown000[0xC0];
    /* 0x0C0 */ t4Vector Position;
    /* 0x0D0 */ t4Vector Velocity;
    /* 0x0E0 */ char Unknown0E0[0x10];
    /* 0x0F0 */ int Unknown0F0;
    /* 0x0F4 */ char Unknown0F4[0x12C];
    /* 0x220 */ t4Vector Normal;
    /* 0x230 */ char Unknown230[0x30];
    /* 0x260 */ int Unknown260; // SSX Tricky: Unknown2E0 (nothing sprays while it is 2)
    /* 0x264 */ char Unknown264[0x108];
    /* 0x36C */ int Unknown36C;
};

#endif /* AI_RIDERVIEW_H */
