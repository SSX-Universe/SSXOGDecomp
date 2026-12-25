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
#include "object/objunknown346488.h"
#include "ui/overlaytextcolours.h"
#include <huff.h>
#include <string.h>

// How a world instance is saved in a replay frame with its node: its id, its flags and whether the node drives it.
struct tReplayRefRecord {
    /* 0x0 */ tInstanceId Id;
    /* 0x4 */ unsigned short Flags;
    /* 0x8 */ int Valid;
};

// The base the replay saves pointers against: the word at 0x28 of the course data (object/objunknown346488.h
// still has Tricky's member there).
static inline char* replayPointerBase()
{
    return *reinterpret_cast<char**>(reinterpret_cast<char*>(&gCourseData) + 0x28);
}

int func_00192D20(cBxReplayFrame* frame);
extern "C" int func_00198AF0(cReplay* replay); // the bytes a save takes

// Descriptive name: the number of riders (the AI manager's word at 0x80; src/ai/aimanager.h is not yet right).
static inline int riderCount(cGame* game)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(game->AI) + 0x80);
}

// The rider the AI manager's view entry (from 0x90) leads to, 0 for none.
static inline cBoarder* replayViewRider(cGame* game, int player)
{
    cBoarder** entry = *reinterpret_cast<cBoarder***>(reinterpret_cast<char*>(game->AI) + 0x90 + player * 4);
    return entry ? *entry : 0;
}
static inline int replayRiderIndex(cBoarder* rider)
{
    return *reinterpret_cast<int*>(reinterpret_cast<char*>(rider) + 0x390);
}
void getReplayCamera(float* a, float* b, float* c, float* d, int* mode);
void setReplayCamera(float a, float b, float c, float d, int rider, int mode);

// Another file's copy of cHighlightPlaylist's "empties the list".
class cUnknown18A0E0 {
public:
    void func_0018A0E0();
};

class cBxCamera;
void stopScript(cBxCamera* camera);

// The buckets a replay frame restores node by node.
extern const int kReplayBuckets[4];
void saveAIRandom(cBxReplayFrame* data);
void restoreAIRandom(cBxReplayFrame* data);

void func_0023D5B0(cBxReplayFrame* data);
void func_0023D5C0(cBxReplayFrame* data);
void func_0015F700(int on);
void setReplayCameraMode(int value);
int func_0015F828();
// Unknown076C of the table is set while the replay keeps more than one camera setting per player.
#include "main/gametable.h"
extern cGameData gGameData;
void func_0015C970();
extern "C" int func_00197110(const cReplayCache* cache);
extern "C" int func_00197148(const cReplayCache* cache);
extern char D_002B5090[]; // the name the dead nodes are allocated under
extern char D_002B5188[];
extern char D_002B5198[];
extern char D_002B5168[]; // the name the replay's blocks are allocated under
extern "C" tReplayCmdBlock* func_00196C30(cReplayCache* cache, const tControlCmd& cmd);
extern "C" tReplayCmdBlock* func_00196CE0(cReplayCache* cache);
extern "C" void func_00196A80(cReplayCache* cache);
extern "C" void func_00196D58(cReplayCache* cache, const tControlCmd& cmd);
extern "C" void func_00196FE8(cReplayCache* cache, tReplayCmdBlock* block);
extern "C" tReplayCmdBlock* func_00197190(tReplayCmdBlock* block, cReplayCache* cache, const tControlCmd* cmd);
extern "C" tReplayCmdBlock* func_001971D8(tReplayCmdBlock* block, cReplayCache* cache);
// The camera's saved offsets and rider.
void getReplayCamera(float* a, float* b, float* c, float* d, int* rider);
void setReplayCamera(float a, float b, float c, float d, int rider, int arg);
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
// 90.6%: checked against the assembly; the table of the players' records is kept in another register
// Empties the replay: the players' slots, then the blocks of its frames.
void cReplay::purge()
{
    for (int i = 0; i < 4; i++) {
        cHighlightRecorder* record = HighlightRecorders[i];
        if (record) {
            record->freeHighlights();
        }
        for (int j = 0; j < NumHighlights[i]; j++) {
            Highlights[i][j]->func_001987D0();
        }
        NumHighlights[i] = 0;
    }
    for (cReplayFrame* frame = FirstFrame; frame; frame = frame->Next) {
        frame->clearFrame();
    }
    FirstFrame = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00193C38__7cReplayiii);
