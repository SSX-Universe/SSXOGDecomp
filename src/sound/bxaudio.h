// This game's cBXAudio, written from sound/bxaudio (0x1F7420-0x2045F8), of which only the functions named
// here are decompiled. The SSX Tricky decomp's header (GlitcherOG/SSXTrickyDecomp, commit 14b0829) was the
// starting point: its class is a later one (0x7DE0 bytes on allocated tables; this one is 0xA4AA0 bytes with
// the tables inside), so nothing of its layout is kept. Names with an address are this game's addresses.
#ifndef SOUND_BXAUDIO_H
#define SOUND_BXAUDIO_H

#include "common.h"
#include "sound/controller.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "math/vector.h"

class cBoarder;
struct tInstanceRecord;

// An entry of the three tables at the end of cBXAudio (0x50 bytes, unnamed): a small program that sets a
// rider's sound volume and pitch. The layout is the one Tricky's has.
struct tAudioUnknown50 {
    tAudioUnknown50() : Unknown00(0), Unknown44(0), Unknown48(0) {}
    ~tAudioUnknown50(); // 0x00204478

    /* 0x00 */ unsigned char* Unknown00; // the program's bytes ("BoardProg" is the allocation tag)
    /* 0x04 */ int Unknown04[16];
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
};

// The game's audio front end, on cController. Size 0xA4AA0 ("BXAudioSystem"). Only what decompiled code uses
// is declared; the rest of the object is padding here.
class cBXAudio : public cController {
public:
    cBXAudio(int MaxBanks, int numStreams);
    ~cBXAudio();
    void func_001FC6C0(); // called by the track loading screen (main/loadmodules)
    void func_001FC918(); // called by the track loading screen (main/loadmodules)
    // Slot 2 of cSoundSys: the sound code's assertion handler, empty in this build.
    virtual void Unknown_2(int passed, const char* test, const char* file, int line);
    virtual unsigned int SndRand(); // slot 3
    // Slots 6 to 10 (SSX 3's names): cBankMonitor's, cBankSys's, cMusicSys's, cSpeechSys's and cController's.
    virtual float Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts);
    virtual int SFX_Play2D(int Bank, int Patch);
    virtual int MusicBeatCallback(cMonitorInstance* cue);
    virtual int PlayPositional(int stream, const char* name, int offset, int priority);
    virtual void Update(float time);

    // A sound for a rider at a world object (unnamed; object/railmannode calls it).
    void func_001FEDD0(cBoarder* rider, tInstanceRecord* instance);
    void func_001F87C8(); // gives the current song one second (cMusicSys::func_00207150)
    int func_001F87D8(); // whether stream 0 has no request
    void func_001F87F8(); // stops the music and the speech and unloads banks 6, 5 and 0
    void func_001F8B30(int value);
    void func_001FABC8(float value);
    void func_00204090(); // the previous of the six modes at 0x8B6D4
    void func_002040D0(); // the next of them
    void func_00204108(int mode); // applies a mode
    void func_00204348();
    void func_00204368(int value);
    // The copies of inline accessors at the file's end.
    int func_00204378();
    int* func_00204390();
    float* func_002043A0();
    float* func_002043B0();
    float* func_002043C0();
    float* func_002043D0();
    float func_002043E0();
    float func_002043F8();
    float func_00204410();
    float func_00204428();
    int func_00204440();

    // (cSpeechSys ends at 0x8B6C8; the class is aligned to 16 bytes.)
    /* 0x8B6D0 */ bool Unknown8B6D0;
    /* 0x8B6D4 */ int Unknown8B6D4; // one of six modes, 0 to 5, applied by func_00204108
    /* 0x8B6D8 */ float Unknown8B6D8;
    /* 0x8B6DC */ float Unknown8B6DC;
    /* 0x8B6E0 */ float Unknown8B6E0;
    /* 0x8B6E4 */ float Unknown8B6E4;
    /* 0x8B6E8 */ char Unknown8B6E8[0x8];
    /* 0x8B6F0 */ bool Unknown8B6F0;
    /* 0x8B6F4 */ char Unknown8B6F4[0x444];
    /* 0x8BB38 */ int Unknown8BB38;
    /* 0x8BB3C */ int Unknown8BB3C;
    /* 0x8BB40 */ char Unknown8BB40[0x1C];
    /* 0x8BB5C */ cCircBuffer mPlayHistory; // 0x50 ints (SSX 3's name for the buffer Tricky has in this place)
    /* 0x8BB6C */ int Unknown8BB6C;
    /* 0x8BB70 */ char Unknown8BB70[0x4];
    /* 0x8BB74 */ int Unknown8BB74;
    /* 0x8BB78 */ char Unknown8BB78[0x186A0];
    /* 0xA4218 */ int UnknownA4218;
    /* 0xA421C */ char UnknownA421C[0xC];
    /* 0xA4228 */ tAudioUnknown50 UnknownA4228[9];
    /* 0xA44F8 */ tAudioUnknown50 UnknownA44F8[9];
    /* 0xA47C8 */ tAudioUnknown50 UnknownA47C8[9]; // ends at 0xA4A98
};

// The sound system object, made by SSXAUDIO_Init.
extern cBXAudio* D_002C56E8;

void SSXAUDIO_Init();
void SSXAUDIO_DeInit();

#endif /* SOUND_BXAUDIO_H */
