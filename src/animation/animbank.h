#ifndef ANIMATION_ANIMBANK_H
#define ANIMATION_ANIMBANK_H

// The animation playback classes of animation/animbank and ai/boarderanim (the classes are named after SSX Tricky's in
// the same place, or are descriptive).
// Only what decompiled code uses is declared; the offsets are this game's.

#pragma interface "animbank.h"

#include "animation/animblend.h"
#include "ai/sequencelist.h"
#include "math/vector.h"
#include "bxassert.h"
#include "memfill.h"

class cBoarder;
class cSequenceUpdate;
class cSequenceExpire;
class cBoarderSequence;
class cBxReplayFrame;

// Descriptive names: the banks of animations, after their files (kAnimationFiles) and what loads them. FE is for the
// front
// end, FL for the finish line, SG for the start gate; the letters in front are the rider's.
enum tAnimBank {
    kAnimBank_Common = 0,
    kAnimBank_BX = 1,
    kAnimBank_EX = 2,
    kAnimBank_FR = 3,
    kAnimBank_GenericFL = 4,
    kAnimBank_GenericSG = 5,
    kAnimBank_El2 = 6,
    kAnimBank_ElFE = 7,
    kAnimBank_ElFL = 8,
    kAnimBank_ElSG = 9,
    kAnimBank_HrFE = 10,
    kAnimBank_HrFL = 11,
    kAnimBank_HrSG = 12,
    kAnimBank_JgFE = 13,
    kAnimBank_JgFL = 14,
    kAnimBank_JgSG = 15,
    kAnimBank_JpFE = 16,
    kAnimBank_JpFL = 17,
    kAnimBank_JpSG = 18,
    kAnimBank_KrFE = 19,
    kAnimBank_KrFL = 20,
    kAnimBank_KrSG = 21,
    kAnimBank_Kr2 = 22,
    kAnimBank_MbFE = 23,
    kAnimBank_MbFL = 24,
    kAnimBank_MbSG = 25,
    kAnimBank_McFE = 26,
    kAnimBank_McFL = 27,
    kAnimBank_McSG = 28,
    kAnimBank_ZFE = 29,
    kAnimBank_ZFL = 30,
    kAnimBank_ZSG = 31,
    kAnimBank_Z2 = 32,
    kAnimBank_WarmUp = 33,
    kNumAnimBanks = 34
};

// Descriptive names: which set of banks is loaded (cAnimBankMan::State).
enum tAnimBankSet {
    kAnimBanks_None = 0,
    // 1: the assertions say it must not be; nothing sets it
    kAnimBanks_FrontEnd = 2,
    kAnimBanks_Race = 3,
    kAnimBanks_Lesson = 4,
    kAnimBanks_StartGate = 5,
    kAnimBanks_Finish = 6,
    kAnimBanks_Streaming = 0x40 // with one of these, while the files are being read
};

// Descriptive names.
enum {
    kAnimPoolSize = 150, // objects in a pool
    kNoHoldFrame = 1000, // cSequenceRecord::HoldFrame: the clip plays to its end
    // Two of a clip's events: between them the clip can't be faded out.
    kClipEvent_SoloStart = 0,
    kClipEvent_SoloEnd = 2
};

// A clip as its bank's file describes it (size 0x2C).
struct tSequenceFrames {
    /* 0x00 */ int Unknown00; // nothing reads it
    /* 0x04 */ int DataOffset; // of its frames in the bank's data; descriptive name
    /* 0x08 */ int FrameSize;  // bytes of a frame
    /* 0x0C */ unsigned int Unknown0C0 : 5; // nothing reads it
    /* 0x0C */ unsigned int HasOffsets : 1; // each frame has a position for each joint too; not blended between frames
    /* 0x0C */ unsigned int Unknown0C6 : 1; // nothing reads it
    /* 0x0C */ unsigned int Count : 8;      // frames
    /* 0x0D */ unsigned int Children : 4;   // its clips for the parts of the model, which follow it in the bank
    /* 0x0E */ unsigned int JointCount : 5; // descriptive name
    /* 0x0F */ unsigned int PartId : 5; // the part of the model that it moves, a tModelPartId
    /* 0x0F */ unsigned int Unknown0C29 : 3; // nothing reads it
    /* 0x10 */ unsigned char EventFrames[15]; // the frame of each of the 15 events
    /* 0x1F */ char Unknown1F; // nothing reads it
    /* 0x20 */ unsigned char Sounds[12]; // one for each of the flags 3 to 14
};

