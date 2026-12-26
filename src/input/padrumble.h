#ifndef INPUT_PADRUMBLE_H
#define INPUT_PADRUMBLE_H

#include "math/vector.h"

class cPadDevice; // input/padcache.h

// The pad rumble of a player (descriptive name; SSX 3 keeps its two levels in cPlayer itself). Its functions are at the
// end of object/broadphasebox.
class cPadRumble {
public:
    cPadRumble(cPadDevice* pad);
    void addHit(const t4Vector& velocity, const t4Vector& normal); // a hit
    void addAmount(float amount);
    void update(); // passes the level to the pad and lets it fade

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Level; // the rumble's level; descriptive name
};

#endif /* INPUT_PADRUMBLE_H */
