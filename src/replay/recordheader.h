// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef REPLAY_RECORDHEADER_H
#define REPLAY_RECORDHEADER_H

// What every state that a replay frame saves starts with: the base of the *State classes (RTTI name, type-info function
// 0x15AD18). It has no virtual functions. Size 0x8.
class cReplayRecordHeader {
public:
    /* 0x0 */ int StateSize;   // the size of the whole state when written
    /* 0x4 */ int StateMarker; // a number for the kind of state, from 0xDEADBEF1 up, when written
};

#endif /* REPLAY_RECORDHEADER_H */
