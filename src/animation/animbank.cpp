// Descriptive file name (the real one isn't known): the animation playback classes and the anim bank loading.
#include "common.h"
#include "ai/boarderanim.h"
#ifdef SKIP_ASM
#pragma implementation "animbank.h"
#include "animation/animbank.h"
#include "bxassert.h"
#include "memfill.h"
#include "realmem.h"
#include "ui/overlaycolours.h"

cAnimBankMan gAnimBankMan;

#include "bx/bxobjnode.h"
#include "main/gametable.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "sound/bxaudio.h"
#include "ai/ai.h"
#include "ai/ridersequenceinfo.h"
#include "ai/boarder.h"

extern "C" void collectClipEvents(tSequenceEvents* flags, tSequenceAnim* clip, float from, float to);

class cBxReplayFrame;

extern "C" void freeClipTree(tSequenceAnim* self);
// The vtables by their addresses: the compiler's own names for them can't be declared.
extern int kSkelSequenceVtable[] asm("_vt$13cSkelSequence"), kBoarderSequenceVtable[] asm("_vt$16cBoarderSequence");
extern char kSkelSequenceListVtable[] asm("_vt$17cSkelSequenceList");
#endif

INCLUDE_ASM("animation/animbank", collectClipEvents);
#ifdef SKIP_ASM
// Marks the events of the clip's header that lie before the end of the step just taken (Set[1]) and, of those, the
// ones that the step passed (Set[0]).
#define CLIP_EVENT(n)                                                                                              \
    if (static_cast<float>(clip->Frames->EventFrames[n]) < high) {                                                \
        flags->Set[1].Bit##n = 1;                                                                                  \
        if (low <= static_cast<float>(clip->Frames->EventFrames[n])) {                                            \
            flags->Set[0].Bit##n = 1;                                                                              \
        }                                                                                                          \
    }
extern "C" void collectClipEvents(tSequenceEvents* flags, tSequenceAnim* clip, float from, float to)
{
    float low;
    float high;
    if (from < to) {
        low = from;
        high = to;
    } else {
        low = to;
        high = from;
    }
    CLIP_EVENT(0);
    CLIP_EVENT(1);
    CLIP_EVENT(2);
    CLIP_EVENT(3);
    CLIP_EVENT(4);
    CLIP_EVENT(5);
    CLIP_EVENT(6);
    CLIP_EVENT(7);
    CLIP_EVENT(8);
    CLIP_EVENT(9);
    CLIP_EVENT(10);
    CLIP_EVENT(11);
    CLIP_EVENT(12);
    CLIP_EVENT(13);
    CLIP_EVENT(14);
}
#endif

INCLUDE_ASM("animation/animbank", create__9cAnimPool);
#ifdef SKIP_ASM
// Makes the objects and the stack that says which are free: all of them.
void cAnimPool::create()
{
    ASSERT(Items == 0);
    init();
    Items = new ("MemPool", 0) void*[kAnimPoolSize];
    Top = Items + (kAnimPoolSize - 1);
    for (int i = 0; i < kAnimPoolSize; i++) {
        Items[i] = getItem(i);
    }
}
#endif

INCLUDE_ASM("animation/animbank", destroy__9cAnimPool);
#ifdef SKIP_ASM
// Frees both.
void cAnimPool::destroy()
{
    purge();
    if (Items != 0) {
        delete[] Items;
        Items = 0;
    }
    Top = 0;
}
#endif

INCLUDE_ASM("animation/animbank", pop__9cAnimPool);
#ifdef SKIP_ASM
// Takes a free object, as good as new.
void* cAnimPool::pop()
{
    ASSERT(Items);
    ASSERT(Top >= Items);
    void* item = *Top;
    reset(item);
    Top--;
    return item;
}
#endif

INCLUDE_ASM("animation/animbank", push__9cAnimPoolPv);
#ifdef SKIP_ASM
// Gives an object back.
void cAnimPool::push(void* item)
{
    if (item != 0) {
        *++Top = item;
    }
}
#endif

INCLUDE_ASM("animation/animbank", allocClipNode__9cAnimPool);
#ifdef SKIP_ASM
// The same as pop; for the pool of clips.
void* cAnimPool::allocClipNode()
{
    return pop();
}
#endif

INCLUDE_ASM("animation/animbank", freeClipNode__9cAnimPoolPv);
#ifdef SKIP_ASM
// The same as push; for the pool of clips.
void cAnimPool::freeClipNode(void* item)
{
    push(item);
}
#endif

INCLUDE_ASM("animation/animbank", init__17cSequenceAnimPool);
#ifdef SKIP_ASM
// Makes the pool's 150 clips.
void cSequenceAnimPool::init()
{
    ASSERT(Objects == 0);
    Objects = new ("SkAnmPool", 0) tSequenceAnim[kAnimPoolSize];
}
#endif

INCLUDE_ASM("animation/animbank", purge__17cSequenceAnimPool);
#ifdef SKIP_ASM
// Frees them.
void cSequenceAnimPool::purge()
{
    if (Objects != 0) {
        delete[] Objects;
        Objects = 0;
    }
}
#endif

INCLUDE_ASM("animation/animbank", getItem__17cSequenceAnimPooli);
#ifdef SKIP_ASM
// One of them.
void* cSequenceAnimPool::getItem(int index)
{
    ASSERT(index < kAnimPoolSize);
    return &Objects[index];
}
#endif

INCLUDE_ASM("animation/animbank", reset__17cSequenceAnimPoolPv);
#ifdef SKIP_ASM
// Clears one.
void cSequenceAnimPool::reset(void* item)
{
    MEM_fill(item, 0, sizeof(tSequenceAnim));
}
#endif

INCLUDE_ASM("animation/animbank", allocStateNode__9cAnimPool);
#ifdef SKIP_ASM
// The same as pop; for the pool of sequences.
void* cAnimPool::allocStateNode()
{
    return pop();
}
#endif

INCLUDE_ASM("animation/animbank", freeStateNode__9cAnimPoolPv);
#ifdef SKIP_ASM
// The same as push; for the pool of sequences.
void cAnimPool::freeStateNode(void* item)
{
    push(item);
}
#endif

INCLUDE_ASM("animation/animbank", init__20cBoarderSequencePool);
#ifdef SKIP_ASM
// Makes the pool's 150 sequences.
void cBoarderSequencePool::init()
{
    ASSERT(!Objects);
    Objects = new ("BdrSeqPool", 0) cBoarderSequence[kAnimPoolSize];
}
#endif

INCLUDE_ASM("animation/animbank", purge__20cBoarderSequencePool);
#ifdef SKIP_ASM
// Frees the sequences.
void cBoarderSequencePool::purge()
{
    if (Objects != 0) {
        delete[] Objects;
        Objects = 0;
    }
}
#endif

INCLUDE_ASM("animation/animbank", getItem__20cBoarderSequencePooli);
#ifdef SKIP_ASM
// One of them.
void* cBoarderSequencePool::getItem(int index)
{
    ASSERT(index < kAnimPoolSize);
    return Objects + index;
}
#endif

INCLUDE_ASM("animation/animbank", reset__20cBoarderSequencePoolPv);
#ifdef SKIP_ASM
// Clears one.
void cBoarderSequencePool::reset(void* item)
{
    static_cast<cBoarderSequence*>(item)->reset();
}
#endif

INCLUDE_ASM("animation/animbank", getClipData__14tAnimBankEntryi);
#ifdef SKIP_ASM
// The data of the clip after the given one: that of its first child.
char* tAnimBankEntry::getClipData(int index)
{
    return Data + Clips[index + 1].DataOffset;
}
#endif

INCLUDE_ASM("animation/animbank", initClip__14tAnimBankEntryiP13tSequenceAnim);
#ifdef SKIP_ASM
// Points a clip in use at its frames in the bank.
void tAnimBankEntry::initClip(int index, tSequenceAnim* state)
{
    tSequenceFrames* clip = &Clips[index];
    char* data = 0;
    ASSERT((clip->Children) < 10);
    if (clip->FrameSize != 0) {
        data = Data + clip->DataOffset;
    }
    state->Frames = clip;
    state->Data = data;
}
#endif

INCLUDE_ASM("animation/animbank", load__14tAnimBankEntryPCci);
#ifdef SKIP_ASM
// Loads the bank's file, if it isn't loaded.
void tAnimBankEntry::load(const char* name, int flags)
{
    if (File == 0) {
        setFile(static_cast<tAnimFileHeader*>(FILE_loadpack(name, flags)));
    }
}
#endif

INCLUDE_ASM("animation/animbank", setFile__14tAnimBankEntryP15tAnimFileHeader);
#ifdef SKIP_ASM
// Finds the parts of the bank's file.
void tAnimBankEntry::setFile(tAnimFileHeader* file)
{
    ASSERT(File == 0);
    File = file;
    ASSERT(File->Type == 9);
    Clips = reinterpret_cast<tSequenceFrames*>(reinterpret_cast<char*>(file) + file->ClipOffset);
    Data = reinterpret_cast<char*>(file) + file->DataOffset;
}
#endif

INCLUDE_ASM("animation/animbank", unload__14tAnimBankEntry);
#ifdef SKIP_ASM
// Frees the bank's file.
void tAnimBankEntry::unload()
{
    if (File != 0) {
        REAL__MEM_free(File);
    }
    File = 0;
    Clips = 0;
    Data = 0;
    Handle = -1;
}
#endif

