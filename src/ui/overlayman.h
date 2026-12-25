// The in-game screen overlays (SSX Tricky's RTTI names) and the manager that owns them. The class and member names
// follow the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, src/ui/overlayman.h); the layouts and the virtual slot
// order are this game's, read from retail (vtable D_002B6228 and cOverlayMan's constructor at 0x1A29D8). Placeholder
// names (func_<addr>, Unknown<offset>) use this game's addresses and offsets.
// Inline functions have out-of-line copies in the unit `ui/overlayman` (#pragma implementation in the .cpp): retail
// has them at 0x1B7170-0x1B71E0, in the reverse of the declaration order.
#ifndef UI_OVERLAYMAN_H
#define UI_OVERLAYMAN_H

#pragma interface

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "fe3d_callees.h"

class cPadDevice;
class cReplayOverlay;
class cPauseMenuOverlay;
class cRaceResultsOverlay;
class cPopFinishOverlay;
extern cPadDevice* D_002C5128; // the pad of the overlay that read the input last

// The base of the overlays. Size 0x1C: the data, then a vtable pointer at 0x18. Flags has a bit per kind of request
// (func_001A37C0 sets the bit of its argument and func_001A3880 clears it; -1 is every bit).
class cScreenOverlay {
public:
    cScreenOverlay() { Flags = 0; }
    virtual ~cScreenOverlay() {}
    // Each of these is overridden by one class only, which returns itself.
    virtual cReplayOverlay* func_001B71D8() { return 0; }
    virtual cPauseMenuOverlay* func_001B71D0() { return 0; }
    virtual cRaceResultsOverlay* func_001B71C8() { return 0; }
    virtual cPopFinishOverlay* func_001B71C0() { return 0; }
    virtual void func_001B71B0() { Unknown14 = Flags; }
    virtual void func_001B71A0() { Flags = Unknown14; }
    virtual void func_001B7198() {} // draws
    virtual void func_001B7190() {}
    virtual void func_001B7188() {} // the update
    virtual void func_001B7180(int arg) {}
    virtual void func_001B7178(int arg) {}
    virtual bool func_001B7170() { return false; }

    void SetUnknown04(bool a, bool b) // descriptive name (inline in the manager's constructor)
    {
        Unknown04 = a;
        Unknown08 = b;
    }
    void func_001C0068(int index, float a, float b, int arg, float c, float d); // not found in this game yet
    void func_001A37C0(int arg);
    void func_001A3880(int arg);
    int func_001A94B0(int pad);
    int func_001A95B0(int pad);
    void func_001A9490();
    void func_001A9498();
    void func_001A94A0();
    void func_001A94A8();

    /* 0x00 */ int Flags;
    /* 0x04 */ bool Unknown04;
    /* 0x08 */ bool Unknown08;
    /* 0x0C */ int Unknown0C; // how long the buttons have been held
    /* 0x10 */ int Unknown10; // the buttons held
    /* 0x14 */ int Unknown14; // Flags saved by func_001B71B0
    /* 0x18 */ // vtable pointer
};

// Keeps 15 overlays. The game holds it at 0x30 of cGame. Size 0x48.
class cOverlayMan : public cBxObjNode {
public:
    cOverlayMan(int bucket);
    virtual ~cOverlayMan();
    virtual void update();
    virtual void func_00186DC8();

    void func_001A31C0();
    bool func_001A3210();
    bool func_001A3260();
    void func_001A32B0(int index, int arg);
    void func_001A32C8(int index, int arg);
    void func_001A32E0(int pad);
    void func_001A3638();
    void func_001A3690();
    cReplayOverlay* func_001A36E8();
    cPopFinishOverlay* func_001A3718();
    cScreenOverlay* func_001A3748();
    cScreenOverlay* func_001A3750();
    cScreenOverlay* func_001A3758();
    cPauseMenuOverlay* func_001A3760();
    cRaceResultsOverlay* func_001A3790();

    /* 0x08 */ // vtable pointer
    /* 0x0C */ cScreenOverlay* Items[15];
};

#endif /* UI_OVERLAYMAN_H */
