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

// Descriptive names, after the names that the replay's panel shows for the cameras (getReplayCameraMode).
enum tReplayCameraMode {
    kReplayCamera_Reverse = 1,
    kReplayCamera_Near = 2,
    kReplayCamera_Eyeball = 3,
    kReplayCamera_Medium = 4,
    kReplayCamera_Far = 5,
    kReplayCamera_Overhead = 6,
    kReplayCamera_TV = 7,
    kReplayCamera_Manual = 8, // moved with the right stick
    kReplayCamera_Artist = 10
};

// Descriptive names: the steps of a save, each a function of cReplay.
enum tReplayWriteState {
    kReplayWrite_HeaderStart = 0,
    kReplayWrite_Header = 1,
    kReplayWrite_CamerasStart = 2,
    kReplayWrite_Cameras = 3,
    kReplayWrite_FramesStart = 4,
    kReplayWrite_Frames = 5,
    kReplayWrite_HighlightsStart = 6,
    kReplayWrite_Highlights = 7,
    kReplayWrite_InputStart = 8,
    kReplayWrite_Input = 9,
    kReplayWrite_SnapShotsStart = 10,
    kReplayWrite_SnapShots = 11,
    kReplayWrite_PadStart = 12,
    kReplayWrite_Pad = 13,
    kReplayWrite_LastStep = 14,
    kReplayWrite_Done = 15
};

// Descriptive names. A block of a saved replay is 16KB, of which the first 8 bytes are its header.
enum { kReplayWriteBlock = 0x4000, kReplayWriteData = 0x3FF8, kReplayVersion = 0x12300003 };
enum { kMaxHighlights = 16, kMaxCameraCuts = 0x80, kReplayBlockData = 0x3FC, kBlockCommands = 200 };

class cBoarder;

// The highlights that a replay shows one after another, set with setPlaylist.
class cHighlightPlaylist {
public:
    cHighlightPlaylist() { clear(); }
    unsigned int getStartTick();
    unsigned int getEndTick();
    cReplayFrame* getCurrentFrame();
    void clear(); // empties the list
    void add(cHighlight* slot); // adds a slot
    cHighlight* getCurrent(); // the current slot
    int next(); // moves to the next slot, or returns 0 at the last one
    int seekNext(unsigned int tick); // moves to the first slot after the tick, or returns 0
    int seekPrev(unsigned int tick); // moves to the last slot before the tick, or returns 0
    void setCurrent(int index); // makes a slot the current one
    // Descriptive name: the number of slots. Written in place, cReplayControlOverlay::updateOverlay is 99.7%.
    int count() const { return Count; }
    void gameClear();   // main/game's copy of clear
    void replayClear(); // ui/replayoverlay's

    /* 0x00 */ int Count;
    /* 0x04 */ int Current;
    /* 0x08 */ cHighlight* Slots[16];
};
// The camera settings from a tick on, one entry of a cCameraTrack (descriptive name).
struct tCameraCut {
    // The values getReplayCamera gives and setReplayCamera takes.
    /* 0x00 */ float Yaw;
    /* 0x04 */ float Pitch;
    /* 0x08 */ float Distance;
    /* 0x0C */ float FieldOfView;
    /* 0x10 */ int Rider;
    /* 0x14 */ int Mode; // the camera (getReplayCameraMode)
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
    // Descriptive name: the number of entries. Written in place, cReplayControlOverlay::createItems is 99.2%.
    int count() const { return Count; }
    int advance(unsigned int tick);
    void applyCamera();
    void seek(unsigned int tick);

    /* 0x000 */ int Count;
    /* 0x004 */ int Current;
    /* 0x008 */ tCameraCut Default; // used while cGameData::AdvancedReplay is clear
    /* 0x024 */ tCameraCut Entries[0x80];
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
    /* 0x00 */ int CheckSum; // of all that writeReplaySetup wrote, with 0 here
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
// What fillSaveInfo fills in about the replay (unnamed). Size 0x78.
class cReplaySaveInfo {
public:
    void clear(); // zeroes it

    /* 0x00 */ int TimerTick;
    /* 0x04 */ unsigned int Length; // the replay's EndRecordTick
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
    void update();
    void processInput();
    cHighlightRecorder* addSnapShot(int player);
    void fillSaveInfo(cReplaySaveInfo* info);
    int canAddHighlight();
    int beginHighlight();
    int startSnapShots();
    int removeHighlight();
    bool isCameraTarget(cBoarder* rider);
    // Fills the write block with the next part of the saved replay; false once all of it has been given (SSX 3
    // name).
    bool getSaveData(char** data, int& size);
    // The stages of a save, one for each value of WriteState.
    void writeHeaderStart();
    void writeHeader();
    void writeCamerasStart();
    void writeCameras();
    void writeFramesStart();
    void writeFrames();
    void writeHighlightsStart();
    void writeHighlights();
    void writeInputStart();
    void writeInput();
    void writeSnapShotsStart();
    void writeSnapShots();
    void writePadStart();
    void writePad();
    void writeCheckSumStart();
    void writeCheckSum();
    ~cReplay();
    void reset();
    void freeSaveBuffers();
    void finishSave();
    cReplayFrame* getFrame(int index);
    int getFrameIndex(cReplayFrame* frame);
    int getNumFrames();
    int countFrames();
    int getLastFrameIndex();
    void cancelSnapShots();
    void stopReplay();
    void applyCamera();
    int addCameraCut(unsigned int tick);
    void updateCameraCut(unsigned int tick);
    int hasCameraRoom();
    int removeCameraCut(int arg);
    void initCameras();
    void freeReplayFrame(cReplayFrame* frame);
    cReplayFrame* findFrameToFree(cReplayFrame* frame);
    void freeOneReplayFrame();
    bool load(char** data);
    cHighlight* allocHighlight(unsigned int tick, int player);
    void freeHighlight(int player, cHighlight* slot);
    void removeSnapShot(cHighlightRecorder* player);
    // Gives the first free input cache a new cache, or 0 when all four are taken (SSX 3's addCache).
    cReplayCache* addCache();
    // Deletes the cache (SSX 3's removeCache).
    void removeCache(cReplayCache* cache);
    void endHighlight();
    cReplayFrame* saveFrame(int unknown, int ticks, int arg); // three arguments in this game
    void startReplay(int unused, cHighlightPlaylist* list);
    void holdForPlayback(); // descriptive name; as the replay's overlay opens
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
    cHighlight* findHighlight(int player, unsigned int ticks);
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
    /* 0x20 */ tReplayCommand Cmd;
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
    /* 0x5D7C */ int WriteState; // a tReplayWriteState
    // Without Tricky's checksum; checked where the save functions use them.
    /* 0x5D80 */ int WriteSize; // bytes in the write block so far (SSX 3 name)
    /* 0x5D84 */ int WriteIndex;
    /* 0x5D88 */ int WriteIndexMax;
    /* 0x5D8C */ int WriteSaveSize;
    /* 0x5D90 */ int WriteRemaining;
    /* 0x5D94 */ int WritePadSize; // zeroes that fill the block after the last data
    /* 0x5D98 */ cReplayFrame* WriteFrame; // the next frame to save (SSX 3 name)
    /* 0x5D9C */ char* WriteBlockData; // the frame block to save next (SSX 3 name)
    /* 0x5DA0 */ struct tReplayCmdBlock* WriteCmdBlock; // the commands to save next
    /* 0x5DA4 */ tReplayCacheSave* WriteCacheSave; // the cache header to save next (SSX 3 name)
};

class cReplayCache;
extern "C" void resetReplayCache(cReplayCache* cache);

#endif /* REPLAY_REPLAY_H */