// A clip in use: an entry of the pool of 150.
class tSequenceAnim {
public:
    tSequenceAnim();
    void setChild(int index, tSequenceAnim* child);
    tSequenceAnim* getChild(int index) const
    {
        ASSERT(index < 8);
        return Child[index];
    }

    /* 0x00 */ int Index; // the clip's number in its bank
    /* 0x04 */ int Bank;
    /* 0x08 */ tSequenceFrames* Frames;
    /* 0x0C */ tSequenceAnim* Child[8];
    /* 0x2C */ char BlendedJoints[0x84]; // a frame's blended joints
    /* 0xB0 */ char BlendedPosition[0xC]; // a frame's blended position
    /* 0xBC */ char* Data; // its frames
};

// One set of 15 event flags.
struct tSequenceEventSet {
    unsigned int Bit0 : 1;
    unsigned int Bit1 : 1;
    unsigned int Bit2 : 1;
    unsigned int Bit3 : 1;
    unsigned int Bit4 : 1;
    unsigned int Bit5 : 1;
    unsigned int Bit6 : 1;
    unsigned int Bit7 : 1;
    unsigned int Bit8 : 1;
    unsigned int Bit9 : 1;
    unsigned int Bit10 : 1;
    unsigned int Bit11 : 1;
    unsigned int Bit12 : 1;
    unsigned int Bit13 : 1;
    unsigned int Bit14 : 1;
    unsigned int Bit15 : 17;
};

struct tSequenceEvents;
extern "C" void clearClipFlags(tSequenceEvents* flags);

// The two sets: the events passed in the last step, and all those before the clip's place now (descriptive reading).
// Bits 3 to 14 of the first play the clip's sounds.
struct tSequenceEvents {
    tSequenceEvents() { clearClipFlags(this); }

    tSequenceEventSet Set[2];

    void clear()
    {
        Set[0].Bit14 = 0;
        Set[1].Bit14 = 0;
        Set[0].Bit13 = 0;
        Set[1].Bit13 = 0;
        Set[0].Bit12 = 0;
        Set[1].Bit12 = 0;
        Set[0].Bit11 = 0;
        Set[1].Bit11 = 0;
        Set[0].Bit10 = 0;
        Set[1].Bit10 = 0;
        Set[0].Bit9 = 0;
        Set[1].Bit9 = 0;
        Set[0].Bit8 = 0;
        Set[1].Bit8 = 0;
        Set[0].Bit7 = 0;
        Set[1].Bit7 = 0;
        Set[0].Bit6 = 0;
        Set[1].Bit6 = 0;
        Set[0].Bit5 = 0;
        Set[1].Bit5 = 0;
        Set[0].Bit4 = 0;
        Set[1].Bit4 = 0;
        Set[0].Bit3 = 0;
        Set[1].Bit3 = 0;
        Set[0].Bit2 = 0;
        Set[1].Bit2 = 0;
        Set[0].Bit1 = 0;
        Set[1].Bit1 = 0;
        Set[0].Bit0 = 0;
        Set[1].Bit0 = 0;
    }
};

// The part of a sequence a replay keeps: its second base, 0x4C bytes from 0x1D4 (descriptive name). Being a base,
// its flags are cleared before the sequence's table pointer is set.
class cSequenceRecord {
public:
    /* 0x1D4 */ int Size;   // of the record; descriptive name
    /* 0x1D8 */ int Marker; // descriptive name
    /* 0x1DC */ int Id; // a tAIAnimID
    /* 0x1E0 */ int Category;
    /* 0x1E4 */ int Count;
    /* 0x1E8 */ float Frames[3];
    /* 0x1F4 */ float Weights[3];
    /* 0x200 */ int HasUpdateRule;
    /* 0x204 */ int Unknown204; // cleared by reset; only the two accessors that nothing calls use it
    /* 0x208 */ int HoldFrame;
    /* 0x20C */ tBool IsFlipped;
    /* 0x210 */ int HasExpireRule; // Expire says what follows when it has ended; without, it is only taken out
    /* 0x214 */ tSequenceEvents Flags;
    /* 0x21C */ int Variant; // which of a state's variants was picked
};