INCLUDE_ASM("animation/animbank", finishStreaming__14tAnimBankEntryP13cAsyncBigFile);
#ifdef SKIP_ASM
// Takes the bank's file if it has been read; whether the bank is there.
int tAnimBankEntry::finishStreaming(cAsyncBigFile* archive)
{
    if (File != 0) {
        return 1;
    }
    ASSERT(Handle >= 0);
    if (archive->isLoaded(Handle)) {
        setFile(reinterpret_cast<tAnimFileHeader*>(archive->takeFile(Handle, 0, "AsyncAnimData")));
        archive->releaseFile(Handle);
        Handle = -1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/animbank", stream__14tAnimBankEntryP13cAsyncBigFilePCci);
#ifdef SKIP_ASM
// Asks for the bank's file.
void tAnimBankEntry::stream(cAsyncBigFile* archive, const char* name, int priority)
{
    ASSERT(Handle < 0);
    Handle = archive->requestFile(name, priority, 0, 0);
}
#endif

INCLUDE_ASM("animation/animbank", __12cAnimBankMan);
#ifdef SKIP_ASM
// No bank is loaded.
cAnimBankMan::cAnimBankMan() : State(kAnimBanks_None)
{
    MEM_fill(Pending, 0, sizeof(Pending));
}
#endif

INCLUDE_ASM("animation/animbank", createClipNode__12cAnimBankManii);
#ifdef SKIP_ASM
// Makes a clip of a bank ready to play, with its clips for the parts of the model.
tSequenceAnim* cAnimBankMan::createClipNode(int bank, int clip)
{
    ASSERT(static_cast<unsigned int>(bank) < kNumAnimBanks);
    ASSERT(clip >= 0 && clip < (Entries + bank)->File->ClipCount);
    int i = 0;
    tSequenceAnim* state = static_cast<tSequenceAnim*>(AnimPool.allocClipNode());
    (bank + Entries)->initClip(clip, state);
    state->Index = clip;
    state->Bank = bank;
    short children = state->Frames->Children;
    for (; i < children; i++) {
        tSequenceAnim* child = static_cast<tSequenceAnim*>(AnimPool.allocClipNode());
        (bank + Entries)->initClip(clip + i + 1, child);
        child->Index = clip + i + 1;
        child->Bank = bank;
        state->setChild(i, child);
    }
    return state;
}
#endif

INCLUDE_ASM("animation/animbank", loadBank__12cAnimBankMani);
#ifdef SKIP_ASM
// Loads a bank and waits for it.
void cAnimBankMan::loadBank(int index)
{
    Entries[index].load(kAnimationFiles[index], 0);
}
#endif

INCLUDE_ASM("animation/animbank", streamBank__12cAnimBankMani);
#ifdef SKIP_ASM
// Asks for a bank, unless it is there or was asked for already.
void cAnimBankMan::streamBank(int index)
{
    if (Pending[index] == 0 && (index + Entries)->File == 0) {
        (index + Entries)->stream(&Archive, kAnimationFiles[index], 0x10);
        Pending[index] = 1;
    }
}
#endif

INCLUDE_ASM("animation/animbank", unloadBanks__12cAnimBankMani);
#ifdef SKIP_ASM
// Frees every bank and closes the archive.
void cAnimBankMan::unloadBanks(int unused)
{
    for (int i = 0; i < kNumAnimBanks; i++) {
        Entries[i].unload();
        Pending[i] = 0;
    }
    State = kAnimBanks_None;
    cAsyncBigFile* archive = &Archive;
    if (archive->IsOpen != 0) {
        archive->cAsyncBigFile::close();
    }
}
#endif

INCLUDE_ASM("animation/animbank", createPools__12cAnimBankMan);
#ifdef SKIP_ASM
// Makes the two pools.
void cAnimBankMan::createPools()
{
    AnimPool.create();
    Sequences.create();
}
#endif

INCLUDE_ASM("animation/animbank", destroyPools__12cAnimBankMan);
#ifdef SKIP_ASM
// Frees them.
void cAnimBankMan::destroyPools()
{
    AnimPool.destroy();
    Sequences.destroy();
}
#endif

INCLUDE_ASM("animation/animbank", updateStreaming__12cAnimBankMan);
#ifdef SKIP_ASM
// Takes the banks that have been read; whether all are there. The archive is closed after the last one.
int cAnimBankMan::updateStreaming()
{
    int done = 1;
    if (State & kAnimBanks_Streaming) {
        for (int i = 0; i < kNumAnimBanks; i++) {
            if (Pending[i] != 0) {
                if (Entries[i].finishStreaming(&Archive)) {
                    Pending[i] = 0;
                } else {
                    done = 0;
                }
            }
        }
        if (done) {
            Archive.close();
            State &= ~kAnimBanks_Streaming;
        }
    }
    return done;
}
#endif

INCLUDE_ASM("animation/animbank", func_00146D08__12cAnimBankMan);
#ifdef SKIP_ASM
// Empty; bx/appman calls it after making the pools.
void cAnimBankMan::func_00146D08()
{
}
#endif

INCLUDE_ASM("animation/animbank", streamFrontEndBanks__12cAnimBankMan);
#ifdef SKIP_ASM
// Asks for the riders' animations in the menus.
void cAnimBankMan::streamFrontEndBanks()
{
    ASSERT(State != 1);
    if (State == kAnimBanks_FrontEnd) {
        return;
    }
    gAnimBankMan.unloadBanks(0);
    State = kAnimBanks_FrontEnd;
    Archive.openAsync("data/char/anm.big", 0x10);
    State |= kAnimBanks_Streaming;
    streamBank(kAnimBank_ElFE);
    streamBank(kAnimBank_HrFE);
    streamBank(kAnimBank_JgFE);
    streamBank(kAnimBank_JpFE);
    streamBank(kAnimBank_KrFE);
    streamBank(kAnimBank_MbFE);
    streamBank(kAnimBank_McFE);
    streamBank(kAnimBank_ZFE);
}
#endif

INCLUDE_ASM("animation/animbank", streamRaceBanks__12cAnimBankMan);
#ifdef SKIP_ASM
// Asks for the animations of a race.
void cAnimBankMan::streamRaceBanks()
{
    ASSERT(State != 1);
    if (State == kAnimBanks_Race) {
        return;
    }
    unloadBanks(0);
    State = kAnimBanks_Race;
    Archive.openAsync("data/char/anm.big", 0x10);
    State |= kAnimBanks_Streaming;
    streamBank(kAnimBank_Common);
    streamBank(kAnimBank_GenericFL);
    streamBank(kAnimBank_El2);
    streamBank(kAnimBank_Kr2);
    streamBank(kAnimBank_Z2);
    streamBank(kAnimBank_BX);
    streamBank(kAnimBank_EX);
    streamBank(kAnimBank_FR);
}
#endif

INCLUDE_ASM("animation/animbank", streamLessonBanks__12cAnimBankMan);
#ifdef SKIP_ASM
// Asks for the animations of a lesson: a race's, and those of warming up.
void cAnimBankMan::streamLessonBanks()
{
    ASSERT(State != 1);
    if (State == kAnimBanks_Lesson) {
        return;
    }
    unloadBanks(0);
    State = kAnimBanks_Lesson;
    Archive.openAsync("data/char/anm.big", 0x10);
    State |= kAnimBanks_Streaming;
    streamBank(kAnimBank_Common);
    streamBank(kAnimBank_GenericFL);
    streamBank(kAnimBank_El2);
    streamBank(kAnimBank_Kr2);
    streamBank(kAnimBank_Z2);
    streamBank(kAnimBank_BX);
    streamBank(kAnimBank_EX);
    streamBank(kAnimBank_FR);
    streamBank(kAnimBank_WarmUp);
}
#endif

INCLUDE_ASM("animation/animbank", loadLessonBanks__12cAnimBankMan);
#ifdef SKIP_ASM
// Loads the same banks and waits for them.
void cAnimBankMan::loadLessonBanks()
{
    ASSERT(State != 1);
    if (State == kAnimBanks_Lesson) {
        return;
    }
    unloadBanks(0);
    State = kAnimBanks_Lesson;
    Archive.openAsync("data/char/anm.big", 0x10);
    loadBank(kAnimBank_Common);
    loadBank(kAnimBank_GenericFL);
    loadBank(kAnimBank_El2);
    loadBank(kAnimBank_Kr2);
    loadBank(kAnimBank_Z2);
    loadBank(kAnimBank_BX);
    loadBank(kAnimBank_EX);
    loadBank(kAnimBank_FR);
    loadBank(kAnimBank_WarmUp);
}
#endif

INCLUDE_ASM("animation/animbank", loadRaceBanks__12cAnimBankMan);
#ifdef SKIP_ASM
// Loads the animations of a race and waits for them.
void cAnimBankMan::loadRaceBanks()
{
    if (State == kAnimBanks_Race) {
        return;
    }
    unloadBanks(0);
    State = kAnimBanks_Race;
    loadBank(kAnimBank_Common);
    loadBank(kAnimBank_GenericFL);
    loadBank(kAnimBank_El2);
    loadBank(kAnimBank_Kr2);
    loadBank(kAnimBank_Z2);
    loadBank(kAnimBank_BX);
    loadBank(kAnimBank_EX);
    loadBank(kAnimBank_FR);
}
#endif

INCLUDE_ASM("animation/animbank", loadStartGateBanks__FPvi);
#ifdef SKIP_ASM
// The animations of the start gate, for the riders of the race: loads them (full), or only asks for them.
void loadStartGateBanks(void* self, int full)
{
    cAnimBankMan* anims = static_cast<cAnimBankMan*>(self);
    ASSERT(anims->State != 1);
    if (anims->State == kAnimBanks_StartGate) {
        return;
    }
    anims->unloadBanks(0);
    anims->State = kAnimBanks_StartGate;
    anims->Archive.openAsync("data/char/anm.big", 0x10);
    if (!full) {
        anims->State |= kAnimBanks_Streaming;
        anims->streamBank(kAnimBank_Common);
    } else {
        anims->loadBank(kAnimBank_Common);
    }
    if (full) {
        anims->loadBank(kAnimBank_GenericSG);
    } else {
        anims->streamBank(kAnimBank_GenericSG);
    }
    int mask = 0;
    tRaceRoster* roster = gGameData.getRoster();
    for (int i = 0; i < roster->NumPlayers; i++) {
        if (roster->Players[i].Rider < 0) {
            continue;
        }
        int character = roster->Players[i].RiderRecord;
        if ((mask >> character & 1) != 0) {
            continue;
        }
        mask |= 1 << character;
        if (full) {
            if (character == 0) {
                anims->loadBank(kAnimBank_HrSG);
            } else if (character == 1) {
                anims->loadBank(kAnimBank_KrSG);
            } else if (character == 2) {
                anims->loadBank(kAnimBank_JgSG);
            } else if (character == 3) {
                anims->loadBank(kAnimBank_McSG);
            } else if (character == 4) {
                anims->loadBank(kAnimBank_MbSG);
            } else if (character == 5) {
                anims->loadBank(kAnimBank_ZSG);
            } else if (character == 6) {
                anims->loadBank(kAnimBank_JpSG);
            } else if (character == 7) {
                anims->loadBank(kAnimBank_ElSG);
            }
        } else {
            if (character == 0) {
                anims->streamBank(kAnimBank_HrSG);
            } else if (character == 1) {
                anims->streamBank(kAnimBank_KrSG);
            } else if (character == 2) {
                anims->streamBank(kAnimBank_JgSG);
            } else if (character == 3) {
                anims->streamBank(kAnimBank_McSG);
            } else if (character == 4) {
                anims->streamBank(kAnimBank_MbSG);
            } else if (character == 5) {
                anims->streamBank(kAnimBank_ZSG);
            } else if (character == 6) {
                anims->streamBank(kAnimBank_JpSG);
            } else if (character == 7) {
                anims->streamBank(kAnimBank_ElSG);
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/animbank", streamStartGateBanks__FPv);
#ifdef SKIP_ASM
// Asks for the animations of the start gate.
void streamStartGateBanks(void* self)
{
    loadStartGateBanks(self, 0);
}
#endif

INCLUDE_ASM("animation/animbank", streamFinishBanks);
#ifdef SKIP_ASM
// Asks for the animations of the finish line, for the riders of the race.
extern "C" void streamFinishBanks(cAnimBankMan* anims)
{
    ASSERT(anims->State != 1);
    if (anims->State == kAnimBanks_Finish) {
        return;
    }
    anims->unloadBanks(0);
    anims->State = kAnimBanks_Finish;
    anims->Archive.openAsync("data/char/anm.big", 0x10);
    anims->State |= kAnimBanks_Streaming;
    int mask = 0;
    tRaceRoster* roster = gGameData.getRoster();
    for (int i = 0; i < roster->NumPlayers; i++) {
        if (roster->Players[i].Rider < 0) {
            continue;
        }
        int character = gGameData.getRiderId(roster->Players[i].Rider);
        if ((mask >> character & 1) != 0) {
            continue;
        }
        mask |= 1 << character;
        if (character == 0) {
            anims->streamBank(kAnimBank_HrFL);
        } else if (character == 1) {
            anims->streamBank(kAnimBank_KrFL);
        } else if (character == 2) {
            anims->streamBank(kAnimBank_JgFL);
        } else if (character == 3) {
            anims->streamBank(kAnimBank_McFL);
        } else if (character == 4) {
            anims->streamBank(kAnimBank_MbFL);
        } else if (character == 5) {
            anims->streamBank(kAnimBank_ZFL);
        } else if (character == 6) {
            anims->streamBank(kAnimBank_JpFL);
        } else if (character == 7) {
            anims->streamBank(kAnimBank_ElFL);
        }
    }
}
#endif

INCLUDE_ASM("animation/animbank", __13tSequenceAnim);
#ifdef SKIP_ASM
// A clip without frames.
tSequenceAnim::tSequenceAnim()
{
    Data = 0;
    Frames = 0;
    Bank = 0;
    Index = 0;
    MEM_fill(Child, 0, sizeof(Child));
}
#endif

INCLUDE_ASM("animation/animbank", setChild__13tSequenceAnimiP13tSequenceAnim);
#ifdef SKIP_ASM
// Sets one of its clips for the parts of the model.
void tSequenceAnim::setChild(int index, tSequenceAnim* child)
{
    ASSERT(index < 8);
    Child[index] = child;
}
#endif

INCLUDE_ASM("animation/animbank", sampleClipFrame);
#ifdef SKIP_ASM
// Descriptive name.
static inline void copyVector(t3Vector* to, const t3Vector* from)
{
    to->Vector.X = from->Vector.X;
    to->Vector.Y = from->Vector.Y;
    to->Vector.Z = from->Vector.Z;
}

// Finds a clip's pose at a time: the root's position, the joints' angles and, if it has them, the joints' offsets. It
// is blended from the frames before and after, but not in a clip with offsets.
extern "C" void sampleClipFrame(tSequenceAnim* state, float time, char** positionOut, char** anglesOut,
                                char** offsetsOut)
{
    ASSERT(state);
    ASSERT(state->Data);
    ASSERT(positionOut && anglesOut && offsetsOut);
    int frame = static_cast<int>(time);
    char* data = state->Data;
    *positionOut = data + state->Frames->FrameSize * frame;
    char* root = *positionOut + 0xC;
    if (state->Frames->HasOffsets) {
        *offsetsOut = root;
        root += (state->Frames->JointCount) * 12;
    } else {
        *offsetsOut = 0;
    }
    *anglesOut = root;
    if (time != static_cast<float>(frame) && !state->Frames->HasOffsets) {
        int count = state->Frames->JointCount;
        char* next = data + state->Frames->FrameSize * (frame + 1);
        float t = time - static_cast<float>(frame);
        MEM_copy(state->BlendedJoints, root, count * 6);
        blendAngleList(reinterpret_cast<tAngleSet*>(state->BlendedJoints), reinterpret_cast<tAngleSet*>(next + 0xC),
                       state->Frames->JointCount, t);
        t3Vector* from = reinterpret_cast<t3Vector*>(*positionOut);
        t3Vector* to = reinterpret_cast<t3Vector*>(next);
        t3Vector position = (*to - *from) * t + *from;
        copyVector(reinterpret_cast<t3Vector*>(state->BlendedPosition), &position);
        *anglesOut = state->BlendedJoints;
        *positionOut = state->BlendedPosition;
    }
}
#endif

INCLUDE_ASM("animation/animbank", freeClipTree);
#ifdef SKIP_ASM
// Frees a clip and, first, its clips for the parts of the model.
extern "C" void freeClipTree(tSequenceAnim* self)
{
    if (self->Frames) {
        for (unsigned int i = 0; i < self->Frames->Children; i++) {
            if (self->Child[i]) {
                freeClipTree(self->Child[i]);
            }
        }
    }
    gAnimBankMan.freeClip(self);
}
#endif

INCLUDE_ASM("animation/animbank", setStateClip);
#ifdef SKIP_ASM
// Gives a layer another of the player's clips, the one for the rider's board.
extern "C" void setStateClip(cBoarderSequence* state, int layer, int clip)
{
    char name[16]; // not used: retail's stack frame has room for it
    const tClipCode* code = &reinterpret_cast<const tClipCode*>(kPlayerClipCodes[clip])[state->getBoarder()->BoardKind];
    if (!(*code == state->LayerCodes[layer])) {
        state->LayerCodes[layer] = *code;
        if (state->Anims[layer] != 0) {
            freeClipTree(state->Anims[layer]);
        }
        state->Anims[layer] = gAnimBankMan.createClipNode(code->bank(), code->clip());
        if (layer == 0) {
            state->HoldFrame = state->Anims[0]->Frames->Count;
        }
    }
}
#endif

INCLUDE_ASM("animation/animbank", fadeOut__16cBoarderSequencei);
#ifdef SKIP_ASM
// Fades the sequence out in a number of frames (30 a second), with the clip held at its end.
void cBoarderSequence::fadeOut(int frames)
{
    float speed = FrameRateFactor;
    float rate;
    if (speed < 0.0f) {
        rate = -speed;
        HoldFrame = 0;
    } else {
        holdLastFrame();
        rate = speed;
    }
    FadeSpeed = rate * -30.0f / static_cast<float>(frames * 60);
}
#endif

INCLUDE_ASM("animation/animbank", fadeInClipState);
#ifdef SKIP_ASM
// Fades a sequence in; one with a solo part is there at the latest when one of its clips ends.
extern "C" void fadeInClipState(cBoarderSequence* state, int frames)
{
    if (state->HasUpdateRule == 0) {
        tSequenceFrames* clip = state->Anims[0]->Frames;
        if (clip->EventFrames[kClipEvent_SoloStart] != 0 && clip->EventFrames[kClipEvent_SoloEnd] != 0) {
            for (int i = 0; i < state->Count; i++) {
                int left = static_cast<int>(
                    static_cast<float>(static_cast<int>(state->Anims[i]->Frames->Count) - 1)
                    - state->Frames[i]);
                frames = frames < left ? frames : left;
            }
        }
    }
    float speed = state->FrameRateFactor < 0.0f ? -state->FrameRateFactor : state->FrameRateFactor;
    state->FadeSpeed = (1.0f - state->Weight) * (speed * 30.0f / static_cast<float>(frames * 60));
}
#endif

INCLUDE_ASM("animation/animbank", getClipStateFramesLeft);
#ifdef SKIP_ASM
// How many frames there are to fade the sequence out: at most 3, or -1 while it can't be.
static inline int frameCount(const tSequenceFrames* clip) { return clip->Count; }
extern "C" int getClipStateFramesLeft(cBoarderSequence* state)
{
    if (state->HasUpdateRule != 0) {
        return 3;
    }
    int limit = 1000;
    int left = 1000;
    for (int i = 0; i < state->Count; i++) {
        tSequenceFrames* clip = state->Anims[i]->Frames;
        int frame = static_cast<int>(state->Frames[i]);
        int start = clip->EventFrames[kClipEvent_SoloStart];
        int end = clip->EventFrames[kClipEvent_SoloEnd];
        left = left < frameCount(clip) - frame ? left : frameCount(clip) - frame;
        if (start == 0) {
            if (end == 0) {
                return 3;
            }
        }
        if (frame >= start && frame <= end) {
            return -1;
        }
    }
    return limit != 1000 ? limit : left < 4 ? left : 3;
}
#endif

INCLUDE_ASM("animation/animbank", getFadeOutFrames);
#ifdef SKIP_ASM
// The same, but the sequence can't be faded out before its solo part either.
extern "C" int getFadeOutFrames(cBoarderSequence* state)
{
    if (state->HasUpdateRule != 0) {
        return 3;
    }
    int limit = 1000;
    int left = 1000;
    for (int i = 0; i < state->Count; i++) {
        tSequenceFrames* clip = state->Anims[i]->Frames;
        int frame = static_cast<int>(state->Frames[i]);
        int start = clip->EventFrames[kClipEvent_SoloStart];
        int end = clip->EventFrames[kClipEvent_SoloEnd];
        left = left < frameCount(clip) - frame ? left : frameCount(clip) - frame;
        if (start == 0) {
            if (end == 0) {
                continue;
            }
        }
        if (frame <= end) {
            return -1;
        }
    }
    return limit != 1000 ? limit : left < 4 ? left : 3;
}
#endif

INCLUDE_ASM("animation/animbank", holdLastFrame__16cBoarderSequence);
#ifdef SKIP_ASM
// The sequence stops at its clip's last frame.
void cBoarderSequence::holdLastFrame()
{
    HoldFrame = static_cast<int>(Anims[0]->Frames->Count) - 1;
}
#endif

INCLUDE_ASM("animation/animbank", getClipStateProgress__FP16cBoarderSequence);
#ifdef SKIP_ASM
// How much of the clip has been played, 0 to 1.
float getClipStateProgress(cBoarderSequence* state)
{
    float frame = state->Frames[0];
    float length = static_cast<float>(static_cast<int>(state->Anims[0]->Frames->Count) - 1);
    if (length == 0.0f) {
        length = 1.0f;
    }
    if (state->FrameRateFactor < 0.0f) {
        return (length - frame) / length;
    }
    return frame / length;
}
#endif

INCLUDE_ASM("animation/animbank", writeToReplayFrame__16cBoarderSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the sequence, and the number and bank of each of its clips.
void cBoarderSequence::writeToReplayFrame(cBxReplayFrame* frame)
{
    cSkelSequence::writeToReplayFrame(frame);
    cSequenceRecord* record = static_cast<cSequenceRecord*>(this);
    record->Size = sizeof(cSequenceRecord);
    record->Marker = kStateMarker_BoarderSequence;
    frame->write(reinterpret_cast<const char*>(record), sizeof(cSequenceRecord));
    for (int i = 0; i < Count; i++) {
        frame->write(reinterpret_cast<const char*>(Anims[i]), 4);
        frame->write(reinterpret_cast<const char*>(Anims[i]) + 4, 4);
    }
}
#endif

INCLUDE_ASM("animation/animbank", readFromReplayFrame__16cBoarderSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads them back, and makes the clips again.
void cBoarderSequence::readFromReplayFrame(cBxReplayFrame* frame)
{
    for (int i = 0; i < Count; i++) {
        freeClipTree(Anims[i]);
    }
    cSkelSequence::readFromReplayFrame(frame);
    cSequenceRecord* record = static_cast<cSequenceRecord*>(this);
    frame->read(reinterpret_cast<char*>(record), sizeof(cSequenceRecord));
    ASSERT(record->Size == sizeof(cSequenceRecord));
    for (int j = 0; j < Count; j++) {
        int clip;
        int bank;
        frame->read(reinterpret_cast<char*>(&clip), sizeof(clip));
        frame->read(reinterpret_cast<char*>(&bank), sizeof(bank));
        Anims[j] = gAnimBankMan.createClipNode(bank, clip);
    }
}
#endif

#ifdef SKIP_ASM
// Written out in place (an inline member reloads each word).
#define CLEAR_CLIP_EVENTS(flags) \
    (flags).Set[0].Bit14 = 0; \
    (flags).Set[1].Bit14 = 0; \
    (flags).Set[0].Bit13 = 0; \
    (flags).Set[1].Bit13 = 0; \
    (flags).Set[0].Bit12 = 0; \
    (flags).Set[1].Bit12 = 0; \
    (flags).Set[0].Bit11 = 0; \
    (flags).Set[1].Bit11 = 0; \
    (flags).Set[0].Bit10 = 0; \
    (flags).Set[1].Bit10 = 0; \
    (flags).Set[0].Bit9 = 0; \
    (flags).Set[1].Bit9 = 0; \
    (flags).Set[0].Bit8 = 0; \
    (flags).Set[1].Bit8 = 0; \
    (flags).Set[0].Bit7 = 0; \
    (flags).Set[1].Bit7 = 0; \
    (flags).Set[0].Bit6 = 0; \
    (flags).Set[1].Bit6 = 0; \
    (flags).Set[0].Bit5 = 0; \
    (flags).Set[1].Bit5 = 0; \
    (flags).Set[0].Bit4 = 0; \
    (flags).Set[1].Bit4 = 0; \
    (flags).Set[0].Bit3 = 0; \
    (flags).Set[1].Bit3 = 0; \
    (flags).Set[0].Bit2 = 0; \
    (flags).Set[1].Bit2 = 0; \
    (flags).Set[0].Bit1 = 0; \
    (flags).Set[1].Bit1 = 0; \
    (flags).Set[0].Bit0 = 0; \
    (flags).Set[1].Bit0 = 0;
#endif

INCLUDE_ASM("animation/animbank", reset__16cBoarderSequence);
#ifdef SKIP_ASM
// Back to an empty sequence, without clips, rules or links.
void cBoarderSequence::reset()
{
    FadeSpeed = 0.0f;
    HeadingOffset = 0.0f;
    JointCount = 0;
    Weight = 1.0f;
    FrameRateFactor = 1.0f;
    Frames[0] = Frames[1] = Frames[2] = 0.0f;
    Weights[0] = Weights[1] = Weights[2] = 1.0f;
    GraftingMask = 0xFFFFFFFF;
    IsLooping = 0;
    HoldFrame = kNoHoldFrame;
    Id = kAID_None;
    CLEAR_CLIP_EVENTS(Flags); // here, after Id, to match
    HasExpired = 0;
    IsPlaying = 0;
    HasExtras = 0;
    Previous = 0;
    Next = 0;
    HasUpdateRule = 0;
    Unknown204 = 0;
    Count = 0;
    IsFlipped = kFalse;
    HasExpireRule = 0;
    Update = 0;
    Expire = 0;
    for (int j = 0; j < 3; j++) {
        tSequenceAnim*& clip = Anims[j];
        if (clip != 0) {
            ASSERT((clip->Frames->Children) < 10);
            freeClipTree(clip);
            clip = 0;
        }
    }
    MEM_fill(LayerCodes, -1, 6);
}
#endif

INCLUDE_ASM("animation/animbank", release__16cBoarderSequence);
#ifdef SKIP_ASM
// Gives the sequence back to its pool.
void cBoarderSequence::release()
{
    reset();
    gAnimBankMan.freeState(this);
}
#endif

INCLUDE_ASM("animation/animbank", advanceClipState);
#ifdef SKIP_ASM
// Plays the clips on, and starts the sounds of the events passed. A clip that repeats starts again at its end.
extern "C" void advanceClipState(cBoarderSequence* state, float timeWarp)
{
    if (state->IsLooping != 0) {
        bool done = static_cast<float>(static_cast<int>(state->Anims[0]->Frames->Count) - 1)
                    <= state->Frames[0];
        if (done) {
            for (int i = 0; i < state->Count; i++) {
                state->Frames[i] = 0.0f;
            }
            return;
        }
    }
    CLEAR_CLIP_EVENTS(state->Flags);
    for (int i = 0; i < state->Count; i++) {
        float rate = 30.0f;
        float step = timeWarp * state->FrameRateFactor * rate / 60.0f;
        float next = state->Frames[i] + step;
        if (i == 0) {
            collectClipEvents(&state->Flags, state->Anims[0], state->Frames[0], next);
            if (state->Flags.Set[0].Bit3) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[0]);
            }
            if (state->Flags.Set[0].Bit4) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[1]);
            }
            if (state->Flags.Set[0].Bit5) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[2]);
            }
            if (state->Flags.Set[0].Bit6) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[3]);
            }
            if (state->Flags.Set[0].Bit7) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[4]);
            }
            if (state->Flags.Set[0].Bit8) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[5]);
            }
            if (state->Flags.Set[0].Bit9) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[6]);
            }
            if (state->Flags.Set[0].Bit10) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[7]);
            }
            if (state->Flags.Set[0].Bit11) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[8]);
            }
            if (state->Flags.Set[0].Bit12) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[0]->Frames->Sounds[9]);
            }
            if (state->Flags.Set[0].Bit13) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[i]->Frames->Sounds[10]);
            }
            if (state->Flags.Set[0].Bit14) {
                gpBXAudio->PlayRiderPatch(state->getBoarder(), state->Anims[i]->Frames->Sounds[11]);
            }
        }
        float old = state->Frames[i];
        state->Frames[i] = next;
        if (step > 0.0f) {
            if (static_cast<float>(state->HoldFrame) < next) {
                state->Frames[i] = static_cast<float>(state->HoldFrame);
            }
            int end = static_cast<int>(state->Anims[i]->Frames->Count) - 1;
            if (static_cast<float>(end) < state->Frames[i]) {
                if (end <= old) {
                    if (state->IsLooping == 0) {
                        state->HasExpired = 1;
                    }
                }
                state->Frames[i] = end;
            }
        } else {
            if (next < static_cast<float>(state->HoldFrame)) {
                state->Frames[i] = static_cast<float>(state->HoldFrame);
            }
            if (state->Frames[i] < 0.0f) {
                state->Frames[i] = 0.0f;
                if (state->IsLooping == 0) {
                    state->HasExpired = 1;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/animbank", getMinFramesLeft);
#ifdef SKIP_ASM
// How many frames there are to fade out all sequences, by the one that has the fewest left.
extern "C" int getMinFramesLeft(cSkelSequenceList* self)
{
    int frames = 1000;
    for (cBoarderSequence* state = self->First.Next; state != self->end(); state = state->Next) {
        ASSERT(state->IsPlaying);
        if (state->HasUpdateRule == 0 && state->Category != kAnimCategory_Extra) {
            frames = getClipStateFramesLeft(state) <= frames ? getClipStateFramesLeft(state) : frames;
        }
        if (frames < 0) {
            return -1;
        }
    }
    return frames != 1000 ? frames : 3;
}
#endif

INCLUDE_ASM("animation/animbank", fadeOutAll__17cSkelSequenceListi);
#ifdef SKIP_ASM
// Fades every sequence out.
void cSkelSequenceList::fadeOutAll(int frames)
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        state->fadeOut(frames);
    }
}
#endif

INCLUDE_ASM("animation/animbank", removeExtraClips);
#ifdef SKIP_ASM
// Takes out the sequences that lie on top of others; returns the last other one's id.
extern "C" int removeExtraClips(cSkelSequenceList* self)
{
    int clip = kAID_None;
    for (cBoarderSequence* state = self->First.Next; state != self->end();) {
        cBoarderSequence* current = state;
        ASSERT(current->IsPlaying);
        if (current->Category == kAnimCategory_Extra) {
            state = state->Next;
            self->ring()->removeNode(current->ring());
        } else {
            clip = current->Id;
            state = state->Next;
        }
    }
    return clip;
}
#endif

INCLUDE_ASM("animation/animbank", changeHeadingOffset__17cSkelSequenceListf);
#ifdef SKIP_ASM
// Turns every sequence.
void cSkelSequenceList::changeHeadingOffset(float amount)
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        state->HeadingOffset += amount;
    }
}
#endif

