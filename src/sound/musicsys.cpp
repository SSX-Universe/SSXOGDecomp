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

// The sound library and its music player (unnamed here). By their use: SNDGRAPH_getstream gives the stream of a
// player (Tricky reads it from its player table), SNDSTRM_pitchmult is Tricky's SNDSTRM_pitchmult, SNDSTRM_vol
// SNDSTRM_vol, SNDSTRM_autovol SNDSTRM_autovol, SNDSTRM_status SNDSTRM_status, func_00227498
// SNDSTRM_requeststatus, SNDGRAPH_jump PATH_event, SNDGRAPH_getplayingnode PATH_status,
// SNDGRAPH_destroy PATH_destroy, SNDGRAPH_play PATH_createstream and SNDGRAPH_overhead the memory a player needs.
extern "C" {
int SNDGRAPH_getstream(int player);
int SNDSTRM_pitchmult(int stream, int pitch);
int SNDSTRM_vol(int stream, int volume);
int SNDSTRM_autovol(int stream, int fadetime, int volume);
int SNDSTRM_status(int stream, SNDSTREAMSTATUS* status);
int SNDGRAPH_jump(int player, int value, int flag);
int SNDGRAPH_gotokey(int player, int value);
int SNDGRAPH_setkey(int player, int value);
int SNDGRAPH_setleadtime(int player, int value);
int SNDGRAPH_getplayingnode(int player, void* status);
int SNDGRAPH_destroy(int player);
int SNDGRAPH_overhead(int requests, int packets);
int SNDGRAPH_play(void* pathFile, const char* name, int arg2, SNDPLAYOPTS* opts, int requests, int packets,
                  void* buffer, int size);
}