// The code of a player's clip: its bank and its number there (descriptive name). A class: retail compares and copies
// it as one.
struct tClipCode {
    int bank() const { return Value & 0x3F; }
    int clip() const { return Value >> 6; }
    bool operator==(const tClipCode& code) const { return Value == code.Value; }

    unsigned short Value;
};

// A sequence being played: up to three clips at once, blended (constructor 0x149138, vtable pointer at 0x1D0).
class cBoarderSequence : public cSkelSequence, public cSequenceRecord {
public:
    cBoarderSequence() { init(); }
    // Its virtual table is at 0x2AC230.
    virtual void release(); // back to the pool
    virtual void reset();
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
    virtual void readFromReplayFrame(cBxReplayFrame* frame);
    void init(); // descriptive: what the constructor does after its members
    // As a node of its list's ring (ai/sequencelist.h).
    tSequenceNode* ring() { return reinterpret_cast<tSequenceNode*>(this); }
    int isEvent14JustSet();
    int isEvent14Set();
    int isEvent13JustSet();
    int isEvent13Set();
    int isEvent12JustSet();
    int isEvent12Set();
    int isEvent11JustSet();
    int isEvent11Set();
    int isEvent10JustSet();
    int isEvent10Set();
    int isEvent9JustSet();
    int isEvent9Set();
    int isEvent8JustSet();
    int isEvent8Set();
    int isEvent7JustSet();
    int isEvent7Set();
    int isEvent6JustSet();
    int isEvent6Set();
    int isEvent5JustSet();
    int isEvent5Set();
    int isEvent4JustSet();
    int isEvent4Set();
    int isEvent3JustSet();
    int isEvent3Set();
    int isEvent2JustSet();
    int isEvent2Set();
    int isEvent1JustSet();
    int isEvent1Set();
    int isEvent0JustSet();
    int isEvent0Set();
    void setHoldFrame(int value);
    void clearHoldFrame();
    bool hasHoldFrame();
    void func_00148DD8(int value); // sets Unknown204; nothing calls it or the next, which reads it
    int func_00148DE0();
    int isFlipped();
    void setFlipped(int value);
    void clearExpireRule();
    void setExpireRule();
    int hasExpireRule();
    void setHasUpdateRule(int value);
    int hasUpdateRule();
    void setWeight(int index, float value);
    float getWeight(int index);
    void setFrame(int index, float value);
    float getFrame(int index);
    void setCategory(int value);
    int getCategory();
    void setId(int value);
    int getId();
    void setCount(int value);
    int getCount();
    void setAnim(int index, tSequenceAnim* clip);
    tSequenceAnim* getAnim(int index);
    tSequenceAnim* getClip(int index);
    cBoarder* getRider();
    cBoarder* getBoarder() const { return reinterpret_cast<cBoarder*>(Rider); } // the rider in a race
    void setRider(cBoarder* rider);
    void setEndHandler(cSequenceExpire* handler);
    void setUpdateHandler(cSequenceUpdate* handler);
    bool isAtClipStart();
    bool isAtClipEnd();
    void holdLastFrame();

    void fadeOut(int frames);
    const int* words() const { return reinterpret_cast<const int*>(&Flags); } // the flags as two words

    /* 0x220 */ cBoarder* Rider;
    /* 0x224 */ tSequenceAnim* Anims[3];
    /* 0x230 */ tClipCode LayerCodes[4]; // what each layer plays
    /* 0x238 */ cSequenceUpdate* Update;
    /* 0x23C */ cSequenceExpire* Expire;
};

// A stack of 150 free objects (vtable pointer at 0x8; the objects themselves at 0xC, in the derived classes).
class cAnimPool {
public:
    cAnimPool()
    {
        Items = 0;
        Top = 0;
    }

    void create();
    void destroy();
    void* pop();
    void push(void* item);
    void* allocClipNode();
    void freeClipNode(void* item);
    void* allocStateNode();
    void freeStateNode(void* item);

    /* 0x00 */ void** Items;
    /* 0x04 */ void** Top;
    virtual void init() = 0;
    virtual void* getItem(int index) = 0;
    virtual void purge() = 0;
    virtual void reset(void* item) = 0;
};