INCLUDE_ASM("animation/animbank", setFlipped__17cSkelSequenceListi);
#ifdef SKIP_ASM
// Mirrors every sequence, or not.
void cSkelSequenceList::setFlipped(int value)
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        state->IsFlipped = static_cast<tBool>(value);
    }
}
#endif

INCLUDE_ASM("animation/animbank", writeClipStates);
#ifdef SKIP_ASM
// Saves how many sequences there are, and each of them.
extern "C" void writeClipStates(cSkelSequenceList* self, cBxReplayFrame* frame)
{
    int count = self->getCount();
    frame->write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (cBoarderSequence* state = self->Last.Previous; state != self->rend(); state = state->Previous) {
        state->writeToReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("animation/animbank", readClipStates);
#ifdef SKIP_ASM
// Reads them back.
extern "C" void readClipStates(cSkelSequenceList* self, cBxReplayFrame* frame)
{
    int count;
    frame->read(reinterpret_cast<char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        cBoarderSequence* state = self->newSequence();
        state->readFromReplayFrame(frame);
        self->Player->setHandlers(state);
        state->Previous = self->rend();
        state->Next = self->First.Next;
        self->First.Next->Previous = state;
        self->First.Next = state;
    }
}
#endif

INCLUDE_ASM("animation/animbank", crossFadeClipState);
#ifdef SKIP_ASM
// Puts a sequence in the list: the others fade out while it fades in, or it is there at once.
extern "C" void crossFadeClipState(cSkelSequenceList* self, cBoarderSequence* state, int frames)
{
    tSequenceNode* list = self->ring();
    if (list->getCount() > 0 && frames > 0) {
        self->fadeOutAll(frames);
        fadeInClipState(state, frames);
    } else {
        state->Weight = 1.0f;
    }
    list->insertBefore(state->ring());
}
#endif

INCLUDE_ASM("animation/animbank", findState__17cSkelSequenceListi);
#ifdef SKIP_ASM
// The sequence with an id, or 0.
cBoarderSequence* cSkelSequenceList::findState(int id)
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        if (state->Id == id) {
            return state;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/animbank", getState__17cSkelSequenceListi);
#ifdef SKIP_ASM
// The same once more.
cBoarderSequence* cSkelSequenceList::getState(int id)
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        if (state->Id == id) {
            return state;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/animbank", newSequence__17cSkelSequenceList);
#ifdef SKIP_ASM
// A sequence from the player's pool.
cBoarderSequence* cSkelSequenceList::newSequence()
{
    return Player->newSequence();
}
#endif

INCLUDE_ASM("animation/animbank", clearHoldFrames__17cSkelSequenceList);
#ifdef SKIP_ASM
// Every sequence plays to its end.
void cSkelSequenceList::clearHoldFrames()
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        state->HoldFrame = kNoHoldFrame;
    }
}
#endif

INCLUDE_ASM("animation/animbank", clearHoldFramesOfType__17cSkelSequenceListi);
#ifdef SKIP_ASM
// Those of one category do.
void cSkelSequenceList::clearHoldFramesOfType(int value)
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        if (state->Category == value) {
            state->HoldFrame = kNoHoldFrame;
        }
    }
}
#endif

