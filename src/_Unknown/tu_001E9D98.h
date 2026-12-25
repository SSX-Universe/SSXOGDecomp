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
    virtual void writeToReplayFrame(cBxReplayFrame* frame);  // writes its first 0x30 bytes to a replay
    virtual void readFromReplayFrame(cBxReplayFrame* frame);  // reads them back
    void advanceBlend();
    int StateSize;   // the replay keeps the first 0x30 bytes
    int StateMarker;
    float Value;
    float Rate;
    float Unknown10;
    int Unknown14;
    int Unknown18;
    char Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
    int Unknown30;
    int Unknown34;
    tUnknownListEntry Entries[22]; // place not known
    char Unknown90[0x1D0 - 0x38 - 22 * 4];
};

#endif
