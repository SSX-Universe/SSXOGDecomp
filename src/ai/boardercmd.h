// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
#ifndef AI_BOARDERCMD_H
#define AI_BOARDERCMD_H

// SSX Tricky's names; only the values this game's code was seen to share.
enum  {
    kFullStick = 31,
};

// One frame's command for a rider (SSX 3's name; there it is a union of the controls' own layouts too, named as below).
// cBoarder::func_00122E50 fills it in, cBoarderHandler::func_0011C9A0 gives it to the control in use and cReplayCache
// records it. The bump, fakie, landing, gate-to-base, prewind, rail slide and wipe-out controls read the cruise layout.
union tControlCmd {
    struct {
        unsigned int Reset : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        unsigned int Unknown5_ : 3; // this game only (checked: the stick values start at bit 8)
        int Unknown5 : 6;
        int Unknown11 : 6;
        int Unknown17 : 6;
        int Unknown23 : 2;
        int Unknown25 : 2;
        // The stick values, -1 to 1 (descriptive names).
        float getUnknown5() const { return Unknown5 / 31.0f; }
        float getUnknown11() const { return Unknown11 / 31.0f; }
        float getUnknown17() const { return Unknown17 / 31.0f; }
        float getUnknown23() const { return Unknown23 == -1 ? -1.0f : Unknown23 == 1 ? 1.0f : 0.0f; }
        float getUnknown25() const { return Unknown25 == -1 ? -1.0f : Unknown25 == 1 ? 1.0f : 0.0f; }
        // Bit 3 as an int: retail shifts it out of the word with an arithmetic shift.
        int getUnknown3() const { return (*reinterpret_cast<const int*>(this) >> 3) & 1; }
        int getUnknown4() const { return (*reinterpret_cast<const int*>(this) >> 4) & 1; }
        int getUnknown5Flag() const { return (*reinterpret_cast<const int*>(this) >> 5) & 1; }
        int getUnknown6() const { return (*reinterpret_cast<const int*>(this) >> 6) & 1; }
        int getUnknown7() const { return (*reinterpret_cast<const int*>(this) >> 7) & 1; }
    } CruiseCmd;
    // The wipe-out control's layout in this game (checked: two stick values after the reset flag).
    struct {
        unsigned int Reset : 1;
        int Unknown1 : 6;
        int Unknown7 : 6;
        float getUnknown1() const { return Unknown1 / 31.0f; }
        float getUnknown7() const { return Unknown7 / 31.0f; }
    } WipeOutCmd;
    // The prewind control's layout in this game (checked: four flags, then three stick values from bit 4).
    struct {
        unsigned int Reset : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        int Unknown4 : 6;
        int Unknown10 : 6;
        int Unknown16 : 6;
        float getUnknown4() const { return Unknown4 / 31.0f; }
        float getUnknown10() const { return Unknown10 / 31.0f; }
        float getUnknown16() const { return Unknown16 / 31.0f; }
        int getUnknown3() const { return (*reinterpret_cast<const int*>(this) >> 3) & 1; }
    } PrewindCmd;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Reset : 1;
        int Unknown2 : 6;
        int Unknown8 : 6;
        int Unknown14 : 6;
        int Unknown20 : 6;
        int Unknown26 : 2;
        int Unknown28 : 2;
        float getUnknown2() const { return Unknown2 / 31.0f; }
        float getUnknown8() const { return Unknown8 / 31.0f; }
        float getUnknown14() const { return Unknown14 / 31.0f; }
        float getUnknown20() const { return Unknown20 / 31.0f; }
        float getUnknown26() const { return Unknown26 == -1 ? -1.0f : Unknown26 == 1 ? 1.0f : 0.0f; }
        float getUnknown28() const { return Unknown28 == -1 ? -1.0f : Unknown28 == 1 ? 1.0f : 0.0f; }
    } NaturalAirCmd;
    struct {
        unsigned int Unknown0 : 8;
        unsigned int Reset : 1;
        unsigned int Unknown9 : 1;
        unsigned int Unknown10 : 1; // takes Unknown12 and 14 for the spin and the flip, not Unknown16 and 18
        unsigned int Unknown11 : 1;
        int Unknown12 : 2;
        int Unknown14 : 2;
        int Unknown16 : 2;
        int Unknown18 : 2;
        int Unknown20 : 2;
        int Unknown22 : 2;
        int Unknown24 : 2;
        int Unknown26 : 2;
        float getUnknown12() const { return Unknown12 == -1 ? -1.0f : Unknown12 == 1 ? 1.0f : 0.0f; }
        float getUnknown14() const { return Unknown14 == -1 ? -1.0f : Unknown14 == 1 ? 1.0f : 0.0f; }
        float getUnknown16() const { return Unknown16 == -1 ? -1.0f : Unknown16 == 1 ? 1.0f : 0.0f; }
        float getUnknown18() const { return Unknown18 == -1 ? -1.0f : Unknown18 == 1 ? 1.0f : 0.0f; }
        float getUnknown20() const { return Unknown20 == -1 ? -1.0f : Unknown20 == 1 ? 1.0f : 0.0f; }
        float getUnknown22() const { return Unknown22 == -1 ? -1.0f : Unknown22 == 1 ? 1.0f : 0.0f; }
        float getUnknown24() const { return Unknown24 == -1 ? -1.0f : Unknown24 == 1 ? 1.0f : 0.0f; }
        float getUnknown26() const { return Unknown26 == -1 ? -1.0f : Unknown26 == 1 ? 1.0f : 0.0f; }
    } SpinCmd;
    struct {
        int Unknown0 : 6;
        float getUnknown0() const { return Unknown0 / 31.0f; }
    } GateCmd;
    /* 0x0 */ unsigned int Data[1];

    bool operator!=(const tControlCmd& cmd) const
    {
        for (int i = 0; i < 1; i++) {
            if (Data[i] != cmd.Data[i]) {
                return true;
            }
        }
        return false;
    }
};

#endif /* AI_BOARDERCMD_H */