INCLUDE_ASM("animation/animbank", clearAllExpireRules__17cSkelSequenceList);
#ifdef SKIP_ASM
// No sequence has an expire rule any more.
void cSkelSequenceList::clearAllExpireRules()
{
    for (cBoarderSequence* state = First.Next; state != end(); state = state->Next) {
        ASSERT(state->IsPlaying != 0);
        state->HasExpireRule = 0;
    }
}
#endif

INCLUDE_ASM("animation/animbank", _$_12cAnimBankMan);
#ifdef SKIP_ASM
// Empty; the members have theirs.
cAnimBankMan::~cAnimBankMan()
{
}
#endif

INCLUDE_ASM("animation/animbank", _GLOBAL_$D$gAnimBankMan);

INCLUDE_ASM("animation/animbank", _GLOBAL_$I$gAnimBankMan);

INCLUDE_ASM("animation/animbank", setOwner__17cSkelSequenceListP8cBoarderP11cAnimPlayer);
#ifdef SKIP_ASM
// Says whose sequences they are.
void cSkelSequenceList::setOwner(cBoarder* rider, cAnimPlayer* player)
{
    Rider = rider;
    Player = player;
}
#endif

INCLUDE_ASM("animation/animbank", constructSkelSequenceList);
#ifdef SKIP_ASM
// The list's constructor, out of line (by hand: the class's own, in line, stores Player before Rider, as the
// riders' constructor needs).
extern "C" void* constructSkelSequenceList(char* self)
{
    *reinterpret_cast<int**>(self + 0x1D0) = kSkelSequenceVtable;
    for (int i = 0x15; i != -1; i--) {
    }
    reinterpret_cast<cSkelSequence*>(self)->cSkelSequence::reset();
    char* second = self + 0x1D4;
    *reinterpret_cast<int**>(second + 0x1D0) = kSkelSequenceVtable;
    for (int j = 0x15; j != -1; j--) {
    }
    reinterpret_cast<cSkelSequence*>(second)->cSkelSequence::reset();
    reinterpret_cast<tSequenceNode*>(self)->initList();
    int* state = reinterpret_cast<int*>(self);
    state[0x3A8 / 4] = 0;
    state[0x3AC / 4] = 0;
    state[0x3B0 / 4] = reinterpret_cast<int>(kSkelSequenceListVtable);
    return self;
}
#endif