// The pool of the clips in use ("SkAnmPool").
class cSequenceAnimPool : public cAnimPool {
public:
    cSequenceAnimPool() { Objects = 0; }
    virtual void init();
    virtual void* getItem(int index);
    virtual void purge();
    virtual void reset(void* item);

    /* 0x0C */ tSequenceAnim* Objects;
};

// The pool of the sequences that are played ("BdrSeqPool"; 0x240 bytes each).
class cBoarderSequencePool : public cAnimPool {
public:
    cBoarderSequencePool() { Objects = 0; }
    virtual void init();
    virtual void* getItem(int index);
    virtual void purge();
    virtual void reset(void* item);

    /* 0x0C */ cBoarderSequence* Objects;
};

#include "ai/asyncbigfile.h" // the big file the anim banks are loaded from

struct tAnimFileHeader {
    /* 0x0 */ int Type;
    /* 0x4 */ int ClipOffset;
    /* 0x8 */ int DataOffset;
    /* 0xC */ unsigned short ClipCount;
};

// One of the 34 anim banks.
class tAnimBankEntry {
public:
    tAnimBankEntry()
    {
        File = 0;
        Clips = 0;
        Data = 0;
        Handle = -1;
    }
    ~tAnimBankEntry();
    char* getClipData(int index);
    void initClip(int index, tSequenceAnim* state);
    void load(const char* name, int flags);
    void setFile(tAnimFileHeader* file);
    void unload();
    int finishStreaming(cAsyncBigFile* archive);
    void stream(cAsyncBigFile* archive, const char* name, int priority);

    /* 0x0 */ tAnimFileHeader* File;
    /* 0x4 */ tSequenceFrames* Clips;
    /* 0x8 */ char* Data;
    /* 0xC */ int Handle;
};

// The animation banks and the two pools (gAnimBankMan).
class cAnimBankMan {
public:
    cAnimBankMan();
    ~cAnimBankMan();
    void loadBank(int index);
    void streamBank(int index);
    void unloadBanks(int unused);
    void func_00146D08(); // empty; called once the pools are made
    void createPools();
    void destroyPools();
    int updateStreaming();
    void streamFrontEndBanks();
    void streamRaceBanks();
    void streamLessonBanks();
    void loadLessonBanks();
    void loadRaceBanks();
    class tSequenceAnim* createClipNode(int bank, int clip);
    void freeState(void* item);
    void freeClip(void* item);

    /* 0x000 */ tAnimBankEntry Entries[kNumAnimBanks];
    /* 0x220 */ cSequenceAnimPool AnimPool;
    /* 0x230 */ cBoarderSequencePool Sequences;
    /* 0x240 */ int State; // a tAnimBankSet
    /* 0x244 */ cAsyncBigFile Archive;
    /* 0x258 */ int Pending[kNumAnimBanks]; // 1 while the bank is asked for and not there yet
};

extern cAnimBankMan gAnimBankMan;
extern unsigned short kPlayerClipCodes[][3]; // each clip's codes (tClipCode), by the kind of the rider's board
extern const char* kAnimationFiles[];
extern "C" void* FILE_loadpack(const char* name, int flags);

void loadStartGateBanks(void* self, int full);
float getClipStateProgress(cBoarderSequence* state);

class cSkelSequenceList;
void streamStartGateBanks(void* self);
extern "C" void streamFinishBanks(cAnimBankMan* anims);
extern "C" void crossFadeClipState(cSkelSequenceList* self, cBoarderSequence* state, int frames);
extern "C" int getMinFramesLeft(cSkelSequenceList* self);
extern "C" int getClipStateFramesLeft(cBoarderSequence* state);
extern "C" void fadeInClipState(cBoarderSequence* state, int frames);
extern "C" void setStateClip(cBoarderSequence* state, int layer, int clip);
extern "C" void advanceClipState(cBoarderSequence* state, float weight);
extern "C" void writeClipStates(cSkelSequenceList* self, cBxReplayFrame* frame);
extern "C" void readClipStates(cSkelSequenceList* self, cBxReplayFrame* frame);
extern "C" void sampleClipFrame(tSequenceAnim* state, float time, char** positionOut, char** anglesOut, char** offsetsOut);

#endif /* ANIMATION_ANIMBANK_H */
