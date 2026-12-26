// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef REPLAY_FRAME_H
#define REPLAY_FRAME_H

#include "common.h"
#include "bx/bxobjnode.h"

// Descriptive names: what the parts of a saved replay start with.
enum tReplayMark {
    kReplayMark_Blocks = 0x11111111,
    kReplayMark_Cache = 0x11111112, // a player's commands
    kReplayMark_Frame = 0x11111113,
    kReplayMark_Recorder = 0x11111114,
    kReplayMark_Highlight = 0x11111115
};

// One recorded replay frame, a node of the replay's doubly linked list (SSX 3's cReplayFrame, which is a
// cReplayFramePtr with its list links after the block; Tricky's cBxReplayFrame has no vtable, so they start
// at 0x10).
class cReplayFrame : public cBxReplayFrame {
public:
    cReplayFrame()
    {
        IsInserted = kFalse;
        FrameType = 0;
    }
    ~cReplayFrame();
    // Reads a saved frame: its header, then its block (SSX 3's loadFrame).
    bool loadFrame(char** d);

    /* 0x28 */ cReplayFrame* Next;
    /* 0x2C */ cReplayFrame* Prev;
    /* 0x30 */ tBool IsInserted; // saved out of turn: a highlight starts from it, or the race comes back to it; descriptive name
    /* 0x34 */ int FrameType;
    /* 0x38 */ unsigned int FrameStartTick; // the tick the frame starts at

    unsigned int getFrameStartTick() const { return FrameStartTick; } // SSX 3 has the same accessor

    // Empties the frame's block and fields (SSX 3's cReplayFrame::clearFrame, older layout).
    void clearFrame();
    void purge(); // zeroes the frame without freeing its blocks
    void resetFrame();
    int getSaveSize(); // the size it is saved in
};

// A frame as the replay saves it: this header, then the blocks. Size 0x1C (this game's; SSX 3's tReplayFrameSave).
struct tReplayFrameSave {
    /* 0x00 */ int Marker; // kReplayMark_Frame
    /* 0x04 */ unsigned int Tick; // the frame starts at
    /* 0x08 */ int IsInserted; // the frame's
    /* 0x0C */ tReplayBlocksSave Data;
};

// What a player's record is saved as, before its highlights (descriptive name).
struct tHighlightRecorderSave {
    /* 0x00 */ int Marker; // kReplayMark_Recorder
    /* 0x04 */ int Count;
    /* 0x08 */ unsigned int Ticks[3]; // of each slot's frame
};

// A highlight as the replay saves it (0x18 bytes in this game; descriptive name).
struct tHighlightSave {
    /* 0x00 */ int Marker; // kReplayMark_Highlight
    /* 0x04 */ unsigned int Tick; // of the slot's frame, -1 for none
    /* 0x08 */ int Duration;
    /* 0x0C */ float Score;
    /* 0x10 */ int Index; // of the frame in the replay's list
    /* 0x14 */ int Player;
};

// A highlight: a part of the replay that a player marked or that his tricks earned. It has a frame of its own to start
// from. It sits in a free list while unused (player -1).
class cHighlight {
public:
    cHighlight() {}
    ~cHighlight();
    void setDuration(int frames);
    void save(char** data);
    bool load(char** data);

    void purge(); // gives its frame back to the replay
    void setDuration();
    int getSaveSize();
    void reset() // descriptive name; inline in this game
    {
        Player = -1;
        Duration = 0;
        Score = 0.0f;
        Frame = 0;
        NextFree = 0;
    }

    // This game's layout (0x14 bytes). SSX Tricky's type and second float are not here.
    /* 0x00 */ cReplayFrame* Frame; // descriptive name
    /* 0x04 */ int Duration; // in ticks
    /* 0x08 */ float Score; // of its tricks: the best three are kept
    /* 0x0C */ cHighlight* NextFree; // the next free slot
    /* 0x10 */ int Player; // the owning player
};

// What the replay keeps for each of up to four players (cReplay::HighlightRecorders): the highlight that is being
// marked while he rides, and the best three so far.
class cHighlightRecorder {
public:
    cHighlightRecorder(int player);
    ~cHighlightRecorder();
    void clear();
    void freeHighlights();
    void save(char** data);
    bool load(char** data);
    // Forgets a frame.
    void forgetHighlight(cHighlight* slot);

    void reset();
    int update();
    void cancel();
    void dropCurrent();
    void begin();
    void end();
    void holdSlot(cReplayFrame* frame);
    void keepHighlight();
    int getSaveSize();

    // This game's layout (0x18 bytes; the names are this game's offsets).
    /* 0x00 */ int Current; // 0 idle, 1 a snapshot is asked for, 2 being marked, 3 to be closed
    /* 0x04 */ int Player; // the player; descriptive name
    /* 0x08 */ cHighlight* HeldHighlight; // the one being marked
    /* 0x0C */ cHighlight* Highlights[3]; // the kept snapshots
};

#endif /* REPLAY_FRAME_H */