extern float gMusicVolumeScale; // the music volume scale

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
    int size = SNDGRAPH_overhead(10, 300) + 0x20000;
    mpStreamBuffer = new ("PathfinderStream", 0) char[size];
    gMusicSys->mParser.rewind();
    if (gMusicSys->mParser.FindSection(name)) {
        while (!gMusicSys->mParser.IsEOF()) {
            char* key = gMusicSys->mParser.GetName();
            gMusicSys->mParser.AssignString("PATHDATA", mPathData);
            gMusicSys->mParser.AssignString("MUSDATA", mMusData);
            gMusicSys->mParser.AssignFloat("BPM", &mBPM);
            gMusicSys->mParser.AssignInt("BeatsPerMeasure", &mBeatsPerMeasure);
            gMusicSys->mParser.AssignInt("MeasuresPerBar", &mMeasuresPerBar);
            gMusicSys->mParser.AssignInt("PhrasesPerbank", reinterpret_cast<int*>(&mPhrasesPerBank));
            gMusicSys->mParser.AssignInt("BeatsPerPhrase", &mBeatsPerPhrase);
            gMusicSys->mParser.AssignInt("PhraseAlign", &mPhraseAlign);
            gMusicSys->mParser.AssignInt("DelayCount", &mDelayCount);
            gMusicSys->mParser.AssignInt("DelayTime", &mDelayTime);
            gMusicSys->mParser.AssignInt("DelayFeedback", &mDelayFeedback);
            gMusicSys->mParser.AssignInt("DelayLevel", &mDelayLevel);
            gMusicSys->mParser.AssignInt("PathLevel", &mPathLevel);
            gMusicSys->mParser.AssignInt("AsyncLevel", &mAsyncLevel);
            if (gMusicSys->mParser.AssignString("LOOPDATA", mLoopData[mNumBankData])) {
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
    SoundSys->SndAssert(FILE_size(file) <= 0x2000, "FILE_size(filename) <= MAXMPFSIZE",
                          "source/sound/newsound/musicsys.cpp", 84);
    FILE_loadat(file, mPathFile, sizeof(mPathFile));
    sprintf(file, "%s%s", path, mMusData);
    monitor->OPTS_ScaleVol(mPathLevel / 100.0f);
    monitor->OPTS_ScaleVol(0.75f);
    mHandle = SNDGRAPH_play(mPathFile, file, 2000, monitor->OPTS_Current(), 10, 300, mpStreamBuffer, size);
}
#endif

INCLUDE_ASM("sound/musicsys", _$_12cMusicStream);
#ifdef SKIP_ASM
// Stops the song and drops its loop bank.
cMusicStream::~cMusicStream()
{
    gMusicSys->ASYNCSYS_Cancel(mBank);
    SNDGRAPH_destroy(mHandle);
    if (mpStreamBuffer) {
        delete[] mpStreamBuffer;
    }
    if (mBank >= 0) {
        gMusicSys->BANK_UnLoad(mBank);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", Pause__12cMusicStream);
#ifdef SKIP_ASM
// Stops playback by setting the pitch to zero.
void cMusicStream::Pause()
{
    SNDSTRM_pitchmult(SNDGRAPH_getstream(mHandle), 0);
}
#endif

INCLUDE_ASM("sound/musicsys", Resume__12cMusicStream);
#ifdef SKIP_ASM
// Restores the normal pitch.
void cMusicStream::Resume()
{
    SNDSTRM_pitchmult(SNDGRAPH_getstream(mHandle), 0x1000);
}
#endif

INCLUDE_ASM("sound/musicsys", sendEvent__12cMusicStreami);
#ifdef SKIP_ASM
// Asks the song's graph (PathFinder) for the section of an event, when the music gets to a place where it can change.
void cMusicStream::sendEvent(int value)
{
    SNDGRAPH_jump(mHandle, value, 0);
}
#endif

INCLUDE_ASM("sound/musicsys", sendUrgentEvent__12cMusicStreami);
#ifdef SKIP_ASM
// The same as sendEvent, but at once.
void cMusicStream::sendUrgentEvent(int value)
{
    SNDGRAPH_gotokey(mHandle, value);
}
#endif

INCLUDE_ASM("sound/musicsys", SetControl__12cMusicStreami);
#ifdef SKIP_ASM
// Sets the control value (0 to 99) that the song's graph chooses its sections by.
void cMusicStream::SetControl(int value)
{
    SNDGRAPH_setkey(mHandle, value);
}
#endif

INCLUDE_ASM("sound/musicsys", SetLatency__12cMusicStreami);
#ifdef SKIP_ASM
// Sets how far ahead the player decides.
void cMusicStream::SetLatency(int value)
{
    SNDGRAPH_setleadtime(mHandle, value);
}
#endif

INCLUDE_ASM("sound/musicsys", updateVolume__12cMusicStream);
#ifdef SKIP_ASM
// Applies the volume control and the levels, unless the song is fading out.
void cMusicStream::updateVolume()
{
    if (mFadingOut == 0) {
        float volume;
        if (mpVolControl) {
            volume = mVolume * (mPathLevel / 100.0f) * *mpVolControl;
        } else {
            volume = mVolume * (mPathLevel / 100.0f);
        }
        volume *= gMusicVolumeScale;
        int handle = SNDGRAPH_getstream(mHandle);
        signed char level = static_cast<signed char>(SNDOPTS_FMAX(SNDOPTS_MIN(volume, 127.0f), 0.0f));
        SNDSTRM_vol(handle, level);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", FadeOut__12cMusicStreamf);
#ifdef SKIP_ASM
void cMusicStream::FadeOut(float seconds)
{
    SNDSTRM_autovol(SNDGRAPH_getstream(mHandle), static_cast<int>(seconds * 1000.0f), 0);
    mFadingOut = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetRandomBank__12cMusicStream);
#ifdef SKIP_ASM
// One of the song's loop banks.
int cMusicStream::GetRandomBank()
{
    return SoundSys->SndRand() % mNumBankData;
}
#endif

INCLUDE_ASM("sound/musicsys", pickPhraseOffset__12cMusicStream);
#ifdef SKIP_ASM
// The first patch of one of the loop bank's phrases.
int cMusicStream::pickPhraseOffset()
{
    return (SoundSys->SndRand() % mPhrasesPerBank) * mPhraseAlign;
}
#endif

INCLUDE_ASM("sound/musicsys", getPlayingNode__12cMusicStream);
#ifdef SKIP_ASM
// The section of the graph that plays now.
int cMusicStream::getPlayingNode()
{
    int info[4];
    SNDGRAPH_getplayingnode(mHandle, info);
    return info[0];
}
#endif

INCLUDE_ASM("sound/musicsys", GetStatus__12cMusicStreamP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
int cMusicStream::GetStatus(SNDSTREAMSTATUS* overhead)
{
    return SNDSTRM_status(SNDGRAPH_getstream(mHandle), overhead);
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
// How far the section is, in milliseconds.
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
// How much of the section is left; a bar when it isn't playing.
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
// All in milliseconds.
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
// Gives the sound being opened the song's echo.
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
    gMusicSys = this;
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

INCLUDE_ASM("sound/musicsys", SetSectionSongs__9cMusicSysPCc);
#ifdef SKIP_ASM
// Lets only the songs play that musicmap.inf lists for the course, or the first song if there are none.
void cMusicSys::SetSectionSongs(const char* section)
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
                    if (libc__strstr(SongNames[i], song)) {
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
    MUSIC_NextSong();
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
        mSongInstance->Pause();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Resume__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Resume()
{
    if (mSongInstance) {
        mSongInstance->Resume();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Stop__9cMusicSys);
#ifdef SKIP_ASM
// Stops the song and its beats.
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

INCLUDE_ASM("sound/musicsys", MUSIC_Event__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Event(int value)
{
    if (mSongInstance) {
        mSongInstance->sendEvent(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", sendUrgentEvent__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::sendUrgentEvent(int value)
{
    if (mSongInstance) {
        mSongInstance->sendUrgentEvent(value);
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
// How many songs may play.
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
// The count-th of the songs that may play.
void cMusicSys::MUSIC_SelectSong(int count)
{
    CurrentSong = -1;
    MUSIC_NextSong();
    if (count > 0) {
        do {
            MUSIC_NextSong();
        } while (--count);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_PrevSong__9cMusicSys);
#ifdef SKIP_ASM
// The song before, of those that may play.
void cMusicSys::MUSIC_PrevSong()
{
    do {
        CurrentSong--;
        if (CurrentSong < 0) {
            CurrentSong = mNumSongs - 1;
        }
    } while (!((PlayedSongMask >> CurrentSong) & 1));
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_NextSong__9cMusicSys);
#ifdef SKIP_ASM
// The next one.
void cMusicSys::MUSIC_NextSong()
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
// Loads one of the song's loop banks at random; a song with a single one keeps it.

void cMusicSys::MUSIC_LoadLoopBank()
{
    cMusicStream* stream = mSongInstance;
    if (stream) {
        int bank = stream->mBank;
        if (stream->mNumBankData) {
            if (stream->mNumBankData == 1 && BANK_Used(bank)) {
                return;
            }
            char path[0x100];
            int index = stream->GetRandomBank();
            cMusicStream* song = mSongInstance;
            sprintf(path, "%s%s", mBasePath, song->mLoopData[index]);
            ASYNCSYS_QueueLoad(path, bank, mLoopBank, sizeof(mLoopBank));
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StartBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
// Starts the beats that play over the music during a jump, as soon as their bank is there.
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
// Ends the beats.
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
// Plays a phrase of the loop bank, a beat at a time, from the song's next beat on.
void cMusicSys::MUSIC_QueueBeat(cMusicStream* stream)
{
    if (mSongInstance) {
        float beatLength = stream->GetBeatLength();
        float timeLeft = stream->GetTimeToNextBeat();
        int beat = stream->GetCurrentBeat() + 1;
        int offset = stream->pickPhraseOffset();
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
// Waits for the loop bank, then starts the beats; gives up if there is none.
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
// Waits until the loop bank is silent; one time in four another one is loaded then.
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

INCLUDE_ASM("sound/musicsys", applySongDelay__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::applySongDelay()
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
        return SNDGRAPH_getstream(mSongInstance->mHandle);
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

INCLUDE_ASM("sound/musicsys", musicSysFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in). Nothing in this file calls
// either copy: the destructors call __builtin_delete and __builtin_vec_delete.
void musicSysFreeBlock(void* block)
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

INCLUDE_ASM("sound/musicsys", musicSysFreeArray__FPv);
#ifdef SKIP_ASM
void musicSysFreeArray(void* block)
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
// The unit's uninitialised data.
cMusicSys* gMusicSys;
#endif
