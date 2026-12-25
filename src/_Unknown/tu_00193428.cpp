// The first functions of cReplay (SSX Tricky has them in _Unknown/tu_0018E850, after the constructor and destructor,
// which are not in this game's file).
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "replay/replay.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
extern "C" void func_00196A58(cReplayCache* cache);
#endif

INCLUDE_ASM("_Unknown/tu_00193428", init__7cReplay);
#ifdef SKIP_ASM
// 85.7%: checked against the assembly; register use and how the four tables are addressed
// Gets the replay ready for its first use (SSX 3's init).
void cReplay::init()
{
    Unknown30 = 600;
    Unknown3960 = 0xFFFFFFFF;
    Unknown00 = 0;
    Unknown04 = 0;
    Unknown08 = 0;
    Unknown1C = 0;
    Unknown395C = 0;
    Unknown3964 = 0;
    for (int i = 0; i < 4; i++) {
        Caches[i] = 0;
        Unknown392C[i] = 0;
        Unknown394C[i] = 0;
        for (int j = 0; j < 16; j++) {
            Unknown3E68[i][j] = 0;
        }
    }
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00193428", func_001934D0);
#ifdef SKIP_ASM
extern "C" void func_001934D0(cReplay* replay, int count)
{
    replay->Unknown30 = count * 200;
}
#endif

INCLUDE_ASM("_Unknown/tu_00193428", reset__7cReplay);
#ifdef SKIP_ASM
// 90.3%: checked against the assembly; register use and how the four tables are addressed
// Clears the recording and gets ready for a new race (SSX 3's reset).
void cReplay::reset()
{
    State = 10;
    Unknown3960 = 0xFFFFFFFF;
    Unknown20 = 0;
    AutoReplay = 0;
    Loaded = 0;
    ReplayError = false;
    ShowError = 0;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown2C = 0;
    Unknown40 = 0;
    Unknown3C = 0;
    Unknown14 = 0;
    Unknown3928 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    Unknown10 = 0;
    Unknown395C = 0;
    EndReplay = 0;
    WriteBlock = 0;
    WriteData = 0;
    WriteTmp = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState = 0;
    WriteSize = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteCmdBlock = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    Unknown5D94 = 0;
    for (int i = 0; i < 4; i++) {
        if (Caches[i]) {
            func_00196A58(Caches[i]);
        }
        if (Unknown392C[i]) {
            Unknown392C[i]->func_001981F8();
        }
        for (int j = 0; j < Unknown394C[i]; j++) {
            cUnknown193A78* slot = Unknown3E68[i][j];
            slot->func_001987D0();
            slot->Unknown10 = -1;
            slot->Unknown04 = 0;
            slot->Unknown0C = 0;
            Unknown3E68[i][j] = 0;
            slot->Unknown08 = 0.0f;
            slot->Unknown00 = 0;
        }
        Unknown394C[i] = 0;
    }
    for (cReplayFrame* frame = Unknown00; frame; frame = frame->Next) {
        frame->clearFrame();
        frame->func_00197F88();
    }
    Unknown00 = 0;
    Unknown04 = 0;
    cReplayFrame* free = Unknown3F68;
    for (int n = 0; n < 128; n++, free++) {
        free->Prev = 0;
        free->Next = Unknown04;
        Unknown04 = free;
    }
    for (int player = 0; player < 4; player++) {
        Unknown50[player].func_00199C98();
        Unknown50[player].func_0019A240(0);
    }
    Unknown3964 = Unknown3968;
    Unknown3968[0].Unknown0C = 0;
    for (int k = 1; k < 16; k++) {
        Unknown3968[k].Unknown0C = Unknown3964;
        Unknown3964 = &Unknown3968[k];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00193428", allocReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Takes a frame off the free list, freeing the oldest one it can when the list is empty (SSX 3's
// allocReplayFrame).
cReplayFrame* cReplay::allocReplayFrame()
{
    if (!Unknown04) {
        freeOneReplayFrame();
    }
    ASSERT(Unknown04 != 0);
    cReplayFrame* frame = Unknown04;
    Unknown04 = frame->Next;
    frame->Unknown30 = 0;
    frame->Next = 0;
    frame->Prev = 0;
    return frame;
}
#endif

INCLUDE_ASM("_Unknown/tu_00193428", func_001937D8__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// The next frame after the given one, or after the first, with Unknown10 clear, if two such frames follow.
cReplayFrame* cReplay::func_001937D8(cReplayFrame* frame)
{
    if (!frame) {
        frame = Unknown00;
    }
    frame = frame->Next;
    while (true) {
        if (!frame) {
            return 0;
        }
        if (!frame->Unknown30) {
            break;
        }
        frame = frame->Next;
    }
    cReplayFrame* next = frame->Next;
    if (!next) {
        return 0;
    }
    if (next->Unknown30) {
        do {
            next = next->Next;
        } while (next && next->Unknown30);
        if (!next) {
            frame = 0;
        }
    }
    return frame;
}
#endif

INCLUDE_ASM("_Unknown/tu_00193428", freeOneReplayFrame__7cReplay);
#ifdef SKIP_ASM
// 93.8%: checked against the assembly; register use
// Frees the next frame that is not in use, going back to the start once (SSX 3's freeOneReplayFrame).
void cReplay::freeOneReplayFrame()
{
    cReplayFrame* frame = func_001937D8(Unknown10);
    if (!frame) {
        frame = func_001937D8(Unknown00->Next);
    }
    Unknown10 = frame->Next;
    cReplayFrame* next = frame->Next;
    while (next->Unknown30) {
        next = next->Next;
    }
    freeReplayFrame(frame);
}
#endif

INCLUDE_ASM("_Unknown/tu_00193428", freeReplayFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// Clears the frame and moves it to the free list (SSX 3's freeReplayFrame).
void cReplay::freeReplayFrame(cReplayFrame* frame)
{
    if (Unknown08 == frame) {
        Unknown08 = frame->Prev;
    }
    frame->clearFrame();
    frame->func_00197F88();
    if (frame->Prev) {
        frame->Prev->Next = frame->Next;
    }
    if (frame->Next) {
        frame->Next->Prev = frame->Prev;
    }
    frame->Next = Unknown04;
    frame->Prev = 0;
    Unknown04 = frame;
}
#endif