INCLUDE_ASM("animation/animbank", getNextClip);
#ifdef SKIP_ASM
// What the sequence's rule says comes after it, or kAID_None without a rule.
extern "C" int getNextClip(cBoarderSequence* self, cSkelSequenceList* list, int id)
{
    cSequenceExpire* handler = self->Expire;
    if (handler) {
        return handler->expire(self, list, id);
    }
    return kAID_None;
}
#endif

INCLUDE_ASM("animation/animbank", runUpdateHandler);
#ifdef SKIP_ASM
// Lets the sequence's rule set its clips' weights and frames, if it has one.
extern "C" void runUpdateHandler(cBoarderSequence* self)
{
    cSequenceUpdate* handler = self->Update;
    if (handler) {
        handler->update(self);
    }
}
#endif

INCLUDE_ASM("animation/animbank", setEndHandler__16cBoarderSequenceP15cSequenceExpire);
#ifdef SKIP_ASM
// Sets the rule for what comes after the sequence.
void cBoarderSequence::setEndHandler(cSequenceExpire* handler)
{
    Expire = handler;
}
#endif

INCLUDE_ASM("animation/animbank", setUpdateHandler__16cBoarderSequenceP15cSequenceUpdate);
#ifdef SKIP_ASM
// Sets the rule that updates the sequence.
void cBoarderSequence::setUpdateHandler(cSequenceUpdate* handler)
{
    Update = handler;
}
#endif

