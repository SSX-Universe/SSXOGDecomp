// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// bx/bxobjnode and object/counternode compile. Checked against this game: the two words are written by
// every writeToReplayFrame of those units (the type-info function Tricky names the class from doesn't exist here).
#ifndef REPLAY_RECORDHEADER_H
#define REPLAY_RECORDHEADER_H

// What every state that a replay frame saves starts with: the base of the *State classes (Tricky's RTTI name).
// It has no virtual functions. Size 0x8.
class cReplayRecordHeader {
public:
    /* 0x0 */ int StateSize;   // the size of the whole state when written
    /* 0x4 */ int StateMarker; // a number for the kind of state, from 0xDEADBEF1 up, when written
};

#endif /* REPLAY_RECORDHEADER_H */
