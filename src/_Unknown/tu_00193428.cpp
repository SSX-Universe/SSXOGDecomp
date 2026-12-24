// The first functions of cReplay (SSX Tricky has them in _Unknown/tu_0018E850, after the constructor and destructor,
// which are not in this game's file).
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "replay/replay.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#endif

INCLUDE_ASM("_Unknown/tu_00193428", init__7cReplay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Allocates the frames' blocks and resets the replay (SSX 3's init).
void cReplay::init()
{
    Unknown3960 = 0xFFFFFFFF;
    Unknown00 = 0;
    Unknown04 = 0;
    Unknown08 = 0;
    Unknown1C = 0;
    Unknown395C = 0;
    Unknown3964 = 0;
    int i;
    for (i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        cache = 0;
        cUnknown193118*& player = Unknown392C[i];
        player = 0;
        Unknown394C[i] = 0;
        for (int j = 0; j < 10; j++) {
            Unknown3E68[i][j] = 0;
        }
    }
    for (i = 0; i < NoUnknown08; i++) {
        Unknown3F68[i].initBlock(NoUnknown0C);
    }
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00193428", func_001934D0);

INCLUDE_ASM("_Unknown/tu_00193428", reset__7cReplay);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Clears the recording and gets ready for a new race (SSX 3's reset).
void cReplay::reset()
{
    frameSync();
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
    WriteBlockDataSize = 0;
    WriteCmdFrame = 0;
    Unknown5DAC = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    int i;
    cReplayFrame* frame;
    for (i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->func_00192750();
        }
        cUnknown193118*& player = Unknown392C[i];
        if (player) {
            player->func_001932E8();
        }
        for (int j = 0; j < Unknown394C[i]; j++) {
            Unknown3E68[i][j]->func_001956C8();
            Unknown3E68[i][j] = 0;
        }
        Unknown394C[i] = 0;
    }
    for (frame = Unknown00; frame; frame = frame->Next) {
        frame->clearFrame();
    }
    Unknown00 = 0;
    Unknown04 = 0;
    frame = Unknown3F68;
    for (i = 0; i < NoUnknown08; i++, frame++) {
        frame->Prev = 0;
        frame->Next = Unknown04;
        Unknown04 = frame;
    }
    for (i = 0; i < 4; i++) {
        Unknown50[i].func_00199C98();
        Unknown50[i].func_0019A240(0);
    }
    Unknown3964 = Unknown3968;
    Unknown3964->Unknown14 = 0;
    for (int i = 1; i < 10; i++) {
        Unknown3968[i].Unknown14 = Unknown3964;
        Unknown3964 = &Unknown3968[i];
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
// 93.8%: SSX Tricky's source, not yet checked against this game's assembly.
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
