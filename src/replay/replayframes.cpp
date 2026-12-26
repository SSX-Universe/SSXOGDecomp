// The first functions of cReplay (SSX Tricky has them in _Unknown/tu_0018E850, after the constructor and destructor,
// which are not in this game's file).
#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "replay/replay.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
extern "C" void resetReplayCache(cReplayCache* cache);
#endif

INCLUDE_ASM("replay/replayframes", init__7cReplay);
#ifdef SKIP_ASM
// 85.7%: checked against the assembly; register use and how the four tables are addressed
// Gets the replay ready for its first use (SSX 3's init).
void cReplay::init()
{
    SaveFrameTicks = 600;
    RecordingStartTick = 0xFFFFFFFF;
    FirstFrame = 0;
    FreeFrames = 0;
    LastFrame = 0;
    Player = 0;
    RecordingHighlight = 0;
    FreeHighlights = 0;
    int i;
    for (i = 0; i < 4; i++) {
        // through references, to match (as in SSX Tricky)
        cReplayCache*& cache = Caches[i];
        cache = 0;
        cHighlightRecorder*& recorder = HighlightRecorders[i];
        recorder = 0;
        NumHighlights[i] = 0;
        for (int j = 0; j < 16; j++) {
            Highlights[i][j] = 0;
        }
    }
    reset();
}
#endif

INCLUDE_ASM("replay/replayframes", setSaveFrameSeconds);
#ifdef SKIP_ASM
extern "C" void setSaveFrameSeconds(cReplay* replay, int count)
{
    replay->SaveFrameTicks = count * 200;
}
#endif

INCLUDE_ASM("replay/replayframes", reset__7cReplay);
#ifdef SKIP_ASM
// 98.81%: only the loop test of the slots comes one store later than retail's.
// Clears the recording and gets ready for a new race (SSX 3's reset).
void cReplay::reset()
{
    State = kPreRace;
    RecordingStartTick = 0xFFFFFFFF;
    Cmd = kReplayCmd_None;
    AutoReplay = 0;
    Loaded = 0;
    ReplayError = false;
    ShowError = 0;
    RecordTick = 0;
    EndRecordTick = 0;
    PlaybackTick = 0;
    NextFrame = 0;
    Unknown3C = 0;
    SaveFrame = 0;
    Playlist = 0;
    LastFrame = 0;
    PlaybackFrame = 0;
    NextToFree = 0;
    RecordingHighlight = 0;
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
    int i;
    for (i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            resetReplayCache(cache);
        }
        cHighlightRecorder*& recorder = HighlightRecorders[i];
        if (recorder) {
            recorder->reset();
        }
        for (int j = 0; j < NumHighlights[i]; j++) {
            cHighlight* slot = Highlights[i][j];
            slot->purge();
            slot->Unknown10 = -1;
            slot->Unknown04 = 0;
            slot->NextFree = 0;
            Highlights[i][j] = 0;
            slot->Frame = 0;
            slot->Unknown08 = 0.0f;
        }
        NumHighlights[i] = 0;
    }
    cReplayFrame* frame;
    for (frame = FirstFrame; frame; frame = frame->Next) {
        frame->clearFrame();
        frame->purge();
    }
    FirstFrame = 0;
    FreeFrames = 0;
    frame = Frames;
    for (i = 0; i < 128; i++, frame++) {
        frame->Prev = 0;
        frame->Next = FreeFrames;
        FreeFrames = frame;
    }
    for (i = 0; i < 4; i++) {
        CameraTracks[i].reset();
        CameraTracks[i].seek(0);
    }
    FreeHighlights = HighlightPool;
    FreeHighlights->NextFree = 0;
    for (i = 1; i < 16; i++) {
        HighlightPool[i].NextFree = FreeHighlights;
        FreeHighlights = &HighlightPool[i];
    }
}
#endif

INCLUDE_ASM("replay/replayframes", allocReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Takes a frame off the free list, freeing the oldest one it can when the list is empty (SSX 3's
// allocReplayFrame).
cReplayFrame* cReplay::allocReplayFrame()
{
    if (!FreeFrames) {
        freeOneReplayFrame();
    }
    ASSERT(FreeFrames != 0);
    cReplayFrame* frame = FreeFrames;
    FreeFrames = frame->Next;
    frame->HoldCount = 0;
    frame->Next = 0;
    frame->Prev = 0;
    return frame;
}
#endif

INCLUDE_ASM("replay/replayframes", findFrameToFree__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// The next frame after the given one, or after the first, with Unknown10 clear, if two such frames follow.
cReplayFrame* cReplay::findFrameToFree(cReplayFrame* frame)
{
    if (!frame) {
        frame = FirstFrame;
    }
    frame = frame->Next;
    while (true) {
        if (!frame) {
            return 0;
        }
        if (!frame->HoldCount) {
            break;
        }
        frame = frame->Next;
    }
    cReplayFrame* next = frame->Next;
    if (!next) {
        return 0;
    }
    if (next->HoldCount) {
        do {
            next = next->Next;
        } while (next && next->HoldCount);
        if (!next) {
            frame = 0;
        }
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replayframes", freeOneReplayFrame__7cReplay);
#ifdef SKIP_ASM
// Frees the next frame that is not in use, going back to the start once (SSX 3's freeOneReplayFrame).
void cReplay::freeOneReplayFrame()
{
    cReplayFrame* frame = findFrameToFree(NextToFree);
    if (!frame) {
        frame = findFrameToFree(FirstFrame->Next);
    }
    NextToFree = frame->Next;
    cReplayFrame* next = frame->Next;
    while (next->HoldCount) {
        next = next->Next;
        ASSERT(next); // compiled out; it changes which register holds the frame
    }
    freeReplayFrame(frame);
}
#endif

INCLUDE_ASM("replay/replayframes", freeReplayFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// Clears the frame and moves it to the free list (SSX 3's freeReplayFrame).
void cReplay::freeReplayFrame(cReplayFrame* frame)
{
    if (LastFrame == frame) {
        LastFrame = frame->Prev;
    }
    frame->clearFrame();
    frame->purge();
    if (frame->Prev) {
        frame->Prev->Next = frame->Next;
    }
    if (frame->Next) {
        frame->Next->Prev = frame->Prev;
    }
    frame->Next = FreeFrames;
    frame->Prev = 0;
    FreeFrames = frame;
}
#endif
