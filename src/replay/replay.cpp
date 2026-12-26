#include "common.h"

#ifdef SKIP_ASM
#include "bxassert.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/bxobjnode.h"
#include "replay/replay.h"
#include "ai/aiworld.h"
#include "replay/frame.h"
#include "replay/replaycache.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "object/counternode.h"
#include "object/animobject.h"
#include "realmem.h"
#include "bx/blockman.h"
#include "bx/appman.h"
#include "main/game.h"
#include "object/nodereplay.h"
#include "world/coursedata.h"
#include "ui/overlaytextcolours.h"
#include <huff.h>
#include <string.h>

// How a world instance is saved in a replay frame with its node: its id, its flags and whether the node drives it.
struct tReplayRefRecord {
    /* 0x0 */ tInstanceId Id;
    /* 0x4 */ unsigned short Flags;
    /* 0x8 */ int Valid;
};

// The base the replay saves pointers against: they are the scripts'.
static inline char* replayPointerBase() { return reinterpret_cast<char*>(gCourseData.Scripts); }

extern "C" int getReplaySaveSize(cReplay* replay); // the bytes a save takes

// Descriptive name: the number of players (the AI manager's word at 0x80).
static inline int playerCount(cGame* game)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(game->AI) + 0x80);
}

// Descriptive name: the frame a highlight starts at.
static inline cReplayFrame* highlightFrame(cHighlight* slot)
{
    ASSERT(slot);
    return slot->Frame;
}

// The rider the AI manager's view entry (from 0x90) leads to, 0 for none.
static inline cBoarder* replayViewRider(cGame* game, int player)
{
    struct tViews { char Unknown00[0x90]; cBoarder** Entries[4]; };
    cBoarder** entry = reinterpret_cast<tViews*>(game->AI)->Entries[player];
    return entry ? *entry : 0;
}
static inline int replayRiderIndex(cBoarder* rider)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x390);
}
void getReplayCamera(float* yaw, float* pitch, float* distance, float* fieldOfView, int* rider);
void setReplayCamera(float yaw, float pitch, float distance, float fieldOfView, int rider, int update);


class cBxCamera;
extern "C" void stopScript(cBxCamera* camera);

// The buckets a replay frame restores node by node.
extern const int kReplayBuckets[4];
void saveAIRandom(cBxReplayFrame* data);
void restoreAIRandom(cBxReplayFrame* data);

void startReplayCamera(int on);
void setReplayCameraMode(int value);
int getReplayCameraMode();
#include "main/gametable.h"
extern cGameData gGameData;
void startFade();
extern "C" int countCmdBlocks(const cReplayCache* cache);
extern "C" int getRecordingCmdBlock(const cReplayCache* cache);
extern "C" tReplayCmdBlock* newContinuationCmdBlock(cReplayCache* cache, const tControlCmd& cmd);
extern "C" tReplayCmdBlock* newEmptyCmdBlock(cReplayCache* cache);
extern "C" void clearReplayCache(cReplayCache* cache);
extern "C" void appendControlCmd(cReplayCache* cache, const tControlCmd& cmd);
extern "C" void appendCmdBlock(cReplayCache* cache, tReplayCmdBlock* block);
extern "C" tReplayCmdBlock* initContinuationCmdBlock(tReplayCmdBlock* block, cReplayCache* cache,
                                                     const tControlCmd* cmd);
extern "C" tReplayCmdBlock* initEmptyCmdBlock(tReplayCmdBlock* block, cReplayCache* cache);
#endif

