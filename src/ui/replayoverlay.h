// The two overlays of the unit `ui/replayoverlay`. Names from the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp);
// sizes, offsets and virtual functions are this game's, read from the constructors (0x1E14C0, 0x1E52A8) and the
// vtables (D_002B7D20; D_002B7BD8 and D_002B7C48). Only the members decompiled code uses are declared.
#ifndef UI_REPLAYOVERLAY_H
#define UI_REPLAYOVERLAY_H

#include "ui/overlays.h"
#include "replay/replay.h"

class cFont;

// The replay's controls: the panel that slides up from the foot of the screen. Size 0x43C, cOverlayMan's Items[5].
class cReplayControlOverlay : public cBackdropOverlay {
public:
    cReplayControlOverlay();
    virtual ~cReplayControlOverlay();
    virtual void func_001B7198();
    virtual void func_001B7188();
    virtual void func_001B7180(int arg);
    virtual void func_001B7178(int arg);

    void func_001E2570();
    void func_001E2D58(); // the texts
    void func_001E3360(); // the close view of the recording
    void func_001E3C80();
    void func_001E4508();
    void func_001E4B18();
    // Descriptive name (the member's class has a constructor this one does not call).
    cUnknown195440* slots() { return reinterpret_cast<cUnknown195440*>(Unknown3A8); }
    void func_001E25B0(); // slides the panel towards its target
    void func_001E3C60(int value);
    void func_001E44F8();
    // In line in the original; the unit's tail holds the copies.
    void func_001E6458();
    void func_001E6460();
    void func_001E6468();
    void func_001E6478();

    /* 0x0EC */ cFont* Unknown0EC;
    /* 0x0F0 */ float UnknownF0; // the panel's height, and the heights it has
    /* 0x0F4 */ float UnknownF4;
    /* 0x0F8 */ float UnknownF8;
    /* 0x0FC */ float Unknown0FC; // the panel's left, right and width
    /* 0x100 */ float Unknown100;
    /* 0x104 */ float Unknown104;
    /* 0x108 */ float Unknown108;
    /* 0x10C */ float Unknown10C; // its middle
    /* 0x110 */ int Unknown110;
    /* 0x114 */ int Unknown114;
    /* 0x118 */ cUnknown1956B0 Unknown118; // what the replay holds
    /* 0x368 */ unsigned short Unknown368[0x20]; // a title
    /* 0x3A8 */ char Unknown3A8[0x48]; // a cUnknown195440: the slots the replay is told to follow
    /* 0x3F0 */ int Unknown3F0; // how many ticks the close view covers
    /* 0x3F4 */ int Unknown3F4;
    /* 0x3F8 */ int Unknown3F8;
    /* 0x3FC */ int Unknown3FC;
    /* 0x400 */ int Unknown400;
    /* 0x404 */ int Unknown404;
    /* 0x408 */ float Unknown408;
    /* 0x40C */ int Unknown40C;
    /* 0x410 */ int Unknown410;
    /* 0x414 */ int Unknown414;
    /* 0x418 */ int Target;
    /* 0x41C */ int Unknown41C;
    /* 0x420 */ int Unknown420;
    /* 0x424 */ int Unknown424;
    /* 0x428 */ int Unknown428;
    /* 0x42C */ int Unknown42C;
    /* 0x430 */ int Unknown430;
    /* 0x434 */ int Moving;
    /* 0x438 */ int Unknown438;
};

// The replay's memory card screens: a save overlay. Size 0x280, cOverlayMan's Items[9].
class cReplayOverlay : public cSaveOverlay {
public:
    cReplayOverlay();
    virtual ~cReplayOverlay() {}
    virtual cReplayOverlay* func_001B71D8() { return this; }
    virtual void func_001B7198(); // draws
    virtual void func_001B7188(); // the update
    virtual void func_001B7180(int arg);
    virtual void func_001B7178(int arg);
    // The memory card dialogue's.
    virtual void func_001DC4C0();
    virtual int func_001DC4B8(int remaining);
    virtual void func_001DC4B0();
    virtual void func_001DC4A8();
    virtual int func_001DC460();
    virtual void func_001DC450();
    virtual void func_001DC448();
    virtual void func_001DC440();

    void func_001E5608(int state);
    void func_001E6280(int value); // in line in the original
    void func_001E5998(int port);
    // Descriptive name (an inline of the original, inferred from the xori test).
    bool isUnknown44() const { return Unknown44 == 1; }
    void func_001E5AD8();
    void func_001E5CB8();
    void func_001E5D98();

    /* 0x180 */ int State;
    /* 0x184 */ int Unknown184; // the answer chosen
    /* 0x188 */ int Unknown188;
    /* 0x18C */ int Port;
    /* 0x190 */ int Unknown190;
};

#endif /* UI_REPLAYOVERLAY_H */