#ifdef SKIP_ASM
// 95.0%: checked against the assembly; register use
// Saves a new frame, after the last or (when asked) in tick order; 0 once the replay has failed.
cReplayFrame* cReplay::func_00193C38(int insert, int ticks, int arg)
{
    if (!ReplayError || arg) {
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
            if (LastFrame) {
                LastFrame->Next = frame;
                frame->Prev = LastFrame;
            } else {
                ASSERT(!FirstFrame);
                FirstFrame = frame;
            }
            LastFrame = frame;
        }
        saveFrame(frame, insert, ticks);
        if (insert) {
            frame->HoldCount = 1;
        }
        D_002852F8.getGame()->OverlapMan->sortEdges();
        D_002852F8.getGame()->OverlapMan->sortPairs();
        return frame;
    }
    D_002852F8.getGame()->OverlapMan->sortEdges();
    D_002852F8.getGame()->OverlapMan->sortPairs();
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", saveFrame__7cReplayP12cReplayFrameii);
#ifdef SKIP_ASM
// Writes the game's state into the frame's block (SSX 3's saveFrame, older layout).
void cReplay::saveFrame(cReplayFrame* frame, int unused, int ticks)
{
    frame->FrameType = 1;
    frame->func_0019A6C0();
    saveAIRandom(frame);
    frame->FrameStartTick = ticks;
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(kReplayBuckets[i]); node; node = gBucketMan.next(node, kReplayBuckets[i])) {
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
void cReplay::restoreFrame(cReplayFrame* frame)
{
    ASSERT(State != 0xD);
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
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    data->func_0019A6B8();
    restoreAIRandom(data);
    for (int i = 0; i < 4; i++) {
        for (cBxObjNode* node = gBucketMan.first(kReplayBuckets[i]); node; node = gBucketMan.next(node, kReplayBuckets[i])) {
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
extern const char D_002B4B98[];
extern const char D_002C4F98[];
extern const char D_002B4BA8[];
extern const char D_002B4BB8[];
extern const char D_002B4BC8[];
extern const char D_002C4FA0[];
extern const char D_002C4F80[];
extern const char D_002B4BD8[];
extern const char D_002C4FA8[];
extern const char D_002C4FB0[];
extern const char D_002C4FB8[];
extern const char D_002C4FC0[];
extern const char D_002B4BE8[];
extern const char D_002C4FC8[];
extern const char D_002B4BF8[];
extern const char D_002C4FD0[];
extern const char D_002C4FD8[];
extern const char D_002C4FE0[];
extern const char D_002B4C08[];
extern const char D_002B4C18[];
extern const char D_002B4C28[];
extern const char D_002C4FE8[];
extern const char D_002B4C38[];
extern const char D_002B4C48[];
extern const char D_002B4C58[];
extern const char D_002B4C68[];
#endif

INCLUDE_ASM("replay/replay", restoreObject__7cReplayP14cBxReplayFramei);
#ifdef SKIP_ASM
// Makes the node the frame's next object record describes; the node's constructor reads the record.
void cReplay::restoreObject(cBxReplayFrame* data, int bucket)
{
    switch (data->func_00197A98()) {
    case 0x2:
        new (D_002B4B98, 0x40000000) cDebounceNode(bucket, data);
        break;
    case 0x0:
        new (D_002C4F98, 0x40000000) cRollerNode(bucket, data);
        break;
    case 0x100:
        new (D_002B4BA8, 0x40000000) cAnimObjectNode(bucket, data);
        break;
    case 0x101:
        new (D_002B4BB8, 0x40000000) cAnimDeltaNode(bucket, data);
        break;
    case 0x102:
        new (D_002B4BC8, 0x40000000) cAnimComboNode(bucket, data);
        break;
    case 0x6:
        new (D_002C4FA0, 0x40000000) cCounterNode(bucket, data);
        break;
    case 0x17:
        new (D_002C4F80, 0x40000000) cScriptNode(bucket, data);
        break;
    case 0x18:
        new (D_002B4BD8, 0x40000000) cSplinePathNode(bucket, data);
        break;
    case 0x7:
        new (D_002C4FA8, 0x40000000) cBoostNode(bucket, data);
        break;
    case 0x19:
        new (D_002C4FB0, 0x40000000) cEmitterNode(bucket, data);
        break;
    case 0x8:
        new (D_002C4FB8, 0x40000000) cTimerNode(bucket, data);
        break;
    case 0x9:
        new (D_002C4FC0, 0x40000000) cRailNode(bucket, data);
        break;
    case 0xA:
        new (D_002B4BE8, 0x40000000) cUVScrollNode(bucket, data);
        break;
    case 0xB:
        new (D_002C4FC8, 0x40000000) cTexFlipNode(bucket, data);
        break;
    case 0x13:
        new (D_002B4BF8, 0x40000000) cUVScrollTexFlipNode(bucket, data);
        break;
    case 0xC:
        new (D_002C4FD0, 0x40000000) cFenceNode(bucket, data);
        break;
    case 0xD:
        new (D_002C4FD8, 0x40000000) cFlagNode(bucket, data);
        break;
    case 0xE:
        new (D_002C4FE0, 0x40000000) cCrackedNode(bucket, data);
        break;
    case 0xF:
        new (D_002B4C08, 0x40000000) cLapBoostNode(bucket, data);
        break;
    case 0x10:
        new (D_002B4C18, 0x40000000) cRandomBoostNode(bucket, data);
        break;
    case 0x11:
        new (D_002B4C28, 0x40000000) cCrowdBoxNode(bucket, data);
        break;
    case 0x12:
        new (D_002C4FE8, 0x40000000) cZBoostNode(bucket, data);
        break;
    case 0x103:
        new (D_002B4C38, 0x40000000) cAnimTexFlipNode(bucket, data);
        break;
    case 0x14:
        new (D_002B4C48, 0x40000000) cMeshAnimNode(bucket, data);
        break;
    case 0x15:
        new (D_002B4C58, 0x40000000) cTrickTriggerNode(bucket, data);
        break;
    case 0x16:
        new (D_002B4C68, 0x40000000) cParticleNode(bucket, data);
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", saveDeadBucket__7cReplayP14cBxReplayFrame);
#ifdef SKIP_ASM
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
void cReplay::restoreDeadBucket(cBxReplayFrame* data)
{
    tNumObj numobj;
    data->read(reinterpret_cast<char*>(&numobj), sizeof(numobj));
    for (int i = 0; i < numobj.Count; i++) {
        tInstanceId id;
        data->read(reinterpret_cast<char*>(&id), sizeof(id));
        new (D_002B5090, 0x40000000) cDeadNode(func_002237F8(&gCourseData, id), 0);
    }
}
#endif

INCLUDE_ASM("replay/replay", stepFrame__7cReplayi);
#ifdef SKIP_ASM
// 94.0%: checked against the assembly; register use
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
        D_002852F8.getGame()->OverlayMan->func_001A32C8(7, -1);
        D_002852F8.getGame()->OverlayMan->func_001A32C8(4, -1);
        D_002852F8.getGame()->AI->func_00101488();
        if (AutoReplay && Playlist) {
            int player = AutoPlaylist.func_0019A3C0()->Unknown10;
            ASSERT(static_cast<unsigned int>(player) < 4);
            cBoarder* rider = replayViewRider(D_002852F8.getGame(), player);
            float camera[4];
            int mode;
            getReplayCamera(&camera[0], &camera[1], &camera[2], &camera[3], &mode);
            setReplayCamera(camera[0], camera[1], camera[2], camera[3], replayRiderIndex(rider), 0);
            setReplayCameraMode(7);
        } else {
            CameraTracks[Player].seek(PlaybackTick);
            applyCamera();
        }
        if (Playlist) {
            func_0015C970();
        }
        D_002852F8.getGame()->PostAI->func_001032D0();
        return;
    }
    if (PlaybackTick >= EndRecordTick) {
        if (AutoReplay) {
            Playlist = 0;
            rewind();
            PlaybackTick = 0;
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
                cGame* game = D_002852F8.getGame();
                Player = game->LeaderView;
                if (Player < 0) {
                    Player = 0;
                }
                Playlist = 0;
                rewind();
                PlaybackTick = 0;
                stepFrame(1);
                cBoarder* rider = replayViewRider(D_002852F8.getGame(), Player);
                float camera[4];
                int mode;
                getReplayCamera(&camera[0], &camera[1], &camera[2], &camera[3], &mode);
                setReplayCamera(camera[0], camera[1], camera[2], camera[3], replayRiderIndex(rider), 0);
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
        D_002852F8.getGame()->PostAI->func_001032D0();
    } else if (PlaybackTick % 10 == 0) {
        D_002852F8.getGame()->OverlapMan->sortEdges();
        D_002852F8.getGame()->OverlapMan->sortPairs();
    }
    PlaybackTick++;
}
#endif

INCLUDE_ASM("replay/replay", applyCamera__7cReplay);
#ifdef SKIP_ASM
void cReplay::applyCamera()
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    CameraTracks[Player].applyCamera();
}
#endif

INCLUDE_ASM("replay/replay", func_001951A8__7cReplayUi);
#ifdef SKIP_ASM
int cReplay::func_001951A8(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    return CameraTracks[Player].addCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_001951E0__7cReplayUi);
#ifdef SKIP_ASM
void cReplay::func_001951E0(unsigned int tick)
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    CameraTracks[Player].updateCut(tick);
}
#endif

INCLUDE_ASM("replay/replay", func_00195200__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_00195200()
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    return CameraTracks[Player].hasRoom();
}
#endif

INCLUDE_ASM("replay/replay", removeCameraCut__7cReplayi);
#ifdef SKIP_ASM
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
void cReplay::initCameras()
{
    for (int i = 0; i < 4; i++) {
        CameraTracks[i].init();
    }
}
#endif

INCLUDE_ASM("replay/replay", getFrame__7cReplayi);
#ifdef SKIP_ASM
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
cReplayFrame* cReplay::findFrame(unsigned int ticks)
{
    cReplayFrame* p;
    for (p = FirstFrame; p->Next; p = p->Next) {
        if (p->FrameStartTick == ticks) {
            if (!p->HoldCount || isHighlightFrame(Player, p)) {
                break;
            }
        }
        if (p->FrameStartTick < ticks && ticks < p->Next->FrameStartTick) {
            if (!p->HoldCount || isHighlightFrame(Player, p)) {
                break;
            }
        }
    }
    return p;
}
#endif

INCLUDE_ASM("replay/replay", findNextFrame__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::findNextFrame(unsigned int ticks)
{
    cReplayFrame* found = findFrame(ticks);
    cReplayFrame* p = found->Next;
    while (p) {
        if (!p->HoldCount || isHighlightFrame(Player, p)) {
            break;
        }
        p = p->Next;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", findPrevFrame__7cReplayUi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::findPrevFrame(unsigned int ticks)
{
    cReplayFrame* found = findFrame(ticks);
    cReplayFrame* p = found->Prev;
    while (p) {
        if (!p->HoldCount || isHighlightFrame(Player, p)) {
            break;
        }
        p = p->Prev;
    }
    return p ? p : found;
}
#endif

INCLUDE_ASM("replay/replay", isHighlightFrame__7cReplayiP12cReplayFrame);
#ifdef SKIP_ASM
// 86.4%: registers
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

INCLUDE_ASM("replay/replay", func_001955E0__7cReplay);
#ifdef SKIP_ASM
int cReplay::func_001955E0()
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
void cReplay::startRace()
{
    if (State == kPreRace) {
        State = kStartRace;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001957C8__7cReplay);
#ifdef SKIP_ASM
// 98.75%: checked against the assembly; the behaviour is the same; register use differs
// The replay's step, once a frame.
void cReplay::func_001957C8()
{
    if (D_002852F8.getGame()->isPausedOrInMenu()) {
        return;
    }
    if (ShowError > 0) {
        ShowError--;
    }
    int asked = Cmd;
    NextFrame = 0;
    if (asked == 7) {
        State = 3;
    }
    switch (State) {
    case 11:
        gBucketMan.purgeBucket(3);
        gBucketMan.purgeBucket(0xD);
        gBucketMan.purgeBucket(4);
        D_002852F8.getGame()->AIWorld->clear();
        func_00104210(D_002852F8.getGame()->AIWorld);
        initCameras();
        State = 12;
        break;
    case 0:
    case 12:
        State = 0;
        SaveFrame = 0;
        if (EndReplay) {
            if (Loaded) {
                break;
            }
            func_00193C38(0, RecordTick, 1);
            State = 13;
        } else {
            if (RecordTick % SaveFrameTicks == 0) {
                func_00193C38(0, RecordTick, 0);
            } else if (RecordTick % 10 == 0 && !func_00195D60()) {
                D_002852F8.getGame()->OverlapMan->sortEdges();
                D_002852F8.getGame()->OverlapMan->sortPairs();
            }
            if (!ReplayError) {
                EndRecordTick++;
            }
            RecordTick++;
        }
        break;
    case 3:
        func_00196768();
        processInput();
        break;
    case 2:
        if (PlaybackTick % SaveFrameTicks != 0 && PlaybackTick % 10 == 0) {
            State = func_001965B8() ? 1 : 3;
        }
        processInput();
        break;
    case 9: {
        ASSERT(Loaded || EndReplay);
        reinterpret_cast<cUnknown18A0E0*>(&AutoPlaylist)->func_0018A0E0();
        int player = D_002852F8.getGame()->LeaderView;
        if (player < 0) {
            Player = 0;
        } else {
            Player = player;
        }
        int count = 0;
        cHighlightRecorder** record = &HighlightRecorders[Player];
        if (*record) {
            for (int j = 0; j < 3; j++) {
                if ((*record)->Highlights[j]) {
                    AutoPlaylist.func_0019A558((*record)->Highlights[j]);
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
                            AutoPlaylist.func_0019A558((*other)->Highlights[j]);
                            count++;
                        }
                    }
                }
            }
        }
        initCameras();
        func_0015F700(1);
        if (count > 0) {
            func_00195F68(0, &AutoPlaylist);
        } else {
            func_00195F68(0, 0);
        }
        AutoReplay = 1;
        State = 1;
        break;
    }
    case 8:
        processInput();
        State = 3;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        State = 3;
        break;
    case 1:
    default:
        processInput();
        break;
    case 10:
    case 13:
        break;
    }
}
#endif

INCLUDE_ASM("replay/replay", processInput__7cReplay);
#ifdef SKIP_ASM
// Carries out the command given in Unknown20, or plays the next tick.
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
            State = 5;
        } else {
            State = 6;
        }
        func_0015C970();
        break;
    case kReplayCmd_LastFrame:
        Playlist = 0;
        lastFrame();
        stepFrame(1);
        if (PlaybackTick) {
            State = 5;
        } else {
            State = 6;
        }
        func_0015C970();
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
            State = 5;
        } else {
            State = 6;
        }
        func_0015C970();
        break;
    }
    case kReplayCmd_NextFrame:
        Playlist = 0;
        if (PlaybackFrame->Next) {
            nextFrame();
            stepFrame(1);
            State = kPlaybackUpdate;
            func_0015C970();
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

INCLUDE_ASM("replay/replay", func_00195D60__7cReplay);
#ifdef SKIP_ASM
// Starts marking the highlight a player's record asks for; whether one did.
int cReplay::func_00195D60()
{
    ASSERT(State);
    ASSERT(RecordTick % SaveFrameTicks);
    ASSERT(RecordTick % 10);
    for (int i = 0; i < 4; i++) {
        if (HighlightRecorders[i] && HighlightRecorders[i]->func_00198208()) {
            cReplayFrame* frame = func_00193C38(1, RecordTick, 0);
            HighlightRecorders[i]->func_001983E8(frame);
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
void cReplay::setPlaylist(cHighlightPlaylist* arg)
{
    Playlist = arg;
    if (arg) {
        rewind();
        stepFrame(1);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00195F68__7cReplayiP18cHighlightPlaylist);
#ifdef SKIP_ASM
// Starts an instant replay, of the whole run or of the slots listed.
void cReplay::func_00195F68(int unused, cHighlightPlaylist* list)
{
    cancelSnapShots();
    if (!Loaded && !SaveFrame) {
        SaveFrame = func_00193C38(1, RecordTick, 1);
    }
    Playlist = list;
    Cmd = 0;
    AutoReplay = 0;
    State = 7;
    rewind();
    stepFrame(1);
}
#endif

INCLUDE_ASM("replay/replay", func_00195FF0__7cReplay);
#ifdef SKIP_ASM
// 88.3%: checked against the assembly
void cReplay::func_00195FF0()
{
    if (AutoReplay) {
        Player = 0;
        func_0015F700(0);
    }
    AutoReplay = 0;
    cancelSnapShots();
    if (Loaded) {
        ASSERT(SaveFrame);
    } else {
        ASSERT(State != 0xD);
        Playlist = 0;
        restoreFrame(SaveFrame);
        if (EndReplay) {
            D_002852F8.getGame()->PostAI->func_001032D0();
            State = 13;
        } else {
            freeReplayFrame(SaveFrame);
            SaveFrame = 0;
            D_002852F8.getGame()->PostAI->func_001032D0();
            State = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", addCache__7cReplay);
#ifdef SKIP_ASM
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

INCLUDE_ASM("replay/replay", func_00196198__7cReplayP15cReplaySaveInfo);
#ifdef SKIP_ASM
void cReplay::func_00196198(cReplaySaveInfo* info)
{
    info->func_0019A6A8();
    info->FrameCount = getNumFrames();
    info->Length = EndRecordTick;
    int i = 0;
    for (cReplayFrame* p = FirstFrame; p; p = p->Next) {
        if (!p->HoldCount || p == SaveFrame) {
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

INCLUDE_ASM("replay/replay", func_001962B0__7cReplayUii);
#ifdef SKIP_ASM
// 91.3%: checked against the assembly; register use
// Takes a free slot for the player and puts it in tick order; 0 when the player holds sixteen already.
cHighlight* cReplay::func_001962B0(unsigned int tick, int player)
{
    ASSERT(static_cast<unsigned int>(player) < 4);
    if (NumHighlights[player] >= 16) {
        return 0;
    }
    for (int i = 0; i < NumHighlights[player]; i++) {
        if (Highlights[player][i]->Frame->FrameStartTick >= tick) {
            cHighlight* slot = FreeHighlights;
            slot->Unknown10 = player;
            slot->Unknown04 = 0;
            FreeHighlights = slot->NextFree;
            slot->Unknown08 = 0.0f;
            slot->Frame = 0;
            slot->NextFree = 0;
            for (int j = NumHighlights[player] - 1; j >= i; j--) {
                Highlights[player][j + 1] = Highlights[player][j];
            }
            Highlights[player][i] = slot;
            NumHighlights[player]++;
            return slot;
        }
    }
    cHighlight* slot = FreeHighlights;
    slot->Unknown10 = player;
    slot->Unknown04 = 0;
    FreeHighlights = slot->NextFree;
    slot->NextFree = 0;
    Highlights[player][NumHighlights[player]++] = slot;
    slot->Unknown08 = 0.0f;
    slot->Frame = 0;
    return slot;
}
#endif

INCLUDE_ASM("replay/replay", func_001963E0__7cReplayiP10cHighlight);
#ifdef SKIP_ASM
// Gives a player's slot back to the free ones.
void cReplay::func_001963E0(int player, cHighlight* slot)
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

INCLUDE_ASM("replay/replay", func_001964A8__7cReplayiUi);
#ifdef SKIP_ASM
cHighlight* cReplay::func_001964A8(int player, unsigned int ticks)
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
        if (ticks >= 0 && ticks <= Highlights[Player][i]->Unknown04) {
            break;
        }
    }
    if (i < NumHighlights[Player]) {
        return 1;
    }
    return NumHighlights[Player] < 16;
}
#endif

INCLUDE_ASM("replay/replay", func_001965B8__7cReplay);
#ifdef SKIP_ASM
// 67.6%: checked against the assembly; register use and the loop's counters
// Starts keeping a slot for the player being watched, from the current tick; whether it did.
int cReplay::func_001965B8()
{
    if (RecordingHighlight) {
        return 0;
    }
    if (PlaybackTick == EndRecordTick) {
        return 0;
    }
    int player = Player;
    ASSERT(static_cast<unsigned int>(player) < 4);
    int i;
    for (i = 0; i < NumHighlights[player]; i++) {
        cHighlight* slot = Highlights[player][i];
        int ticks = PlaybackTick - slot->Frame->FrameStartTick;
        if (ticks >= 0 && slot->Unknown04 + 11 >= ticks) {
            break;
        }
    }
    if (i < NumHighlights[player]) {
        RecordingStartTick = PlaybackTick;
        RecordingHighlight = Highlights[player][i];
        RecordingHighlight->Unknown04 = PlaybackTick - RecordingHighlight->Frame->FrameStartTick;
        return 1;
    }
    cHighlight* slot = func_001962B0(PlaybackTick, Player);
    if (slot) {
        RecordingHighlight = slot;
        RecordingStartTick = PlaybackTick;
        cReplayFrame* frame = func_00193C38(1, PlaybackTick, 0);
        slot->Unknown04 = 0;
        slot->Frame = frame;
        slot->Unknown08 = 0.0f;
        slot->Unknown10 = Player;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", cancelSnapShots__7cReplay);
#ifdef SKIP_ASM
void cReplay::cancelSnapShots()
{
    for (int i = 0; i < 4; i++) {
        cHighlightRecorder*& player = HighlightRecorders[i];
        if (player) {
            player->func_001982B8();
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00196768__7cReplay);
#ifdef SKIP_ASM
// 95.1%: checked against the assembly; register use
// Ends the slot being recorded, taking in the later slots it now covers.
void cReplay::func_00196768()
{
    if (RecordingHighlight) {
        int player = RecordingHighlight->Unknown10;
        ASSERT(static_cast<unsigned int>(player) < 4);
        ASSERT(PlaybackTick >= RecordingStartTick);
        RecordingHighlight->Unknown04 += PlaybackTick - RecordingStartTick;
        unsigned int start = RecordingHighlight->Frame->FrameStartTick;
        unsigned int end = PlaybackTick;
        for (int i = 0; i < NumHighlights[player]; i++) {
            cHighlight* other = Highlights[player][i];
            if (other != RecordingHighlight) {
                unsigned int tick = other->Frame->FrameStartTick;
                if (tick >= start && tick < end) {
                    int over = other->Unknown04 - static_cast<int>(end - tick);
                    if (over > 0) {
                        RecordingHighlight->Unknown04 += over;
                    }
                    HighlightRecorders[player]->forgetHighlight(Highlights[player][i]);
                    Highlights[player][i]->func_001987D0();
                    func_001963E0(player, Highlights[player][i]);
                    i--;
                }
            }
        }
    }
    RecordingHighlight = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001968C0__7cReplay);
#ifdef SKIP_ASM
// 90.3%: checked against the assembly; register use
// Gives up the slot that covers the current tick; whether there was one.
int cReplay::func_001968C0()
{
    ASSERT(static_cast<unsigned int>(Player) < 4);
    for (int i = 0; i < NumHighlights[Player]; i++) {
        cHighlight* slot = Highlights[Player][i];
        int ticks = PlaybackTick - slot->Frame->FrameStartTick;
        if (slot->Unknown04 >= ticks) {
            HighlightRecorders[Player]->forgetHighlight(slot);
            Highlights[Player][i]->func_001987D0();
            func_001963E0(Player, Highlights[Player][i]);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", __12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::cReplayCache()
{
    reset();
}
#endif

INCLUDE_ASM("replay/replay", _$_12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::~cReplayCache()
{
    func_00196A80(this);
}
#endif

INCLUDE_ASM("replay/replay", reset__12cReplayCache);
#ifdef SKIP_ASM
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

INCLUDE_ASM("replay/replay", func_00196A58);
#ifdef SKIP_ASM
extern "C" void func_00196A58(cReplayCache* cache)
{
    func_00196A80(cache);
    cache->reset();
}
#endif

INCLUDE_ASM("replay/replay", func_00196A80);
#ifdef SKIP_ASM
extern "C" void func_00196A80(cReplayCache* cache)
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
bool cReplayCache::moveTo(unsigned int ticks)
{
    tReplayCmdBlock* block;
    int count = 0;
    unsigned int total = 0;
    for (block = First; block; block = block->Next) {
        int i;
        for (i = 0; i < 200 && count < RecordCursor; i++, count++) {
            total += block->Counts[i];
            if (ticks < total) {
                break;
            }
        }
        if (i < 200) {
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
bool cReplayCache::updateControlCmd(tControlCmd& cmd)
{
    bool ret = false;
    switch (D_002852F8.getGame()->Replay->State) {
    case kGameRecording:
        if (D_002852F8.getGame()->Replay->EndReplay || D_002852F8.getGame()->Replay->Loaded
            || D_002852F8.getGame()->Replay->ReplayError) {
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

INCLUDE_ASM("replay/replay", func_00196C30);
#ifdef SKIP_ASM
// Descriptive name: marks the replay as failed for want of room.
static inline void replayFull(cReplay* replay)
{
    replay->ReplayError = true;
    replay->ShowError = 0xB4;
}

// A new block that carries the command on, or 0 (and the replay marked as failed) with the pool used up.
extern "C" tReplayCmdBlock* func_00196C30(cReplayCache* cache, const tControlCmd& cmd)
{
    tReplayCmdBlock* block = func_00197190(
        static_cast<tReplayCmdBlock*>(operator new(sizeof(tReplayCmdBlock), D_002B5168, 0x28000000)), cache, &cmd);
    if (!block) {
        replayFull(D_002852F8.getGame()->Replay);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00196CE0);
#ifdef SKIP_ASM
// An empty block at the end of the cache.
extern "C" tReplayCmdBlock* func_00196CE0(cReplayCache* cache)
{
    return func_001971D8(
        static_cast<tReplayCmdBlock*>(operator new(sizeof(tReplayCmdBlock), D_002B5168, 0x8000000)), cache);
}
#endif

INCLUDE_ASM("replay/replay", func_00196D58);
#ifdef SKIP_ASM
extern "C" void func_00196D58(cReplayCache* cache, const tControlCmd& cmd)
{
    int index = cache->RecordCursor % 200;
    if ((cache->RecordCursor - 1) % 200 == 199) {
        if (cache->RecordCursor >= 0x6338) {
            replayFull(D_002852F8.getGame()->Replay);
            return;
        }
        tReplayCmdBlock* block = func_00196C30(cache, cmd);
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
// Descriptive name: the command is one word.
// 82.3%: checked against the assembly; the compare of the two commands is laid out differently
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
        int index = (RecordCursor - 1) % 200;
        if (!differ(cmd, Current->Commands[index]) && Current->Counts[index] < 0xFF) {
            Current->Counts[index]++;
        } else {
            func_00196D58(this, cmd);
        }
        return true;
    }
    ASSERT(First == 0);
    tReplayCmdBlock* block = func_00196C30(this, cmd);
    if (block) {
        Current = block;
        RecordCursor = 1;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("replay/replay", getControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
bool cReplayCache::getControlCmd(tControlCmd& cmd)
{
    MEM_fill(&cmd, 0, 4);
    if (PlaybackCursor >= RecordCursor) {
        return false;
    }
    int index = PlaybackCursor % 200;
    if (PlaybackLeft <= 0) {
        PlaybackLeft = PlaybackBlock->Counts[index];
    }
    cmd = PlaybackBlock->Commands[index];
    if (--PlaybackLeft <= 0) {
        PlaybackCursor++;
        if (PlaybackCursor % 200 == 0) {
            PlaybackBlock = PlaybackBlock->Next;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00196FE8);
#ifdef SKIP_ASM
extern "C" void func_00196FE8(cReplayCache* self, tReplayCmdBlock* block)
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

INCLUDE_ASM("replay/replay", func_00197008);
#ifdef SKIP_ASM
// The bytes the cache takes when saved: a header and a thousand for each block.
extern "C" int func_00197008(const cReplayCache* cache)
{
    int size = 0x10;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next) {
        size += 0x3E8;
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", func_00197040);
#ifdef SKIP_ASM
// 97.31%: the loop's counter and block pointer are in each other's registers
extern "C" bool func_00197040(cReplayCache* cache, char** data)
{
    int header[4];
    MEM_copy(header, *data, sizeof(header));
    *data += sizeof(header);
    ASSERT(header[0] == 0x11111112);
    cache->RecordCursor = header[1];
    int i;
    for (i = 0; i < header[2]; i++) {
        tReplayCmdBlock* block = func_00196CE0(cache);
        MEM_copy(block->Commands, *data, 0x3E8);
        *data += 0x3E8;
        if (i == header[3]) {
            cache->Current = block;
        }
    }
    ASSERT(cache->Current);
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00197110);
#ifdef SKIP_ASM
extern "C" int func_00197110(const cReplayCache* cache)
{
    int count = 0;
    for (tReplayCmdBlock* block = cache->First; block; block = block->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("replay/replay", func_00197148);
#ifdef SKIP_ASM
// The number of the block being recorded into, or -1.
extern "C" int func_00197148(const cReplayCache* cache)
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

INCLUDE_ASM("replay/replay", func_00197190);
#ifdef SKIP_ASM
extern "C" tReplayCmdBlock* func_00197190(tReplayCmdBlock* block, cReplayCache* cache, const tControlCmd* cmd)
{
    if (block) {
        block->Next = 0;
        block->Counts[0] = 1;
        block->Commands[0] = *cmd;
        func_00196FE8(cache, block);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_001971D8);
#ifdef SKIP_ASM
extern "C" tReplayCmdBlock* func_001971D8(tReplayCmdBlock* block, cReplayCache* cache)
{
    if (block) {
        block->Next = 0;
        block->Counts[0] = 0;
        *reinterpret_cast<int*>(&block->Commands[0]) = 0;
        func_00196FE8(cache, block);
    }
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00197218__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_00197218()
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

INCLUDE_ASM("replay/replay", func_00197248__14cBxReplayFrame);
#ifdef SKIP_ASM
// A new block. When the replay's pool is full, the oldest frame that can go is freed first.
tReplayFrameBlock* cBxReplayFrame::func_00197248()
{
    tReplayFrameBlock* block = new ("ReplayBlock", 0x28000000) tReplayFrameBlock;
    if (block == 0) {
        D_002852F8.getGame()->Replay->freeOneReplayFrame();
        block = new ("ReplayBlock", 0x08000000) tReplayFrameBlock;
    }
    block->Next = 0;
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00197320__14cBxReplayFrame);
#ifdef SKIP_ASM
tReplayFrameBlock* cBxReplayFrame::func_00197320()
{
    tReplayFrameBlock* block = new ("ReplayBlock", 0x08000000) tReplayFrameBlock;
    block->Next = 0;
    return block;
}
#endif

INCLUDE_ASM("replay/replay", func_00197388__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_00197388()
{
    ReadBlock = Block;
    ReadData = Block->Data;
}
#endif

INCLUDE_ASM("replay/replay", func_001973A0__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_001973A0()
{
    if (Block == 0) {
        Block = func_00197248();
    }
    Size = 0;
    WriteBlock = Block;
    WriteData = Block->Data;
}
#endif

INCLUDE_ASM("replay/replay", write__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// 97.7%: written from this game's assembly; the instructions still differ (see check_func.py).
// Appends to the frame, adding blocks as they fill up.
void cBxReplayFrame::write(const char* data, int size)
{
    int room = writeRoom();
    if (room == 0) {
        nextWriteBlock();
        room = 0x3FC;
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
        while (size >= 0x3FC) {
            nextWriteBlock();
            MEM_copy(WriteData, data, 0x3FC);
            size -= 0x3FC;
            data += 0x3FC;
            WriteData += 0x3FC;
            Size += 0x3FC;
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

INCLUDE_ASM("replay/replay", func_00197578__14cBxReplayFrameP14cBxReplayFramei);
#ifdef SKIP_ASM
// Copies size bytes from another frame's read cursor.
void cBxReplayFrame::func_00197578(cBxReplayFrame* from, int size)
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

INCLUDE_ASM("replay/replay", func_00197610__14cBxReplayFramePCci);
#ifdef SKIP_ASM
// 67.7%: checked against the assembly; layout of the branches and registers
// Writes over what the frame holds from the write cursor on; no blocks are added.
void cBxReplayFrame::func_00197610(const char* data, int size)
{
    int room = writeRoom();
    if (room == 0) {
        WriteBlock = WriteBlock->Next;
        WriteData = WriteBlock->Data;
        room = 0x3FC;
    }
    if (room >= size) {
        MEM_copy(WriteData, data, size);
        WriteData += size;
    } else {
        MEM_copy(WriteData, data, room);
        size -= room;
        data += room;
        WriteData += room;
        while (size >= 0x3FC) {
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data;
            MEM_copy(WriteData, data, 0x3FC);
            size -= 0x3FC;
            data += 0x3FC;
            WriteData += 0x3FC;
        }
        if (size > 0) {
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data;
            MEM_copy(WriteData, data, size);
            WriteData += size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00197738__14cBxReplayFramei);
#ifdef SKIP_ASM
// 93.3%: checked against the assembly; register use and the order of two loads
// Moves the write cursor on by size bytes, adding blocks where there are none.
void cBxReplayFrame::func_00197738(int size)
{
    int room = writeRoom();
    if (room == 0) {
        if (WriteBlock->Next == 0) {
            WriteBlock->Next = func_00197248();
        }
        WriteBlock = WriteBlock->Next;
        WriteData = WriteBlock->Data;
        room = 0x3FC;
    }
    if (room >= size) {
        WriteData += size;
        Size += size;
    } else {
        size -= room;
        WriteData += room;
        Size += room;
        while (size >= 0x3FC) {
            if (WriteBlock->Next == 0) {
                WriteBlock->Next = func_00197248();
            }
            size -= 0x3FC;
            Size += 0x3FC;
            WriteBlock = WriteBlock->Next;
            WriteData = reinterpret_cast<char*>(WriteBlock) + 0x400;
        }
        if (size > 0) {
            if (WriteBlock->Next == 0) {
                WriteBlock->Next = func_00197248();
            }
            Size += size;
            WriteBlock = WriteBlock->Next;
            WriteData = WriteBlock->Data + size;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", read__14cBxReplayFramePci);
#ifdef SKIP_ASM
// 95.1%: checked against the assembly; register use and layout
// Reads from the read cursor on, following the chain of blocks.
void cBxReplayFrame::read(char* data, int size)
{
    int room = readRoom();
    if (room == 0) {
        nextReadBlock();
        room = 0x3FC;
    }
    if (room < size) {
        MEM_copy(data, ReadData, room);
        size -= room;
        data += room;
        nextReadBlock();
        while (size >= 0x3FC) {
            ASSERT(ReadBlock != 0);
            MEM_copy(data, ReadData, 0x3FC);
            size -= 0x3FC;
            data += 0x3FC;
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

INCLUDE_ASM("replay/replay", func_001979A0__14cBxReplayFramePci);
#ifdef SKIP_ASM
// Reads without moving the read cursor.
void cBxReplayFrame::func_001979A0(char* data, int size)
{
    tReplayFrameBlock* readBlock = ReadBlock;
    char* readData = ReadData;
    read(data, size);
    ReadBlock = readBlock;
    ReadData = readData;
}
#endif

INCLUDE_ASM("replay/replay", func_001979E8__14cBxReplayFramei);
#ifdef SKIP_ASM
// 87.9%: checked against the assembly; register use and layout
// Moves the read cursor on by size bytes.
void cBxReplayFrame::func_001979E8(int size)
{
    int room = readRoom();
    if (room == 0) {
        nextReadBlock();
        room = 0x3FC;
    }
    if (room < size) {
        size -= room;
        nextReadBlock();
        while (size >= 0x3FC) {
            size -= 0x3FC;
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

INCLUDE_ASM("replay/replay", func_00197A98__14cBxReplayFrame);
#ifdef SKIP_ASM
// 89.6%: checked against the assembly; the cursor is addressed from another base register
// The third word of the 12-byte record at the read cursor (a node's type), without moving the cursor.
int cBxReplayFrame::func_00197A98()
{
    int record[3];
    ASSERT(ReadBlock != 0 && ReadData != 0);
    Cursor18.Data = ReadData;
    Cursor18.Block = ReadBlock;
    read(reinterpret_cast<char*>(record), 0xC);
    ASSERT(Cursor18.Block != 0 && Cursor18.Data != 0);
    ReadData = Cursor18.Data;
    ReadBlock = Cursor18.Block;
    return record[2];
}
#endif

INCLUDE_ASM("replay/replay", func_00197B20__14cBxReplayFrame);
#ifdef SKIP_ASM
// The room in the frame's blocks.
int cBxReplayFrame::func_00197B20()
{
    int size = 0;
    for (tReplayFrameBlock* block = Block; block != 0; block = block->Next) {
        size += 0x3FC;
    }
    return size;
}
#endif

INCLUDE_ASM("replay/replay", func_00197B58__14cBxReplayFramePPcPCc);
#ifdef SKIP_ASM
// 95.4%: checked against the assembly; register use
// Reads a saved frame's blocks: header is what was saved before them, *data moves past them.
bool cBxReplayFrame::func_00197B58(char** data, const char* header)
{
    tReplayBlocksSave save;
    MEM_copy(&save, header, 0x10);
    ASSERT(save.Marker == 0x11111111);
    for (int i = 0; i < save.Count; i++) {
        tReplayFrameBlock* block = func_00197320();
        if (WriteBlock != 0) {
            WriteBlock->Next = block;
            WriteBlock = block;
        } else {
            WriteBlock = block;
            Block = block;
        }
        MEM_copy(block->Data, *data, 0x3FC);
        *data += 0x3FC;
    }
    Size = save.Size;
    WriteData = reinterpret_cast<char*>(WriteBlock) + (save.Offset + 4);
    func_00197388();
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_00197C30__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
// 84.9%: checked against the assembly; how the instance id is copied to the call
// Reads the id of a world instance and gives the instance, or 0 for none.
cAIUnknownRefItem* func_00197C30(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    tInstanceId id;
    data->read(reinterpret_cast<char*>(&id), 4);
    tInstanceRecord* instance = 0;
    if (id.Index != 0xFFFF) {
        instance = func_002237F8(&gCourseData, id);
    }
    return reinterpret_cast<cAIUnknownRefItem*>(instance);
}
#endif

INCLUDE_ASM("replay/replay", func_00197CA0__FP14cBxReplayFrameP10cBxObjNodeT0);
#ifdef SKIP_ASM
// 86.7%: checked against the assembly; how the instance id is copied to the call
// The same for an instance saved with its node: the node drives the instance again if it did when saved.
cAIUnknownRefItem* func_00197CA0(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data)
{
    tReplayRefRecord record;
    data->read(reinterpret_cast<char*>(&record), 0xC);
    tInstanceRecord* instance = 0;
    if (record.Id.Index != 0xFFFF) {
        instance = func_002237F8(&gCourseData, record.Id);
        ASSERT(instance->m_pActiveNode == 0);
        if (record.Valid) {
            instance->m_pActiveNode = static_cast<cControllerNode*>(node);
            instance->m_iFlags = (instance->m_iFlags & 0xFFFF0000) | record.Flags;
        }
    }
    return reinterpret_cast<cAIUnknownRefItem*>(instance);
}
#endif

INCLUDE_ASM("replay/replay", readReplayEmitterData__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* readReplayEmitterData(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return replayPointerBase() + offset;
}
#endif

INCLUDE_ASM("replay/replay", readReplayNodeData__FP14cBxReplayFrameT0);
#ifdef SKIP_ASM
char* readReplayNodeData(cBxReplayFrame* unused, cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    return replayPointerBase() + offset;
}
#endif

INCLUDE_ASM("replay/replay", writeReplayInstance__FP14cBxReplayFrameP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
// Writes the id of a world instance (an index of 0xFFFF for none).
void writeReplayInstance(cBxReplayFrame* unused, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(item);
    tInstanceId id;
    if (instance != 0) {
        id = instance->UnknownC0;
    } else {
        id.Index = 0xFFFF;
    }
    data->write(reinterpret_cast<const char*>(&id), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00197E00__FP14cBxReplayFrameP10cBxObjNodeP17cAIUnknownRefItemT0);
#ifdef SKIP_ASM
// The same with the instance's flags and whether the node drives it.
void func_00197E00(cBxReplayFrame* unused, cBxObjNode* node, cAIUnknownRefItem* item, cBxReplayFrame* data)
{
    tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(item);
    tReplayRefRecord record;
    if (instance != 0) {
        record.Id = instance->UnknownC0;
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
void writeReplayEmitterData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - replayPointerBase();
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", writeReplayNodeData__FP14cBxReplayFramePcT0);
#ifdef SKIP_ASM
void writeReplayNodeData(cBxReplayFrame* unused, char* pointer, cBxReplayFrame* data)
{
    int offset = pointer - replayPointerBase();
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("replay/replay", func_00197ED8__14cBxReplayFrame);
#ifdef SKIP_ASM
// Frees the frame's blocks.
void cBxReplayFrame::func_00197ED8()
{
    while (Block != 0) {
        tReplayFrameBlock* block = Block;
        Block = block->Next;
        delete block;
    }
    func_00197218();
}
#endif

INCLUDE_ASM("replay/replay", func_00197F28__14cBxReplayFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
// Takes over another frame's blocks and cursors.
void cBxReplayFrame::func_00197F28(cBxReplayFrame* from)
{
    func_00197218();
    Block = from->Block;
    WriteData = from->WriteData;
    WriteBlock = from->WriteBlock;
    ReadBlock = from->ReadBlock;
    ReadData = from->ReadData;
    Size = from->Size;
}
#endif

INCLUDE_ASM("replay/replay", func_00197F88__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::func_00197F88()
{
    func_0019A6E8();
    func_00197FD8();
}
#endif

INCLUDE_ASM("replay/replay", clearFrame__12cReplayFrame);
#ifdef SKIP_ASM
// Frees the frame's blocks and clears its fields (SSX 3's cReplayFrame::clearFrame).
void cReplayFrame::clearFrame()
{
    func_00197ED8();
    func_00197FD8();
}
#endif

INCLUDE_ASM("replay/replay", func_00197FD8__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::func_00197FD8()
{
    FrameStartTick = 0;
    func_00197218();
    HoldCount = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_00198008__12cReplayFrame);
#ifdef SKIP_ASM
// The size the frame is saved in.
int cReplayFrame::func_00198008()
{
    return func_00197B20() + 0x1C;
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
    ASSERT(save.Marker == 0x11111113);
    func_00197B58(d, src + 0xC);
    FrameStartTick = save.Tick;
    HoldCount = save.HoldCount;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", __18cHighlightRecorderi);
#ifdef SKIP_ASM
cHighlightRecorder::cHighlightRecorder(int player)
{
    ASSERT(player >= 0 && player < 4);
    Player = player;
    clear();
}
#endif

INCLUDE_ASM("replay/replay", _$_18cHighlightRecorder);
#ifdef SKIP_ASM
cHighlightRecorder::~cHighlightRecorder()
{
    freeHighlights();
}
#endif

INCLUDE_ASM("replay/replay", clear__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::clear()
{
    Current = 0;
    HeldFrame = 0;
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
    func_001982E0();
    for (int i = 0; i < 3; i++) {
        if (Highlights[i]) {
            Highlights[i]->func_001987D0();
            ASSERT(Player >= 0 && Player < 4);
            D_002852F8.getGame()->Replay->func_001963E0(Player, Highlights[i]);
            Highlights[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001981F8__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::func_001981F8()
{
    Current = 0;
    freeHighlights();
}
#endif

INCLUDE_ASM("replay/replay", func_00198208__18cHighlightRecorder);
#ifdef SKIP_ASM
// Moves the marking of a snapshot on a step; 1 when one was started.
int cHighlightRecorder::func_00198208()
{
    if (Current == 1) {
        if (D_002852F8.getGame()->Replay->ReplayError) {
            func_001982B8();
        } else {
            func_001982E0();
            Current = 2;
            return 1;
        }
    } else if (Current == 3) {
        if (D_002852F8.getGame()->Replay->ReplayError) {
            func_001982B8();
        } else {
            Current = 0;
            if (HeldFrame) {
                HeldFrame->func_00198810();
            }
            func_00198460();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001982B8__18cHighlightRecorder);
#ifdef SKIP_ASM
void cHighlightRecorder::func_001982B8()
{
    func_001982E0();
    Current = 0;
}
#endif

INCLUDE_ASM("replay/replay", func_001982E0__18cHighlightRecorder);
#ifdef SKIP_ASM
// Gives the slot being marked back to the replay.
void cHighlightRecorder::func_001982E0()
{
    if (HeldFrame) {
        HeldFrame->func_001987D0();
        ASSERT(Player >= 0 && Player < 4);
        D_002852F8.getGame()->Replay->func_001963E0(Player, HeldFrame);
        HeldFrame = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198338__18cHighlightRecorder);
#ifdef SKIP_ASM
// Starts marking a snapshot, if the replay is recording.
void cHighlightRecorder::func_00198338()
{
    if (!D_002852F8.getGame()->Replay->ReplayError && !D_002852F8.getGame()->Replay->isPlayback() &&
        !D_002852F8.getGame()->Replay->EndReplay) {
        if (Current != 0) {
            func_001982B8();
        } else {
            Current = 1;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198398__18cHighlightRecorder);
#ifdef SKIP_ASM
// Ends the marking of a snapshot.
void cHighlightRecorder::func_00198398()
{
    if (!D_002852F8.getGame()->Replay->ReplayError && !D_002852F8.getGame()->Replay->isPlayback()) {
        if (Current != 2) {
            func_001982B8();
        } else {
            Current = 3;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001983E8__18cHighlightRecorderP12cReplayFrame);
#ifdef SKIP_ASM
// Takes a slot for the frame the snapshot starts at.
void cHighlightRecorder::func_001983E8(cReplayFrame* frame)
{
    ASSERT(Player >= 0 && Player < 4);
    HeldFrame = D_002852F8.getGame()->Replay->func_001962B0(frame->FrameStartTick, Player);
    if (HeldFrame == 0) {
        frame->clearFrame();
        func_001982B8();
    } else {
        HeldFrame->Frame = frame;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198460__18cHighlightRecorder);
#ifdef SKIP_ASM
// 91.2%: checked against the assembly; register use in the loop
// Keeps the marked slot if it is better than the worst of the three kept, then starts afresh.
void cHighlightRecorder::func_00198460()
{
    cHighlight* slot = HeldFrame;
    if (slot && slot->Frame) {
        int player = slot->Unknown10;
        if (slot->Unknown08 > 0.0f) {
            ASSERT(static_cast<unsigned int>(player) < 4);
            int worst = 0;
            for (int i = 0; i < 3; i++) {
                if (!Highlights[i]) {
                    Highlights[i] = slot;
                    HeldFrame = 0;
                    return;
                }
                if (Highlights[i]->Unknown08 < Highlights[worst]->Unknown08) {
                    worst = i;
                }
            }
            if (Highlights[worst]->Unknown08 < slot->Unknown08) {
                Highlights[worst]->func_001987D0();
                D_002852F8.getGame()->Replay->func_001963E0(player, Highlights[worst]);
                Highlights[worst] = HeldFrame;
                HeldFrame = 0;
                return;
            }
        }
    }
    func_001982B8();
}
#endif

INCLUDE_ASM("replay/replay", forgetHighlight__18cHighlightRecorderP10cHighlight);
#ifdef SKIP_ASM
void cHighlightRecorder::forgetHighlight(cHighlight* slot)
{
    for (int i = 0; i < 3; i++) {
        if (Highlights[i] == slot) {
            Highlights[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001985C0__18cHighlightRecorder);
#ifdef SKIP_ASM
// The size the record is saved in.
int cHighlightRecorder::func_001985C0()
{
    int size = 0x14;
    for (int i = 0; i < 3; i++) {
        if (Highlights[i]) {
            size += Highlights[i]->func_00198840();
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
    tUnknown193118Save save;
    save.Marker = 0x11111114;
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
            Highlights[j]->func_00198848(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_001986F8__18cHighlightRecorderPPc);
#ifdef SKIP_ASM
// 83%: the loads of the loop come in another order
// Reads what save saved.
bool cHighlightRecorder::func_001986F8(char** data)
{
    char* src = *data;
    tUnknown193118Save save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    ASSERT(save.Marker == 0x11111114);
    for (int i = 0; i < save.Count; i++) {
        ASSERT(static_cast<unsigned int>(Player) < 4);
        Highlights[i] = D_002852F8.getGame()->Replay->func_001964A8(Player, save.Ticks[i]);
        Highlights[i]->func_00198900(data);
    }
    HeldFrame = 0;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", func_001987D0__10cHighlight);
#ifdef SKIP_ASM
// Gives the slot's frame back to the replay.
void cHighlight::func_001987D0()
{
    if (Frame) {
        D_002852F8.getGame()->Replay->freeReplayFrame(Frame);
        Frame = 0;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198810__10cHighlight);
#ifdef SKIP_ASM
// Sets how long the snapshot runs: from its frame to now, and a second more.
void cHighlight::func_00198810()
{
    ASSERT(Frame != 0);
    Unknown04 = D_002852F8.getGame()->Replay->RecordTick - Frame->FrameStartTick + 0x3C;
}
#endif

INCLUDE_ASM("replay/replay", func_00198840__10cHighlight);
#ifdef SKIP_ASM
// The size a slot is saved in.
int cHighlight::func_00198840()
{
    return 0x18;
}
#endif

INCLUDE_ASM("replay/replay", func_00198848__10cHighlightPPc);
#ifdef SKIP_ASM
void cHighlight::func_00198848(char** data)
{
    char* dest = *data;
    tUnknown193A78Save save;
    save.Marker = 0x11111115;
    *data = dest + 0x18;
    if (Frame) {
        save.Tick = Frame->FrameStartTick;
        save.Unknown04 = Unknown04;
        save.Unknown08 = Unknown08;
        save.Index = D_002852F8.getGame()->Replay->getFrameIndex(Frame);
        save.Player = Unknown10;
    } else {
        save.Tick = 0xFFFFFFFF;
        save.Index = -1;
        save.Unknown04 = 0;
        save.Unknown08 = 0.0f;
        save.Player = 0;
    }
    MEM_copy(dest, &save, 0x18);
}
#endif

INCLUDE_ASM("replay/replay", func_00198900__10cHighlightPPc);
#ifdef SKIP_ASM
// 86%: one load comes a little earlier
bool cHighlight::func_00198900(char** data)
{
    char* src = *data;
    tUnknown193A78Save save;
    *data = src + sizeof(save);
    MEM_copy(&save, src, sizeof(save));
    ASSERT(save.Marker == 0x11111115);
    if (save.Index != -1) {
        Frame = D_002852F8.getGame()->Replay->getFrame(save.Index);
    } else {
        Frame = 0;
    }
    Unknown04 = save.Unknown04;
    Unknown10 = save.Player;
    Unknown08 = save.Unknown08;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", startAutoReplay__7cReplay);
#ifdef SKIP_ASM
// 94.7%: checked against the assembly; the camera function is declared with a type here and has no name in retail
void cReplay::startAutoReplay()
{
    if (!AutoReplay && State != kStartAutoReplay) {
        State = kStartAutoReplay;
        stopScript(reinterpret_cast<cBxCamera**>(D_002852F8.getGame())[0xA0 / 4]);
        D_002C56E8->BeginAllRiderSound();
    }
}
#endif

INCLUDE_ASM("replay/replay", stopAutoReplay__7cReplay);
#ifdef SKIP_ASM
void cReplay::stopAutoReplay()
{
    if (AutoReplay) {
        func_00195FF0();
        D_002C56E8->StopAllRiderSounds();
    }
    State = kReplayEnd;
}
#endif

INCLUDE_ASM("replay/replay", isCameraTarget__7cReplayP8cBoarder);
#ifdef SKIP_ASM
// 95.6%: retail keeps the unused result of the state test (one instruction)
bool cReplay::isCameraTarget(cBoarder* rider)
{
    ASSERT(State != 0 && State < 10);
    if (rider) {
        float a, b, c, d;
        int index;
        getReplayCamera(&a, &b, &c, &d, &index);
        if (rider->AIIndex == index) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("replay/replay", func_00198A88__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00198A88()
{
    Playlist = 0;
    if (!SaveFrame) {
        if (!D_002852F8.getGame()->Replay->Loaded) {
            func_00196768();
            SaveFrame = func_00193C38(0, RecordTick, 0);
        }
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00198AF0);
#ifdef SKIP_ASM
// 93.1%: checked against the assembly; the two tables are kept in other registers
// The bytes a save takes.
extern "C" int func_00198AF0(cReplay* replay)
{
    int size = sizeof(tReplayManSaveHeader);
    for (int player = 0; player < riderCount(D_002852F8.getGame()); player++) {
        size += sizeof(cCameraTrack);
    }
    for (cReplayFrame* frame = replay->FirstFrame; frame; frame = frame->Next) {
        if (frame != replay->SaveFrame) {
            size += frame->func_00198008();
        }
    }
    for (int i = 0; i < 4; i++) {
        if (replay->Caches[i]) {
            size += func_00197008(replay->Caches[i]);
        }
    }
    for (int owner = 0; owner < 4; owner++) {
        if (replay->HighlightRecorders[owner]) {
            size += replay->HighlightRecorders[owner]->func_001985C0();
        }
        for (int j = 0; j < replay->NumHighlights[owner]; j++) {
            size += replay->HighlightPool[j].func_00198840();
        }
    }
    size += (size + 0x3FF7) / 0x3FF8 * 8;
    ASSERT(size <= 0x10FD70);
    return size;
}
#endif

INCLUDE_ASM("replay/replay", initSave__7cReplay);
#ifdef SKIP_ASM
void cReplay::initSave()
{
    WriteBlock = static_cast<char*>(operator new(0x4000, D_002B5188, 0x4000000));
    WriteTmp = new (D_002B5198, 0x4000000) char[0x4000];
    WriteState = 0;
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
    Unknown5D94 = 0;
}
#endif

INCLUDE_ASM("replay/replay", writeBuffered__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeBuffered()
{
    if (WriteSrc && WriteSrcSize > 0) {
        int size = WriteSrcSize <? (0x3FF8 - WriteSize);
        if (size > 0) {
            MEM_copy(WriteData, WriteSrc, size);
            WriteData += size;
            WriteSrc += size;
            WriteSrcSize -= size;
            WriteSize += size;
        }
    }
    ASSERT(WriteSize <= 0x3FF8);
    ASSERT(WriteSrcSize >= 0);
}
#endif

INCLUDE_ASM("replay/replay", getSaveData__7cReplayPPcRi);
#ifdef SKIP_ASM
// 92.8%: checked against the assembly; the loop is entered at its test where retail enters at its top
bool cReplay::getSaveData(char** data, int& size)
{
    if (WriteState == 15) {
        return false;
    }
    WriteSize = 0;
    WriteData = WriteBlock + 8;
    do {
        writeBuffered();
        if (WriteSize < 0x3FF8) {
        switch (WriteState) {
        case 0:
            writeHeaderStart();
            break;
        case 1:
            writeHeader();
            break;
        case 2:
            func_001990C0();
            break;
        case 3:
            func_001990F8();
            break;
        case 4:
            writeFramesStart();
            break;
        case 5:
            writeFrames();
            break;
        case 6:
            func_00199280();
            break;
        case 7:
            func_00199298();
            break;
        case 8:
            writeInputStart();
            break;
        case 9:
            writeInput();
            break;
        case 10:
            func_001994C0();
            break;
        case 11:
            writeSnapShots();
            break;
        case 12:
            writePadStart();
            break;
        case 13:
            writePad();
            break;
        case 14:
            WriteState++;
            break;
        case 15:
            break;
        }
        }
    } while (WriteSize < 0x3FF8 && WriteState != 15);
    size = WriteSize + 8;
    *data = WriteBlock;
    reinterpret_cast<int*>(WriteBlock)[1] = WriteSize;
    return true;
}
#endif

INCLUDE_ASM("replay/replay", writeHeaderStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writeHeaderStart()
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(WriteTmp);
    header->SaveSize = WriteSaveSize = func_00198AF0(this);
    header->NumSaveFrames = countFrames();
    header->SaveFrameTicks = SaveFrameTicks;
    header->ReplayError = ReplayError;
    header->RecordTick = RecordTick;
    header->EndRecordTick = EndRecordTick;
    header->Players = riderCount(D_002852F8.getGame());
    header->Version = 0x12300003;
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
void cReplay::writeHeader()
{
    WriteSrcSize = 0x58;
    WriteSrc = WriteTmp;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_001990C0__7cReplay);
#ifdef SKIP_ASM
// Gets ready to save the players' camera records.
void cReplay::func_001990C0()
{
    WriteIndex = 0;
    WriteIndexMax = riderCount(D_002852F8.getGame());
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_001990F8__7cReplay);
#ifdef SKIP_ASM
// Saves the next player's camera record.
// 86.7%: checked against the assembly; the two stores of the queued data and the index are ordered differently
void cReplay::func_001990F8()
{
    if (WriteIndex < WriteIndexMax) {
        WriteSrcSize = sizeof(cCameraTrack);
        WriteSrc = reinterpret_cast<char*>(&CameraTracks[WriteIndex]);
        WriteIndex++;
    } else {
        WriteSrc = 0;
        WriteSrcSize = 0;
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", writeFramesStart__7cReplay);
#ifdef SKIP_ASM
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
// 68.0%: checked against the assembly; the loads and stores of the header come in another order
// Gives the writer the next piece of the frames: a block of the current frame, or the next frame's header.
void cReplay::writeFrames()
{
    if (WriteBlockData) {
        char* block = WriteBlockData;
        WriteSrcSize = 0x3FC;
        WriteSrc = block + 4;
        WriteBlockData = *reinterpret_cast<char**>(block);
        return;
    }
    cReplayFrame* frame = WriteFrame;
    if (frame) {
        tReplayFrameSave* save = reinterpret_cast<tReplayFrameSave*>(WriteTmp);
        save->Marker = 0x11111113;
        save->Data.Marker = 0x11111111;
        save->Tick = frame->FrameStartTick;
        save->HoldCount = frame->HoldCount;
        const int* words = reinterpret_cast<const int*>(frame);
        int size = words[0x14 / 4];
        int count = 0;
        for (tReplayFrameBlock* block = *reinterpret_cast<tReplayFrameBlock* const*>(frame); block;
             block = block->Next) {
            count++;
        }
        save->Data.Size = size;
        save->Data.Count = count;
        save->Data.Offset = words[0xC / 4] - 4 - words[1];
        WriteSrc = reinterpret_cast<char*>(save);
        WriteSrcSize = sizeof(tReplayFrameSave);
        WriteBlockData = *reinterpret_cast<char* const*>(frame);
        WriteFrame = frame->Next;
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

INCLUDE_ASM("replay/replay", func_00199280__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_00199280()
{
    WriteSrc = 0;
    WriteSrcSize = 0;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", func_00199298__7cReplay);
#ifdef SKIP_ASM
// Saves the slots every player holds.
void cReplay::func_00199298()
{
    char* data = WriteTmp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < NumHighlights[i]; j++) {
            Highlights[i][j]->func_00198848(&data);
        }
    }
    int size = data - WriteTmp;
    ASSERT(size <= 0x3FF8);
    WriteSrc = WriteTmp;
    WriteSrcSize = size;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writeInputStart__7cReplay);
#ifdef SKIP_ASM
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
            header->Type = 0x11111112;
            WriteCmdBlock = cache->First;
            WriteCacheSave = header;
            WriteCacheSave->CurrentBlock = func_00197148(cache);
            WriteCacheSave->RecordCursor = cache->RecordCursor;
            WriteCacheSave->NumBlocks = func_00197110(cache);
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

INCLUDE_ASM("replay/replay", func_001994C0__7cReplay);
#ifdef SKIP_ASM
void cReplay::func_001994C0()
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
    ASSERT(size <= 0x3FF8);
    WriteSrc = WriteTmp;
    WriteSrcSize = size;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePadStart__7cReplay);
#ifdef SKIP_ASM
void cReplay::writePadStart()
{
    MEM_fill(WriteTmp, 0, 0x4000);
    Unknown5D94 = 0;
    if (WriteSize > 0) {
        Unknown5D94 = 0x3FF8 - WriteSize;
    }
    WriteRemaining = 0x10FD70 - WriteSaveSize;
    if (Unknown5D94 >= WriteRemaining) {
        Unknown5D94 = WriteRemaining;
        WriteRemaining = 0;
    } else {
        WriteRemaining -= Unknown5D94;
    }
    WriteRemaining -= (static_cast<unsigned int>(WriteRemaining + 0x3FFF) >> 14) * 8;
    WriteState++;
}
#endif

INCLUDE_ASM("replay/replay", writePad__7cReplay);
#ifdef SKIP_ASM
void cReplay::writePad()
{
    if (Unknown5D94 > 0) {
        WriteSrcSize = Unknown5D94;
        WriteSrc = WriteTmp;
        Unknown5D94 = 0;
    } else if (WriteRemaining > 0) {
        int size = WriteRemaining <= 0x3FF8 ? WriteRemaining : 0x3FF8;
        WriteSrc = WriteTmp;
        WriteSrcSize = size;
        WriteRemaining -= size;
    } else {
        WriteState++;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_00199660__7cReplay);
#ifdef SKIP_ASM
// Frees the save buffers.
void cReplay::func_00199660()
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

INCLUDE_ASM("replay/replay", func_001996B0__7cReplay);
#ifdef SKIP_ASM
// The same code as func_00199660 again.
void cReplay::func_001996B0()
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

INCLUDE_ASM("replay/replay", func_00199700);
#ifdef SKIP_ASM
// 83.4%: checked against the assembly; register use
// Writes everything but the frames and the input of a save to *data, moving it past them.
extern "C" void func_00199700(cReplay* replay, char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    header->SaveSize = func_00198AF0(replay);
    header->NumSaveFrames = replay->countFrames();
    header->ReplayError = replay->ReplayError;
    header->SaveFrameTicks = replay->SaveFrameTicks;
    header->RecordTick = replay->RecordTick;
    header->EndRecordTick = replay->EndRecordTick;
    header->Players = riderCount(D_002852F8.getGame());
    for (int i = 0; i < 4; i++) {
        header->SlotCounts[i] = replay->NumHighlights[i];
    }
    *data = reinterpret_cast<char*>(header + 1);
    header->Version = 0x12300003;
    for (int owner = 0; owner < 4; owner++) {
        for (int j = 0; j < replay->NumHighlights[owner]; j++) {
            replay->Highlights[owner][j]->func_00198848(data);
        }
    }
    for (int record = 0; record < 4; record++) {
        if (replay->HighlightRecorders[record]) {
            replay->HighlightRecorders[record]->save(data);
        }
    }
    header->Unknown00 = 0;
    int sum = 0;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(header);
    for (unsigned int k = 0; k < static_cast<unsigned int>(header->SaveSize); k++) {
        sum += bytes[k];
    }
    header->Unknown00 = sum;
}
#endif

INCLUDE_ASM("replay/replay", load__7cReplayPPc);
#ifdef SKIP_ASM
// 94.8%: checked against the assembly; register use
// Loads a saved replay, moving *data past it, and gets ready to play it back. Fails if it was saved with a
// different number of riders.
bool cReplay::load(char** data)
{
    tReplayManSaveHeader* header = reinterpret_cast<tReplayManSaveHeader*>(*data);
    if (header->Players != riderCount(D_002852F8.getGame())) {
        return false;
    }
    ASSERT(header->Version == 0x12300003);
    SaveFrameTicks = header->SaveFrameTicks;
    Loaded = 1;
    RecordTick = header->RecordTick;
    ReplayError = header->ReplayError != 0;
    EndRecordTick = header->EndRecordTick;
    for (int i = 0; i < 4; i++) {
        NumHighlights[i] = 0;
    }
    PlaybackTick = 0;
    *data = reinterpret_cast<char*>(header + 1);
    Player = header->Player;
    LastFrame = 0;
    SaveFrame = 0;
    for (int player = 0; player < riderCount(D_002852F8.getGame()); player++) {
        MEM_copy(&CameraTracks[player], *data, sizeof(cCameraTrack));
        *data += sizeof(cCameraTrack);
    }
    for (int saved = 0; saved < header->NumSaveFrames; saved++) {
        cReplayFrame* frame = allocReplayFrame();
        if (LastFrame) {
            LastFrame->Next = frame;
            frame->Prev = LastFrame;
        } else {
            FirstFrame = frame;
        }
        LastFrame = frame;
        frame->loadFrame(data);
    }
    for (int owner = 0; owner < 4; owner++) {
        NumHighlights[owner] = 0;
        while (NumHighlights[owner] < header->SlotCounts[owner]) {
            Highlights[owner][NumHighlights[owner]] = FreeHighlights;
            FreeHighlights = FreeHighlights->NextFree;
            cHighlight* slot = Highlights[owner][NumHighlights[owner]];
            slot->Unknown10 = -1;
            slot->Unknown04 = 0;
            slot->NextFree = 0;
            slot->Unknown08 = 0.0f;
            slot->Frame = 0;
            Highlights[owner][NumHighlights[owner]]->func_00198900(data);
            NumHighlights[owner]++;
        }
    }
    for (int cache = 0; cache < header->Players; cache++) {
        if (Caches[cache]) {
            func_00197040(Caches[cache], data);
        }
    }
    for (int record = 0; record < header->Players; record++) {
        if (HighlightRecorders[record]) {
            HighlightRecorders[record]->func_001986F8(data);
        }
    }
    Cmd = 1;
    State = 8;
    Playlist = 0;
    for (int rider = 0; rider < *reinterpret_cast<int*>(reinterpret_cast<char*>(D_002852F8.getGame()->AI) + 0x8C);
         rider++) {
        char* boarder = reinterpret_cast<char*>(D_002852F8.getGame()->func_00189B78(rider));
        (*reinterpret_cast<cBoarderRender**>(boarder + 0x8584))->func_0011DA60();
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replay", getLastTick__12cCameraTrack);
#ifdef SKIP_ASM
// The tick of the last entry, or 0.
unsigned int cCameraTrack::getLastTick()
{
    if (gGameData.Unknown076C && Count > 0) {
        return Entries[Count - 1].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", clear__12cCameraTrack);
#ifdef SKIP_ASM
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
void cCameraTrack::reset()
{
    clear();
}
#endif

INCLUDE_ASM("replay/replay", init__12cCameraTrack);
#ifdef SKIP_ASM
// 76.9%: checked against the assembly
// Starts the record with the replay camera's first settings.
void cCameraTrack::init()
{
    reset();
    func_0015F700(1);
    addCut(0);
    func_0015F700(0);
    seek(0);
}
#endif

INCLUDE_ASM("replay/replay", addCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Records the camera's settings at the tick, in tick order. Gives whether an entry was added: one that is already
// there is changed instead.
int cCameraTrack::addCut(unsigned int tick)
{
    float a, b, c, d;
    int rider;
    getReplayCamera(&a, &b, &c, &d, &rider);
    if (!tick) {
        Default.Mode = func_0015F828();
        Default.Unknown00 = a;
        Default.Unknown04 = b;
        Default.Unknown08 = c;
        Default.Unknown0C = d;
        Default.Rider = rider;
    }
    for (int i = 0; i < Count; i++) {
        if (Entries[i].Tick == tick) {
            Entries[i].Mode = func_0015F828();
            Entries[i].Unknown00 = a;
            Entries[i].Unknown04 = b;
            Entries[i].Unknown08 = c;
            Entries[i].Unknown0C = d;
            Entries[i].Rider = rider;
            seek(tick);
            return 0;
        }
    }
    if (Count < 0x80) {
        for (int i = Count - 1; i >= 0; i--) {
            if (Entries[i].Tick < tick) {
                for (int j = Count - 1; j > i; j--) {
                    Entries[j + 1] = Entries[j];
                }
                i++;
                Entries[i].Mode = func_0015F828();
                Entries[i].Unknown00 = a;
                Entries[i].Unknown04 = b;
                Entries[i].Unknown08 = c;
                Entries[i].Unknown0C = d;
                Entries[i].Rider = rider;
                Entries[i].Tick = tick;
                Count++;
                seek(tick);
                return 1;
            }
        }
        Entries[Count].Mode = func_0015F828();
        Entries[Count].Unknown00 = a;
        Entries[Count].Unknown04 = b;
        Entries[Count].Unknown08 = c;
        Entries[Count].Unknown0C = d;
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
    float a, b, c, d;
    int rider;
    getReplayCamera(&a, &b, &c, &d, &rider);
    if (gGameData.Unknown076C) {
        for (int i = Count - 1; i >= 0; i--) {
            if (!(tick < Entries[i].Tick)) {
                Entries[i].Mode = func_0015F828();
                Entries[i].Unknown00 = a;
                Entries[i].Unknown04 = b;
                Entries[i].Unknown08 = c;
                Entries[i].Unknown0C = d;
                Entries[i].Rider = rider;
                break;
            }
        }
    } else {
        Default.Mode = func_0015F828();
        Default.Unknown00 = a;
        Default.Unknown04 = b;
        Default.Unknown08 = c;
        Default.Unknown0C = d;
        Default.Rider = rider;
    }
}
#endif

INCLUDE_ASM("replay/replay", hasRoom__12cCameraTrack);
#ifdef SKIP_ASM
// Whether there is room for another entry.
int cCameraTrack::hasRoom()
{
    if (gGameData.Unknown076C) {
        return Count < 0x80;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", removeCut__12cCameraTrackUi);
#ifdef SKIP_ASM
// Removes the first entry at the tick or after it, except entry 0.
int cCameraTrack::removeCut(unsigned int tick)
{
    if (gGameData.Unknown076C) {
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
    if (gGameData.Unknown076C) {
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
// 90.7%: checked against the assembly; registers, and one unused constant in a delay slot
// Moves to the next entry once its tick is reached.
int cCameraTrack::advance(unsigned int tick)
{
    if (gGameData.Unknown076C) {
        if (Count <= 0 || Current + 1 >= Count) {
            return 0;
        }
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
unsigned int cCameraTrack::getTick(int index)
{
    ASSERT(index >= 0 && index < Count);
    if (gGameData.Unknown076C) {
        return Entries[index].Tick;
    }
    return 0;
}
#endif

INCLUDE_ASM("replay/replay", applyCamera__12cCameraTrack);
#ifdef SKIP_ASM
// 99.3%: a register
// Gives the current entry's settings to the replay camera.
void cCameraTrack::applyCamera()
{
    tUnknown194D18Entry* entry = &Default;
    if (gGameData.Unknown076C) {
        entry = &Entries[Current];
    }
    setReplayCameraMode(entry->Mode);
    if (entry->Mode == 8) {
        setReplayCamera(entry->Unknown00, entry->Unknown04, entry->Unknown08, entry->Unknown0C, entry->Rider, 1);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0019A3C0__18cHighlightPlaylist);
#ifdef SKIP_ASM
cHighlight* cHighlightPlaylist::func_0019A3C0()
{
    ASSERT(Slots[Current]->Frame);
    return Slots[Current];
}
#endif

INCLUDE_ASM("replay/replay", getStartTick__18cHighlightPlaylist);
#ifdef SKIP_ASM
// 85.0%: checked against the assembly; registers only
// The tick the current slot's frame starts at.
unsigned int cHighlightPlaylist::getStartTick()
{
    cHighlight* slot = Slots[Current];
    return slot->Frame->FrameStartTick;
}
#endif

INCLUDE_ASM("replay/replay", getEndTick__18cHighlightPlaylist);
#ifdef SKIP_ASM
// 86.3%: checked against the assembly; registers only
// The tick the current slot ends at.
unsigned int cHighlightPlaylist::getEndTick()
{
    cHighlight* slot = Slots[Current];
    return slot->Frame->FrameStartTick + slot->Unknown04;
}
#endif

INCLUDE_ASM("replay/replay", next__18cHighlightPlaylist);
#ifdef SKIP_ASM
// 68.12%: the two returns are laid out the other way round
int cHighlightPlaylist::next()
{
    ASSERT(Slots[Current]->Frame);
    if (Current >= Count - 1) {
        return 0;
    }
    Current++;
    return 1;
}
#endif

INCLUDE_ASM("replay/replay", seekNext__18cHighlightPlaylistUi);
#ifdef SKIP_ASM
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
cReplayFrame* cHighlightPlaylist::getCurrentFrame()
{
    cHighlight* slot = Slots[Current];
    ASSERT(slot != 0);
    return slot->Frame;
}
#endif

INCLUDE_ASM("replay/replay", func_0019A558__18cHighlightPlaylistP10cHighlight);
#ifdef SKIP_ASM
void cHighlightPlaylist::func_0019A558(cHighlight* slot)
{
    if (Count < 16) {
        Slots[Count++] = slot;
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0019A580__18cHighlightPlaylisti);
#ifdef SKIP_ASM
// Makes a slot the current one.
void cHighlightPlaylist::func_0019A580(int index)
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

INCLUDE_ASM("replay/replay", func_0019A688__18cHighlightPlaylist);
#ifdef SKIP_ASM
void cHighlightPlaylist::func_0019A688()
{
    Count = 0;
    Current = 0;
    MEM_fill(Slots, 0, sizeof(Slots));
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6A8__15cReplaySaveInfo);
#ifdef SKIP_ASM
void cReplaySaveInfo::func_0019A6A8()
{
    MEM_fill(this, 0, 0x250);
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6B8__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0019A6B8()
{
    func_00197388();
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6C0__14cBxReplayFrame);
#ifdef SKIP_ASM
// The file's copies of three inline functions of the frame's header.
void cBxReplayFrame::func_0019A6C0()
{
    func_001973A0();
}
#endif

INCLUDE_ASM("replay/replay", _$_10cHighlight);
#ifdef SKIP_ASM
cHighlight::~cHighlight()
{
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6E8__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0019A6E8()
{
    func_00197218();
}
#endif

INCLUDE_ASM("replay/replay", func_0019A6F0__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_0019A6F0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("replay/replay", func_0019A758__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_0019A758(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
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