INCLUDE_ASM("replay/replay", isPauseAI__C7cReplay);
#ifdef SKIP_ASM
// Whether the AI should hold still for the current replay state (SSX 3's isPauseAI, older layout).
bool cReplay::isPauseAI() const
{
    bool ret = false;
    switch (State) {
    case kGamePlayback:
    case kInstantPlayback:
    case kPlaybackStart:
        if (!NextFrame) {
            ret = true;
        }
        if (!(PlaybackTick < EndRecordTick)) {
            ret = true;
        }
        if (Playlist && !(PlaybackTick < Playlist->getEndTick())) {
            return true;
        }
        break;
    case kPlaybackStep:
        if (!(PlaybackTick < EndRecordTick)) {
            ret = true;
        }
        break;
    case kPlaybackInput:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackLoad:
    case kStartAutoReplay:
        ret = true;
        break;
    case kGameRecording:
    case kPreRace:
    case kStartRace:
    case kStartRace1:
    case kReplayEnd:
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", rewind__7cReplay);
#ifdef SKIP_ASM
// Goes back to the start, or to the start of the playlist's highlight.
void cReplay::rewind()
{
    NextFrame = 0;
    if (Playlist) {
        PlaybackTick = Playlist->getStartTick();
        PlaybackFrame = Playlist->getCurrentFrame();
    } else {
        PlaybackTick = 0;
        PlaybackFrame = FirstFrame;
    }
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", lastFrame__7cReplay);
#ifdef SKIP_ASM
// Goes to the last frame, or to the start of the playlist's highlight.
void cReplay::lastFrame()
{
    NextFrame = 0;
    if (Playlist) {
        PlaybackTick = Playlist->getStartTick();
        PlaybackFrame = Playlist->getCurrentFrame();
    } else {
        cReplayFrame* frame = findFrame(100000000);
        PlaybackFrame = frame;
        PlaybackTick = frame->FrameStartTick;
    }
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", purge__7cReplay);
#ifdef SKIP_ASM
// Empties the replay: the players' slots, then the blocks of its frames.
void cReplay::purge()
{
    for (int i = 0; i < 4; i++) {
        cHighlightRecorder* record = *(HighlightRecorders + i);
        ASSERT(this);
        if (record) {
            record->freeHighlights();
        }
        for (int j = 0; j < NumHighlights[i]; j++) {
            Highlights[i][j]->purge();
        }
        NumHighlights[i] = 0;
    }
    for (cReplayFrame* frame = FirstFrame; frame; frame = frame->Next) {
        frame->clearFrame();
    }
    FirstFrame = 0;
}
#endif

INCLUDE_ASM("replay/replay", saveFrame__7cReplayiii);
#ifdef SKIP_ASM
// Saves a new frame, after the last or (when asked) in tick order; 0 once the replay has failed.
cReplayFrame* cReplay::saveFrame(int insert, int ticks, int always)
{
    ASSERT(insert >= 0); // compiles to nothing; only with it does the function match
    if (!ReplayError || always) {
        cReplayFrame* frame = allocReplayFrame();
        if (insert) {
            ASSERT(LastFrame);
            cReplayFrame* p;
            for (p = FirstFrame; p->Next; p = p->Next) {
                if (static_cast<unsigned int>(ticks) < p->Next->FrameStartTick) {
                    break;
                }
            }
            if (p->Next) {
                p->Next->Prev = frame;
            }
            frame->Next = p->Next;
            p->Next = frame;
            frame->Prev = p;
            if (!frame->Next) {
                LastFrame = frame;
            }
        } else {
            if (!LastFrame) {
                ASSERT(!FirstFrame);
                FirstFrame = frame;
            } else {
                LastFrame->Next = frame;
                frame->Prev = LastFrame;
            }
            LastFrame = frame;
        }
        saveFrame(frame, insert, ticks);
        if (insert) {
            frame->IsInserted = kTrue;
        }
        gApplication.getGame()->OverlapMan->sortEdges();
        gApplication.getGame()->OverlapMan->sortPairs();
        return frame;
    }
    gApplication.getGame()->OverlapMan->sortEdges();
    gApplication.getGame()->OverlapMan->sortPairs();
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", saveFrame__7cReplayP12cReplayFrameii);
#ifdef SKIP_ASM
// Writes the game's state into the frame's block (SSX 3's saveFrame, older layout).
void cReplay::saveFrame(cReplayFrame* frame, int unused, int ticks)
{
    frame->FrameType = 1;
    frame->beginWrite();
    saveAIRandom(frame);
    frame->FrameStartTick = ticks;
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(kReplayBuckets[i]); node; node =
             gBucketMan.next(node, kReplayBuckets[i])) {
            node->writeToReplayFrame(frame);
        }
    }
    saveBucket(frame, kBucket_Objects);
    saveBucket(frame, kBucket_Emitters);
    saveDeadBucket(frame);
    frame->FrameType = 0;
}
#endif

INCLUDE_ASM("replay/replay", restoreFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// Puts the game back to a frame of the replay.
void cReplay::restoreFrame(cReplayFrame* frame)
{
    ASSERT(State != kReplayEnd);
    ASSERT(PlaybackFrame);
    restoreFrame(reinterpret_cast<cBxReplayFrame*>(frame));
}
#endif

INCLUDE_ASM("replay/replay", saveBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Saves how many object nodes the bucket holds, then each node's state.
void cReplay::saveBucket(cBxReplayFrame* data, int bucket)
{
    tNumObj numobj;
    numobj.clear();
    cBxObjNode* node = gBucketMan.first(bucket);
    for (; node; node = gBucketMan.next(node, bucket)) {
        numobj.Count++;
    }
    data->write(reinterpret_cast<const char*>(&numobj), sizeof(numobj));
    if (numobj.Count > 0) {
        for (node = gBucketMan.first(bucket); node; node = gBucketMan.next(node, bucket)) {
            node->writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreFrame__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
// Puts the game back to the state the frame's block holds (SSX 3's restoreFrame).
void cReplay::restoreFrame(cBxReplayFrame* data)
{
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(kBucket_Emitters);
    data->beginRead();
    restoreAIRandom(data);
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(kReplayBuckets[i]); node; node =
             gBucketMan.next(node, kReplayBuckets[i])) {
            node->readFromReplayFrame(data);
        }
    }
    restoreBucket(data, kBucket_Objects);
    restoreBucket(data, kBucket_Emitters);
    restoreDeadBucket(data);
}
#endif

INCLUDE_ASM("replay/replay", restoreBucket__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Makes the objects that saveBucket saved again.
void cReplay::restoreBucket(cBxReplayFrame* data, int bucket)
{
    int header[2];
    data->read(reinterpret_cast<char*>(header), 8);
    for (int i = 0; i < header[0]; i++) {
        restoreObject(data, bucket);
    }
    gBucketMan.mergeBucket(bucket);
}
#endif

#ifdef SKIP_ASM
#endif

INCLUDE_ASM("replay/replay", restoreObject__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Makes the node the frame's next object record describes; the node's constructor reads the record.
void cReplay::restoreObject(cBxReplayFrame* data, int bucket)
{
    switch (data->peekObjNodeType()) {
    case ATYPE_DEBOUNCE:
        new ("Debounce", 0x40000000) cDebounceNode(bucket, data);
        break;
    case ATYPE_ROLLER:
        new ("Roller", 0x40000000) cRollerNode(bucket, data);
        break;
    case ATYPE_ANIMOBJECT:
        new ("AnimObject", 0x40000000) cAnimObjectNode(bucket, data);
        break;
    case ATYPE_ANIMDELTA:
        new ("AnimDelta", 0x40000000) cAnimDeltaNode(bucket, data);
        break;
    case ATYPE_ANIMCOMBO:
        new ("AnimCombo", 0x40000000) cAnimComboNode(bucket, data);
        break;
    case ATYPE_COUNTER:
        new ("Counter", 0x40000000) cCounterNode(bucket, data);
        break;
    case ATYPE_SCRIPT:
        new ("Script", 0x40000000) cScriptNode(bucket, data);
        break;
    case ATYPE_SPLINEPATH:
        new ("Splinepath", 0x40000000) cSplinePathNode(bucket, data);
        break;
    case ATYPE_BOOST:
        new ("Boost", 0x40000000) cBoostNode(bucket, data);
        break;
    case ATYPE_EMITTER:
        new ("Emitter", 0x40000000) cEmitterNode(bucket, data);
        break;
    case ATYPE_TIMER:
        new ("Timer", 0x40000000) cTimerNode(bucket, data);
        break;
    case ATYPE_RAIL:
        new ("Rail", 0x40000000) cRailNode(bucket, data);
        break;
    case ATYPE_UVSCROLL:
        new ("UVScroll", 0x40000000) cUVScrollNode(bucket, data);
        break;
    case ATYPE_TEXFLIP:
        new ("TexFlip", 0x40000000) cTexFlipNode(bucket, data);
        break;
    case ATYPE_UVSCROLLTEXFLIP:
        new ("UVScrollTexFlip", 0x40000000) cUVScrollTexFlipNode(bucket, data);
        break;
    case ATYPE_FENCE:
        new ("Fence", 0x40000000) cFenceNode(bucket, data);
        break;
    case ATYPE_FLAG:
        new ("Flag", 0x40000000) cFlagNode(bucket, data);
        break;
    case ATYPE_CRACKED:
        new ("Cracked", 0x40000000) cCrackedNode(bucket, data);
        break;
    case ATYPE_LAPBOOST:
        new ("LapBoost", 0x40000000) cLapBoostNode(bucket, data);
        break;
    case ATYPE_RANDOMBOOST:
        new ("RandomBoost", 0x40000000) cRandomBoostNode(bucket, data);
        break;
    case ATYPE_CROWDBOX:
        new ("CrowdBox", 0x40000000) cCrowdBoxNode(bucket, data);
        break;
    case ATYPE_ZBOOST:
        new ("ZBoost", 0x40000000) cZBoostNode(bucket, data);
        break;
    case ATYPE_ANIMTEXFLIP:
        new ("AnimTexFlip", 0x40000000) cAnimTexFlipNode(bucket, data);
        break;
    case ATYPE_MESHANIM:
        new ("MeshAnim", 0x40000000) cMeshAnimNode(bucket, data);
        break;
    case ATYPE_TRICKTRIGGER:
        new ("TrickTrigger", 0x40000000) cTrickTriggerNode(bucket, data);
        break;
    case ATYPE_PARTICLE:
        new ("Particle", 0x40000000) cParticleNode(bucket, data);
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", saveDeadBucket__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the ids of the instances that are gone.
void cReplay::saveDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    numobj.clear();
    cBxObjNode* node = gBucketMan.first(kBucket_Dead);
    for (; node; node = gBucketMan.next(node, kBucket_Dead)) {
        numobj.Count++;
    }
    data->write(reinterpret_cast<const char*>(&numobj), sizeof(numobj));
    if (numobj.Count > 0) {
        for (node = gBucketMan.first(kBucket_Dead); node; node = gBucketMan.next(node, kBucket_Dead)) {
            // Slot 11 gives the instance a controller node drives; its id is at 0xC0.
            const char* instance =
                reinterpret_cast<const char*>(static_cast<cBxTypeObjNode*>(node)->getInstance());
            data->write(instance + 0xC0, 4);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", restoreDeadBucket__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
// Takes them away again.
void cReplay::restoreDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    data->read(reinterpret_cast<char*>(&numobj), sizeof(numobj));
    for (int i = 0; i < numobj.Count; i++) {
        tInstanceId id;
        data->read(reinterpret_cast<char*>(&id), sizeof(id));
        new ("Dead Object", 0x40000000) cDeadNode(findCourseInstance(&gCourseData, id), 0);
    }
}
#endif

INCLUDE_ASM("replay/replay", stepFrame__7cReplayi);
#ifdef SKIP_ASM
// Plays the replay on by one frame; when asked, first restores the frame the playback starts from.
void cReplay::stepFrame(int restart)
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    if (restart) {
        if (Playlist) {
            PlaybackFrame = Playlist->getCurrentFrame();
        } else {
            PlaybackFrame = findFrame(PlaybackTick);
        }
        PlaybackTick = PlaybackFrame->FrameStartTick;
        for (int i = 0; i < 4; i++) {
            if (Caches[i]) {
                Caches[i]->moveTo(PlaybackTick);
            }
        }
        restoreFrame(PlaybackFrame);
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayPopFinish, -1);
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayCountdown, -1);
        gApplication.getGame()->AI->resetAllEffects();
        if (AutoReplay && Playlist) {
            int player = AutoPlaylist.getCurrent()->Player;
            ASSERT(static_cast<unsigned int>(player) < 4);
            cBoarder* rider = replayViewRider(gApplication.getGame(), player);
            float yaw, pitch, distance, fieldOfView;
            int followed;
            getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &followed);
            setReplayCamera(yaw, pitch, distance, fieldOfView, replayRiderIndex(rider), 0);
            setReplayCameraMode(kReplayCamera_TV);
        } else {
            CameraTracks[Player].seek(PlaybackTick);
            applyCamera();
        }
        if (Playlist) {
            startFade();
        }
        gApplication.getGame()->PostAI->poseRiders();
        return;
    }
    if (PlaybackTick >= EndRecordTick) {
        if (AutoReplay) {
            Playlist = 0;
            PlaybackTick = 0;
            rewind();
            stepFrame(1);
        } else {
            PlaybackTick = EndRecordTick;
            State = kPlaybackInput;
        }
        return;
    }
    if (Playlist && PlaybackTick >= Playlist->getEndTick()) {
        if (!Playlist->next()) {
            if (AutoReplay) {
                cGame* game = gApplication.getGame();
                Player = game->LeaderView;
                if (Player < 0) {
                    Player = 0;
                }
                Playlist = 0;
                PlaybackTick = 0;
                rewind();
                stepFrame(1);
                cBoarder* rider = replayViewRider(gApplication.getGame(), Player);
                float yaw, pitch, distance, fieldOfView;
                int followed;
                getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &followed);
                setReplayCamera(yaw, pitch, distance, fieldOfView, replayRiderIndex(rider), 0);
            } else {
                State = kPlaybackInput;
            }
            return;
        }
        rewind();
        stepFrame(1);
    }
    if (CameraTracks[Player].advance(PlaybackTick)) {
        applyCamera();
    }
    if (PlaybackTick % SaveFrameTicks == 0) {
        gApplication.getGame()->PostAI->poseRiders();
    } else if (PlaybackTick % 10 == 0) {
        gApplication.getGame()->OverlapMan->sortEdges();
        gApplication.getGame()->OverlapMan->sortPairs();
    }
    PlaybackTick++;
}
#endif

INCLUDE_ASM("replay/replay", applyCamera__7cReplay);
#ifdef SKIP_ASM
// Gives the watched player's camera cut to the camera.
void cReplay::applyCamera()
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    CameraTracks[Player].applyCamera();
}
#endif

INCLUDE_ASM("replay/replay", addCameraCut__7cReplayUi);
#ifdef SKIP_ASM
// Adds a cut for the watched player; whether it is a new one.
int cReplay::addCameraCut(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    return CameraTracks[Player].addCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", updateCameraCut__7cReplayUi);
#ifdef SKIP_ASM
// Changes the cut that covers the tick.
void cReplay::updateCameraCut(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    CameraTracks[Player].updateCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", hasCameraRoom__7cReplay);
#ifdef SKIP_ASM
// Whether the watched player can have another cut.
int cReplay::hasCameraRoom()
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    return CameraTracks[Player].hasRoom();
}
#endif

INCLUDE_ASM("replay/replay", removeCameraCut__7cReplayi);
#ifdef SKIP_ASM
// Removes the watched player's first cut at the tick or after it; whether there was one.
int cReplay::removeCameraCut(int arg)
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    if (CameraTracks[Player].removeCut(arg)) {
        if (CameraTracks[Player].advance(arg)) {
            applyCamera();
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", initCameras__7cReplay);
#ifdef SKIP_ASM
// Gives every player's cuts the camera as it is.
void cReplay::initCameras()
{
    for (int i = 0; i < 4; i++) {
        CameraTracks[i].init();
    }
}
#endif

INCLUDE_ASM("replay/replay", getFrame__7cReplayi);
#ifdef SKIP_ASM
// A frame by its place in the list.
cReplayFrame* cReplay::getFrame(int index)
{
    cReplayFrame* frame = FirstFrame;
    while (index && frame) {
        frame = frame->Next;
        index--;
    }
    return frame;
}
#endif

INCLUDE_ASM("replay/replay", findFrame__7cReplayUi);
#ifdef SKIP_ASM
// The frame that covers a tick; the frames of other players' highlights don't count.
cReplayFrame* cReplay::findFrame(unsigned int ticks)
{
    cReplayFrame* p;
    for (p = FirstFrame; p->Next; p = p->Next) {
        if (p->FrameStartTick == ticks) {
            if (!p->IsInserted || isHighlightFrame(Player, p)) {
                break;
            }
        }
        if (p->FrameStartTick < ticks && ticks < p->Next->FrameStartTick) {
            if (!p->IsInserted || isHighlightFrame(Player, p)) {
                break;
            }
        }
    }
    return p;
}
#endif

INCLUDE_ASM("replay/replay", findNextFrame__7cReplayUi);
#ifdef SKIP_ASM
// The frame after it, or itself at the end.
cReplayFrame* cReplay::findNextFrame(unsigned int ticks)
{
    cReplayFrame* found = findFrame(ticks);
    cReplayFrame* p = found->Next;
    while (p) {
        if (!p->IsInserted || isHighlightFrame(Player, p)) {
            break;
        }
        p = p->Next;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", findPrevFrame__7cReplayUi);
#ifdef SKIP_ASM
// The frame before it, or itself at the start.
cReplayFrame* cReplay::findPrevFrame(unsigned int ticks)
{
    cReplayFrame* found = findFrame(ticks);
    cReplayFrame* p = found->Prev;
    while (p) {
        if (!p->IsInserted || isHighlightFrame(Player, p)) {
            break;
        }
        p = p->Prev;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", isHighlightFrame__7cReplayiP12cReplayFrame);
#ifdef SKIP_ASM
// Whether a highlight of the player starts from the frame.
int cReplay::isHighlightFrame(int player, cReplayFrame* frame)
{
    ASSERT(static_cast<unsigned int>(player) < 4);
    for (int i = 0; i < NumHighlights[player]; i++) {
        if (Highlights[player][i]->Frame == frame) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getFrameIndex__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
// A frame's place in the list.
int cReplay::getFrameIndex(cReplayFrame* frame)
{
    int index = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (p == frame) {
            return index;
        }
        index++;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getNumFrames__7cReplay);
#ifdef SKIP_ASM
// How many frames there are.
int cReplay::getNumFrames()
{
    if (!LastFrame) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", countFrames__7cReplay);
#ifdef SKIP_ASM
// The same without the one that holds the race while the replay plays.
int cReplay::countFrames()
{
    if (!LastFrame) {
        return 0;
    }
    int count = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (p != SaveFrame) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", getLastFrameIndex__7cReplay);
#ifdef SKIP_ASM
// The place of the last frame.
int cReplay::getLastFrameIndex()
{
    if (!LastFrame) {
        return 0;
    }
    int index = 0;
    for (cReplayFrame* p = FirstFrame; p && p != LastFrame; p = p->Next) {
        index++;
    }
    return index;
}
#endif

INCLUDE_ASM("replay/replay", rewindFrame__7cReplay);
#ifdef SKIP_ASM
// Goes back to the start of the frame that covers the current tick.
void cReplay::rewindFrame()
{
    if (Playlist) {
        PlaybackFrame = Playlist->getCurrentFrame();
    } else {
        PlaybackFrame = findFrame(PlaybackTick);
    }
    PlaybackTick = PlaybackFrame->FrameStartTick;
    for (int i = 0; i < 4; i++) {
        cReplayCache*& cache = Caches[i];
        if (cache) {
            cache->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", nextFrame__7cReplay);
#ifdef SKIP_ASM
// Goes a frame on; not while a playlist plays.
void cReplay::nextFrame()
{
    if (!Playlist) {
        cReplayFrame* frame = findNextFrame(PlaybackTick);
        PlaybackFrame = frame;
        PlaybackTick = frame->FrameStartTick;
        rewindFrame();
    }
}
#endif

INCLUDE_ASM("replay/replay", prevFrame__7cReplay);
#ifdef SKIP_ASM
// Goes a frame back; not while a playlist plays.
void cReplay::prevFrame()
{
    if (!Playlist) {
        cReplayFrame* frame = findPrevFrame(PlaybackTick);
        PlaybackFrame = frame;
        PlaybackTick = frame->FrameStartTick;
        rewindFrame();
    }
}
#endif

INCLUDE_ASM("replay/replay", endReplay__7cReplay);
#ifdef SKIP_ASM
// The race is over: the recording ends at the next update.
void cReplay::endReplay()
{
    if (!EndReplay && !Loaded) {
        ASSERT(SaveFrame);
        cancelSnapShots();
    }
    EndReplay = 1;
}
#endif

INCLUDE_ASM("replay/replay", startRace__7cReplay);
#ifdef SKIP_ASM
// Starts the recording.
void cReplay::startRace()
{
    if (State == kPreRace) {
        State = kStartRace;
    }
}
#endif

INCLUDE_ASM("replay/replay", update__7cReplay);
#ifdef SKIP_ASM
// The replay's step, once a frame.
void cReplay::update()
{
    if (gApplication.getGame()->isPausedOrInMenu()) {
        return;
    }
    if (ShowError > 0) {
        ShowError--;
    }
    int asked = Cmd;
    NextFrame = 0;
    if (asked == kReplayCmd_Pause) {
        State = kPlaybackInput;
    }
    switch (State) {
    case kStartRace:
        gBucketMan.purgeBucket(kBucket_Objects);
        gBucketMan.purgeBucket(kBucket_Dead);
        gBucketMan.purgeBucket(kBucket_Emitters);
        gApplication.getGame()->AIWorld->clear();
        resetCourseObjects(gApplication.getGame()->AIWorld);
        initCameras();
        State = kStartRace1;
        break;
    case kGameRecording:
    case kStartRace1:
        State = kGameRecording;
        SaveFrame = 0;
        if (EndReplay) {
            if (Loaded) {
                break;
            }
            saveFrame(0, RecordTick, 1);
            State = kReplayEnd;
        } else {
            if (RecordTick % SaveFrameTicks == 0) {
                saveFrame(0, RecordTick, 0);
            } else if (RecordTick % 10 == 0 && !startSnapShots()) {
                gApplication.getGame()->OverlapMan->sortEdges();
                gApplication.getGame()->OverlapMan->sortPairs();
            }
            if (!ReplayError) {
                EndRecordTick++;
            }
            RecordTick++;
        }
        break;
    case kPlaybackInput:
        endHighlight();
        processInput();
        break;
    case kInstantPlayback:
        if (PlaybackTick % SaveFrameTicks != 0 && PlaybackTick % 10 == 0) {
            if (beginHighlight()) {
                State = kGamePlayback;
            } else {
                State = kPlaybackInput;
            }
        }
        processInput();
        break;
    case kStartAutoReplay: {
        ASSERT(Loaded || EndReplay);
        AutoPlaylist.gameClear();
        Player = gApplication.getGame()->LeaderView;
        if (Player < 0) {
            Player = 0;
        }
        int count = 0;
        cHighlightRecorder** record = &HighlightRecorders[Player];
        if (*record) {
            for (int j = 0; j < 3; j++) {
                if ((*record)->Highlights[j]) {
                    AutoPlaylist.add((*record)->Highlights[j]);
                    count++;
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            if (i != Player) {
                cHighlightRecorder** other = &HighlightRecorders[i];
                if (*other) {
                    for (int j = 0; j < 3; j++) {
                        if ((*other)->Highlights[j]) {
                            AutoPlaylist.add((*other)->Highlights[j]);
                            count++;
                        }
                    }
                }
            }
        }
        initCameras();
        startReplayCamera(1);
        if (count > 0) {
            startReplay(0, &AutoPlaylist);
        } else {
            startReplay(0, 0);
        }
        State = kGamePlayback;
        AutoReplay = 1;
        break;
    }
    case kPlaybackLoad:
        processInput();
        State = kPlaybackInput;
        break;
    case kPlaybackStep:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackStart:
        State = kPlaybackInput;
        break;
    case kGamePlayback:
    default:
        processInput();
        break;
    case kPreRace:
    case kReplayEnd:
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", processInput__7cReplay);
#ifdef SKIP_ASM
// Carries out the command in Cmd, or plays the next tick.
void cReplay::processInput()
{
    switch (Cmd) {
    case kReplayCmd_NextHighlight:
    case kReplayCmd_PrevHighlight:
        rewind();
        stepFrame(1);
        State = kPlaybackUpdate;
        break;
    case kReplayCmd_FirstFrame:
        Playlist = 0;
        rewind();
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    case kReplayCmd_LastFrame:
        Playlist = 0;
        lastFrame();
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    case kReplayCmd_PrevFrame: {
        Playlist = 0;
        cReplayFrame* frame = findFrame(PlaybackTick);
        PlaybackFrame = frame;
        if (PlaybackTick == frame->FrameStartTick) {
            prevFrame();
        } else if (frame->Next && frame->Next->FrameStartTick == PlaybackTick) {
            prevFrame();
        }
        stepFrame(1);
        if (PlaybackTick) {
            State = kPlaybackUpdate;
        } else {
            State = kPlaybackStepUpdate;
        }
        startFade();
        break;
    }
    case kReplayCmd_NextFrame:
        Playlist = 0;
        if (PlaybackFrame->Next) {
            nextFrame();
            stepFrame(1);
            State = kPlaybackUpdate;
            startFade();
        }
        break;
    case kReplayCmd_Step:
        Playlist = 0;
        stepFrame(0);
        State = kPlaybackStep;
        break;
    case kReplayCmd_Pause:
        State = kPlaybackInput;
        break;
    case kReplayCmd_PlayPause:
        if (State == kPlaybackInput) {
            State = kGamePlayback;
        } else {
            State = kPlaybackInput;
        }
        break;
    case kReplayCmd_RecordHighlight:
        State = kInstantPlayback;
        break;
    default:
        if (State != kPlaybackInput) {
            NextFrame = 1;
            stepFrame(0);
        }
        break;
    }
    Cmd = kReplayCmd_None;
}
#endif

INCLUDE_ASM("replay/replay", startSnapShots__7cReplay);
#ifdef SKIP_ASM
// Starts marking the highlight a player's record asks for; whether one did.
int cReplay::startSnapShots()
{
    ASSERT(State);
    ASSERT(RecordTick % SaveFrameTicks);
    ASSERT(RecordTick % 10);
    for (int i = 0; i < 4; i++) {
        if (HighlightRecorders[i] && HighlightRecorders[i]->update()) {
            cReplayFrame* frame = saveFrame(1, RecordTick, 0);
            HighlightRecorders[i]->holdSlot(frame);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", addSnapShot__7cReplayi);
#ifdef SKIP_ASM
// Makes the record of a player in the first free place, or gives 0 when all four are taken.
cHighlightRecorder* cReplay::addSnapShot(int player)
{
    for (int i = 0; i < 4; i++) {
        if (HighlightRecorders[i] == 0) {
            HighlightRecorders[i] = new ("PlayerSnapShot", 0x08000000) cHighlightRecorder(player);
            return HighlightRecorders[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeSnapShot__7cReplayP18cHighlightRecorder);
#ifdef SKIP_ASM
// Deletes a player's record and frees its place.
void cReplay::removeSnapShot(cHighlightRecorder* player)
{
    int i = 0;
    cHighlightRecorder** p = HighlightRecorders;
    do {
        if (*p == player) {
            if (*p) {
                delete *p;
            }
            *p = 0;
            break;
        }
        i++;
        p++;
    } while (i < 4);
}
#endif

INCLUDE_ASM("replay/replay", setPlaylist__7cReplayP18cHighlightPlaylist);
#ifdef SKIP_ASM
// Has the replay follow a list of highlights, or none.
void cReplay::setPlaylist(cHighlightPlaylist* arg)
{
    Playlist = arg;
    if (arg) {
        rewind();
        stepFrame(1);
    }
}
#endif

INCLUDE_ASM("replay/replay", startReplay__7cReplayiP18cHighlightPlaylist);
#ifdef SKIP_ASM
// Starts an instant replay, of the whole run or of the slots listed.
void cReplay::startReplay(int unused, cHighlightPlaylist* list)
{
    cancelSnapShots();
    if (!Loaded && !SaveFrame) {
        SaveFrame = saveFrame(1, RecordTick, 1);
    }
    Playlist = list;
    Cmd = kReplayCmd_None;
    AutoReplay = 0;
    State = kPlaybackStart;
    rewind();
    stepFrame(1);
}
#endif

INCLUDE_ASM("replay/replay", stopReplay__7cReplay);
#ifdef SKIP_ASM
// Goes back to the race as it was when the replay started.
void cReplay::stopReplay()
{
    if (AutoReplay) {
        Player = 0;
        startReplayCamera(0);
    }
    AutoReplay = 0;
    cancelSnapShots();
    if (Loaded) {
        ASSERT(SaveFrame);
    } else {
        cReplayFrame* frame = SaveFrame;
        ASSERT(frame != 0);
        ASSERT(State != kReplayEnd);
        Playlist = 0;
        restoreFrame(frame);
        if (EndReplay) {
            gApplication.getGame()->PostAI->poseRiders();
            State = kReplayEnd;
        } else {
            freeReplayFrame(SaveFrame);
            SaveFrame = 0;
            gApplication.getGame()->PostAI->poseRiders();
            State = kGameRecording;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", addCache__7cReplay);
#ifdef SKIP_ASM
// As addSnapShot, for a player's commands.
cReplayCache* cReplay::addCache()
{
    for (int i = 0; i < 4; i++) {
        if (Caches[i] == 0) {
            Caches[i] = new ("ReplayCache", 0x08000000) cReplayCache;
            return Caches[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeCache__7cReplayP12cReplayCache);
#ifdef SKIP_ASM
// Deletes it and frees its place.
void cReplay::removeCache(cReplayCache* cache)
{
    int i = 0;
    cReplayCache** p = Caches;
    do {
        if (*p == cache) {
            if (*p) {
                delete *p;
            }
            *p = 0;
            break;
        }
        i++;
        p++;
    } while (i < 4);
}
#endif

INCLUDE_ASM("replay/replay", fillSaveInfo__7cReplayP15cReplaySaveInfo);
#ifdef SKIP_ASM
// What the panel shows about the recording.
void cReplay::fillSaveInfo(cReplaySaveInfo* info)
{
    info->clear();
    info->NumFrames = getNumFrames();
    info->Length = EndRecordTick;
    int i = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (!p->IsInserted || p == SaveFrame) {
            info->FrameTicks[i] = p->getFrameStartTick();
        }
        i++;
    }
    info->SlotCount = 0;
    ASSERT(static_cast<unsigned int>(Player) < 4);
    for (int j = 0; j < NumHighlights[Player]; j++) {
        info->Slots[info->SlotCount++] = Highlights[Player][j];
    }
    info->CameraTrack = &CameraTracks[Player];
}
#endif

INCLUDE_ASM("replay/replay", allocHighlight__7cReplayUii);
#ifdef SKIP_ASM
// Takes a free slot for the player and puts it in tick order; 0 when the player holds sixteen already.
cHighlight* cReplay::allocHighlight(unsigned int tick, int player)
{
    ASSERT(static_cast<unsigned int>(player) < 4);
    if (NumHighlights[player] >= kMaxHighlights) {
        return 0;
    }
    ASSERT(FreeHighlights);
    for (int i = 0; i < NumHighlights[player]; i++) {
        ASSERT(Highlights[player][i]->Frame);
        if (highlightFrame(Highlights[player][i])->FrameStartTick >= tick) {
            cHighlight* slot = FreeHighlights;
            slot->Player = player;
            slot->Duration = 0;
            FreeHighlights = slot->NextFree;
            slot->Frame = 0;
            slot->NextFree = 0;
            slot->Score = 0.0f;
            for (int j = NumHighlights[player] - 1; j >= i; j--) {
                Highlights[player][j + 1] = Highlights[player][j];
            }
            Highlights[player][i] = slot;
            NumHighlights[player]++;
            return slot;
        }
    }
    cHighlight* slot = FreeHighlights;
    slot->Player = player;
    slot->Duration = 0;
    FreeHighlights = slot->NextFree;
    slot->NextFree = 0;
    Highlights[player][NumHighlights[player]++] = slot;
    slot->Score = 0.0f;
    slot->Frame = 0;
    return slot;
}
#endif

INCLUDE_ASM("replay/replay", freeHighlight__7cReplayiP10cHighlight);
#ifdef SKIP_ASM
// Gives a player's slot back to the free ones.
void cReplay::freeHighlight(int player, cHighlight* slot)
{
    for (int i = 0; i < NumHighlights[player]; i++) {
        if (slot == Highlights[player][i]) {
            slot->NextFree = FreeHighlights;
            FreeHighlights = slot;
            for (int j = i; j < NumHighlights[player] - 1; j++) {
                Highlights[player][j] = Highlights[player][j + 1];
            }
            NumHighlights[player]--;
            return;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", findHighlight__7cReplayiUi);
#ifdef SKIP_ASM
// The player's highlight that starts at the tick.
cHighlight* cReplay::findHighlight(int player, unsigned int ticks)
{
    for (int i = 0; i < NumHighlights[player]; i++) {
        cHighlight* slot = Highlights[player][i];
        if (slot->Frame->FrameStartTick == ticks) {
            return slot;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", canAddHighlight__7cReplay);
#ifdef SKIP_ASM
// Whether the current tick can go into a slot: -1 at the end, 1 inside one the player holds, else whether a slot
// is left.
int cReplay::canAddHighlight()
{
    if (PlaybackTick == EndRecordTick) {
        return -1;
    }
    ASSERT(static_cast<unsigned int>(Player) < 4);
    int i;
    for (i = 0; i < NumHighlights[Player]; i++) {
        int ticks = PlaybackTick - Highlights[Player][i]->Frame->FrameStartTick;
        if (ticks >= 0 && ticks <= Highlights[Player][i]->Duration) {
            break;
        }
    }
    if (i < NumHighlights[Player]) {
        return 1;
    }
    return NumHighlights[Player] < kMaxHighlights;
}
#endif

INCLUDE_ASM("replay/replay", beginHighlight__7cReplay);
#ifdef SKIP_ASM
// Starts keeping a slot for the player being watched, from the current tick; whether it did.
int cReplay::beginHighlight()
{
    if (RecordingHighlight) {
        return 0;
    }
    if (PlaybackTick == EndRecordTick) {
        return 0;
    }
    ASSERT(static_cast<unsigned int>(Player) < 4);
    int i;
    for (i = 0; i < NumHighlights[Player]; i++) {
        int ticks = PlaybackTick - Highlights[Player][i]->Frame->FrameStartTick;
        if (ticks >= 0 && ticks <= Highlights[Player][i]->Duration + 11) {
            break;
        }
    }
    if (i < NumHighlights[Player]) {
        RecordingStartTick = PlaybackTick;
        RecordingHighlight = Highlights[Player][i];
        RecordingHighlight->Duration = PlaybackTick - Highlights[Player][i]->Frame->FrameStartTick;
        return 1;
    }
    cHighlight* slot = allocHighlight(PlaybackTick, Player);
    if (slot) {
        RecordingHighlight = slot;
        RecordingStartTick = PlaybackTick;
        cReplayFrame* frame = saveFrame(1, PlaybackTick, 0);
        slot->Duration = 0;
        slot->Frame = frame;
        slot->Score = 0.0f;
        slot->Player = Player;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", cancelSnapShots__7cReplay);
#ifdef SKIP_ASM
// Gives up the highlights that are being recorded.
void cReplay::cancelSnapShots()
{
    for (int i = 0; i < 4; i++) {
        cHighlightRecorder*& player = HighlightRecorders[i];
        if (player) {
            player->cancel();
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", endHighlight__7cReplay);
#ifdef SKIP_ASM
// Ends the slot being recorded, taking in the later slots it now covers.
void cReplay::endHighlight()
{
    if (RecordingHighlight) {
        int player = RecordingHighlight->Player;
        ASSERT(static_cast<unsigned int>(player) < 4);
        ASSERT(PlaybackTick >= RecordingStartTick);
        RecordingHighlight->Duration += PlaybackTick - RecordingStartTick;
        unsigned int start = RecordingHighlight->Frame->FrameStartTick;
        unsigned int end = PlaybackTick;
        for (int i = 0; i < NumHighlights[player]; i++) {
            cHighlight* other = Highlights[player][i];
            if (other != RecordingHighlight) {
                unsigned int tick = other->Frame->FrameStartTick;
                if (tick >= start && tick < end) {
                    int over = end - tick;
                    over = other->Duration - over;
                    if (over > 0) {
                        RecordingHighlight->Duration += over;
                    }
                    cHighlightRecorder*& recorder = HighlightRecorders[player];
                    ASSERT(recorder);
                    recorder->forgetHighlight(Highlights[player][i]);
                    Highlights[player][i]->purge();
                    freeHighlight(player, Highlights[player][i]);
                    i--;
                }
            }
        }
    }
    RecordingHighlight = 0;
}
#endif

INCLUDE_ASM("replay/replay", removeHighlight__7cReplay);
#ifdef SKIP_ASM
// Gives up the player's first highlight that ends at the current tick or later: the one that covers it, or else the
// next one. Whether there was one.
int cReplay::removeHighlight()
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    for (int i = 0; i < NumHighlights[Player]; i++) {
        cHighlight* slot = Highlights[Player][i];
        int ticks = PlaybackTick - slot->Frame->FrameStartTick;
        if (slot->Duration >= ticks) {
            cHighlightRecorder* record = *(HighlightRecorders + Player);
            ASSERT(this);
            record->forgetHighlight(slot);
            Highlights[Player][i]->purge();
            freeHighlight(Player, Highlights[Player][i]);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", __12cReplayCache);
#ifdef SKIP_ASM
// Without commands.
cReplayCache::cReplayCache()
{
    reset();
}
#endif

INCLUDE_ASM("replay/replay", _$_12cReplayCache);
#ifdef SKIP_ASM
// Frees the blocks.
cReplayCache::~cReplayCache()
{
    clearReplayCache(this);
}
#endif

INCLUDE_ASM("replay/replay", reset__12cReplayCache);
#ifdef SKIP_ASM
// Forgets the blocks without freeing them.
void cReplayCache::reset()
{
    Current = 0;
    RecordCursor = 0;
    PlaybackBlock = 0;
    PlaybackCursor = 0;
    PlaybackLeft = 0;
    Last = 0;
    First = 0;
}
#endif

INCLUDE_ASM("replay/replay", resetReplayCache);
#ifdef SKIP_ASM
// Frees the blocks and starts afresh.
extern "C" void resetReplayCache(cReplayCache* cache)
{
    clearReplayCache(cache);
    cache->reset();
}
#endif

INCLUDE_ASM("replay/replay", clearReplayCache);
#ifdef SKIP_ASM
// Frees the blocks.
extern "C" void clearReplayCache(cReplayCache* cache)
{
    tReplayCmdBlock* block;
    while ((block = cache->First) != 0) {
        cache->First = block->Next;
        delete reinterpret_cast<cHighlight*>(block);
    }
    cache->Last = 0;
    cache->First = 0;
}
#endif

INCLUDE_ASM("replay/replay", moveTo__12cReplayCacheUi);
#ifdef SKIP_ASM
// Finds the command that covers a tick; false past the last.
bool cReplayCache::moveTo(unsigned int ticks)
{
    tReplayCmdBlock* block;
    int count = 0;
    unsigned int total = 0;
    for (block = First; block; block = block->Next) {
        int i;
        for (i = 0; i < kBlockCommands && count < RecordCursor; i++, count++) {
            total += block->Counts[i];
            if (ticks < total) {
                break;
            }
        }
        if (i < kBlockCommands) {
            break;
        }
    }
    if (!block || count >= RecordCursor) {
        return false;
    }
    PlaybackLeft = total - ticks;
    PlaybackCursor = count;
    PlaybackBlock = block;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", updateControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
// A player's command of this tick: recorded while he plays, replaced by the recorded one in a replay.
bool cReplayCache::updateControlCmd(tControlCmd& cmd)
{
    bool ret = false;
    switch (gApplication.getGame()->Replay->State) {
    case kGameRecording:
        if (gApplication.getGame()->Replay->EndReplay || gApplication.getGame()->Replay->Loaded
            || gApplication.getGame()->Replay->ReplayError) {
            break;
        }
        addControlCmd(cmd);
        ret = true;
    case kPlaybackInput:
    case kPlaybackUpdate:
    case kPlaybackStepUpdate:
    case kPlaybackStart:
    case kPlaybackLoad:
    case kStartAutoReplay:
    case kPreRace:
    case kStartRace:
    case kStartRace1:
    case kReplayEnd:
        break;
    case kGamePlayback:
    case kInstantPlayback:
    case kPlaybackStep:
        ret = getControlCmd(cmd);
        break;
    }
    return ret;
}
#endif

INCLUDE_ASM("replay/replay", newContinuationCmdBlock);
#ifdef SKIP_ASM
// Descriptive name: marks the replay as failed for want of room.
static inline void replayFull(cReplay* replay)
{
    replay->ReplayError = true;
    replay->ShowError = 0xB4;
}

// A new block that carries the command on, or 0 (and the replay marked as failed) with the pool used up.
extern "C" tReplayCmdBlock* newContinuationCmdBlock(cReplayCache* cache, const tControlCmd& cmd)
{
    tReplayCmdBlock* block = initContinuationCmdBlock(
        static_cast<tReplayCmdBlock*>(operator new(sizeof(tReplayCmdBlock), "CmdFrameList", 0x28000000)), cache, &cmd);
    if (!block) {
        replayFull(gApplication.getGame()->Replay);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", newEmptyCmdBlock);
#ifdef SKIP_ASM
// An empty block at the end of the cache.
extern "C" tReplayCmdBlock* newEmptyCmdBlock(cReplayCache* cache)
{
    return initEmptyCmdBlock(
        static_cast<tReplayCmdBlock*>(operator new(sizeof(tReplayCmdBlock), "CmdFrameList", 0x8000000)), cache);
}
#endif

INCLUDE_ASM("replay/replay", appendControlCmd);
#ifdef SKIP_ASM
// Adds a command that lasts one tick so far. 127 blocks are the most.
extern "C" void appendControlCmd(cReplayCache* cache, const tControlCmd& cmd)
{
    int index = cache->RecordCursor % kBlockCommands;
    if ((cache->RecordCursor - 1) % kBlockCommands == kBlockCommands - 1) {
        if (cache->RecordCursor >= 0x6338) {
            replayFull(gApplication.getGame()->Replay);
            return;
        }
        tReplayCmdBlock* block = newContinuationCmdBlock(cache, cmd);
        if (!block) {
            return;
        }
        cache->Current = block;
    } else {
        cache->Current->Counts[index] = 1;
        cache->Current->Commands[index] = cmd;
    }
    cache->RecordCursor++;
}
#endif

INCLUDE_ASM("replay/replay", addControlCmd__12cReplayCacheRC11tControlCmd);
#ifdef SKIP_ASM
// Adds a tick to the last command when nothing changed, else a new command.
static inline bool differ(const tControlCmd& a, const tControlCmd& b)
{
    for (int i = 0; i < 1; i++) {
        if (reinterpret_cast<const int*>(&a)[i] != reinterpret_cast<const int*>(&b)[i]) {
            return true;
        }
    }
    return false;
}

bool cReplayCache::addControlCmd(const tControlCmd& cmd)
{
    if (RecordCursor > 0) {
        int index = (RecordCursor - 1) % kBlockCommands;
        if (differ(cmd, Current->Commands[index])) {
            appendControlCmd(this, cmd);
            return true;
        }
        if (Current->Counts[index] < 0xFF) {
            Current->Counts[index]++;
        } else {
            appendControlCmd(this, cmd);
        }
    } else {
        ASSERT(First == 0);
        tReplayCmdBlock* block = newContinuationCmdBlock(this, cmd);
        if (!block) {
            return false;
        }
        Current = block;
        RecordCursor = 1;
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", getControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
// The recorded command of the next tick.
bool cReplayCache::getControlCmd(tControlCmd& cmd)
{
    MEM_fill(&cmd, 0, 4);
    if (PlaybackCursor >= RecordCursor) {
        return false;
    }
    int index = PlaybackCursor % kBlockCommands;
    if (PlaybackLeft <= 0) {
        PlaybackLeft = PlaybackBlock->Counts[index];
    }
    cmd = PlaybackBlock->Commands[index];
    if (--PlaybackLeft <= 0) {
        PlaybackCursor++;
        if (PlaybackCursor % kBlockCommands == 0) {
            PlaybackBlock = PlaybackBlock->Next;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", appendCmdBlock);
#ifdef SKIP_ASM
// Adds a block to the end of the list.
extern "C" void appendCmdBlock(cReplayCache* self, tReplayCmdBlock* block)
{
    if (self->Last) {
        self->Last->Next = block;
        self->Last = block;
    } else {
        self->Last = block;
        self->First = block;
    }
}
#endif

INCLUDE_ASM("replay/replay", getReplayCacheSaveSize);
#ifdef SKIP_ASM
// The bytes the cache takes when saved: a header and a thousand for each block.
extern "C" int getReplayCacheSaveSize(const cReplayCache* cache)
{
    int size = 0x10;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next) {
        size += 0x3E8;
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", loadReplayCache);
#ifdef SKIP_ASM
// Reads what writeInput saved.
extern "C" bool loadReplayCache(cReplayCache* cache, char** data)
{
    int header[4];
    MEM_copy(header, *data, sizeof(header));
    *data += sizeof(header);
    ASSERT(header[0] == kReplayMark_Cache);
    cache->RecordCursor = header[1];
    int i;
    for (i = 0; i < header[2]; i++) {
        tReplayCmdBlock* block = newEmptyCmdBlock(cache);
        MEM_copy(block->Commands, *data, 0x3E8);
        *data += 0x3E8;
        if (i == header[3]) {
            cache->Current = block;
        }
        ASSERT(block); // compiles to nothing; only with it does the function match
    }
    ASSERT(cache->Current);
    return true;
}
#endif

INCLUDE_ASM("replay/replay", countCmdBlocks);
#ifdef SKIP_ASM
// How many blocks there are.
extern "C" int countCmdBlocks(const cReplayCache* cache)
{
    int count = 0;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", getRecordingCmdBlock);
#ifdef SKIP_ASM
// The number of the block being recorded into, or -1.
extern "C" int getRecordingCmdBlock(const cReplayCache* cache)
{
    int result = -1;
    int index = 0;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next, index++) {
        if (block == cache->Current) {
            result = index;
            break;
        }
    }
    ASSERT(result != -1);
    return result;
}
#endif

INCLUDE_ASM("replay/replay", initContinuationCmdBlock);
#ifdef SKIP_ASM
// Sets up a block that starts with a command.
extern "C" tReplayCmdBlock* initContinuationCmdBlock(tReplayCmdBlock* block, cReplayCache* cache,
                                                     const tControlCmd* cmd)
{
    if (block) {
        block->Next = 0;
        block->Counts[0] = 1;
        block->Commands[0] = *cmd;
        appendCmdBlock(cache, block);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", initEmptyCmdBlock);
#ifdef SKIP_ASM
// Sets up a block without commands.
extern "C" tReplayCmdBlock* initEmptyCmdBlock(tReplayCmdBlock* block, cReplayCache* cache)
{
    if (block) {
        block->Next = 0;
        block->Counts[0] = 0;
        *reinterpret_cast<int*>(&block->Commands[0]) = 0;
        appendCmdBlock(cache, block);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", clear__14cBxReplayFrame);
#ifdef SKIP_ASM
// No blocks; those it had aren't freed.
void cBxReplayFrame::clear()
{
    Block = 0;
    WriteBlock = 0;
    WriteData = 0;
    ReadBlock = 0;
    ReadData = 0;
    Size = 0;
    Cursor18.Block = 0;
    Cursor18.Data = 0;
    Cursor20.Block = 0;
    Cursor20.Data = 0;
}
#endif

INCLUDE_ASM("replay/replay", allocBlock__14cBxReplayFrame);
#ifdef SKIP_ASM
// A new block. When the replay's pool is full, the oldest frame that can go is freed first.
tReplayFrameBlock* cBxReplayFrame::allocBlock()
{
    tReplayFrameBlock* block = new ("ReplayBlock", 0x28000000) tReplayFrameBlock;
    if (block == 0) {
        gApplication.getGame()->Replay->freeOneReplayFrame();
        block = new ("ReplayBlock", 0x08000000) tReplayFrameBlock;
    }
    block->Next = 0;
    return block;
}
#endif

INCLUDE_ASM("replay/replay", newBlock__14cBxReplayFrame);
#ifdef SKIP_ASM
// A new block; the pool must have room.
tReplayFrameBlock* cBxReplayFrame::newBlock()
{
    tReplayFrameBlock* block = new ("ReplayBlock", 0x08000000) tReplayFrameBlock;
    block->Next = 0;
    return block;
}
#endif

INCLUDE_ASM("replay/replay", readRewind__14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads from the start.
void cBxReplayFrame::readRewind()
{
    ReadBlock = Block;
    ReadData = Block->Data;
}
#endif

INCLUDE_ASM("replay/replay", writeRewind__14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes from the start; the blocks stay.
void cBxReplayFrame::writeRewind()
{
    if (Block == 0) {
        Block = allocBlock();
    }
    Size = 0;
    WriteBlock = Block;
    WriteData = Block->Data;
}
#endif

INCLUDE_ASM("replay/replay", write__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// Appends to the frame, adding blocks as they fill up.
void cBxReplayFrame::write(const char* data, int size)
{
    int room = writeRoom();
    if (room == 0) {
        nextWriteBlock();
        room = kReplayBlockData;
    }
    if (room >= size) {
        MEM_copy(WriteData, data, size);
        WriteData += size;
        Size += size;
    } else {
        MEM_copy(WriteData, data, room);
        size -= room;
        data += room;
        WriteData += room;
        Size += room;
        while (size >= kReplayBlockData) {
            nextWriteBlock();
            MEM_copy(WriteData, data, kReplayBlockData);
            size -= kReplayBlockData;
            data += kReplayBlockData;
            WriteData += kReplayBlockData;
            Size += kReplayBlockData;
        }
        if (size > 0) {
            nextWriteBlock();
            MEM_copy(WriteData, data, size);
            WriteData += size;
            Size += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", copyFrom__14cBxReplayFrameP14cBxReplayFramei);
#ifdef SKIP_ASM
// Copies size bytes from another frame's read cursor.
void cBxReplayFrame::copyFrom(cBxReplayFrame* from, int size)
{
    char buffer[0x400];
    while (size >= 0x400) {
        from->read(buffer, 0x400);
        size -= 0x400;
        write(buffer, 0x400);
    }
    if (size > 0) {
        from->read(buffer, size);
        write(buffer, size);
    }
}
#endif

INCLUDE_ASM("replay/replay", overwrite__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// Writes over what the frame holds from the write cursor on; no blocks are added.
void cBxReplayFrame::overwrite(const char* data, int size)
{
    int room = writeRoom();
    if (room == 0) {
        ASSERT(WriteBlock->Next);
        WriteBlock = WriteBlock->Next;
        WriteData = WriteBlock->Data;
        room = kReplayBlockData;
    }
    if (room >= size) {
        MEM_copy(WriteData, data, size);
        WriteData += size;
    } else {
        MEM_copy(WriteData, data, room);
        size -= room;
        data += room;
        WriteData += room;
        while (size >= kReplayBlockData) {
            ASSERT(WriteBlock->Next);
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data;
            MEM_copy(WriteData, data, kReplayBlockData);
            size -= kReplayBlockData;
            data += kReplayBlockData;
            WriteData += kReplayBlockData;
        }
        if (size > 0) {
            ASSERT(WriteBlock->Next);
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data;
            MEM_copy(WriteData, data, size);
            WriteData += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", writeSkip__14cBxReplayFramei);
#ifdef SKIP_ASM
// Moves the write cursor on by size bytes, adding blocks where there are none.
void cBxReplayFrame::writeSkip(int size)
{
    int room = writeRoom();
    if (room == 0) {
        if (WriteBlock->Next == 0) {
            WriteBlock->Next = allocBlock();
        }
        WriteBlock = WriteBlock->Next;
        WriteData = WriteBlock->Data;
        room = kReplayBlockData;
    }
    if (room >= size) {
        WriteData += size;
        Size += size;
    } else {
        size -= room;
        WriteData += room;
        Size += room;
        while (size >= kReplayBlockData) {
            if (WriteBlock->Next == 0) {
                WriteBlock->Next = allocBlock();
            }
            size -= kReplayBlockData;
            Size += kReplayBlockData;
            WriteBlock = WriteBlock->Next;
            WriteData = reinterpret_cast<char*>(WriteBlock) + 0x400;
        }
        if (size > 0) {
            if (WriteBlock->Next == 0) {
                WriteBlock->Next = allocBlock();
            }
            Size += size;
            WriteBlock = WriteBlock->Next;
            char (&data)[sizeof(WriteBlock->Data)] = WriteBlock->Data;
            WriteData = data + size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", read__14cBxReplayFramePci);
#ifdef SKIP_ASM
// Reads from the read cursor on, following the chain of blocks.
void cBxReplayFrame::read(char* data, int size)
{
    int room = readRoom();
    if (room == 0) {
        nextReadBlock();
        room = kReplayBlockData;
    }
    if (room < size) {
        MEM_copy(data, ReadData, room);
        size -= room;
        data += room;
        nextReadBlock();
        while (size >= kReplayBlockData) {
            ASSERT(ReadBlock != 0);
            MEM_copy(data, ReadData, kReplayBlockData);
            size -= kReplayBlockData;
            data += kReplayBlockData;
            nextReadBlock();
        }
        if (size > 0) {
            ASSERT(ReadBlock != 0);
            MEM_copy(data, ReadData, size);
            ReadData += size;
        }
    } else {
        MEM_copy(data, ReadData, size);
        ReadData += size;
    }
}
#endif

INCLUDE_ASM("replay/replay", peekReplayData__14cBxReplayFramePci);
#ifdef SKIP_ASM
// Reads without moving the read cursor.
void cBxReplayFrame::peekReplayData(char* data, int size)
{
    tReplayFrameBlock* readBlock = ReadBlock;
    char* readData = ReadData;
    read(data, size);
    ReadBlock = readBlock;
    ReadData = readData;
}
#endif

INCLUDE_ASM("replay/replay", readSkip__14cBxReplayFramei);
#ifdef SKIP_ASM
// Moves the read cursor on by size bytes.
void cBxReplayFrame::readSkip(int size)
{
    int room = readRoom();
    if (room == 0) {
        nextReadBlock();
        room = kReplayBlockData;
    }
    if (room < size) {
        size -= room;
        nextReadBlock();
        while (size >= kReplayBlockData) {
            ASSERT(ReadBlock);
            size -= kReplayBlockData;
            nextReadBlock();
        }
        if (size > 0) {
            ASSERT(ReadBlock != 0);
            ReadData += size;
        }
    } else {
        ReadData += size;
    }
}
#endif

INCLUDE_ASM("replay/replay", peekObjNodeType__14cBxReplayFrame);
#ifdef SKIP_ASM
// The third word of the 12-byte record at the read cursor (a node's type), without moving the cursor.
int cBxReplayFrame::peekObjNodeType()
{
    int record[3];
    // The cursor's address is taken before the test and again after the read, as retail does.
    tReplayFrameCursor* cursor = &Cursor18;
    ASSERT(ReadBlock != 0 && ReadData != 0);
    cursor->Data = ReadData;
    cursor->Block = ReadBlock;
    read(reinterpret_cast<char*>(record), 0xC);
    tReplayFrameCursor* after = &Cursor18;
    ASSERT(after->Block != 0 && after->Data != 0);
    ReadBlock = after->Block;
    ReadData = after->Data;
    return record[2];
}
#endif

INCLUDE_ASM("replay/replay", getCapacity__14cBxReplayFrame);
#ifdef SKIP_ASM
// The room in the frame's blocks.
int cBxReplayFrame::getCapacity()
{
    int size = 0;
    for (tReplayFrameBlock* block = Block; block != 0; block = block->Next) {
        size += kReplayBlockData;
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", loadBlock__14cBxReplayFramePPcPCc);
#ifdef SKIP_ASM
// Reads a saved frame's blocks: header is what was saved before them, *data moves past them.
bool cBxReplayFrame::loadBlock(char** data, const char* header)
{
    tReplayBlocksSave save;
    MEM_copy(&save, header, 0x10);
    ASSERT(save.Marker == kReplayMark_Blocks);
    for (int i = 0; i < save.Count; i++) {
        tReplayFrameBlock* block = newBlock();
        if (WriteBlock != 0) {
            WriteBlock->Next = block;
            WriteBlock = block;
        } else {
            WriteBlock = block;
            Block = block;
        }
        MEM_copy(block->Data, *data, kReplayBlockData);
        *data += kReplayBlockData;
    }
    ASSERT(WriteBlock);
    Size = save.Size;
    WriteData = &WriteBlock->Data[save.Offset];
    readRewind();
    return true;
}
#endif

INCLUDE_ASM("replay/replay", readReplayInstance__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
// Reads the id of a world instance and gives the instance, or 0 for none.
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    tInstanceId id;
    tInstanceRecord* instance = 0;
    data->read(reinterpret_cast<char*>(&id), 4);
    if (id.Index != 0xFFFF) {
        instance = findCourseInstance(&gCourseData, id);
    }
    return instance;
}
#endif

INCLUDE_ASM("replay/replay", readReplayInstance__FP14cBxReplayFrameP10cBxObjNodeT0);
#ifdef SKIP_ASM
// The same for an instance saved with its node: the node drives the instance again if it did when saved.
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data)
{
    tReplayRefRecord record;
    tInstanceRecord* instance = 0;
    data->read(reinterpret_cast<char*>(&record), 0xC);
    if (record.Id.Index != 0xFFFF) {
        instance = findCourseInstance(&gCourseData, record.Id);
        ASSERT(instance->m_pActiveNode == 0);
        if (record.Valid) {
            instance->m_pActiveNode = static_cast<cControllerNode*>(node);
            instance->m_iFlags = (instance->m_iFlags & 0xFFFF0000) | record.Flags;
        }
    }
    return instance;
}
#endif

INCLUDE_ASM("replay/replay", readReplayEmitterData__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
// Reads a pointer that was saved as an offset in the course.
char* readReplayEmitterData(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return replayPointerBase() + offset;
}
#endif

INCLUDE_ASM("replay/replay", readReplayNodeData__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
// The same again.
char* readReplayNodeData(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return replayPointerBase() + offset;
}
#endif

INCLUDE_ASM("replay/replay", writeReplayInstance__FP14cBxReplayFrameP15tInstanceRecordT0);
#ifdef SKIP_ASM
// Writes the id of a world instance (an index of 0xFFFF for none).
void writeReplayInstance(cBxReplayFrame* unused, tInstanceRecord* item, cBxReplayFrame* data)
{
    tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(item);
    tInstanceId id;
    if (instance != 0) {
        id = instance->Id;
    } else {
        id.Index = 0xFFFF;
    }
    data->write(reinterpret_cast<const char*>(&id), 4);
}
#endif

INCLUDE_ASM("replay/replay", writeReplayInstance__FP14cBxReplayFrameP10cBxObjNodeP15tInstanceRecordT0);
#ifdef SKIP_ASM
// The same with the instance's flags and whether the node drives it.
void writeReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, tInstanceRecord* item, cBxReplayFrame* data)
{
    tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(item);
    tReplayRefRecord record;
    if (instance != 0) {
        record.Id = instance->Id;
        record.Flags = instance->m_iFlags;
        record.Valid = instance->m_pActiveNode == node;
    } else {
        record.Id.Index = 0xFFFF;
        record.Valid = 0;
        record.Flags = 0;
    }
    data->write(reinterpret_cast<const char*>(&record), 0xC);
}
#endif

INCLUDE_ASM("replay/replay", writeReplayEmitterData__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
// Saves a pointer as an offset in the course.
void writeReplayEmitterData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - replayPointerBase();
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", writeReplayNodeData__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
// The same again.
void writeReplayNodeData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - replayPointerBase();
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", purgeBlock__14cBxReplayFrame);
#ifdef SKIP_ASM
// Frees the frame's blocks.
void cBxReplayFrame::purgeBlock()
{
    while (Block != 0) {
        tReplayFrameBlock* block = Block;
        Block = block->Next;
        delete block;
    }
    clear();
}
#endif

INCLUDE_ASM("replay/replay", takeFrom__14cBxReplayFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
// Takes over another frame's blocks and cursors.
void cBxReplayFrame::takeFrom(cBxReplayFrame* from)
{
    clear();
    Block = from->Block;
    WriteData = from->WriteData;
    WriteBlock = from->WriteBlock;
    ReadBlock = from->ReadBlock;
    ReadData = from->ReadData;
    Size = from->Size;
}
#endif

INCLUDE_ASM("replay/replay", purge__12cReplayFrame);
#ifdef SKIP_ASM
// Clears the frame without freeing its blocks.
void cReplayFrame::purge()
{
    dropBlocks();
    resetFrame();
}
#endif

INCLUDE_ASM("replay/replay", clearFrame__12cReplayFrame);
#ifdef SKIP_ASM
// Frees the frame's blocks and clears its fields (SSX 3's cReplayFrame::clearFrame).
void cReplayFrame::clearFrame()
{
    purgeBlock();
    resetFrame();
}
#endif

INCLUDE_ASM("replay/replay", resetFrame__12cReplayFrame);
#ifdef SKIP_ASM
// The frame's fields.
void cReplayFrame::resetFrame()
{
    FrameStartTick = 0;
    clear();
    IsInserted = kFalse;
}
#endif

INCLUDE_ASM("replay/replay", getSaveSize__12cReplayFrame);
#ifdef SKIP_ASM
// The size the frame is saved in.
int cReplayFrame::getSaveSize()
{
    return getCapacity() + 0x1C;
}
#endif

INCLUDE_ASM("replay/replay", loadFrame__12cReplayFramePPc);
#ifdef SKIP_ASM
// Reads a saved frame: its header, then its blocks (SSX 3's loadFrame).
bool cReplayFrame::loadFrame(char** d)
{
    tReplayFrameSave save;
    char* src = *d;
    *d = src + 0x1C;
    MEM_copy(&save, src, 0x1C);
    ASSERT(save.Marker == kReplayMark_Frame);
    loadBlock(d, src + 0xC);
    FrameStartTick = save.Tick;
    IsInserted = static_cast<tBool>(save.IsInserted);
    return true;
}
#endif

INCLUDE_ASM("replay/replay", __18cHighlightRecorderi);
#ifdef SKIP_ASM
// A player's record, empty.
cHighlightRecorder::cHighlightRecorder(int player)
{
    ASSERT(player >= 0 && player < 4);
    Player = player;
    clear();
}
#endif

INCLUDE_ASM("replay/replay", _$_18cHighlightRecorder);
#ifdef SKIP_ASM
// Gives up his highlights.
cHighlightRecorder::~cHighlightRecorder()
{
    freeHighlights();
}
#endif

INCLUDE_ASM("replay/replay", clear__18cHighlightRecorder);
#ifdef SKIP_ASM
// Nothing is being marked, and nothing is kept.
void cHighlightRecorder::clear()
{
    Current = 0;
    HeldHighlight = 0;
    for (int i = 0; i < 3; i++) {
        Highlights[i] = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", freeHighlights__18cHighlightRecorder);
#ifdef SKIP_ASM
// Gives every slot back to the replay.
void cHighlightRecorder::freeHighlights()
{
    dropCurrent();
    for (int i = 0; i < 3; i++) {
        if (Highlights[i]) {
            Highlights[i]->purge();
            ASSERT(Player >= 0 && Player < 4);
            gApplication.getGame()->Replay->freeHighlight(Player, Highlights[i]);
            Highlights[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", reset__18cHighlightRecorder);
#ifdef SKIP_ASM
// The same for a record in use.
void cHighlightRecorder::reset()
{
    Current = 0;
    freeHighlights();
}
#endif

INCLUDE_ASM("replay/replay", update__18cHighlightRecorder);
#ifdef SKIP_ASM
// Moves the marking of a snapshot on a step; 1 when one was started.
int cHighlightRecorder::update()
{
    if (Current == 1) {
        if (gApplication.getGame()->Replay->ReplayError) {
            cancel();
        } else {
            dropCurrent();
            Current = 2;
            return 1;
        }
    } else if (Current == 3) {
        if (gApplication.getGame()->Replay->ReplayError) {
            cancel();
        } else {
            Current = 0;
            if (HeldHighlight) {
                HeldHighlight->setDuration();
            }
            keepHighlight();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", cancel__18cHighlightRecorder);
#ifdef SKIP_ASM
// Gives up the highlight that is being marked.
void cHighlightRecorder::cancel()
{
    dropCurrent();
    Current = 0;
}
#endif

INCLUDE_ASM("replay/replay", dropCurrent__18cHighlightRecorder);
#ifdef SKIP_ASM
// Gives the slot being marked back to the replay.
void cHighlightRecorder::dropCurrent()
{
    if (HeldHighlight) {
        HeldHighlight->purge();
        ASSERT(Player >= 0 && Player < 4);
        gApplication.getGame()->Replay->freeHighlight(Player, HeldHighlight);
        HeldHighlight = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", begin__18cHighlightRecorder);
#ifdef SKIP_ASM
// Starts marking a snapshot, if the replay is recording.
void cHighlightRecorder::begin()
{
    if (!gApplication.getGame()->Replay->ReplayError && !gApplication.getGame()->Replay->isPlayback() &&
        !gApplication.getGame()->Replay->EndReplay) {
        if (Current != 0) {
            cancel();
        } else {
            Current = 1;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", end__18cHighlightRecorder);
#ifdef SKIP_ASM
// Ends the marking of a snapshot.
void cHighlightRecorder::end()
{
    if (!gApplication.getGame()->Replay->ReplayError && !gApplication.getGame()->Replay->isPlayback()) {
        if (Current != 2) {
            cancel();
        } else {
            Current = 3;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", holdSlot__18cHighlightRecorderP12cReplayFrame);
#ifdef SKIP_ASM
// Takes a slot for the frame the snapshot starts at.
void cHighlightRecorder::holdSlot(cReplayFrame* frame)
{
    ASSERT(Player >= 0 && Player < 4);
    HeldHighlight = gApplication.getGame()->Replay->allocHighlight(frame->FrameStartTick, Player);
    if (HeldHighlight == 0) {
        frame->clearFrame();
        cancel();
    } else {
        HeldHighlight->Frame = frame;
    }
}
#endif

INCLUDE_ASM("replay/replay", keepHighlight__18cHighlightRecorder);
#ifdef SKIP_ASM
// Keeps the marked slot if it is better than the worst of the three kept, then starts afresh.
void cHighlightRecorder::keepHighlight()
{
    if (HeldHighlight && HeldHighlight->Frame) {
        int player = HeldHighlight->Player;
        ASSERT(static_cast<unsigned int>(player) < 4);
        if (HeldHighlight->Score > 0.0f) {
            int worst = 0;
            for (int i = 0; i < 3; i++) {
                if (!Highlights[i]) {
                    Highlights[i] = HeldHighlight;
                    HeldHighlight = 0;
                    return;
                }
                if (Highlights[i]->Score < Highlights[worst]->Score) {
                    worst = i;
                }
            }
            if (Highlights[worst]->Score < HeldHighlight->Score) {
                Highlights[worst]->purge();
                gApplication.getGame()->Replay->freeHighlight(player, Highlights[worst]);
                Highlights[worst] = HeldHighlight;
                HeldHighlight = 0;
                return;
            }
        }
    }
    cancel();
}
#endif

INCLUDE_ASM("replay/replay", forgetHighlight__18cHighlightRecorderP10cHighlight);
#ifdef SKIP_ASM
// A highlight is about to be freed.
void cHighlightRecorder::forgetHighlight(cHighlight* slot)
{
    for (int i = 0; i < 3; i++) {
        if (Highlights[i] == slot) {
            Highlights[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", getSaveSize__18cHighlightRecorder);
#ifdef SKIP_ASM
// The size the record is saved in.
int cHighlightRecorder::getSaveSize()
{
    int size = 0x14;
    for (int i = 0; i < 3; i++) {
        if (Highlights[i]) {
            size += Highlights[i]->getSaveSize();
        }
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", save__18cHighlightRecorderPPc);
#ifdef SKIP_ASM
// Saves what the player holds: a header (marker, how many slots, each slot's frame tick), then each slot.
void cHighlightRecorder::save(char** data)
{
    char* dest = *data;
    tHighlightRecorderSave save;
    save.Marker = kReplayMark_Recorder;
    *data = dest + sizeof(save);
    save.Count = 0;
    for (int i = 0; i < 3; i++) {
        if (Highlights[i]) {
            save.Ticks[save.Count++] = Highlights[i]->Frame->FrameStartTick;
        }
    }
    MEM_copy(dest, &save, sizeof(save));
    for (int j = 0; j < 3; j++) {
        if (Highlights[j]) {
            Highlights[j]->save(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", load__18cHighlightRecorderPPc);
#ifdef SKIP_ASM
// Reads what save saved.
bool cHighlightRecorder::load(char** data)
{
    char* src = *data;
    tHighlightRecorderSave save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    ASSERT(save.Marker == kReplayMark_Recorder);
    for (int i = 0; i < save.Count; i++) {
        ASSERT(static_cast<unsigned int>(Player) < 4);
        Highlights[i] = gApplication.getGame()->Replay->findHighlight(Player, save.Ticks[i]);
        ASSERT(this);
        Highlights[i]->load(data);
    }
    HeldHighlight = 0;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", purge__10cHighlight);
#ifdef SKIP_ASM
// Gives the slot's frame back to the replay.
void cHighlight::purge()
{
    if (Frame) {
        gApplication.getGame()->Replay->freeReplayFrame(Frame);
        Frame = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", setDuration__10cHighlight);
#ifdef SKIP_ASM
// Sets how long the snapshot runs: from its frame to now, and a second more.
void cHighlight::setDuration()
{
    ASSERT(Frame != 0);
    Duration = gApplication.getGame()->Replay->RecordTick - Frame->FrameStartTick + 0x3C;
}
#endif

INCLUDE_ASM("replay/replay", getSaveSize__10cHighlight);
#ifdef SKIP_ASM
// The size a slot is saved in.
int cHighlight::getSaveSize()
{
    return 0x18;
}
#endif

INCLUDE_ASM("replay/replay", save__10cHighlightPPc);
#ifdef SKIP_ASM
// Saves the highlight.
void cHighlight::save(char** data)
{
    char* dest = *data;
    tHighlightSave save;
    save.Marker = kReplayMark_Highlight;
    *data = dest + 0x18;
    if (Frame) {
        save.Tick = Frame->FrameStartTick;
        save.Duration = Duration;
        save.Score = Score;
        save.Index = gApplication.getGame()->Replay->getFrameIndex(Frame);
        save.Player = Player;
    } else {
        save.Tick = 0xFFFFFFFF;
        save.Index = -1;
        save.Duration = 0;
        save.Score = 0.0f;
        save.Player = 0;
    }
    MEM_copy(dest, &save, 0x18);
}
#endif

INCLUDE_ASM("replay/replay", load__10cHighlightPPc);
#ifdef SKIP_ASM
// Reads what save saved.
bool cHighlight::load(char** data)
{
    char* src = *data;
    tHighlightSave save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    ASSERT(save.Marker == kReplayMark_Highlight);
    if (save.Index != -1) {
        Frame = gApplication.getGame()->Replay->getFrame(save.Index);
    } else {
        Frame = 0;
    }
    Duration = save.Duration;
    Score = save.Score;
    Player = save.Player;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", startAutoReplay__7cReplay);
#ifdef SKIP_ASM
// The replay behind the results.
void cReplay::startAutoReplay()
{
    if (!AutoReplay && State != kStartAutoReplay) {
        State = kStartAutoReplay;
        stopScript(gApplication.getGame()->Views[0].Camera);
        gpBXAudio->BeginAllRiderSound();
    }
}
#endif

INCLUDE_ASM("replay/replay", stopAutoReplay__7cReplay);
#ifdef SKIP_ASM
// Ends it.
void cReplay::stopAutoReplay()
{
    if (AutoReplay) {
        stopReplay();
        gpBXAudio->StopAllRiderSounds();
    }
    State = kReplayEnd;
}
#endif

#ifdef SKIP_ASM
static inline bool isStateValid(int state) { return state != 0 && state < 10; }
#endif
INCLUDE_ASM("replay/replay", isCameraTarget__7cReplayP8cBoarder);
#ifdef SKIP_ASM
// Whether the replay's camera follows the rider.
bool cReplay::isCameraTarget(cBoarder* rider)
{
    ASSERT(isStateValid(State));
    if (rider) {
        float yaw, pitch, distance, fieldOfView;
        int index;
        getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &index);
        if (rider->AIIndex == index) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("replay/replay", holdForPlayback__7cReplay);
#ifdef SKIP_ASM
// Keeps the race as it is now in a frame, to come back to, unless there is one already.
void cReplay::holdForPlayback()
{
    Playlist = 0;
    if (!SaveFrame) {
        if (!gApplication.getGame()->Replay->Loaded) {
            endHighlight();
            SaveFrame = saveFrame(0, RecordTick, 0);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", getReplaySaveSize);
#ifdef SKIP_ASM
// The bytes a save takes.
extern "C" int getReplaySaveSize(cReplay* replay)
{
    int size = sizeof(tReplayManSaveHeader);
    for (int player = 0; player < playerCount(gApplication.getGame()); player++) {
        size += sizeof(cCameraTrack);
    }
    for (cReplayFrame* frame = replay->FirstFrame; frame; frame = frame->Next) {
        if (frame != replay->SaveFrame) {
            size += frame->getSaveSize();
        }
    }
    for (int i = 0; i < 4; i++) {
        if (*(replay->Caches + i)) {
            size += getReplayCacheSaveSize(*(replay->Caches + i));
        }
    }
    for (int owner = 0; owner < 4; owner++) {
        if (*(replay->HighlightRecorders + owner)) {
            size += (*(replay->HighlightRecorders + owner))->getSaveSize();
        }
        for (int j = 0; j < replay->NumHighlights[owner]; j++) {
            size += replay->HighlightPool[j].getSaveSize();
        }
    }
    size += (size + 0x3FF7) / kReplayWriteData * 8;
    ASSERT(size <= 0x10FD70);
    return size;
}
#endif

INCLUDE_ASM("replay/replay", initSave__7cReplay);
#ifdef SKIP_ASM
// Takes the buffers and starts with the header.
void cReplay::initSave()
{
    WriteBlock = static_cast<char*>(operator new(0x4000, "WriteBlock", 0x4000000));
    WriteTmp = new ("WriteTmp", 0x4000000) char[kReplayWriteBlock];
    WriteState = kReplayWrite_HeaderStart;
    WriteData = 0;
    WriteIndex = 0;
    WriteIndexMax = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteSize = 0;
    WriteFrame = 0;
    WriteBlockData = 0;
    WriteCmdBlock = 0;
    WriteCacheSave = 0;
    WriteSaveSize = 0;
    WriteRemaining = 0;
    WritePadSize = 0;
}
#endif

INCLUDE_ASM("replay/replay", writeBuffered__7cReplay);
#ifdef SKIP_ASM
// Copies what the step gave into the block, as far as there is room.
void cReplay::writeBuffered()
{
    if (WriteSrc && WriteSrcSize > 0) {
        int size = WriteSrcSize <? (kReplayWriteData - WriteSize);
        if (size > 0) {
            MEM_copy(WriteData, WriteSrc, size);
            WriteData += size;
            WriteSrc += size;
            WriteSrcSize -= size;
            WriteSize += size;
        }
    }
    ASSERT(WriteSize <= kReplayWriteData);
    ASSERT(WriteSrcSize >= 0);
}
#endif

INCLUDE_ASM("replay/replay", getSaveData__7cReplayPPcRi);
#ifdef SKIP_ASM
// Fills a block of 16KB; its first word is left for a checksum, the second is how much of it is used.
bool cReplay::getSaveData(char** data, int& size)
{
    if (WriteState == kReplayWrite_Done) {
        return false;
    }
    WriteSize = 0;
    WriteData = WriteBlock + 8;
    for (;;) {
        writeBuffered();
        if (WriteSize < kReplayWriteData) {
        switch (WriteState) {
        case kReplayWrite_HeaderStart:
            writeHeaderStart();
            break;
        case kReplayWrite_Header:
            writeHeader();
            break;
        case kReplayWrite_CamerasStart:
            writeCamerasStart();
            break;
        case kReplayWrite_Cameras:
            writeCameras();
            break;
        case kReplayWrite_FramesStart:
            writeFramesStart();
            break;
        case kReplayWrite_Frames:
            writeFrames();
            break;
        case kReplayWrite_HighlightsStart:
            writeHighlightsStart();
            break;
        case kReplayWrite_Highlights:
            writeHighlights();
            break;
        case kReplayWrite_InputStart:
            writeInputStart();
            break;
        case kReplayWrite_Input:
            writeInput();
            break;
        case kReplayWrite_SnapShotsStart:
            writeSnapShotsStart();
            break;
        case kReplayWrite_SnapShots:
            writeSnapShots();
            break;
        case kReplayWrite_PadStart:
            writePadStart();
            break;
        case kReplayWrite_Pad:
            writePad();
            break;
        case kReplayWrite_LastStep:
            WriteState++;
            break;
        case kReplayWrite_Done:
            break;
        }
        }
        if (WriteSize >= kReplayWriteData || WriteState == kReplayWrite_Done) {
            break;
        }
    }
    size = WriteSize + 8;
    *data = WriteBlock;
    reinterpret_cast<int*>(WriteBlock)[1] = WriteSize;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", writeHeaderStart__7cReplay);
#ifdef SKIP_ASM
// Sets up the header.
void cReplay::writeHeaderStart()
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(WriteTmp);
    header->SaveSize = WriteSaveSize = getReplaySaveSize(this);
    header->NumSaveFrames = countFrames();
    header->SaveFrameTicks = SaveFrameTicks;
    header->ReplayError = ReplayError;
    header->RecordTick = RecordTick;
    header->EndRecordTick = EndRecordTick;
    header->Players = playerCount(gApplication.getGame());
    header->Version = kReplayVersion;
    header->Player = Player;
    for (int i = 0; i < 4; i++) {
        header->SlotCounts[i] = NumHighlights[i];
    }
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeHeader__7cReplay);
#ifdef SKIP_ASM
// Saves it.
void cReplay::writeHeader()
{
    WriteSrcSize = 0x58;
    WriteSrc = WriteTmp;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeCamerasStart__7cReplay);
#ifdef SKIP_ASM
// Gets ready to save the players' camera records.
void cReplay::writeCamerasStart()
{
    WriteIndex = 0;
    WriteIndexMax = playerCount(gApplication.getGame());
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

#ifdef SKIP_ASM
static inline void setSource(char*& source, int& bytes, char* data, int size)
{
    source = data;
    bytes = size;
}
#endif

INCLUDE_ASM("replay/replay", writeCameras__7cReplay);
#ifdef SKIP_ASM
// Saves the next player's camera record.
void cReplay::writeCameras()
{
    if (WriteIndex < WriteIndexMax) {
        setSource(WriteSrc, WriteSrcSize, reinterpret_cast<char*>(&CameraTracks[WriteIndex++]), sizeof(cCameraTrack));
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeFramesStart__7cReplay);
#ifdef SKIP_ASM
// The first frame to save: not the one that holds the race.
void cReplay::writeFramesStart()
{
    WriteFrame = FirstFrame;
    if (WriteFrame && WriteFrame == SaveFrame) {
        WriteFrame = WriteFrame->Next;
    }
    WriteBlockData = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeFrames__7cReplay);
#ifdef SKIP_ASM
// Gives the writer the next piece of the frames: a block of the current frame, or the next frame's header.
void cReplay::writeFrames()
{
    if (WriteBlockData) {
        tReplayFrameBlock* block = reinterpret_cast<tReplayFrameBlock*>(WriteBlockData);
        WriteSrc = block->Data;
        WriteSrcSize = kReplayBlockData;
        WriteBlockData = reinterpret_cast<char*>(block->Next);
        return;
    }
    if (WriteFrame) {
        tReplayFrameSave* save = reinterpret_cast<tReplayFrameSave*>(WriteTmp);
        save->Marker = kReplayMark_Frame;
        save->Tick = WriteFrame->FrameStartTick;
        save->Data.Marker = kReplayMark_Blocks;
        save->Data.Size = WriteFrame->Size;
        save->IsInserted = WriteFrame->IsInserted;
        int count = 0;
        for (tReplayFrameBlock* block = WriteFrame->Block; block; block = block->Next) {
            count++;
        }
        save->Data.Count = count;
        int end = reinterpret_cast<int>(WriteFrame->WriteData) - 4;
        save->Data.Offset = end - reinterpret_cast<int>(WriteFrame->WriteBlock);
        WriteSrc = reinterpret_cast<char*>(save);
        WriteSrcSize = sizeof(tReplayFrameSave);
        WriteBlockData = reinterpret_cast<char*>(WriteFrame->Block);
        WriteFrame = WriteFrame->Next;
        if (WriteFrame && WriteFrame == SaveFrame) {
            WriteFrame = WriteFrame->Next;
        }
        return;
    }
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeHighlightsStart__7cReplay);
#ifdef SKIP_ASM
// Nothing to prepare.
void cReplay::writeHighlightsStart()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeHighlights__7cReplay);
#ifdef SKIP_ASM
// Saves the slots every player holds.
void cReplay::writeHighlights()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < NumHighlights[i]; j++) {
            Highlights[i][j]->save(&data);
        }
    }
    int size = data - WriteTmp;
    ASSERT(size <= kReplayWriteData);
    WriteSrc = WriteTmp;
    WriteSrcSize = size;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInputStart__7cReplay);
#ifdef SKIP_ASM
// The players' commands from the first player on.
void cReplay::writeInputStart()
{
    WriteIndex = 0;
    WriteIndexMax = 4;
    WriteCmdBlock = 0;
    WriteCacheSave = 0;
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInput__7cReplay);
#ifdef SKIP_ASM
// Queues the next piece of the input caches: each cache's header, then its blocks.
void cReplay::writeInput()
{
    if (WriteCacheSave) {
        WriteSrc = reinterpret_cast<char*>(WriteCacheSave);
        WriteSrcSize = sizeof(tReplayCacheSave);
        WriteCacheSave = 0;
    } else if (WriteCmdBlock) {
        WriteSrc = reinterpret_cast<char*>(WriteCmdBlock->Commands);
        WriteSrcSize = sizeof(WriteCmdBlock->Commands) + sizeof(WriteCmdBlock->Counts);
        WriteCmdBlock = WriteCmdBlock->Next;
    } else if (WriteIndex < WriteIndexMax) {
        WriteCmdBlock = 0;
        WriteCacheSave = 0;
        cReplayCache*& cache = Caches[WriteIndex];
        if (cache) {
            tReplayCacheSave* header = reinterpret_cast<tReplayCacheSave*>(WriteTmp);
            header->Type = kReplayMark_Cache;
            WriteCmdBlock = cache->First;
            WriteCacheSave = header;
            WriteCacheSave->CurrentBlock = getRecordingCmdBlock(cache);
            WriteCacheSave->RecordCursor = cache->RecordCursor;
            WriteCacheSave->NumBlocks = countCmdBlocks(cache);
            WriteIndex++;
        } else {
            WriteSrc = 0;
            WriteSrcSize = 0;
            WriteIndex++;
        }
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeSnapShotsStart__7cReplay);
#ifdef SKIP_ASM
// Nothing to prepare.
void cReplay::writeSnapShotsStart()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeSnapShots__7cReplay);
#ifdef SKIP_ASM
// Saves the players' records.
void cReplay::writeSnapShots()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        if (HighlightRecorders[i]) {
            HighlightRecorders[i]->save(&data);
        }
    }
    int size = data - WriteTmp;
    ASSERT(size <= kReplayWriteData);
    WriteSrc = WriteTmp;
    WriteSrcSize = size;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePadStart__7cReplay);
#ifdef SKIP_ASM
// How much is missing to the size of a save: it is the same for all.
void cReplay::writePadStart()
{
    MEM_fill(WriteTmp, 0, kReplayWriteBlock);
    WritePadSize = 0;
    if (WriteSize > 0) {
        WritePadSize = kReplayWriteData - WriteSize;
    }
    WriteRemaining = 0x10FD70 - WriteSaveSize;
    if (WritePadSize >= WriteRemaining) {
        WritePadSize = WriteRemaining;
        WriteRemaining = 0;
    } else {
        WriteRemaining -= WritePadSize;
    }
    WriteRemaining -= (static_cast<unsigned int>(WriteRemaining + 0x3FFF) >> 14) * 8;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePad__7cReplay);
#ifdef SKIP_ASM
// Saves zeroes.
void cReplay::writePad()
{
    if (WritePadSize > 0) {
        WriteSrcSize = WritePadSize;
        WriteSrc = WriteTmp;
        WritePadSize = 0;
    } else if (WriteRemaining > 0) {
        int size = WriteRemaining <= kReplayWriteData ? WriteRemaining : kReplayWriteData;
        WriteSrc = WriteTmp;
        WriteSrcSize = size;
        WriteRemaining -= size;
    } else {
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", freeSaveBuffers__7cReplay);
#ifdef SKIP_ASM
// Frees the save buffers.
void cReplay::freeSaveBuffers()
{
    if (WriteBlock) {
        delete[] WriteBlock;
    }
    if (WriteTmp) {
        delete[] WriteTmp;
    }
    WriteBlock = 0;
    WriteTmp = 0;
}
#endif

INCLUDE_ASM("replay/replay", finishSave__7cReplay);
#ifdef SKIP_ASM
// The same code as freeSaveBuffers again.
void cReplay::finishSave()
{
    if (WriteBlock) {
        delete[] WriteBlock;
    }
    if (WriteTmp) {
        delete[] WriteTmp;
    }
    WriteBlock = 0;
    WriteTmp = 0;
}
#endif

INCLUDE_ASM("replay/replay", writeReplaySetup);
#ifdef SKIP_ASM
// Writes everything but the frames and the input of a save to *data, moving it past them.
extern "C" void writeReplaySetup(cReplay* replay, char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    header->SaveSize = getReplaySaveSize(replay);
    header->NumSaveFrames = replay->countFrames();
    header->SaveFrameTicks = replay->SaveFrameTicks;
    header->ReplayError = replay->ReplayError;
    header->RecordTick = replay->RecordTick;
    header->EndRecordTick = replay->EndRecordTick;
    header->Players = playerCount(gApplication.getGame());
    header->SlotCounts = replay->NumHighlights; // GCC 2.9 copies whole arrays, as retail does here
    *data = reinterpret_cast<char*>(header + 1);
    header->Version = kReplayVersion;
    for (int owner = 0; owner < 4; owner++) {
        for (int j = 0; j < replay->NumHighlights[owner]; j++) {
            replay->Highlights[owner][j]->save(data);
        }
    }
    for (int record = 0; record < 4; record++) {
        if ((*(replay->HighlightRecorders + record))) {
            replay->HighlightRecorders[record]->save(data);
        }
    }
    header->CheckSum = 0;
    int sum = 0;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(header);
    for (unsigned int k = 0; k < static_cast<unsigned int>(header->SaveSize); k++) {
        sum += *bytes++;
    }
    header->CheckSum = sum;
}
#endif

INCLUDE_ASM("replay/replay", load__7cReplayPPc);
#ifdef SKIP_ASM
// Loads a saved replay, moving *data past it, and gets ready to play it back. Fails if it was saved with a
// different number of players.
bool cReplay::load(char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    cGame* game = gApplication.getGame();
    int saved = header->Players;
    cAI* ai = game->AI;
    int now = *reinterpret_cast<int*>(reinterpret_cast<char*>(ai) + 0x80); // playerCount()
    // The two checks have no effect here; they decide the registers of game, ai and saved.
    ASSERT(gApplication.Game);
    ASSERT(header->Players);
    if (saved != now) {
        return false;
    }
    ASSERT(header->Version == kReplayVersion);
    SaveFrameTicks = header->SaveFrameTicks;
    Loaded = 1;
    ReplayError = header->ReplayError != 0;
    RecordTick = header->RecordTick;
    EndRecordTick = header->EndRecordTick;
    for (int i = 0; i < 4; i++) {
        NumHighlights[i] = 0;
    }
    PlaybackTick = 0;
    *data = reinterpret_cast<char*>(header + 1);
    Player = header->Player;
    LastFrame = 0;
    SaveFrame = 0;
    for (int player = 0; player < playerCount(gApplication.getGame()); player++) {
        MEM_copy(&CameraTracks[player], *data, sizeof(cCameraTrack));
        *data += sizeof(cCameraTrack);
    }
    for (int saved = 0; saved < header->NumSaveFrames; saved++) {
        cReplayFrame* frame = allocReplayFrame();
        if (LastFrame) {
            LastFrame->Next = frame;
            frame->Prev = LastFrame;
            LastFrame = frame;
        } else {
            FirstFrame = frame;
            LastFrame = frame;
        }
        frame->loadFrame(data);
    }
    for (int owner = 0; owner < 4; owner++) {
        NumHighlights[owner] = 0;
        while (NumHighlights[owner] < header->SlotCounts[owner]) {
            Highlights[owner][NumHighlights[owner]] = FreeHighlights;
            FreeHighlights = FreeHighlights->NextFree;
            Highlights[owner][NumHighlights[owner]]->reset();
            Highlights[owner][NumHighlights[owner]]->load(data);
            NumHighlights[owner]++;
        }
    }
    for (int cache = 0; cache < header->Players; cache++) {
        if (Caches[cache]) {
            loadReplayCache(Caches[cache], data);
        }
    }
    for (int record = 0; record < header->Players; record++) {
        if (HighlightRecorders[record]) {
            HighlightRecorders[record]->load(data);
        }
    }
    State = kPlaybackLoad;
    Playlist = 0;
    Cmd = static_cast<tReplayCommand>(1);
    for (int rider = 0; rider < *reinterpret_cast<int*>(reinterpret_cast<char*>(gApplication.getGame()->AI) + 0x8C);
         rider++) {
        char* boarder = reinterpret_cast<char*>(gApplication.getGame()->getRider(rider));
        (*reinterpret_cast<cBoarderRender**>(boarder + 0x8584))->updateLights();
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", getLastTick__12cCameraTrack);
#ifdef SKIP_ASM
// The tick of the last entry, or 0.
unsigned int cCameraTrack::getLastTick()
{
    if (gGameData.AdvancedReplay && Count > 0) {
        return Entries[Count - 1].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", clear__12cCameraTrack);
#ifdef SKIP_ASM
// No cuts.
void cCameraTrack::clear()
{
    MEM_fill(Entries, 0, sizeof(Entries));
    MEM_fill(&Default, 0, sizeof(Default));
    Count = 0;
    Current = -1;
}
#endif

INCLUDE_ASM("replay/replay", reset__12cCameraTrack);
#ifdef SKIP_ASM
// The same.
void cCameraTrack::reset()
{
    clear();
}
#endif

INCLUDE_ASM("replay/replay", init__12cCameraTrack);
#ifdef SKIP_ASM
// Starts the record with the replay camera's first settings.
void cCameraTrack::init()
{
    reset();
    startReplayCamera(1);
    addCut(0);
    startReplayCamera(0);
    seek(0);
}
#endif

INCLUDE_ASM("replay/replay", addCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Records the camera's settings at the tick, in tick order. Gives whether an entry was added: one that is already
// there is changed instead.
int cCameraTrack::addCut(unsigned int tick)
{
    float yaw, pitch, distance, fieldOfView;
    int rider;
    getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &rider);
    if (!tick) {
        Default.Mode = getReplayCameraMode();
        Default.Yaw = yaw;
        Default.Pitch = pitch;
        Default.Distance = distance;
        Default.FieldOfView = fieldOfView;
        Default.Rider = rider;
    }
    for (int i = 0; i < Count; i++) {
        if (Entries[i].Tick == tick) {
            Entries[i].Mode = getReplayCameraMode();
            Entries[i].Yaw = yaw;
            Entries[i].Pitch = pitch;
            Entries[i].Distance = distance;
            Entries[i].FieldOfView = fieldOfView;
            Entries[i].Rider = rider;
            seek(tick);
            return 0;
        }
    }
    if (Count < kMaxCameraCuts) {
        for (int i = Count - 1; i >= 0; i--) {
            if (Entries[i].Tick < tick) {
                for (int j = Count - 1; j > i; j--) {
                    Entries[j + 1] = Entries[j];
                }
                i++;
                Entries[i].Mode = getReplayCameraMode();
                Entries[i].Yaw = yaw;
                Entries[i].Pitch = pitch;
                Entries[i].Distance = distance;
                Entries[i].FieldOfView = fieldOfView;
                Entries[i].Rider = rider;
                Entries[i].Tick = tick;
                Count++;
                seek(tick);
                return 1;
            }
        }
        Entries[Count].Mode = getReplayCameraMode();
        Entries[Count].Yaw = yaw;
        Entries[Count].Pitch = pitch;
        Entries[Count].Distance = distance;
        Entries[Count].FieldOfView = fieldOfView;
        Entries[Count].Rider = rider;
        Entries[Count++].Tick = tick;
        seek(tick);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", updateCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Changes the entry in use at the tick to the camera's settings.
void cCameraTrack::updateCut(unsigned int tick)
{
    float yaw, pitch, distance, fieldOfView;
    int rider;
    getReplayCamera(&yaw, &pitch, &distance, &fieldOfView, &rider);
    if (gGameData.AdvancedReplay) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Entries[i].Mode = getReplayCameraMode();
                Entries[i].Yaw = yaw;
                Entries[i].Pitch = pitch;
                Entries[i].Distance = distance;
                Entries[i].FieldOfView = fieldOfView;
                Entries[i].Rider = rider;
                break;
            }
        }
    } else {
        Default.Mode = getReplayCameraMode();
        Default.Yaw = yaw;
        Default.Pitch = pitch;
        Default.Distance = distance;
        Default.FieldOfView = fieldOfView;
        Default.Rider = rider;
    }
}
#endif

INCLUDE_ASM("replay/replay", hasRoom__12cCameraTrack);
#ifdef SKIP_ASM
// Whether there is room for another entry.
int cCameraTrack::hasRoom()
{
    if (gGameData.AdvancedReplay) {
        return Count < kMaxCameraCuts;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Removes the first entry at the tick or after it, except entry 0.
int cCameraTrack::removeCut(unsigned int tick)
{
    if (gGameData.AdvancedReplay) {
        for (int i = 1; i < Count; i++) {
            if (!(Entries[i].Tick < tick)) {
                for (int j = i; j < Count - 1; j++) {
                    Entries[j] = Entries[j + 1];
                }
                Count--;
                return 1;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", seek__12cCameraTrackUi);
#ifdef SKIP_ASM
// Makes the last entry that is not after the tick the current one.
void cCameraTrack::seek(unsigned int tick)
{
    if (gGameData.AdvancedReplay) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Current = i;
                return;
            }
        }
        Current = Count - 1;
    } else {
        Current = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", advance__12cCameraTrackUi);
#ifdef SKIP_ASM
// Moves to the next entry once its tick is reached.
int cCameraTrack::advance(unsigned int tick)
{
    if (gGameData.AdvancedReplay) {
        if (Count <= 0 || Current + 1 >= Count) {
            return 0;
        }
        ASSERT(Current != -1);
        if (!(tick < Entries[Current + 1].Tick)) {
            Current++;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getTick__12cCameraTracki);
#ifdef SKIP_ASM
// A cut's tick.
unsigned int cCameraTrack::getTick(int index)
{
    ASSERT(index >= 0 && index < Count);
    if (gGameData.AdvancedReplay) {
        return Entries[index].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", applyCamera__12cCameraTrack);
#ifdef SKIP_ASM
// Gives the current entry's settings to the replay camera.
void cCameraTrack::applyCamera()
{
    tCameraCut* entry = &Default;
    if (gGameData.AdvancedReplay) {
        ASSERT(Current >= 0);
        entry = &Entries[Current];
    }
    setReplayCameraMode(entry->Mode);
    if (entry->Mode == kReplayCamera_Manual) {
        setReplayCamera(entry->Yaw, entry->Pitch, entry->Distance, entry->FieldOfView, entry->Rider, 1);
    }
}
#endif

INCLUDE_ASM("replay/replay", getCurrent__18cHighlightPlaylist);
#ifdef SKIP_ASM
// The highlight that plays.
cHighlight* cHighlightPlaylist::getCurrent()
{
    ASSERT(Slots[Current]->Frame);
    return Slots[Current];
}
#endif

INCLUDE_ASM("replay/replay", getStartTick__18cHighlightPlaylist);
#ifdef SKIP_ASM
// The tick the current slot's frame starts at.
unsigned int cHighlightPlaylist::getStartTick()
{
    cHighlight* slot = Slots[Current];
    ASSERT(slot);
    ASSERT(slot->Frame);
    return slot->Frame->FrameStartTick;
}
#endif

INCLUDE_ASM("replay/replay", getEndTick__18cHighlightPlaylist);
#ifdef SKIP_ASM
// The tick the current slot ends at.
unsigned int cHighlightPlaylist::getEndTick()
{
    cHighlight* slot = Slots[Current];
    ASSERT(slot);
    ASSERT(slot->Frame);
    return slot->Frame->FrameStartTick + slot->Duration;
}
#endif

INCLUDE_ASM("replay/replay", next__18cHighlightPlaylist);
#ifdef SKIP_ASM
// The next one; whether there is one.
int cHighlightPlaylist::next()
{
    cHighlight* slot = Slots[Current];
    ASSERT(slot);
    ASSERT(slot->Frame);
    if (Current >= Count - 1) {
        return 0;
    }
    Current++;
    return 1;
}
#endif

INCLUDE_ASM("replay/replay", seekNext__18cHighlightPlaylistUi);
#ifdef SKIP_ASM
// The first highlight that starts after a tick; whether there is one.
int cHighlightPlaylist::seekNext(unsigned int tick)
{
    for (int i = 0; i < Count; i++) {
        if (tick < Slots[i]->Frame->FrameStartTick) {
            Current = i;
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", seekPrev__18cHighlightPlaylistUi);
#ifdef SKIP_ASM
// The last highlight that starts before a tick; whether there is one.
int cHighlightPlaylist::seekPrev(unsigned int tick)
{
    for (int i = Count - 1; i > 0; i--) {
        if (Slots[i]->Frame->FrameStartTick == tick) {
            Current = i - 1;
            return 1;
        }
        if (Slots[i]->Frame->FrameStartTick < tick) {
            Current = i;
            return 1;
        }
    }
    if (Slots[0]->Frame->FrameStartTick < tick) {
        Current = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", getCurrentFrame__18cHighlightPlaylist);
#ifdef SKIP_ASM
// The frame it starts from.
cReplayFrame* cHighlightPlaylist::getCurrentFrame()
{
    cHighlight* slot = Slots[Current];
    ASSERT(slot != 0);
    return slot->Frame;
}
#endif

INCLUDE_ASM("replay/replay", add__18cHighlightPlaylistP10cHighlight);
#ifdef SKIP_ASM
// Adds a highlight; past sixteen they are left out.
void cHighlightPlaylist::add(cHighlight* slot)
{
    if (Count < kMaxHighlights) {
        Slots[Count++] = slot;
    }
}
#endif

INCLUDE_ASM("replay/replay", setCurrent__18cHighlightPlaylisti);
#ifdef SKIP_ASM
// Makes a slot the current one.
void cHighlightPlaylist::setCurrent(int index)
{
    ASSERT(index >= 0 && index < Count);
    Current = index;
}
#endif

INCLUDE_ASM("replay/replay", _GLOBAL_$I$isPauseAI__C7cReplay);
#ifdef SKIP_ASM
// The pool the replay's blocks come from (the game's second pool, gBlockMan) is defined in this file: the static
// initialiser ends in its constructor. The asm label is there because realmem.h declares the pool as a plain struct
// for the C callers (as bx/blockman.cpp does for the first pool).
cBlockMan ReplayBlockPool asm("gBlockMan");
#endif

INCLUDE_ASM("replay/replay", clear__18cHighlightPlaylist);
#ifdef SKIP_ASM
// Empties the list.
void cHighlightPlaylist::clear()
{
    Count = 0;
    Current = 0;
    MEM_fill(Slots, 0, sizeof(Slots));
}
#endif

INCLUDE_ASM("replay/replay", clear__15cReplaySaveInfo);
#ifdef SKIP_ASM
// Empties it.
void cReplaySaveInfo::clear()
{
    MEM_fill(this, 0, 0x250);
}
#endif

INCLUDE_ASM("replay/replay", beginRead__14cBxReplayFrame);
#ifdef SKIP_ASM
// The file's copies of three inline functions of the frame's header.
void cBxReplayFrame::beginRead()
{
    readRewind();
}
#endif

INCLUDE_ASM("replay/replay", beginWrite__14cBxReplayFrame);
#ifdef SKIP_ASM
// The file's copies of three inline functions of the frame's header.
void cBxReplayFrame::beginWrite()
{
    writeRewind();
}
#endif

INCLUDE_ASM("replay/replay", _$_10cHighlight);
#ifdef SKIP_ASM
// Empty.
cHighlight::~cHighlight()
{
}
#endif

INCLUDE_ASM("replay/replay", dropBlocks__14cBxReplayFrame);
#ifdef SKIP_ASM
// As beginRead.
void cBxReplayFrame::dropBlocks()
{
    clear();
}
#endif

INCLUDE_ASM("replay/replay", replayDataFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void replayDataFreeBlock(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("replay/replay", replayDataFreeArray__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void replayDataFreeArray(void* block)
{
    if (isInPool(&gMemPool, block)) {
        MemPool_Free(&gMemPool, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

// The buckets the replay saves and restores.
#ifdef SKIP_ASM
extern const int kReplayBuckets[4] = {
    2, 5, 7, 8,
};
#endif

