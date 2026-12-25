#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "string.h"
#include "math/eamath.h"
#include "sound/musicsys.h"
#include "sound/controller.h"
#include "sound/soundsys.h"

// This game's unit has none of the PathFinder glue that opens Tricky's (pathxSND_play and the player table):
// the music player is the sound library's own here, and the unit starts with cMusicStream.

extern "C" int sprintf(char* out, const char* format, ...); // libc

// The sound library and its music player (unnamed here). By their use: func_00228098 gives the stream of a
// player (Tricky reads it from its player table), SNDSTRM_pitchmult is Tricky's SNDSTRM_pitchmult, SNDSTRM_vol
// SNDSTRM_vol, SNDSTRM_autovol SNDSTRM_autovol, SNDSTRM_status SNDSTRM_status, func_00227498
// SNDSTRM_requeststatus, func_00228138 PATH_event, func_00227F80 PATH_status,
// func_002281C0 PATH_destroy, func_00227B10 PATH_createstream and func_00227F00 the memory a player needs.
extern "C" {
int func_00228098(int player);
int SNDSTRM_pitchmult(int stream, int pitch);
int SNDSTRM_vol(int stream, int volume);
int SNDSTRM_autovol(int stream, int fadetime, int volume);
int SNDSTRM_status(int stream, SNDSTREAMSTATUS* status);
int func_00228138(int player, int value, int flag);
int func_00227DA8(int player, int value);
int func_002280E8(int player, int value);
int func_00227F30(int player, int value);
int func_00227F80(int player, void* status);
int func_002281C0(int player);
int func_00227F00(int requests, int packets);
int func_00227B10(void* pathFile, const char* name, int arg2, SNDPLAYOPTS* opts, int requests, int packets,
                  void* buffer, int size);
}

extern float D_002C552C; // the music volume scale

INCLUDE_ASM("sound/musicsys", __12cMusicStreamPCcT1P8cMonitorScPfi);
#ifdef SKIP_ASM
#include "bxassert.h"
// Reads the song's section of music.inf and starts the music player on its files.
cMusicStream::cMusicStream(const char* path, const char* name, cMonitor* monitor, signed char volume, float* volControl,
                           int bank)
    : mHandle(-1), mpStreamBuffer(0), mBank(bank), mpVolControl(volControl), mVolume(volume), mFadingOut(0),
      mNumBankData(0), mTransitioning(0), mBPM(120.0f), mBeatsPerMeasure(4), mMeasuresPerBar(2), mPhrasesPerBank(4),
      mBeatsPerPhrase(8), mPhraseAlign(16), mDelayCount(0), mDelayFeedback(90), mDelayTime(100), mDelayLevel(50),
      mPathLevel(100), mAsyncLevel(100)
{
    int size = func_00227F00(10, 300) + 0x20000;
    mpStreamBuffer = new ("PathfinderStream", 0) char[size];
    D_002C5BC8->mParser.rewind();
    if (D_002C5BC8->mParser.FindSection(name)) {
        while (!D_002C5BC8->mParser.IsEOF()) {
            char* key = D_002C5BC8->mParser.GetName();
            D_002C5BC8->mParser.AssignString("PATHDATA", mPathData);
            D_002C5BC8->mParser.AssignString("MUSDATA", mMusData);
            D_002C5BC8->mParser.AssignFloat("BPM", &mBPM);
            D_002C5BC8->mParser.AssignInt("BeatsPerMeasure", &mBeatsPerMeasure);
            D_002C5BC8->mParser.AssignInt("MeasuresPerBar", &mMeasuresPerBar);
            D_002C5BC8->mParser.AssignInt("PhrasesPerbank", reinterpret_cast<int*>(&mPhrasesPerBank));
            D_002C5BC8->mParser.AssignInt("BeatsPerPhrase", &mBeatsPerPhrase);
            D_002C5BC8->mParser.AssignInt("PhraseAlign", &mPhraseAlign);
            D_002C5BC8->mParser.AssignInt("DelayCount", &mDelayCount);
            D_002C5BC8->mParser.AssignInt("DelayTime", &mDelayTime);
            D_002C5BC8->mParser.AssignInt("DelayFeedback", &mDelayFeedback);
            D_002C5BC8->mParser.AssignInt("DelayLevel", &mDelayLevel);
            D_002C5BC8->mParser.AssignInt("PathLevel", &mPathLevel);
            D_002C5BC8->mParser.AssignInt("AsyncLevel", &mAsyncLevel);
            if (D_002C5BC8->mParser.AssignString("LOOPDATA", mLoopData[mNumBankData])) {
                mNumBankData++;
            }
            if (stricmp_("Sixteenth", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 0.0625f * 1000.0f);
            }
            if (stricmp_("Eighth", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 0.125f * 1000.0f);
            }
            if (stricmp_("Quarter", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 0.25f * 1000.0f);
            }
            if (stricmp_("Whole", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 1000.0f);
            }
        }
    }
    char file[0x100];
    sprintf(file, "%s%s", path, mPathData);
    D_002C5778->Unknown_2(FILE_size(file) <= 0x2000, "FILE_size(filename) <= MAXMPFSIZE",
                          "source/sound/newsound/musicsys.cpp", 84);
    FILE_loadat(file, mPathFile, sizeof(mPathFile));
    sprintf(file, "%s%s", path, mMusData);
    monitor->OPTS_ScaleVol(mPathLevel / 100.0f);
    monitor->OPTS_ScaleVol(0.75f);
    mHandle = func_00227B10(mPathFile, file, 2000, monitor->OPTS_Current(), 10, 300, mpStreamBuffer, size);
}
#endif

