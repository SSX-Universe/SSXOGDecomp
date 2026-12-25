// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"
#include "replay/frame.h"
#include "replay/replaycache.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum tReplayCommand {
    kReplayCmd_None = 0,
    kReplayCmd_FirstFrame = 1,
    kReplayCmd_LastFrame = 2,
    kReplayCmd_PrevFrame = 3,
    kReplayCmd_NextFrame = 4,
    kReplayCmd_Step = 5,
    kReplayCmd_PlayPause = 6,
    kReplayCmd_Pause = 7,
    kReplayCmd_RecordHighlight = 8,
    kReplayCmd_NextHighlight = 9,
    kReplayCmd_PrevHighlight = 10,
};

// SSX Tricky's names; only the values this game's code was seen to share.
enum tReplayState {
    kGameRecording = 0,
    kGamePlayback = 1,
    kInstantPlayback = 2,
    kPlaybackInput = 3,
    kPlaybackStep = 4,
    kPlaybackUpdate = 5,
    kPlaybackStepUpdate = 6,
    kPlaybackStart = 7,
    kPlaybackLoad = 8,
    kStartAutoReplay = 9,
    kPreRace = 10,
    kStartRace = 11,
    kStartRace1 = 12,
    kReplayEnd = 13,
};

class cBoarder;

// The thing the replay follows through the frames, set with setPlaylist (unnamed; no name evidence).
class cHighlightPlaylist {
public:
    cHighlightPlaylist() { func_0019A688(); }
    unsigned int getStartTick();
    unsigned int getEndTick();
    cReplayFrame* getCurrentFrame();
    void func_0019A688(); // empties the list
    void func_0019A558(cHighlight* slot); // adds a slot
    cHighlight* func_0019A3C0(); // the current slot
    int next(); // moves to the next slot, or returns 0 at the last one
    int seekNext(unsigned int tick); // moves to the first slot after the tick, or returns 0
    int seekPrev(unsigned int tick); // moves to the last slot before the tick, or returns 0
    void func_0019A580(int index); // makes a slot the current one
    // Descriptive name: the number of slots. Written in place, cReplayControlOverlay::func_001AB908 is 99.7%.
    int count() const { return Count; }

    /* 0x00 */ int Count;
    /* 0x04 */ int Current;
    /* 0x08 */ cHighlight* Slots[16];
};
// The camera settings from a tick on, one entry of a cCameraTrack (unnamed; no name evidence).
struct tUnknown194D18Entry {
    // The values getReplayCamera gives and setReplayCamera takes.
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ int Rider;
    /* 0x14 */ int Mode; // the camera (func_0015F828)
    /* 0x18 */ unsigned int Tick;
};
// One of the four camera records the replay keeps from 0x5C, one per player (unnamed): the camera settings chosen
// during the recording, in tick order. Size 0xE24.
class cCameraTrack {
public:
    cCameraTrack() { clear(); }
    unsigned int getLastTick();
    void clear(); // empties the record
    void reset();
    void init();
    int addCut(unsigned int tick);
    void updateCut(unsigned int tick);
    unsigned int getTick(int index); // an entry's tick
    int hasRoom();
    int removeCut(unsigned int tick);
    // Descriptive name: the number of entries. Written in place, cReplayControlOverlay::func_001EDEF0 is 99.2%.
    int count() const { return Count; }
    int advance(unsigned int tick);
    void applyCamera();
    void seek(unsigned int tick);

    /* 0x000 */ int Count;
    /* 0x004 */ int Current;
    /* 0x008 */ tUnknown194D18Entry Default; // used while D_0032CA4C is clear
    /* 0x024 */ tUnknown194D18Entry Entries[0x80];
};
// A running count and byte sum of the data written to a saved replay (SSX 3's tWriteCheckSum).
struct tWriteCheckSum {
    /* 0x0 */ int Size;
    /* 0x4 */ int CheckSum;
};
// The replay: SSX 3's cReplay, in an older layout. Its state is the same enumeration (9 StartAutoReplay,
// 10 PreRace, 11 StartRace, 13 ReplayEnd), and its code sits with the replay strings ("Frame Block",
// "ReplayCache", "WriteBlock"). It is the object at game+0x40.
// The header saveBucket writes before a bucket's nodes: how many there are, and a word of flags (SSX 3's tNumObj).
struct tNumObj {
    void clear()
    {
        Count = 0;
        Flags = 0;
    }
    /* 0x0 */ int Count;
    /* 0x4 */ int Flags;
};
// What a saved replay starts with (SSX 3's tReplayManSaveHeader, older layout). Size 0x58.
struct tReplayManSaveHeader {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int SaveSize;
    /* 0x08 */ int Version;
    /* 0x0C */ int NumSaveFrames;
    /* 0x10 */ int SaveFrameTicks;
    /* 0x14 */ int ReplayError;
    /* 0x18 */ int RecordTick;
    /* 0x1C */ int EndRecordTick;
    /* 0x20 */ int Players;
    /* 0x24 */ int SlotCounts[4]; // how many slots each player holds
    /* 0x34 */ int Player;
    /* 0x38 */ char Unknown38[0x20];
};
// What func_00196198 fills in about the replay (unnamed). Size 0x78.
class cReplaySaveInfo {
public:
    void func_0019A6A8(); // zeroes it

