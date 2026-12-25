// Descriptive file name (the real one isn't known): what _Unknown/tu_001E9D98 has that other units use.
#ifndef UNKNOWN_TU_001E9D98_H
#define UNKNOWN_TU_001E9D98_H

class cBxReplayFrame;

struct tUnknownListEntry {
    tUnknownListEntry() {}
    int Unknown0;
};
// One of the two clip lists of a skeleton (vtable D_002BBD98, size 0x1D4). Only what the rider model's
// constructor needs: 22 entries with an empty constructor, their place and size not known. The calls retail
// makes directly are written qualified.
struct tUnknown1EAAF0 {
    tUnknown1EAAF0(); // in line; ai/boarder defines it
    virtual void func_001EAE18();                       // empty
    virtual void func_001EADD0();                       // resets the state
    virtual void func_001EAB58(cBxReplayFrame* frame);  // writes its first 0x30 bytes to a replay
    virtual void func_001EAB80(cBxReplayFrame* frame);  // reads them back
    void func_001EAAF0();
    tUnknownListEntry Entries[22];
    char Unknown58[0x1D0 - 22 * 4];
};

#endif