INCLUDE_ASM("animation/animbank", isAtClipEnd__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether the first clip is at its last frame.
bool cBoarderSequence::isAtClipEnd()
{
    return Frames[0] >= static_cast<float>(static_cast<int>(Anims[0]->Frames->Count) - 1);
}
#endif

INCLUDE_ASM("animation/animbank", isAtClipStart__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether the first clip is at its first frame.
bool cBoarderSequence::isAtClipStart()
{
    return Frames[0] == 0.0f;
}
#endif

INCLUDE_ASM("animation/animbank", setHoldFrame__16cBoarderSequencei);
#ifdef SKIP_ASM
// Sets the frame where the sequence stops.
void cBoarderSequence::setHoldFrame(int value)
{
    HoldFrame = value;
}
#endif

INCLUDE_ASM("animation/animbank", clearHoldFrame__16cBoarderSequence);
#ifdef SKIP_ASM
// The sequence plays to its end.
void cBoarderSequence::clearHoldFrame()
{
    HoldFrame = kNoHoldFrame;
}
#endif

INCLUDE_ASM("animation/animbank", hasHoldFrame__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether the sequence stops at a frame.
bool cBoarderSequence::hasHoldFrame()
{
    return HoldFrame < kNoHoldFrame;
}
#endif

INCLUDE_ASM("animation/animbank", func_00148DD8__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::func_00148DD8(int value)
{
    Unknown204 = value;
}
#endif

INCLUDE_ASM("animation/animbank", func_00148DE0__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
int cBoarderSequence::func_00148DE0()
{
    return Unknown204;
}
#endif

INCLUDE_ASM("animation/animbank", isFlipped__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
int cBoarderSequence::isFlipped()
{
    return IsFlipped;
}
#endif

INCLUDE_ASM("animation/animbank", setFlipped__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setFlipped(int value)
{
    IsFlipped = static_cast<tBool>(value);
}
#endif

INCLUDE_ASM("animation/animbank", clearExpireRule__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::clearExpireRule()
{
    HasExpireRule = 0;
}
#endif

INCLUDE_ASM("animation/animbank", setExpireRule__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setExpireRule()
{
    HasExpireRule = 1;
}
#endif

INCLUDE_ASM("animation/animbank", hasExpireRule__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
int cBoarderSequence::hasExpireRule()
{
    return HasExpireRule;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent14JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 14 was passed in the last step.
int cBoarderSequence::isEvent14JustSet()
{
    return words()[0] >> 14 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent14Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 14 has been passed.
int cBoarderSequence::isEvent14Set()
{
    return words()[1] >> 14 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent13JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 13 was passed in the last step.
int cBoarderSequence::isEvent13JustSet()
{
    return words()[0] >> 13 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent13Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 13 has been passed.
int cBoarderSequence::isEvent13Set()
{
    return words()[1] >> 13 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent12JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 12 was passed in the last step.
int cBoarderSequence::isEvent12JustSet()
{
    return words()[0] >> 12 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent12Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 12 has been passed.
int cBoarderSequence::isEvent12Set()
{
    return words()[1] >> 12 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent11JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 11 was passed in the last step.
int cBoarderSequence::isEvent11JustSet()
{
    return words()[0] >> 11 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent11Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 11 has been passed.
int cBoarderSequence::isEvent11Set()
{
    return words()[1] >> 11 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent10JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 10 was passed in the last step.
int cBoarderSequence::isEvent10JustSet()
{
    return words()[0] >> 10 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent10Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 10 has been passed.
int cBoarderSequence::isEvent10Set()
{
    return words()[1] >> 10 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent9JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 9 was passed in the last step.
int cBoarderSequence::isEvent9JustSet()
{
    return words()[0] >> 9 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent9Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 9 has been passed.
int cBoarderSequence::isEvent9Set()
{
    return words()[1] >> 9 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent8JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 8 was passed in the last step.
int cBoarderSequence::isEvent8JustSet()
{
    return words()[0] >> 8 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent8Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 8 has been passed.
int cBoarderSequence::isEvent8Set()
{
    return words()[1] >> 8 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent7JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 7 was passed in the last step.
int cBoarderSequence::isEvent7JustSet()
{
    return (words()[0] & 0x80) != 0;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent7Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 7 has been passed.
int cBoarderSequence::isEvent7Set()
{
    return (words()[1] & 0x80) != 0;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent6JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 6 was passed in the last step.
int cBoarderSequence::isEvent6JustSet()
{
    return words()[0] >> 6 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent6Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 6 has been passed.
int cBoarderSequence::isEvent6Set()
{
    return words()[1] >> 6 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent5JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 5 was passed in the last step.
int cBoarderSequence::isEvent5JustSet()
{
    return words()[0] >> 5 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent5Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 5 has been passed.
int cBoarderSequence::isEvent5Set()
{
    return words()[1] >> 5 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent4JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 4 was passed in the last step.
int cBoarderSequence::isEvent4JustSet()
{
    return words()[0] >> 4 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent4Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 4 has been passed.
int cBoarderSequence::isEvent4Set()
{
    return words()[1] >> 4 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent3JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 3 was passed in the last step.
int cBoarderSequence::isEvent3JustSet()
{
    return words()[0] >> 3 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent3Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 3 has been passed.
int cBoarderSequence::isEvent3Set()
{
    return words()[1] >> 3 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent2JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 2 was passed in the last step.
int cBoarderSequence::isEvent2JustSet()
{
    return words()[0] >> 2 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent2Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 2 has been passed.
int cBoarderSequence::isEvent2Set()
{
    return words()[1] >> 2 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent1JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 1 was passed in the last step.
int cBoarderSequence::isEvent1JustSet()
{
    return words()[0] >> 1 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent1Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 1 has been passed.
int cBoarderSequence::isEvent1Set()
{
    return words()[1] >> 1 & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent0JustSet__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 0 was passed in the last step.
int cBoarderSequence::isEvent0JustSet()
{
    return words()[0] & 1;
}
#endif

INCLUDE_ASM("animation/animbank", isEvent0Set__16cBoarderSequence);
#ifdef SKIP_ASM
// Whether event 0 has been passed.
int cBoarderSequence::isEvent0Set()
{
    return words()[1] & 1;
}
#endif

INCLUDE_ASM("animation/animbank", setHasUpdateRule__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setHasUpdateRule(int value)
{
    HasUpdateRule = value;
}
#endif

INCLUDE_ASM("animation/animbank", hasUpdateRule__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
int cBoarderSequence::hasUpdateRule()
{
    return HasUpdateRule;
}
#endif

INCLUDE_ASM("animation/animbank", setWeight__16cBoarderSequenceif);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setWeight(int index, float value)
{
    Weights[index] = value;
}
#endif

INCLUDE_ASM("animation/animbank", getWeight__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
float cBoarderSequence::getWeight(int index)
{
    return Weights[index];
}
#endif

INCLUDE_ASM("animation/animbank", setFrame__16cBoarderSequenceif);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setFrame(int index, float value)
{
    Frames[index] = value < 0.0f ? 0.0f : value;
}
#endif

INCLUDE_ASM("animation/animbank", getFrame__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
float cBoarderSequence::getFrame(int index)
{
    return Frames[index];
}
#endif

INCLUDE_ASM("animation/animbank", setCategory__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setCategory(int value)
{
    Category = value;
}
#endif

INCLUDE_ASM("animation/animbank", getCategory__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
int cBoarderSequence::getCategory()
{
    return Category;
}
#endif

INCLUDE_ASM("animation/animbank", setId__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setId(int value)
{
    Id = value;
}
#endif

INCLUDE_ASM("animation/animbank", getId__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
int cBoarderSequence::getId()
{
    return Id;
}
#endif

INCLUDE_ASM("animation/animbank", setCount__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setCount(int value)
{
    Count = value;
}
#endif

INCLUDE_ASM("animation/animbank", getCount__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
int cBoarderSequence::getCount()
{
    return Count;
}
#endif

INCLUDE_ASM("animation/animbank", setAnim__16cBoarderSequenceiP13tSequenceAnim);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setAnim(int index, tSequenceAnim* clip)
{
    ASSERT(index < 3);
    Anims[index] = clip;
}
#endif

INCLUDE_ASM("animation/animbank", getAnim__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
tSequenceAnim* cBoarderSequence::getAnim(int index)
{
    return Anims[index];
}
#endif

INCLUDE_ASM("animation/animbank", getClip__16cBoarderSequencei);
#ifdef SKIP_ASM
// Accessor.
tSequenceAnim* cBoarderSequence::getClip(int index)
{
    return Anims[index];
}
#endif

INCLUDE_ASM("animation/animbank", init__16cBoarderSequence);
#ifdef SKIP_ASM
// What the constructor does after its members.
void cBoarderSequence::init()
{
    MEM_fill(Anims, 0, sizeof(Anims));
    MEM_fill(LayerCodes, 0xFFFFFFFF, 6);
    reset();
}
#endif

INCLUDE_ASM("animation/animbank", getRider__16cBoarderSequence);
#ifdef SKIP_ASM
// Accessor.
cBoarder* cBoarderSequence::getRider()
{
    return Rider;
}
#endif

INCLUDE_ASM("animation/animbank", setRider__16cBoarderSequenceP8cBoarder);
#ifdef SKIP_ASM
// Accessor.
void cBoarderSequence::setRider(cBoarder* rider)
{
    Rider = rider;
}
#endif

INCLUDE_ASM("animation/animbank", __16cBoarderSequence); // in line in animation/animbank.h

INCLUDE_ASM("animation/animbank", freeState__12cAnimBankManPv);
#ifdef SKIP_ASM
// Gives a sequence back to its pool.
void cAnimBankMan::freeState(void* item)
{
    Sequences.freeStateNode(item);
}
#endif

INCLUDE_ASM("animation/animbank", freeClip__12cAnimBankManPv);
#ifdef SKIP_ASM
// Gives a clip back to its pool.
void cAnimBankMan::freeClip(void* item)
{
    AnimPool.freeClipNode(item);
}
#endif

INCLUDE_ASM("animation/animbank", _$_14tAnimBankEntry);
#ifdef SKIP_ASM
// Frees the bank's file.
tAnimBankEntry::~tAnimBankEntry()
{
    unload();
}
#endif

INCLUDE_ASM("animation/animbank", __20cBoarderSequencePool);

INCLUDE_ASM("animation/animbank", __17cSequenceAnimPool);

INCLUDE_ASM("animation/animbank", clearClipFlags);
#ifdef SKIP_ASM
// No event has been passed.
extern "C" void clearClipFlags(tSequenceEvents* flags)
{
    flags->clear();
}
#endif

INCLUDE_ASM("animation/animbank", animBankFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void animBankFreeBlock(void* block)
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

INCLUDE_ASM("animation/animbank", animBankFreeArray__FPv);
#ifdef SKIP_ASM
// The same code as operator delete[], once more.
void animBankFreeArray(void* block)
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

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
// The animation files.
const char* kAnimationFiles[kNumAnimBanks] = {
    "|data/char/animations/cmanim.adf", "|data/char/animations/bxanim.adf", "|data/char/animations/exanim.adf",
    "|data/char/animations/franim.adf", "|data/char/animations/genflanim.adf",
    "|data/char/animations/gensganim.adf", "|data/char/animations/el2anim.adf",
    "|data/char/animations/elfeanim.adf", "|data/char/animations/elflanim.adf",
    "|data/char/animations/elsganim.adf", "|data/char/animations/hrfeanim.adf",
    "|data/char/animations/hrflanim.adf", "|data/char/animations/hrsganim.adf",
    "|data/char/animations/jgfeanim.adf", "|data/char/animations/jgflanim.adf",
    "|data/char/animations/jgsganim.adf", "|data/char/animations/jpfeanim.adf",
    "|data/char/animations/jpflanim.adf", "|data/char/animations/jpsganim.adf",
    "|data/char/animations/krfeanim.adf", "|data/char/animations/krflanim.adf",
    "|data/char/animations/krsganim.adf", "|data/char/animations/kr2anim.adf",
    "|data/char/animations/mbfeanim.adf", "|data/char/animations/mbflanim.adf",
    "|data/char/animations/mbsganim.adf", "|data/char/animations/mcfeanim.adf",
    "|data/char/animations/mcflanim.adf", "|data/char/animations/mcsganim.adf",
    "|data/char/animations/zfeanim.adf", "|data/char/animations/zflanim.adf", "|data/char/animations/zsganim.adf",
    "|data/char/animations/z2anim.adf", "|data/char/animations/warmupanim.adf",
};

unsigned short kPlayerClipCodes[513][3] = {
    { 0x2101, 0x1EC3, 0x2102 }, { 0x3C1, 0x3C3, 0x302 }, { 0x481, 0x483, 0x3C2 }, { 0xC01, 0xC03, 0xB42 },
    { 0xCC1, 0xCC3, 0xC02 }, { 0x1381, 0x1383, 0x12C2 }, { 0x1441, 0x1443, 0x1382 }, { 0x1501, 0x1503, 0x1442 },
    { 0x15C1, 0x15C3, 0x1502 }, { 0x541, 0x543, 0x482 }, { 0x601, 0x603, 0x542 }, { 0x6C1, 0x6C3, 0x602 },
    { 0x781, 0x783, 0x6C2 }, { 0x841, 0x843, 0x782 }, { 0x901, 0x903, 0x842 }, { 0x9C1, 0x9C3, 0x902 },
    { 0xA81, 0xA83, 0x9C2 }, { 0xD81, 0xD83, 0xCC2 }, { 0xE41, 0xE43, 0xD82 }, { 0xF01, 0xF03, 0xE42 },
    { 0xFC1, 0xFC3, 0xF02 }, { 0x1081, 0x1083, 0xFC2 }, { 0x1141, 0x1143, 0x1082 }, { 0x1201, 0x1203, 0x1142 },
    { 0x12C1, 0x12C3, 0x1202 }, { 0x301, 0x303, 0x303 }, { 0xB41, 0xB43, 0xA82 }, { 0xC1, 0xC3, 0xC2 },
    { 0x241, 0x243, 0x242 }, { 1, 3, 2 }, { 0x181, 0x183, 0x182 }, { 0x1BC1, 0x1BC3, 0x1BC2 },
    { 0x1D41, 0x1D43, 0x1D42 }, { 0x1C81, 0x1C83, 0x1C82 }, { 0x1E01, 0x1E03, 0x1E02 }, { 0x1B01, 0x1B03, 0x1B02 },
    { 0x1A41, 0x1A43, 0x1A42 }, { 0, 0, 0 }, { 0xC0, 0xC0, 0xC0 }, { 0x180, 0x180, 0x180 },
    { 0xC00, 0xC00, 0xC00 }, { 0x6C0, 0x6C0, 0x6C0 }, { 0x780, 0x780, 0x780 }, { 0x840, 0x840, 0x840 },
    { 0x900, 0x900, 0x900 }, { 0x9C0, 0x9C0, 0x9C0 }, { 0xA80, 0xA80, 0xA80 }, { 0x1140, 0x1140, 0x1140 },
    { 0x1200, 0x1200, 0x1200 }, { 0x12C0, 0x12C0, 0x12C0 }, { 0x1380, 0x1380, 0x1380 }, { 0x1440, 0x1440, 0x1440 },
    { 0x1500, 0x1500, 0x1500 }, { 0x1F81, 0x2043, 0x1F82 }, { 0xB40, 0xB40, 0xB40 }, { 0x1EC1, 0x1F83, 0x1EC2 },
    { 0x2041, 0x2103, 0x2042 }, { 0x2F41, 0x2F43, 0x3242 }, { 0x3001, 0x3003, 0x3302 }, { 0x3181, 0x3243, 0x3542 },
    { 0x3241, 0x3303, 0x3602 }, { 0x36C2, 0x36C2, 0x36C2 }, { 0x3301, 0x33C3, 0x3782 }, { 0x33C1, 0x3483, 0x3842 },
    { 0x3481, 0x3543, 0x3902 }, { 0x39C2, 0x39C2, 0x39C2 }, { 0x5A01, 0x5AC3, 0x5642 }, { 0x5AC1, 0x5B83, 0x5702 },
    { 0x5B81, 0x5C43, 0x57C2 }, { 0x5D01, 0x5DC3, 0x5942 }, { 0x5DC1, 0x5E83, 0x5A02 }, { 0x5F41, 0x6003, 0x5B82 },
    { 0x6001, 0x60C3, 0x5C42 }, { 0x5C41, 0x5D03, 0x5882 }, { 0x5E81, 0x5F43, 0x5AC2 }, { 0x60C1, 0x6183, 0x5D02 },
    { 0x6181, 0x6243, 0x5DC2 }, { 0x6241, 0x6303, 0x5E82 }, { 0x6301, 0x63C3, 0x5F42 }, { 0x63C1, 0x6483, 0x6002 },
    { 0x6481, 0x6543, 0x60C2 }, { 0x6541, 0x6603, 0x6182 }, { 0x66C1, 0x6783, 0x6302 }, { 0x6601, 0x66C3, 0x6242 },
    { 0x5941, 0x5A03, 0x5582 }, { 0x6841, 0x6903, 0x6482 }, { 0x6901, 0x69C3, 0x6542 }, { 0x69C1, 0x6A83, 0x6602 },
    { 0x6A81, 0x6B43, 0x6B43 }, { 0x6782, 0x6782, 0x6782 }, { 0x6C01, 0x6CC3, 0x6902 }, { 0x6CC1, 0x6D83, 0x69C2 },
    { 0x6D81, 0x6E43, 0x6E43 }, { 0x6781, 0x6843, 0x63C2 }, { 0x6B41, 0x6C03, 0x6842 }, { 0x6E41, 0x6F03, 0x6B42 },
    { 0x2A02, 0x2A02, 0x2A02 }, { 0x9F02, 0x9F02, 0x9F02 }, { 0x9E42, 0x9E42, 0x9E42 }, { 0x2AC1, 0x2AC3, 0x2C42 },
    { 0x2B81, 0x2B83, 0x2D02 }, { 0x2C41, 0x2C43, 0x2DC2 }, { 0x3002, 0x3002, 0x3002 }, { 0x2E82, 0x2E82, 0x2E82 },
    { 0x2F42, 0x2F42, 0x2F42 }, { 0x21C1, 0x21C3, 0x21C2 }, { 0x2DC1, 0x2DC3, 0x30C2 }, { 0x2E81, 0x2E83, 0x3182 },
    { 0x7141, 0x7203, 0x6FC2 }, { 0x7201, 0x72C3, 0x6E42 }, { 0x72C1, 0x7383, 0x6F02 }, { 0x6F01, 0x6FC3, 0x6C02 },
    { 0x6FC1, 0x7083, 0x6CC2 }, { 0x7081, 0x7143, 0x6D82 }, { 0x1681, 0x1683, 0x15C2 }, { 0x1741, 0x1743, 0x1682 },
    { 0x1801, 0x1803, 0x1742 }, { 0x18C1, 0x18C3, 0x18C2 }, { 0x1981, 0x1983, 0x1982 }, { 0x2A01, 0x2A03, 0x2B82 },
    { 0x2941, 0x2943, 0x2AC2 }, { 0x2281, 0x2283, 0x2282 }, { 0x2341, 0x2343, 0x2342 }, { 0x2401, 0x2403, 0x2402 },
    { 0x24C1, 0x24C3, 0x24C2 }, { 0x2581, 0x2583, 0x2582 }, { 0x2641, 0x2643, 0x2702 }, { 0xA081, 0xA143, 0x9FC2 },
    { 0xA2C1, 0xA383, 0xA202 }, { 0xA501, 0xA5C3, 0xA442 }, { 0xA741, 0xA803, 0xA682 }, { 0xA141, 0xA203, 0xA082 },
    { 0xA381, 0xA443, 0xA2C2 }, { 0xA5C1, 0xA683, 0xA502 }, { 0xA801, 0xA8C3, 0xA742 }, { 0xA201, 0xA2C3, 0xA142 },
    { 0xA441, 0xA503, 0xA382 }, { 0xA681, 0xA743, 0xA5C2 }, { 0xA8C1, 0xA983, 0xA802 }, { 0x2D01, 0x2D03, 0x2D03 },
    { 0x8041, 0x8103, 0x7D42 }, { 0x8101, 0x81C3, 0x7E02 }, { 0x81C1, 0x8283, 0x7EC2 }, { 0x84C1, 0x8583, 0x8282 },
    { 0x8581, 0x8643, 0x8342 }, { 0x8641, 0x8703, 0x8402 }, { 0x8281, 0x8343, 0x7F82 }, { 0x8341, 0x8403, 0x8042 },
    { 0x8401, 0x84C3, 0x8102 }, { 0x81C2, 0x81C2, 0x81C2 }, { 0x7B01, 0x7BC3, 0x7802 }, { 0x7BC1, 0x7C83, 0x78C2 },
    { 0x7EC1, 0x7F83, 0x7BC2 }, { 0x7F81, 0x8043, 0x7C82 }, { 0x7C81, 0x7D43, 0x7982 }, { 0x7D41, 0x7E03, 0x7A42 },
    { 0x7E01, 0x7EC3, 0x7B02 }, { 0x9CC1, 0x9D83, 0x9A82 }, { 0x9B41, 0x9C03, 0x9902 }, { 0x9A81, 0x9B43, 0x9842 },
    { 0x9C01, 0x9CC3, 0x99C2 }, { 0x9FC1, 0xA083, 0x9D82 }, { 0x9D81, 0x9E43, 0x9B42 }, { 0x9F01, 0x9FC3, 0x9CC2 },
    { 0x9E41, 0x9F03, 0x9C02 }, { 0x9601, 0x96C3, 0x93C2 }, { 0x9481, 0x9543, 0x9242 }, { 0x93C1, 0x9483, 0x9182 },
    { 0x9541, 0x9603, 0x9302 }, { 0x8F41, 0x9003, 0x8D02 }, { 0x8DC1, 0x8E83, 0x8B82 }, { 0x8D01, 0x8DC3, 0x8AC2 },
    { 0x8E81, 0x8F43, 0x8C42 }, { 0x99C1, 0x9A83, 0x9782 }, { 0x9841, 0x9903, 0x9602 }, { 0x9781, 0x9843, 0x9542 },
    { 0x9901, 0x99C3, 0x96C2 }, { 0x96C1, 0x9783, 0x9482 }, { 0x9301, 0x93C3, 0x90C2 }, { 0x9181, 0x9243, 0x8F42 },
    { 0x90C1, 0x9183, 0x8E82 }, { 0x9241, 0x9303, 0x9002 }, { 0x9001, 0x90C3, 0x8DC2 }, { 0x78C1, 0x7983, 0x75C2 },
    { 0x7681, 0x7743, 0x7382 }, { 0x7801, 0x78C3, 0x7502 }, { 0x7741, 0x7803, 0x7442 }, { 0x75C1, 0x7683, 0x72C2 },
    { 0x7381, 0x7443, 0x7082 }, { 0x7501, 0x75C3, 0x7202 }, { 0x7441, 0x7503, 0x7142 }, { 0x7981, 0x7A43, 0x7682 },
    { 0x7A41, 0x7B03, 0x7742 }, { 0x8C41, 0x8D03, 0x8A02 }, { 0x8941, 0x8A03, 0x8702 }, { 0x8B81, 0x8C43, 0x8942 },
    { 0x8881, 0x8943, 0x8642 }, { 0x8AC1, 0x8B83, 0x8882 }, { 0x8A01, 0x8AC3, 0x87C2 }, { 0x87C1, 0x8883, 0x8582 },
    { 0x8701, 0x87C3, 0x84C2 }, { 0x30C1, 0x30C3, 0x33C2 }, { 0xCC0, 0xCC0, 0xCC0 }, { 0xEC0, 0xEC0, 0xEC0 },
    { 0x1080, 0x1080, 0x1080 }, { 0x205, 0x205, 0x205 }, { 0x405, 0x405, 0x405 }, { 0x605, 0x605, 0x605 },
    { 0x805, 0x805, 0x805 }, { 0xA05, 0xA05, 0xA05 }, { 0xC05, 0xC05, 0xC05 }, { 0x1005, 0x1005, 0x1005 },
    { 0xE05, 0xE05, 0xE05 }, { 0x1205, 0x1205, 0x1205 }, { 0x1805, 0x1805, 0x1805 }, { 0x1E05, 0x1E05, 0x1E05 },
    { 0x1405, 0x1405, 0x1405 }, { 0x1605, 0x1605, 0x1605 }, { 0x1A05, 0x1A05, 0x1A05 }, { 0x1C05, 0x1C05, 0x1C05 },
    { 0x2005, 0x2005, 0x2005 }, { 0x2205, 0x2205, 0x2205 }, { 0x2405, 0x2405, 0x2405 }, { 0x2605, 0x2605, 0x2605 },
    { 0x2805, 0x2805, 0x2805 }, { 0x2A05, 0x2A05, 0x2A05 }, { 0x2C05, 0x2C05, 0x2C05 }, { 0x2E05, 0x2E05, 0x2E05 },
    { 0x3005, 0x3005, 0x3005 }, { 0x3205, 0x3205, 0x3205 }, { 0x3405, 0x3405, 0x3405 }, { 0x3605, 0x3605, 0x3605 },
    { 0x3805, 0x3805, 0x3805 }, { 0x3A05, 0x3A05, 0x3A05 }, { 0x3C05, 0x3C05, 0x3C05 }, { 0x3E05, 0x3E05, 0x3E05 },
    { 0x4005, 0x4005, 0x4005 }, { 0x4205, 0x4205, 0x4205 }, { 0x4405, 0x4405, 0x4405 }, { 0x4605, 0x4605, 0x4605 },
    { 0x4805, 0x4805, 0x4805 }, { 0x4A05, 0x4A05, 0x4A05 }, { 0x5005, 0x5005, 0x5005 }, { 0x4C05, 0x4C05, 0x4C05 },
    { 0x4E05, 0x4E05, 0x4E05 }, { 0x5205, 0x5205, 0x5205 }, { 0x5405, 0x5405, 0x5405 }, { 0x5605, 0x5605, 0x5605 },
    { 0x5805, 0x5805, 0x5805 }, { 0x5A05, 0x5A05, 0x5A05 }, { 0x2C04, 0x2C04, 0x2C04 }, { 0x2E04, 0x2E04, 0x2E04 },
    { 0x3604, 0x3604, 0x3604 }, { 0x3804, 0x3804, 0x3804 }, { 0x3004, 0x3004, 0x3004 }, { 0x4604, 0x4604, 0x4604 },
    { 0x3204, 0x3204, 0x3204 }, { 0x4804, 0x4804, 0x4804 }, { 0x3404, 0x3404, 0x3404 }, { 0x4A04, 0x4A04, 0x4A04 },
    { 0x3A04, 0x3A04, 0x3A04 }, { 0x3C04, 0x3C04, 0x3C04 }, { 0x3E04, 0x3E04, 0x3E04 }, { 0x4004, 0x4004, 0x4004 },
    { 0x4404, 0x4404, 0x4404 }, { 0x4204, 0x4204, 0x4204 }, { 0x4C04, 0x4C04, 0x4C04 }, { 0x4E04, 0x4E04, 0x4E04 },
    { 0x1C04, 0x1C04, 0x1C04 }, { 0x1E04, 0x1E04, 0x1E04 }, { 0x2804, 0x2804, 0x2804 }, { 0x2A04, 0x2A04, 0x2A04 },
    { 0x1004, 0x1004, 0x1004 }, { 0x1204, 0x1204, 0x1204 }, { 0x1404, 0x1404, 0x1404 }, { 0x1604, 0x1604, 0x1604 },
    { 0x1804, 0x1804, 0x1804 }, { 0x1A04, 0x1A04, 0x1A04 }, { 0x2004, 0x2004, 0x2004 }, { 0x2204, 0x2204, 0x2204 },
    { 0x2404, 0x2404, 0x2404 }, { 0x2604, 0x2604, 0x2604 }, { 4, 4, 4 }, { 0x204, 0x204, 0x204 },
    { 0x404, 0x404, 0x404 }, { 0x604, 0x604, 0x604 }, { 0x804, 0x804, 0x804 }, { 0xA04, 0xA04, 0xA04 },
    { 0xC04, 0xC04, 0xC04 }, { 0xE04, 0xE04, 0xE04 }, { 0x3541, 0x3603, 0x3603 }, { 0x3601, 0x36C3, 0x36C3 },
    { 0x36C1, 0x3783, 0x3A82 }, { 0x3B42, 0x3B42, 0x3B42 }, { 0x3841, 0x3903, 0x3CC2 }, { 0x3901, 0x39C3, 0x3D82 },
    { 0x39C1, 0x3A83, 0x3E42 }, { 0x3A81, 0x3B43, 0x3F02 }, { 0x3B41, 0x3C03, 0x3FC2 }, { 0x3C01, 0x3CC3, 0x3CC3 },
    { 0x3CC1, 0x3D83, 0x4082 }, { 0x3F01, 0x3FC3, 0x42C2 }, { 0x3D81, 0x3E43, 0x4142 }, { 0x3E41, 0x3F03, 0x4202 },
    { 0x3FC1, 0x4083, 0x4083 }, { 0x4081, 0x4143, 0x4442 }, { 0x4141, 0x4203, 0x4203 }, { 0x4502, 0x4502, 0x4502 },
    { 0x4201, 0x42C3, 0x42C3 }, { 0x42C1, 0x4383, 0x4383 }, { 0x4381, 0x4443, 0x45C2 }, { 0x4441, 0x4503, 0x4503 },
    { 0x4501, 0x45C3, 0x4682 }, { 0x45C1, 0x4683, 0x4683 }, { 0x4681, 0x4743, 0x4742 }, { 0x3781, 0x3843, 0x3C02 },
    { 0x4741, 0x4803, 0x4803 }, { 0x4801, 0x48C3, 0x48C3 }, { 0x48C1, 0x4983, 0x4802 }, { 0x48C2, 0x48C2, 0x48C2 },
    { 0x4A41, 0x4B03, 0x4A42 }, { 0x4B01, 0x4BC3, 0x4B02 }, { 0x4BC1, 0x4C83, 0x4BC2 }, { 0x4C81, 0x4D43, 0x4C82 },
    { 0x4D41, 0x4E03, 0x4D42 }, { 0x4E01, 0x4EC3, 0x4EC3 }, { 0x4EC1, 0x4F83, 0x4E02 }, { 0x5101, 0x51C3, 0x5042 },
    { 0x4F81, 0x5043, 0x4EC2 }, { 0x5041, 0x5103, 0x4F82 }, { 0x51C1, 0x5283, 0x5283 }, { 0x5281, 0x5343, 0x51C2 },
    { 0x5341, 0x5403, 0x5403 }, { 0x5282, 0x5282, 0x5282 }, { 0x5401, 0x54C3, 0x54C3 }, { 0x54C1, 0x5583, 0x5583 },
    { 0x5581, 0x5643, 0x5342 }, { 0x5641, 0x5703, 0x5703 }, { 0x5701, 0x57C3, 0x5402 }, { 0x57C1, 0x5883, 0x5883 },
    { 0x5881, 0x5943, 0x54C2 }, { 0x4981, 0x4A43, 0x4982 }, { 0x386, 0x386, 0x386 }, { 0x206, 0x206, 0x206 },
    { 0x86, 0x86, 0x86 }, { 0x106, 0x106, 0x106 }, { 0x186, 0x186, 0x186 }, { 6, 6, 6 }, { 0x286, 0x286, 0x286 },
    { 0x306, 0x306, 0x306 }, { 0x406, 0x406, 0x406 }, { 0x556, 0x556, 0x556 }, { 0x16, 0x16, 0x16 },
    { 0xD6, 0xD6, 0xD6 }, { 0x196, 0x196, 0x196 }, { 0x256, 0x256, 0x256 }, { 0x316, 0x316, 0x316 },
    { 0x3D6, 0x3D6, 0x3D6 }, { 0x496, 0x496, 0x496 }, { 0x616, 0x616, 0x616 }, { 0x560, 0x560, 0x560 },
    { 0x20, 0x20, 0x20 }, { 0xE0, 0xE0, 0xE0 }, { 0x1A0, 0x1A0, 0x1A0 }, { 0x260, 0x260, 0x260 },
    { 0x320, 0x320, 0x320 }, { 0x3E0, 0x3E0, 0x3E0 }, { 0x4A0, 0x4A0, 0x4A0 }, { 0x620, 0x620, 0x620 },
    { 7, 7, 7 }, { 0x207, 0x207, 0x207 }, { 0x407, 0x407, 0x407 }, { 0x107, 0x107, 0x107 },
    { 0x307, 0x307, 0x307 }, { 0x507, 0x507, 0x507 }, { 8, 8, 8 }, { 0x148, 0x148, 0x148 },
    { 0x288, 0x288, 0x288 }, { 0x3C8, 0x3C8, 0x3C8 }, { 0x508, 0x508, 0x508 }, { 0x648, 0x648, 0x648 },
    { 0x788, 0x788, 0x788 }, { 9, 9, 9 }, { 0x149, 0x149, 0x149 }, { 0x289, 0x289, 0x289 }, { 0xA, 0xA, 0xA },
    { 0xCA, 0xCA, 0xCA }, { 0x18A, 0x18A, 0x18A }, { 0x24A, 0x24A, 0x24A }, { 0x30A, 0x30A, 0x30A },
    { 0x3CA, 0x3CA, 0x3CA }, { 0xB, 0xB, 0xB }, { 0x10B, 0x10B, 0x10B }, { 0x20B, 0x20B, 0x20B },
    { 0x30B, 0x30B, 0x30B }, { 0x40B, 0x40B, 0x40B }, { 0x50B, 0x50B, 0x50B }, { 0x60B, 0x60B, 0x60B },
    { 0xC, 0xC, 0xC }, { 0x10C, 0x10C, 0x10C }, { 0x20C, 0x20C, 0x20C }, { 0x10, 0x10, 0x10 },
    { 0x190, 0x190, 0x190 }, { 0x310, 0x310, 0x310 }, { 0xD0, 0xD0, 0xD0 }, { 0x250, 0x250, 0x250 },
    { 0x3D0, 0x3D0, 0x3D0 }, { 0x11, 0x11, 0x11 }, { 0x111, 0x111, 0x111 }, { 0x211, 0x211, 0x211 },
    { 0x311, 0x311, 0x311 }, { 0x411, 0x411, 0x411 }, { 0x511, 0x511, 0x511 }, { 0x611, 0x611, 0x611 },
    { 0x12, 0x12, 0x12 }, { 0x112, 0x112, 0x112 }, { 0x212, 0x212, 0x212 }, { 0xD, 0xD, 0xD },
    { 0x18D, 0x18D, 0x18D }, { 0x24D, 0x24D, 0x24D }, { 0xCD, 0xCD, 0xCD }, { 0xE, 0xE, 0xE },
    { 0x30E, 0x30E, 0x30E }, { 0x10E, 0x10E, 0x10E }, { 0x20E, 0x20E, 0x20E }, { 0x40E, 0x40E, 0x40E },
    { 0x50E, 0x50E, 0x50E }, { 0x60E, 0x60E, 0x60E }, { 0xF, 0xF, 0xF }, { 0x10F, 0x10F, 0x10F },
    { 0x20F, 0x20F, 0x20F }, { 0x13, 0x13, 0x13 }, { 0x293, 0x293, 0x293 }, { 0x513, 0x513, 0x513 },
    { 0x153, 0x153, 0x153 }, { 0x3D3, 0x3D3, 0x3D3 }, { 0x653, 0x653, 0x653 }, { 0x14, 0x14, 0x14 },
    { 0x154, 0x154, 0x154 }, { 0x2D4, 0x2D4, 0x2D4 }, { 0x454, 0x454, 0x454 }, { 0x5D4, 0x5D4, 0x5D4 },
    { 0x754, 0x754, 0x754 }, { 0x8D4, 0x8D4, 0x8D4 }, { 0x315, 0x315, 0x315 }, { 0x15, 0x15, 0x15 },
    { 0x195, 0x195, 0x195 }, { 0xDA, 0xDA, 0xDA }, { 0x19A, 0x19A, 0x19A }, { 0x25A, 0x25A, 0x25A },
    { 0x1A, 0x1A, 0x1A }, { 0x1B, 0x1B, 0x1B }, { 0x11B, 0x11B, 0x11B }, { 0x21B, 0x21B, 0x21B },
    { 0x31B, 0x31B, 0x31B }, { 0x41B, 0x41B, 0x41B }, { 0x51B, 0x51B, 0x51B }, { 0x61B, 0x61B, 0x61B },
    { 0x1C, 0x1C, 0x1C }, { 0x11C, 0x11C, 0x11C }, { 0x21C, 0x21C, 0x21C }, { 0x17, 0x17, 0x17 },
    { 0x197, 0x197, 0x197 }, { 0x317, 0x317, 0x317 }, { 0xD7, 0xD7, 0xD7 }, { 0x257, 0x257, 0x257 },
    { 0x3D7, 0x3D7, 0x3D7 }, { 0x18, 0x18, 0x18 }, { 0x118, 0x118, 0x118 }, { 0x218, 0x218, 0x218 },
    { 0x318, 0x318, 0x318 }, { 0x518, 0x518, 0x518 }, { 0x418, 0x418, 0x418 }, { 0x618, 0x618, 0x618 },
    { 0x19, 0x19, 0x19 }, { 0x119, 0x119, 0x119 }, { 0x219, 0x219, 0x219 }, { 0x15D, 0x15D, 0x15D },
    { 0x3DD, 0x3DD, 0x3DD }, { 0x51D, 0x51D, 0x51D }, { 0x29D, 0x29D, 0x29D }, { 0x1D, 0x1D, 0x1D },
    { 0x65D, 0x65D, 0x65D }, { 0x1E, 0x1E, 0x1E }, { 0x19E, 0x19E, 0x19E }, { 0x31E, 0x31E, 0x31E },
    { 0x49E, 0x49E, 0x49E }, { 0x61E, 0x61E, 0x61E }, { 0x79E, 0x79E, 0x79E }, { 0x91E, 0x91E, 0x91E },
    { 0x31F, 0x31F, 0x31F }, { 0x1F, 0x1F, 0x1F }, { 0x19F, 0x19F, 0x19F }, { 0x21, 0x21, 0x21 },
    { 0xE1, 0xE1, 0xE1 }, { 0xCE1, 0xCE1, 0xCE1 }, { 0xDA1, 0xDA1, 0xDA1 }, { 0xE61, 0xE61, 0xE61 },
    { 0x561, 0x561, 0x561 }, { 0x621, 0x621, 0x621 }, { 0x6E1, 0x6E1, 0x6E1 }, { 0x7A1, 0x7A1, 0x7A1 },
    { 0x861, 0x861, 0x861 }, { 0x921, 0x921, 0x921 }, { 0x9E1, 0x9E1, 0x9E1 }, { 0xAA1, 0xAA1, 0xAA1 },
    { 0xB61, 0xB61, 0xB61 }, { 0xC21, 0xC21, 0xC21 }, { 0x1A1, 0x1A1, 0x1A1 }, { 0x261, 0x261, 0x261 },
    { 0x321, 0x321, 0x321 }, { 0x3E1, 0x3E1, 0x3E1 }, { 0x4A1, 0x4A1, 0x4A1 },
};
#endif