    /* 0x00 */ int FrameCount;
    /* 0x04 */ unsigned int Length; // the replay's Unknown30
    /* 0x008 */ unsigned int FrameTicks[128]; // the tick each frame starts at
    /* 0x208 */ int SlotCount;
    /* 0x20C */ cHighlight* Slots[16];
    /* 0x24C */ cCameraTrack* CameraTrack;
};
class cReplay {
public:
    cReplay(int players, int count, int minutes);
    void init();
    void frameSync();
    void purge();
    cReplayFrame* allocReplayFrame();
    void saveFrame(cReplayFrame* frame, int unused, int ticks);
    void func_001957C8();
    void func_00191778(int all);
    void processInput();
    cHighlightRecorder* addSnapShot(int player);
    void func_00196198(cReplaySaveInfo* info);
    int canAddHighlight();
    int func_001965B8();
    int func_00195D60();
    int func_001968C0();
    bool isCameraTarget(cBoarder* rider);
    // Fills the write block with the next part of the saved replay; false once all of it has been given (SSX 3
    // name).
    bool getSaveData(char** data, int& size);
    // The stages of a save, one for each value of WriteState.
    void writeHeaderStart();
    void writeHeader();
    void func_001990C0();
    void func_001990F8();
    void writeFramesStart();
    void writeFrames();
    void func_00199280();
    void func_00199298();
    void writeInputStart();
    void writeInput();
    void func_001994C0();
    void writeSnapShots();
    void writePadStart();
    void writePad();
    void writeCheckSumStart();
    void writeCheckSum();
    ~cReplay();
    void reset();
    void func_00199660();
    void func_001996B0();
    cReplayFrame* getFrame(int index);
    int getFrameIndex(cReplayFrame* frame);
    int getNumFrames();
    int func_00191038(cReplayFrame* frame);
    int countFrames();
    int func_001955E0();
    cReplayFrame* func_00191820();
    void cancelSnapShots();
    void func_00195FF0();
    void applyCamera();
    int func_001951A8(unsigned int tick);
    void func_001951E0(unsigned int tick);
    int func_00195200();
    int removeCameraCut(int arg);
    void initCameras();
    void freeReplayFrame(cReplayFrame* frame);
    cReplayFrame* func_001937D8(cReplayFrame* frame);
    void freeOneReplayFrame();
    bool load(char** data);
    void func_00191728(cReplayFrame* frame);
    cHighlight* func_001962B0(unsigned int tick, int player);
    void func_001963E0(int player, cHighlight* slot);
    void removeSnapShot(cHighlightRecorder* player);
    // Gives the first free input cache a new cache, or 0 when all four are taken (SSX 3's addCache).
    cReplayCache* addCache();
    // Deletes the cache (SSX 3's removeCache).
    void removeCache(cReplayCache* cache);
    void func_00196768();
    cReplayFrame* func_00193C38(int unknown, int ticks, int arg); // three arguments in this game
    void func_00195F68(int unused, cHighlightPlaylist* list);
    void func_00198A88();
    // Adds the block to the running count and checksum of what is saved, and makes it the next to write.
    // Restores the objects saved in a bucket from the frame (SSX 3's restoreBucket takes its arguments the other
    // way round).
    void restoreBucket(cBxReplayFrame* data, int bucket);
    // Saves how many object nodes the bucket holds, then each node's state.
    void saveBucket(cBxReplayFrame* data, int bucket);
    void restoreFrame(cReplayFrame* frame);
    void restoreFrame(cBxReplayFrame* data);
    // Saves which instances are dead (bucket 0xD): their count, then each one's index in the reference table, and
    // makes them again (SSX 3's saveDeadBucket and restoreDeadBucket).
    void saveDeadBucket(cBxReplayFrame* data);
    void restoreDeadBucket(cBxReplayFrame* data);
    // Gives the save buffers and clears what a save writes through (SSX 3's initSave, with allocSaveSpace inlined).
    void initSave();
    // Whether the AI should hold still for the current replay state (SSX 3's isPauseAI).
    bool isPauseAI() const;
    void restoreObject(cBxReplayFrame* data, int bucket);
    void writeSetup(char* data, int size);
    // Copies as much of the data queued with writeSetup into the write block as still fits.
    void writeBuffered();
    void setPlaylist(cHighlightPlaylist* arg);
    void nextFrame();
    void prevFrame();
    void rewind();
    void lastFrame();
    cReplayFrame* findFrame(unsigned int ticks);
    void stepFrame(int arg);
    cReplayFrame* findNextFrame(unsigned int ticks);
    cReplayFrame* findPrevFrame(unsigned int ticks);
    void rewindFrame();
    int isHighlightFrame(int player, cReplayFrame* frame);
    cHighlight* func_001964A8(int player, unsigned int ticks);
    // Starts playing the auto replay (the one after a race), unless one is running.
    void startAutoReplay();
    // Ends the auto replay, if one is running, and the replay.
    void stopAutoReplay();
    // Marks the replay as ended; the race ends the recording once this is set.
    void endReplay();
    // The race starts: leaves the pre-race state.
    void startRace();

