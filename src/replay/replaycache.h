// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef REPLAY_REPLAYCACHE_H
#define REPLAY_REPLAYCACHE_H

#include "ai/boardercmd.h"

#include "common.h"

// Written before an input cache's data in a saved replay (SSX 3's tReplayCacheSave).
struct tReplayCacheSave {
    /* 0x0 */ int Type;
    /* 0x4 */ int RecordCursor;
    /* 0x8 */ int NumBlocks; // the blocks' commands follow, 0x3E8 bytes each
    /* 0xC */ int CurrentBlock;
};

// A block of recorded commands: 200 of them, each with how many frames it lasts (descriptive names).
struct tReplayCmdBlock {
    /* 0x000 */ tReplayCmdBlock* Next;
    /* 0x004 */ tControlCmd Commands[200];
    /* 0x324 */ unsigned char Counts[200];
};

// The recorded control commands of one player's replay (SSX 3's cReplayCache): a list of blocks here, taken from
// the replay's pool as the recording grows. This game's layout; SSX Tricky keeps the commands in the object.
class cReplayCache {
public:
    cReplayCache();
    ~cReplayCache();
    void reset();
    void func_00192750();
    // Puts the playback cursor on the command that covers the given frame.
    bool moveTo(unsigned int ticks);
    // Records or plays back one frame's command, by what the replay is doing.
    bool updateControlCmd(tControlCmd& cmd);
    // Records a new command lasting one frame; with the buffer full, the replay is marked as failed.
    void addCmdFrame(const tControlCmd& cmd);
    // Lengthens the last command when this one repeats it, and records a new one otherwise.
    bool addControlCmd(const tControlCmd& cmd);
    // Gives the command that covers the next played frame; false once all of them have been played.
    bool getControlCmd(tControlCmd& cmd);
    // Reads a saved command cache, moving *d past it.
    bool load(char** d);
    // Descriptive name.
    void append(tReplayCmdBlock* block);

    /* 0x00 */ tReplayCmdBlock* Last;
    /* 0x04 */ tReplayCmdBlock* First;
    /* 0x08 */ tReplayCmdBlock* Current; // the block being recorded into
    /* 0x0C */ int RecordCursor;         // how many commands there are
    /* 0x10 */ tReplayCmdBlock* PlaybackBlock;
    /* 0x14 */ int PlaybackCursor;
    /* 0x18 */ int PlaybackLeft;
};

#endif /* REPLAY_REPLAYCACHE_H */
