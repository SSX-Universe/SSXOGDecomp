// Started from the SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24) and
// rewritten for this game from sound/speechsys (0x208850-0x2097F0): this game's speech classes are simpler than
// Tricky's (no positions, no headers file, the bank loads its own header), so the members, their offsets and the
// functions are this game's. Placeholder names carry this game's addresses.
#ifndef SOUND_SPEECHSYS_H
#define SOUND_SPEECHSYS_H

#include "common.h"
#include "sound/musicsys.h"

// A speech bank: the header file of one speaker's samples, given to the speech library. Size 0x48; the allocation
// tag is "SpeechBank".
class cSpeechBank {
public:
    cSpeechBank(const char* path, const char* name); // loads <path><name>.hdr
    ~cSpeechBank();
    int IsBank(int bank);

    /* 0x00 */ int mBank; // the speech library's number for it
    /* 0x04 */ char mName[0x40]; // the path and the name, without an extension
    /* 0x44 */ void* mHeader; // the loaded header file (the name is in an assertion)
};

class cSpeechInstance;

// A sample request for a channel: the bank and the offset in its data file (descriptive).
struct tSpeechSample {
    /* 0x0 */ int mBank;
    /* 0x4 */ int mOffset;
};

// The speech system. The two channels' instances are part of the object here (Tricky allocates the array).
class cSpeechSys : public cMusicSys {
public:
    cSpeechSys(int MaxBanks, int numStreams);
    ~cSpeechSys();
    // Slot 9, filled by the audio layer above: plays a file on a stream. (Tricky's PlayPositional, slot 14 there,
    // also takes a position, a pointer and a radius.)
    virtual int PlayPositional(int stream, const char* name, int offset, const t4vect* position) = 0;
    void SPEECH_Init(); // starts the speech library
    void func_00209428(); // deletes the channels and shuts the speech library down
    int SPEECH_IsReady(int index); // whether the channel can take a sample now
    void func_002094C8(); // plays what the speech library has for each channel that can take it
    void SPEECH_CreateChannel(int index, int stream, const char* section, float* volControl, int a5); // makes a channel
    void SPEECH_LoadConfig(int index, const char* section); // loads another section into the channel's instance
    int func_00209660(tSpeechSample* sample); // offers the sample to each channel until one takes it
    void SPEECH_SetSync(int index, int value); // sets Unknown190 of the channel's instance
    void func_00209700(int index, const t4vect* value); // sets Unknown194 of it
    void func_00209728(int index); // plays what the speech library has chosen for a channel
    void func_00209730(int index); // the same, and stops the channel

    /* 0x8B6C0 */ cSpeechInstance* mSpeechInstance[2];
};

// The speech system, set by its constructor.
extern cSpeechSys* gpSpeechSys;

// One speaking channel ("SpeechInstance" is its allocation tag). Size 0x198.
class cSpeechInstance {
public:
    cSpeechInstance(int index, int stream, const char* section, float* volControl, int a5);
    void LoadConfig(int index, const char* section); // reads the channel's section of the speech config
    ~cSpeechInstance();
    int IsReady(); // whether the stream is free, or within half a second of its end
    void Update(int value);
    void AddBank(const char* name);
    int FindBank(tSpeechSample* sample); // plays the sample, or times it against the other stream (unnamed)
    void func_00209300(int value);
    void Purge();

    /* 0x000 */ int mStream;
    /* 0x004 */ int mSyncStream; // another stream, or -1: samples are timed against it; descriptive name
    /* 0x008 */ char Unknown008[0x40];
    /* 0x048 */ char mBasePath[0x40]; // SSX 3's name
    /* 0x088 */ void* mEventData[4]; // each base path's event.dat, mNumEventData of them (descriptive name)
    /* 0x098 */ int mNumEventData;
    /* 0x09C */ int mNumBanks;
    /* 0x0A0 */ cSpeechBank* mBanks[60];
    /* 0x190 */ int mSync; // descriptive name
    /* 0x194 */ const t4vect* Unknown194; // where samples are played, or 0 (cBXAudio::PlayPositional takes it)
};

#endif /* SOUND_SPEECHSYS_H */