    // This game's layout, from the offsets its functions use (the names are this game's offsets; Tricky's members
    // from 0x10 on are 8 higher up to 0x58, and Tricky's frame count and block size at 0x08 and 0x0C don't exist).
    /* 0x00 */ cReplayFrame* FirstFrame; // descriptive name
    /* 0x04 */ cReplayFrame* FreeFrames; // the free frames
    /* 0x08 */ cReplayFrame* LastFrame;
    /* 0x0C */ cReplayFrame* PlaybackFrame;
    /* 0x10 */ cReplayFrame* NextToFree; // where the search for a frame to free goes on
    /* 0x14 */ cReplayFrame* SaveFrame;
    /* 0x18 */ int State; // 9 StartAutoReplay, 10 PreRace, 11 StartRace, 13 ReplayEnd (SSX 3 tReplayState)
    // Whether a recording is being played back (SSX 3: not recording and before the pre-race state).
    bool isPlayback() const { return State != 0 && State < 10; }
    bool isEndOfPlayback() const { return isPlayback() && PlaybackTick == EndRecordTick; } // SSX 3's
    // SSX 3's; the local bool is there too.
    bool isPlaybackInput() const
    {
        bool input = State == 3;
        return input;
    }
    // Descriptive names, from SSX 3's states kInstantPlayback (2) and kPlaybackStart (7).
    bool isInstantPlayback() const
    {
        bool instant = State == 2;
        return instant;
    }
    bool isPlaybackStart() const
    {
        bool start = State == 7;
        return start;
    }
    /* 0x1C */ int Player;
    /* 0x20 */ int Cmd;
    /* 0x24 */ unsigned int RecordTick;
    /* 0x28 */ unsigned int EndRecordTick;
    /* 0x2C */ unsigned int PlaybackTick;
    /* 0x30 */ unsigned int SaveFrameTicks;
    /* 0x34 */ int ShowError; // frames left to show the error
    /* 0x38 */ bool ReplayError;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int NextFrame;
    /* 0x44 */ int Loaded;
    /* 0x48 */ int EndReplay;
    /* 0x4C */ int AutoReplay;
    /* 0x50 */ cCameraTrack CameraTracks[4];
    /* 0x38E0 */ cHighlightPlaylist AutoPlaylist;
    /* 0x3928 */ cHighlightPlaylist* Playlist;
    /* 0x392C */ cHighlightRecorder* HighlightRecorders[4];
    /* 0x393C */ cReplayCache* Caches[4];
    /* 0x394C */ int NumHighlights[4]; // how many slots each player holds in Highlights
    /* 0x395C */ cHighlight* RecordingHighlight; // the slot being recorded
    /* 0x3960 */ unsigned int RecordingStartTick; // the tick it was started at
    /* 0x3964 */ cHighlight* FreeHighlights; // the free slots
    /* 0x3968 */ cHighlight HighlightPool[64];
    /* 0x3E68 */ cHighlight* Highlights[4][16]; // per player, in tick order
    /* 0x3F68 */ cReplayFrame Frames[128];
    /* 0x5D68 */ char* WriteBlock; // the 16KB block handed to the memory card (SSX 3 name)
    /* 0x5D6C */ char* WriteData; // where the next saved bytes go in the 16KB block (SSX 3 name)
    /* 0x5D70 */ char* WriteTmp; // the temporary write buffer (SSX 3 name)
    /* 0x5D74 */ char* WriteSrc; // the data being saved (SSX 3 name)
    /* 0x5D78 */ int WriteSrcSize;
    /* 0x5D7C */ int WriteState;
    // Without Tricky's checksum; checked where the save functions use them.
    /* 0x5D80 */ int WriteSize; // bytes in the write block so far (SSX 3 name)
    /* 0x5D84 */ int WriteIndex;
    /* 0x5D88 */ int WriteIndexMax;
    /* 0x5D8C */ int WriteSaveSize;
    /* 0x5D90 */ int WriteRemaining;
    /* 0x5D94 */ int Unknown5D94;
    /* 0x5D98 */ cReplayFrame* WriteFrame; // the next frame to save (SSX 3 name)
    /* 0x5D9C */ char* WriteBlockData; // the frame block to save next (SSX 3 name)
    /* 0x5DA0 */ struct tReplayCmdBlock* WriteCmdBlock; // the commands to save next
    /* 0x5DA4 */ tReplayCacheSave* WriteCacheSave; // the cache header to save next (SSX 3 name)
};

#endif /* REPLAY_REPLAY_H */