INCLUDE_ASM("sound/musicsys", _$_12cMusicStream);
#ifdef SKIP_ASM
cMusicStream::~cMusicStream()
{
    D_002C5BC8->ASYNCSYS_Cancel(mBank);
    func_002281C0(mHandle);
    if (mpStreamBuffer) {
        delete[] mpStreamBuffer;
    }
    if (mBank >= 0) {
        D_002C5BC8->BANK_UnLoad(mBank);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00206248__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::func_00206248()
{
    SNDSTRM_pitchmult(func_00228098(mHandle), 0);
}
#endif

INCLUDE_ASM("sound/musicsys", func_00206270__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::func_00206270()
{
    SNDSTRM_pitchmult(func_00228098(mHandle), 0x1000);
}
#endif

INCLUDE_ASM("sound/musicsys", func_00206298__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::func_00206298(int value)
{
    func_00228138(mHandle, value, 0);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002062A8__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::func_002062A8(int value)
{
    func_00227DA8(mHandle, value);
}
#endif

INCLUDE_ASM("sound/musicsys", SetControl__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::SetControl(int value)
{
    func_002280E8(mHandle, value);
}
#endif

INCLUDE_ASM("sound/musicsys", SetLatency__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::SetLatency(int value)
{
    func_00227F30(mHandle, value);
}
#endif

INCLUDE_ASM("sound/musicsys", updateVolume__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::updateVolume()
{
    if (mFadingOut == 0) {
        float volume;
        if (mpVolControl) {
            volume = mVolume * (mPathLevel / 100.0f) * *mpVolControl;
        } else {
            volume = mVolume * (mPathLevel / 100.0f);
        }
        volume *= D_002C552C;
        int handle = func_00228098(mHandle);
        signed char level = static_cast<signed char>(SNDOPTS_FMAX(SNDOPTS_MIN(volume, 127.0f), 0.0f));
        SNDSTRM_vol(handle, level);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", FadeOut__12cMusicStreamf);
#ifdef SKIP_ASM
void cMusicStream::FadeOut(float seconds)
{
    SNDSTRM_autovol(func_00228098(mHandle), static_cast<int>(seconds * 1000.0f), 0);
    mFadingOut = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetRandomBank__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetRandomBank()
{
    return D_002C5778->SndRand() % mNumBankData;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00206478__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::func_00206478()
{
    return (D_002C5778->SndRand() % mPhrasesPerBank) * mPhraseAlign;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002064D8__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::func_002064D8()
{
    int info[4];
    func_00227F80(mHandle, info);
    return info[0];
}
#endif

INCLUDE_ASM("sound/musicsys", GetStatus__12cMusicStreamP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
int cMusicStream::GetStatus(SNDSTREAMSTATUS* overhead)
{
    return SNDSTRM_status(func_00228098(mHandle), overhead);
}
#endif

INCLUDE_ASM("sound/musicsys", GetRequestStatus__12cMusicStreamP16SNDREQUESTSTATUS);
#ifdef SKIP_ASM
void cMusicStream::GetRequestStatus(SNDREQUESTSTATUS* status)
{
    SNDSTREAMSTATUS overhead;
    GetStatus(&overhead);
    SNDSTRM_requeststatus(overhead.currentrequest, status);
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentTime__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetCurrentTime()
{
    SNDREQUESTSTATUS status;
    GetRequestStatus(&status);
    if (status.state == 2) {
        return status.currenttime;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeToEnd__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeToEnd()
{
    SNDREQUESTSTATUS status;
    GetRequestStatus(&status);
    if (status.state == 2) {
        return status.timetoend;
    }
    return GetBarLength();
}
#endif

INCLUDE_ASM("sound/musicsys", GetBeatLength__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetBeatLength()
{
    return 60.0f / mBPM * 1000.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", GetBarLength__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetBarLength()
{
    return GetBeatLength() * mBeatsPerMeasure * mMeasuresPerBar;
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeRemaining__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeRemaining()
{
    return GetTimeToEnd();
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeToNextBeat__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeToNextBeat()
{
    float beat = GetBeatLength();
    return beat - fmodf(GetCurrentTime(), GetBeatLength());
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentBeat__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetCurrentBeat()
{
    return static_cast<int>(GetCurrentTime() / GetBeatLength());
}
#endif

INCLUDE_ASM("sound/musicsys", IsLoopBankBusy__12cMusicStreamP12cBankManager);
#ifdef SKIP_ASM
int cMusicStream::IsLoopBankBusy(cBankManager* banks)
{
    if (!mTransitioning) {
        if (!banks->BANK_InUse(mBank)) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", ApplyDelay__12cMusicStreamP9cMusicSys);
#ifdef SKIP_ASM
void cMusicStream::ApplyDelay(cMusicSys* sys)
{
    sys->mDelay[sys->mInst].mCount = mDelayCount;
    sys->mDelay[sys->mInst].mFeedback = mDelayFeedback;
    sys->mDelay[sys->mInst].mTime = mDelayTime;
}
#endif

INCLUDE_ASM("sound/musicsys", __9cMusicSysii);
#ifdef SKIP_ASM
// 98.6%: the parser's first rewind keeps its pointer in $v1 where retail has $v0 (two instructions).
// Reads the music directory and the song names from music.inf.
cMusicSys::cMusicSys(int MaxBanks, int numStreams)
    : cStreamSys(MaxBanks, numStreams), mParser("data/config/music.inf", 0x10)
{
    mNumSongs = 0;
    CurrentSong = 0;
    PlayedSongMask = 0;
    mSongInstance = 0;
    D_002C5BC8 = this;
    mParser.rewind();
    if (mParser.FindSection("GLOBAL")) {
        while (!mParser.IsEOF()) {
            mParser.GetName();
            mParser.AssignString("BASEPATH", mBasePath);
        }
    }
    mParser.rewind();
    mNumSongs = 0;
    char* section;
    while (mNumSongs < 32 && (section = mParser.FindNextSection()) != 0) {
        if (stricmp_(section, "GLOBAL") == 0) {
            continue;
        }
        PlayedSongMask |= 1 << mNumSongs;
        libc__strcpy_newlib_(SongNames[mNumSongs++], section);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", _$_9cMusicSys);
#ifdef SKIP_ASM
cMusicSys::~cMusicSys()
{
    if (mSongInstance) {
        delete mSongInstance;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00206A00__9cMusicSysPCc);
#ifdef SKIP_ASM
void cMusicSys::func_00206A00(const char* section)
{
    FileParser file("data/config/musicmap.inf", 0x10);
    PlayedSongMask = 0;
    if (file.FindPartialSection(section)) {
        file.SkipSectionNames();
        while (!file.IsEOF()) {
            if (stricmp_("SONG", file.GetName()) == 0) {
                char song[0x40];
                file.AssignString("SONG", song);
                for (int i = 0; i < mNumSongs; i++) {
                    if (func_0025C288(SongNames[i], song)) {
                        PlayedSongMask |= 1 << i;
                        break;
                    }
                }
            }
        }
    }
    if (PlayedSongMask == 0) {
        PlayedSongMask = 1;
    }
    CurrentSong = -1;
    func_00207268();
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Play__9cMusicSysPCciPf);
#ifdef SKIP_ASM
// Plays a song under its own play-options level, with the given volume control.
void cMusicSys::MUSIC_Play(const char* name, int bank, float* volControl)
{
    OPTS_Open();
    OPTS_VolControl(volControl);
    MUSIC_Start(name, bank);
    OPTS_Close();
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Start__9cMusicSysPCci);
#ifdef SKIP_ASM
// Starts the named song (or the current one) with the volume the play options hold.
void cMusicSys::MUSIC_Start(const char* name, int bank)
{
    MUSIC_Stop();
    signed char volume = OPTS_GetVol();
    float* volControl = OPTS_GetVolControl();
    if (volControl) {
        OPTS_Vol(static_cast<signed char>(SNDOPTS_FMAX(SNDOPTS_MIN(volume * *volControl, 127.0f), 0.0f)));
    }
    if (name) {
        mSongInstance = new ("SongInstance", 0) cMusicStream(mBasePath, name, this, volume, volControl, bank);
    } else {
        mSongInstance =
            new ("SongInstance", 0) cMusicStream(mBasePath, SongNames[CurrentSong], this, volume, volControl, bank);
    }
    MUSIC_LoadLoopBank();
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Pause__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Pause()
{
    if (mSongInstance) {
        mSongInstance->func_00206248();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Resume__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Resume()
{
    if (mSongInstance) {
        mSongInstance->func_00206270();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Stop__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Stop()
{
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatMonitorCallback));
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatCallback));
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_LoopBankFreeCallback));
    MUSIC_Resume();
    delete mSongInstance;
    mSongInstance = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00207088__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_00207088(int value)
{
    if (mSongInstance) {
        mSongInstance->func_00206298(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002070B0__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002070B0(int value)
{
    if (mSongInstance) {
        mSongInstance->func_002062A8(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetControl__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::SetControl(int value)
{
    if (mSongInstance) {
        mSongInstance->SetControl(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetLatency__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::SetLatency(int value)
{
    if (mSongInstance) {
        mSongInstance->SetLatency(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetVolume__9cMusicSysSc);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetVolume(signed char volume)
{
    if (mSongInstance) {
        mSongInstance->mVolume = volume;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeOut__9cMusicSysf);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_FadeOut(float seconds)
{
    if (mSongInstance) {
        mSongInstance->FadeOut(seconds);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", getNumActiveSongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::getNumActiveSongs()
{
    int count = 0;
    unsigned int mask = PlayedSongMask;
    while (mask) {
        count += mask & 1;
        mask >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SelectSong__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SelectSong(int count)
{
    CurrentSong = -1;
    func_00207268();
    if (count > 0) {
        do {
            func_00207268();
        } while (--count);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00207218__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00207218()
{
    do {
        CurrentSong--;
        if (CurrentSong < 0) {
            CurrentSong = mNumSongs - 1;
        }
    } while (!((PlayedSongMask >> CurrentSong) & 1));
}
#endif

INCLUDE_ASM("sound/musicsys", func_00207268__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00207268()
{
    do {
        CurrentSong++;
        if (!(CurrentSong < mNumSongs)) {
            CurrentSong = 0;
        }
    } while (!((PlayedSongMask >> CurrentSong) & 1));
}
#endif

INCLUDE_ASM("sound/musicsys", updateVolume__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::updateVolume()
{
    if (mSongInstance) {
        mSongInstance->updateVolume();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_LoadLoopBank__9cMusicSys);
#ifdef SKIP_ASM
// 99.23%: checked against the assembly; the behaviour is the same; the registers that hold the song and the loop's
// name when the path is built

void cMusicSys::MUSIC_LoadLoopBank()
{
    cMusicStream* stream = mSongInstance;
    if (stream) {
        int bank = stream->mBank;
        if (stream->mNumBankData) {
            if (stream->mNumBankData == 1 && BANK_Used(bank)) {
                return;
            }
            int index = stream->GetRandomBank();
            ASSERT(mSongInstance);
            char path[0x100];
            sprintf(path, "%s%s", mBasePath, mSongInstance->mLoopData[index]);
            ASYNCSYS_QueueLoad(path, bank, mLoopBank, sizeof(mLoopBank));
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StartBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StartBeatMonitor()
{
    cMusicStream* stream = mSongInstance;
    if (stream && !stream->mTransitioning) {
        stream->mTransitioning = 1;
        MONITOR_Create(0, static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatMonitorCallback), 0, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StopBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StopBeatMonitor()
{
    if (mSongInstance) {
        MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatMonitorCallback));
        MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatCallback));
        MUSIC_ClearBeatMonitor();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_BeatCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_BeatCallback(cMonitorInstance* instance)
{
    return MusicBeatCallback(instance);
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_QueueBeat__9cMusicSysP12cMusicStream);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_QueueBeat(cMusicStream* stream)
{
    if (mSongInstance) {
        float beatLength = stream->GetBeatLength();
        float timeLeft = stream->GetTimeToNextBeat();
        int beat = stream->GetCurrentBeat() + 1;
        int offset = stream->func_00206478();
        MONITOR_Create(static_cast<int>(timeLeft), static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatCallback),
                       mSongInstance, offset, beat, static_cast<int>(beatLength), 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_ClearBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_ClearBeatMonitor()
{
    mSongInstance->mTransitioning = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_BeatMonitorCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_BeatMonitorCallback(cMonitorInstance* instance)
{
    cMusicStream* stream = mSongInstance;
    switch (cBankManager::mBank[stream->mBank].mBankStatus) {
    case USED:
        MUSIC_QueueBeat(stream);
        return 1;
    case EMPTY:
        return 1;
    case LOADING:
        return 0;
    default:
        return 1;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_LoopBankFreeCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_LoopBankFreeCallback(cMonitorInstance* instance)
{
    if (BANK_InUse(mSongInstance->mBank)) {
        return 0;
    }
    mSongInstance->mTransitioning = 0;
    if (SndRand() & 3) {
        return 1;
    }
    MUSIC_LoadLoopBank();
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002076C8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002076C8()
{
    mSongInstance->ApplyDelay(this);
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetCurrentSongNum__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetCurrentSongNum()
{
    return CurrentSong;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SongName__9cMusicSys);
#ifdef SKIP_ASM
char* cMusicSys::MUSIC_SongName()
{
    return SongNames[CurrentSong];
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetNumSongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetNumSongs()
{
    return mNumSongs;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetStreamHandle__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetStreamHandle()
{
    if (mSongInstance) {
        return func_00228098(mSongInstance->mHandle);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Current__9cMusicSys);
#ifdef SKIP_ASM
cMusicStream* cMusicSys::MUSIC_Current()
{
    return mSongInstance;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00207770__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls
// either copy: the destructors call __builtin_delete and __builtin_vec_delete.
void func_00207770(void* block)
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

INCLUDE_ASM("sound/musicsys", func_002077D8__FPv);
#ifdef SKIP_ASM
void func_002077D8(void* block)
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
