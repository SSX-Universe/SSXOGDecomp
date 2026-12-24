// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef REPLAY_FRAME_H
#define REPLAY_FRAME_H

#include "common.h"
#include "bx/bxobjnode.h"

// One recorded replay frame, a node of the replay's doubly linked list (SSX 3's cReplayFrame, which is a
// cReplayFramePtr with its list links after the block; Tricky's cBxReplayFrame has no vtable, so they start
// at 0x10).
class cReplayFrame : public cBxReplayFrame {
public:
    cReplayFrame()
    {
        Unknown30 = 0;
        Unknown34 = 0;
    }
    ~cReplayFrame();
    // Reads a saved frame: its header, then its block (SSX 3's loadFrame).
    bool loadFrame(char** d);

    /* 0x28 */ cReplayFrame* Next;
    /* 0x2C */ cReplayFrame* Prev;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ unsigned int Unknown38; // the tick the frame starts at

    unsigned int getFrameStartTick() const { return Unknown38; } // SSX 3 has the same accessor

    // Empties the frame's block and fields (SSX 3's cReplayFrame::clearFrame, older layout).
    void clearFrame();
    void func_00197F88(); // zeroes the frame without freeing its blocks
    void func_00197FD8();
    int func_00198008(); // the size it is saved in
};

// A frame as the replay saves it: this header, then the blocks. Size 0x1C (this game's; SSX 3's tReplayFrameSave).
struct tReplayFrameSave {
    /* 0x00 */ int Marker; // 0x11111113
    /* 0x04 */ unsigned int Tick; // the frame starts at
    /* 0x08 */ int Unknown0C; // the frame's Unknown30
    /* 0x0C */ tReplayBlocksSave Data;
};

// What a player's record is saved as, before its slots (unnamed; Tricky's layout, not checked here).
struct tUnknown193118Save {
    /* 0x00 */ int Marker; // 0x11111114
    /* 0x04 */ int Count;
    /* 0x08 */ unsigned int Ticks[4]; // of each slot's frame
};

// A slot as the replay saves it (unnamed; 0x18 bytes in this game).
struct tUnknown193A78Save {
    /* 0x00 */ int Marker; // 0x11111115
    /* 0x04 */ unsigned int Tick; // of the slot's frame, -1 for none
    /* 0x08 */ int Unknown04;
    /* 0x0C */ float Unknown08;
    /* 0x10 */ int Index; // of the frame in the replay's list
    /* 0x14 */ int Player;
};

// A slot of the replay's per-player tables at 0x3DC8 (unnamed): it keeps a frame, a position in a run of
// frames and two floats, and sits in a free list while unused (owner -1).
class cUnknown193A78 {
public:
    cUnknown193A78() {}
    ~cUnknown193A78();
    void func_001956C8();
    void func_00193A78();
    void func_0019A6C0();
    float func_00193AA0(int which);
    void func_00193AD0();
    void func_00198810(int frames);
    void func_00198848(char** data);
    bool func_00198900(char** data);

    void func_001987D0(); // gives its frame back to the replay
    void func_00198810();
    int func_00198840();

    // This game's layout (0x20 bytes; the names are this game's offsets). Tricky's type and second float are
    // not here.
    /* 0x00 */ cReplayFrame* Unknown00;
    /* 0x04 */ int Unknown04; // how many ticks the snapshot runs
    /* 0x08 */ float Unknown08;
    /* 0x0C */ cUnknown193A78* Unknown0C; // the next free slot
    /* 0x10 */ int Unknown10; // the owning player
    /* 0x14 */ char Unknown14Pad[0xC];
};

// What the replay keeps for each of up to four players (unnamed; the replay holds them at 0x3920): the frame
// being marked, four more frames, and a frame it holds a count on.
class cUnknown193118 {
public:
    cUnknown193118(int player);
    ~cUnknown193118();
    void func_00198130();
    void func_00198168();
    void func_001932E8();
    void func_00193370(int value);
    void func_00193448();
    int func_001935D8(cUnknown193A78* slot);
    void func_001937D0();
    int func_001934F0(int which);
    void func_00198620(char** data);
    bool func_001986F8(char** data);
    int func_00193250(int which);
    int func_001932A8(int type);
    // Forgets a frame.
    void func_00198598(cUnknown193A78* slot);

    void func_001981F8();
    int func_00198208();
    void func_001982B8();
    void func_001982E0();
    void func_00198338();
    void func_00198398();
    void func_001983E8(cReplayFrame* frame);
    void func_00198460();
    int func_001985C0();

    // This game's layout (0x18 bytes; the names are this game's offsets).
    /* 0x00 */ int Unknown00; // 0 idle, 1 a snapshot is asked for, 2 being marked, 3 to be closed
    /* 0x04 */ int Unknown04; // the player
    /* 0x08 */ cUnknown193A78* Unknown08; // the slot being marked
    /* 0x0C */ cUnknown193A78* Unknown0C[3]; // the kept snapshots
};

#endif /* REPLAY_FRAME_H */
