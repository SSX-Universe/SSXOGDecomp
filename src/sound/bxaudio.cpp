#include "common.h"
#include "realmem.h"
#include "bxassert.h"
#include "string.h"
#include "bx/bxutil.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "main/game.h"
#include "math/eamath.h"
#include "object/counternode.h"
#include "replay/replay.h"
#include "sound/fileparser.h"
#include "sound/bxaudio.h"
#include "util/debugmenu.h"

// The sound library (unnamed here). By their use SNDmastervol is Tricky's SNDmastervol and SNDpitchbend its
// SNDpitchbend.
extern "C" {
int SNDmastervol(int vol);
int SNDpitchbend(int handle, int bend);
int SPCH_GetEventCount(int value); // (unnamed)
int SYNCTASK_run(int value); // Tricky's SYNCTASK_run by its use
int sprintf(char* out, const char* format, ...); // libc
void* func_0025A55C(void* dest, const void* src, int size); // libc's memcpy by its use
}

#include "main/gametable.h"

// SSX Tricky's names; only the values this game's code was seen to share.
enum tBoardOp {
    BOARD_OP_LOAD = 0,
    BOARD_OP_LOAD_CONST = 1,
    BOARD_OP_MAP = 2,
    BOARD_OP_SQUARE = 3,
    BOARD_OP_SQRT = 4,
    BOARD_OP_LOG = 5,
    BOARD_OP_ADD = 6,
    BOARD_OP_SUB = 7,
    BOARD_OP_MUL = 8,
    BOARD_OP_DIV = 9,
    BOARD_OP_NEG = 10,
    BOARD_OP_ABS = 11,
    BOARD_OP_BOUND = 12,
    BOARD_OP_PUSH = 13,
    BOARD_OP_POP = 14,
    BOARD_OP_SADD = 15,
    BOARD_OP_SSUB = 16,
    BOARD_OP_SMUL = 17,
    BOARD_OP_SDIV = 18,
    BOARD_OP_ASSIGN_VOL = 19,
    BOARD_OP_ASSIGN_BEND = 20,
    BOARD_OP_END = 127,
};

// SSX Tricky's names; only the values this game's code was seen to share.
enum tSoundSurface {
    SOUND_SURFACE_PACK = 0,
    SOUND_SURFACE_POWDER = 1,
    SOUND_SURFACE_LOOSE = 2,
    SOUND_SURFACE_ICE = 3,
    SOUND_SURFACE_METAL = 4,
    SOUND_SURFACE_WOOD = 5,
    SOUND_SURFACE_RAIL = 6,
    SOUND_SURFACE_ROCK = 7,
    SOUND_SURFACE_GLASS = 8,
};

extern cGameData gGameData;

extern float gSfxVolumeScale;
extern float gMusicVolumeScale;
extern int gWindFadesMusic;
extern int gLastPunchSoundTick; // the tick of the last punch sound

int interpolateSoundCurve(int curve, int value); // unnamed (sound/soundcurve): a value on one of the volume curves

int GetSlipSpeed(cBoarder* rider);
int GetDigForce(cBoarder* rider);
int GetLeanAmount(cBoarder* rider);
int GetBoardAmount(cBoarder* rider);
int GetBendAmount(cBoarder* rider);
tBoardProg* CompileBoardProgram(tBoardProg* program, FileParser* file, const char* surface, const char* sound);
void RunBoardProgram(tBoardProg* program, cBoarder* rider, int* vol, int* bend);

// Descriptive name: a matrix that is asserted to be aligned for the VU0 code (as in object/railmannode).
static inline const t4Matrix& checkAligned(const t4Matrix& m)
{
    ASSERT((reinterpret_cast<int>(&m) & 0xF) == 0);
    return m;
}

// What a course keeps at 0x8 (main/game.h does not declare it yet).
struct tAudioGameCourse {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ int Unknown08; // the course
};

// A sound placed in the world, which PlayEmitterSound plays (unnamed).
struct tAudioEmitter {
    /* 0x00 */ char Unknown00[0x38];
    /* 0x38 */ short Unknown38; // the bank, or from 0x84 on one of the named banks
    /* 0x3A */ short Unknown3A; // the patch
    /* 0x3C */ char Unknown3C[0x14];
    /* 0x50 */ float Unknown50; // how far it is heard, in centimetres
    /* 0x54 */ char Unknown54;
    /* 0x55 */ unsigned char Unknown55; // the volume
    /* 0x56 */ char Unknown56[2];
    /* 0x58 */ signed char Unknown58; // set when it is placed
    bool isPlaced() const { return Unknown58 == 1; } // descriptive name
};

// What the game keeps at 0x2C leads to a rider; only these members are used here.
struct tAudioUnknownGame2C {
    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ cBoarder* Unknown40;
};
struct tAudioRiderCharacter {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int Unknown24; // which character the rider is
};

struct tAudioUnknown2044C8 {
    ~tAudioUnknown2044C8();

    /* 0x0 */ int Unknown00;
    /* 0x4 */ char* Unknown04;
};


// Descriptive names: makes a string lower case.
static inline char toLower(char c)
{
    if (c >= 'A' && c <= 'Z') {
        return c + 0x20;
    }
    return c;
}

static inline char toUpper(char c)
{
    if (c >= 'a' && c <= 'z') {
        return c - 0x20;
    }
    return c;
}

// Descriptive name. In line, so that the two tests stay apart as in retail.
static inline bool isBelow(int value, int limit)
{
    return value < limit;
}

static inline void makeLower(char* text)
{
    for (int i = 0; text[i]; i++) {
        text[i] = toLower(text[i]);
    }
}

// Descriptive name: the game's replay. An inline: retail keeps the pointer apart from the game's, as a function's
// result is.
static inline cReplay* getReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

// The sound code's assertion (slot 2 of cSoundSys, empty in cBXAudio).
#define BXAUDIO_ASSERT(cond, line) SoundSys->Unknown_2(cond, #cond, "source/sound/newsound/bxaudio.cpp", line)

#define BXAUDIO_CLAMP(value, low, high) SNDOPTS_FMAX(SNDOPTS_MIN(value, high), low)
// Descriptive name: value of range, on a volume's scale of 0 to 127.
#define BXAUDIO_SCALE(value, range) \
    BXAUDIO_CLAMP(EA::Math::floatToInt(static_cast<float>((value) * 127 / (range))), 0, 127)

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_Init__Fv);
#ifdef SKIP_ASM
void SSXAUDIO_Init()
{
    if (gpBXAudio == 0) {
        gpBXAudio = new ("BXAudioSystem", 0x80000040) cBXAudio(7, 4);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_DeInit__Fv);
#ifdef SKIP_ASM
void SSXAUDIO_DeInit()
{
    delete gpBXAudio;
    gpBXAudio = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", __8cBXAudioii);
#ifdef SKIP_ASM
cBXAudio::cBXAudio(int MaxBanks, int numStreams)
    : cController(MaxBanks, numStreams), mAudioPaused(0), AmbienceMem(0), mPlayHistory(0x50), mAudioUpdateState(0),
      mTurboRef(0)
{
    SetMasterVolume(10.0f / 11.0f);
    mPreset = 0;
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/bxaudio", _$_8cBXAudio);
#ifdef SKIP_ASM
cBXAudio::~cBXAudio()
{
}
#endif

INCLUDE_ASM("sound/bxaudio", MusicBeatCallback__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// Plays the next beat of the current phrase from the song's loop bank.
int cBXAudio::MusicBeatCallback(cMonitorInstance* cue)
{
    int* beatIndex = &cue->mData2;
    cMusicStream* song = static_cast<cMusicStream*>(cue->mPtr);
    int phraseStart = cue->mData1;
    int beatLength = cue->mData3;
    int level = song->mAsyncLevel;
    int bank = song->mBank;
    int beats = song->mBeatsPerPhrase;
    if (*beatIndex >= beats) {
        *beatIndex = 0;
    }
    if (*beatIndex < beats) {
        int beat = *beatIndex;
        while (beat < 0) {
            beat += beats;
        }
        SFX_Begin(bank, phraseStart + beat);
        OPTS_VolControl(&BeatVolume);
        OPTS_ScaleVol(level / 100.0f);
        applySongDelay();
        SFX_End();
        (*beatIndex)++;
        cue->mCountReset = beatLength;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPositional__8cBXAudioiPCciPC6t4vect);
#ifdef SKIP_ASM
// Queues a file on a stream and, given a position, plays it there; returns the queue's handle.
int cBXAudio::PlayPositional(int stream, const char* name, int offset, const t4vect* position)
{
    int handle = STREAM_Queue(stream, 0, name, offset);
    if (position) {
        OPTS_Open();
        OPTS_Position(position);
        OPTS_Vanish(50.0f);
        OPTS_Viewport(GetClosestCamera(const_cast<t4vect*>(position)));
        cBankMonitorInstance* instance = BANKMONITOR_Create(handle, 127, MONITOR_STREAM);
        if (instance) {
            instance->SetStream(STREAM_GetInstance(stream), name, offset);
        }
        OPTS_Close();
    }
    return handle;
}
#endif

INCLUDE_ASM("sound/bxaudio", Calc3DPos__8cBXAudioPC20cBankMonitorInstanceP11SNDPLAYOPTS);
#ifdef SKIP_ASM
// 90.66%: checked against the assembly; the behaviour is the same; the order of the vector copy and the constant loads
// Gives the sound its direction as its view's camera hears it, and returns the square of its distance in metres.
float cBXAudio::Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts)
{
    cGame* game = D_002852F8.Game;
    if (game == 0) {
        return 1.0f;
    }
    t3Vector pos = asVector3(game->func_00181D40(instance->mViewport)->View.Matrix *
                             t4Vector(asVector3(static_cast<const t4Vector&>(*instance->mPosition)), 1.0f));
    pos.Vector.Z += -100.0f;
    pos.Vector.Y += 25.0f;
    pos *= 0.01f;
    if (gGameData.Unknown072C) {
        opts->azimuth = 0;
        opts->elevation = 0;
    } else {
        opts->azimuth = EA::Math::floatToInt(EA::Math::fATan2(pos.Vector.X, pos.Vector.Z) * (32768.0f / 3.1415927f));
        opts->elevation = static_cast<int>(
            EA::Math::fATan2(pos.Vector.Y, EA::Math::fSqrt(pos.Vector.X * pos.Vector.X + pos.Vector.Z * pos.Vector.Z)) *
            (32768.0f / 3.1415927f));
    }
    return pos.Vector.X * pos.Vector.X + pos.Vector.Y * pos.Vector.Y + pos.Vector.Z * pos.Vector.Z;
}
#endif

INCLUDE_ASM("sound/bxaudio", SFX_Play2D__8cBXAudioii);
#ifdef SKIP_ASM
int cBXAudio::SFX_Play2D(int Bank, int Patch)
{
    SFX_Begin(Bank, Patch);
    OPTS_VolControl(&Unknown8B6E4);
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", GetFocusRider__8cBXAudio);
#ifdef SKIP_ASM
cBoarder* cBXAudio::GetFocusRider()
{
    for (int i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        cGame* game = D_002852F8.getGame();
        if (game->Replay && game->Replay->isPlayback()) {
            if (game->Replay->isCameraTarget(game->getRider(i))) {
                return D_002852F8.getGame()->getRider(i);
            }
        } else if (D_002852F8.getGame()->isFocusRider(i)) {
            return D_002852F8.getGame()->getRider(i);
        }
    }
    return D_002852F8.getGame()->getRider(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", Update__8cBXAudiof);
#ifdef SKIP_ASM
// The audio system's update: the wind and the music's level, then the update state's own work.
void cBXAudio::Update(float time)
{
    cController::Update(time);
    if (D_002852F8.Game == 0) {
        return;
    }
    UpdateJumpFade();
    switch (mAudioUpdateState) {
    case 2:
        if (STREAM_Requests(2) < 4) {
            SetAudioUpdateState(3);
        }
        return;
    case 3:
        if (SPCH_GetEventCount(0) < 2) {
            SayRoundIntro();
            SayTrackIntro();
        }
        if (STREAM_Requests(2) < 2) {
            int track = (SndRand() & 0x7FFF) * 8 / 0x7FFF + 8;
            if (gGameData.Roster.Track == 9) {
                track = UnknownA421C++;
                if (UnknownA421C >= 16) {
                    UnknownA421C = 0;
                }
            }
            STREAM_Queue(2, 0, track, 0);
        }
        return;
    case 4:
        if (SPCH_GetEventCount(0) < 2) {
            SayRoundIntro();
            SayTrackIntro();
        }
        if (STREAM_Requests(2) < 2) {
            int track = (SndRand() & 0x7FFF) * 8 / 0x7FFF + 8;
            if (gGameData.Roster.Track == 9) {
                track = UnknownA421C++;
                if (UnknownA421C >= 16) {
                    UnknownA421C = 0;
                }
            }
            STREAM_Queue(2, 0, track, 0);
        }
        return;
    case 5:
        return;
    case 6: {
        int numRiders = D_002852F8.getGame()->AI->getNumRiders();
        if (numRiders >= 2) {
            int level = 99 - (GetFocusRider()->RaceRanking - 1) * 99 / (numRiders - 1);
            level = SNDOPTS_MAX(SNDOPTS_MIN(level, 99), 0);
            SetControl(level);
        } else if (gGameData.Roster.Track != 10) {
            float speed = GetFocusRider()->BoostPowerBar * 1.5f;
            float level = SNDOPTS_FMAX(SNDOPTS_MIN(speed, 1.0f), 0.0f);
            SetControl(EA::Math::floatToInt(level * 99.0f));
        }
        break;
    }
    default:
        return;
    }
    PlayHistoryUpdate();
}
#endif

INCLUDE_ASM("sound/bxaudio", FrontEndLoad__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::FrontEndLoad()
{
    BeatVolume = Unknown8B6DC;
    UnknownA4224 = -1;
    SetAudioUpdateState(1);
    gMusicVolumeScale = 1.0f;
    gSfxVolumeScale = 1.0f;
    BANK_SyncLoad(0, "|data\\audio\\zbxfe.bnk", 0x10);
    BANK_SyncLoad(5, "|data\\audio\\charspfe.bnk", 0x10);
    SPEECH_Init();
    SPEECH_CreateChannel(0, 0, "FE", &Unknown8B6E0, -1);
    SPEECH_SetSync(0, 0);
    MUSIC_Play("MENU", 6, &Unknown8B6DC);
    sendUrgentEvent(0);
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", fadeOutMusic__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::fadeOutMusic()
{
    MUSIC_FadeOut(1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", isNarratorDone__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::isNarratorDone()
{
    return STREAM_Requests(0) == 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", FrontEndPurge__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::FrontEndPurge()
{
    MUSIC_Stop();
    SPEECH_Deinit();
    SetAudioUpdateState(0);
    ASYNCSYS_CancelCurrent();
    BANK_UnLoad(6);
    BANK_UnLoad(5);
    BANK_UnLoad(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginWind__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::BeginWind()
{
    SFX_Begin(1, 0x70);
    mWindVolume = 0.0f;
    OPTS_VolControl(&mWindVolume);
    OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWind));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Surface__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// The surface sound type of the ground the rider is on (a raw surface code mapped to 0-8).
int cBXAudio::Surface(cBoarder* rider)
{
    int surface;
    if (rider->MotionState == MS_Railslide) {
        surface = RailSurface;
    } else {
        surface = rider->SurfaceType;
    }
    switch (surface) {
    case 0:
    case 3:
        return SOUND_SURFACE_POWDER;
    case -1:
    case 1:
    case 7:
    case 8:
    case 18:
        return SOUND_SURFACE_PACK;
    case 2:
        return SOUND_SURFACE_LOOSE;
    case 5:
    case 6:
        return SOUND_SURFACE_ICE;
    case 9:
    case 10:
    case 11:
        return SOUND_SURFACE_ROCK;
    case 12:
        return SOUND_SURFACE_WOOD;
    case 13:
        return SOUND_SURFACE_METAL;
    case 14:
        return 8;
    }
    return SOUND_SURFACE_PACK;
}
#endif

INCLUDE_ASM("sound/bxaudio", SetAudioUpdateState__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SetAudioUpdateState(int value)
{
    if (mAudioUpdateState != value) {
        mAudioUpdateState = value;
        switch (value) {
        case 3:
            SayEventIntro();
            SPEECH_Play(0);
            break;
        case 5:
            STREAM_Queue(2, 0, 0x10, 0);
            break;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", CameraInRange__8cBXAudioRC8t4Vectorf);
#ifdef SKIP_ASM
int cBXAudio::CameraInRange(const t4Vector& Pos, float Dist)
{
    float rangeSq = Dist * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < D_002852F8.getGame()->NumViews; view++) {
        t4vect* camera = &D_002852F8.getGame()->func_00181D40(view)->View.Position;
        t3Vector offset(camera->Vector.X - Pos.Vector.X, camera->Vector.Y - Pos.Vector.Y,
                        camera->Vector.Z - Pos.Vector.Z);
        if (offset.Vector.X * offset.Vector.X + offset.Vector.Y * offset.Vector.Y + offset.Vector.Z * offset.Vector.Z <
            rangeSq) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", InCameraView__8cBXAudioRC8t4Vectorf);
#ifdef SKIP_ASM
int cBXAudio::InCameraView(const t4Vector& Pos, float Dist)
{
    float rangeSq = Dist * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < D_002852F8.getGame()->NumViews; view++) {
        t4vect* camera = &D_002852F8.getGame()->func_00181D40(view)->View.Position;
        t3Vector offset(camera->Vector.X - Pos.Vector.X, camera->Vector.Y - Pos.Vector.Y,
                        camera->Vector.Z - Pos.Vector.Z);
        if (offset.Vector.X * offset.Vector.X + offset.Vector.Y * offset.Vector.Y + offset.Vector.Z * offset.Vector.Z <
                rangeSq &&
            offset.Vector.Z > 0.0f) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetClosestCamera__8cBXAudioP6t4vect);
#ifdef SKIP_ASM
// 93.6%: checked against the assembly; the behaviour is the same; the registers that hold the two difference vectors
int cBXAudio::GetClosestCamera(t4vect* Pos)
{
    const t4Vector& pos = *static_cast<t4Vector*>(Pos);
    cGame* game = D_002852F8.Game;
    t3Vector toFirst = asVector3(game->Views[0].View.Position - pos);
    ASSERT(Pos);
    t3Vector toSecond = asVector3(game->Views[1].View.Position - pos);
    float firstSq = toFirst.Vector.X * toFirst.Vector.X + toFirst.Vector.Y * toFirst.Vector.Y +
                    toFirst.Vector.Z * toFirst.Vector.Z;
    float secondSq = toSecond.Vector.X * toSecond.Vector.X + toSecond.Vector.Y * toSecond.Vector.Y +
                     toSecond.Vector.Z * toSecond.Vector.Z;
    if (firstSq < secondSq) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetClosestCamera__8cBXAudioPC8cBoarder);
#ifdef SKIP_ASM
int cBXAudio::GetClosestCamera(const cBoarder* rider)
{
    if (rider->Driver == kDriver_Player) {
        return rider->ViewIndex;
    }
    if (D_002852F8.getGame()->NumViews == 1) {
        return 0;
    }
    return GetClosestCamera(const_cast<t4vect*>(static_cast<const t4vect*>(&rider->Position)));
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginChatter__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BeginChatter(cBoarder* rider)
{
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(1, 0);
        OPTS_Vol(0);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleChatter));
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Vanish(45.0f);
        OPTS_Radius(45.0f);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginGlide__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::BeginGlide(cBoarder* rider, int surface)
{
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(1, surface * kBoardSoundsPerSurface + kBoardSound_PlayerGlide);
        OPTS_Vol(0);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleGlide));
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Vanish(45.0f);
        OPTS_Radius(45.0f);
        SFX_End();
    } else {
        SFX_Begin(1, surface * kBoardSoundsPerSurface + kBoardSound_AIGlide);
        OPTS_Vol(0);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleAIGlide));
        OPTS_Ptr(rider);
        OPTS_Vanish(65.0f);
        OPTS_Radius(65.0f);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginCarve__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::BeginCarve(cBoarder* rider, int surface)
{
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(1, surface * kBoardSoundsPerSurface + kBoardSound_Carve);
        OPTS_Vol(0);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleCarve));
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Vanish(45.0f);
        OPTS_Radius(45.0f);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginAllRiderSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::BeginAllRiderSound()
{
    StopAllRiderSounds();
    for (int i = 0; i < D_002852F8.getGame()->AI->getNumRiders(); i++) {
        BeginRiderSound(D_002852F8.getGame()->getRider(i));
    }
    BeginWind();
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginRiderSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BeginRiderSound(cBoarder* rider)
{
    int state = rider->MotionState;
    int surface = Surface(rider);
    rider->SoundMotionState = state;
    rider->Unknown78C = state;
    rider->GlideSurface = surface;
    rider->CarveSurface = surface;
    BeginChatter(rider);
    BeginGlide(rider, surface);
    BeginCarve(rider, surface);
}
#endif

INCLUDE_ASM("sound/bxaudio", StopAllRiderSounds__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopAllRiderSounds()
{
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWind));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleChatter));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleGlide));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleAIGlide));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleCarve));
    MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadBoardPrograms__8cBXAudio);
#ifdef SKIP_ASM
// Loads the programs of the glide, AI glide and carve sounds for each of the nine surfaces.
void cBXAudio::LoadBoardPrograms()
{
    FileParser file("data/config/snow.inf", 0);
    FreeBoardPrograms();
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_PACK], &file, "PACK", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_POWDER], &file, "POWDER", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_LOOSE], &file, "LOOSE", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_ICE], &file, "ICE", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_METAL], &file, "METAL", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_WOOD], &file, "WOOD", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_RAIL], &file, "RAIL", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_ROCK], &file, "ROCK", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_GLASS], &file, "GLASS", "GLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_PACK], &file, "PACK", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_POWDER], &file, "POWDER", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_LOOSE], &file, "LOOSE", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_ICE], &file, "ICE", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_METAL], &file, "METAL", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_WOOD], &file, "WOOD", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_RAIL], &file, "RAIL", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_ROCK], &file, "ROCK", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_GLASS], &file, "GLASS", "AIGLIDE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_PACK], &file, "PACK", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_POWDER], &file, "POWDER", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_LOOSE], &file, "LOOSE", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_ICE], &file, "ICE", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_METAL], &file, "METAL", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_WOOD], &file, "WOOD", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_RAIL], &file, "RAIL", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_ROCK], &file, "ROCK", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_GLASS], &file, "GLASS", "CARVE");
}
#endif

INCLUDE_ASM("sound/bxaudio", InGameInit__8cBXAudio);
#ifdef SKIP_ASM
// 98.59%: checked against the assembly; the behaviour is the same; a delay slot in the lower-casing loops and the
// order of the two counts in the skip loops
// Starts a course's sound: its speech channels, its banks and its music.
void cBXAudio::InGameInit()
{
    UnknownA4220 = -1;
    ClearBankUse();
    for (int i = 0; i < 6; i++) {
        RiderSoundHandles[i] = -1;
    }
    SPEECH_Init();
    SPEECH_CreateChannel(1, 3, "CHARSPCH", &Unknown8B6E0, -1);
    char speaker[0x40];
    int speakerCourse = reinterpret_cast<tAudioGameCourse*>(D_002852F8.getGame())->Unknown08;
    libc__strcpy_newlib_(speaker, getModelEntryName(&D_002852F8.ModelNames, speakerCourse));
    for (char* p = speaker; *p; p++) {
        *p = toUpper(*p);
    }
    SPEECH_CreateChannel(0, 0, speaker, &Unknown8B6E0, 2);
    if (gGameData.Roster.Track >= 0 && isBelow(gGameData.Roster.Track, 9)) {
        SPEECH_LoadConfig(0, "AMATEUR");
    }
    LoadBoardPrograms();

    int length = 0;
    char course[0x40];
    int courseNumber = reinterpret_cast<tAudioGameCourse*>(D_002852F8.getGame())->Unknown08;
    libc__strcpy_newlib_(course, getModelEntryName(&D_002852F8.ModelNames, courseNumber));
    for (char* p = course; *p; p++) {
        *p = toUpper(*p);
        length++;
    }
    SetSectionSongs(course);
    D_002852F8.getGame()->DebugMenu->SoundMenu.fillSongList();
    courseNumber = reinterpret_cast<tAudioGameCourse*>(D_002852F8.getGame())->Unknown08;
    libc__strcpy_newlib_(course, getModelEntryName(&D_002852F8.ModelNames, courseNumber));
    makeLower(course + length);

    char basePath[0x20];
    NumBankNames = 0;
    {
        FileParser file("data/config/banks.inf", 0x10);
        char value[0x40];
        char path[0x40];
        int sfxLevel = -1;
        int musicLevel = -1;
        gSfxVolumeScale = 1.0f;
        gMusicVolumeScale = 1.0f;
        if (file.FindSection("LEVELSCALING")) {
            while (!file.IsEOF()) {
                file.GetName();
                file.AssignInt("SFXLEVEL", &sfxLevel);
                file.AssignInt("MUSICLEVEL", &musicLevel);
            }
        }
        if (sfxLevel >= 0 && sfxLevel <= 100) {
            gSfxVolumeScale = sfxLevel / 100.0f;
        }
        if (musicLevel >= 0 && musicLevel <= 100) {
            gMusicVolumeScale = musicLevel / 100.0f;
        }
        file.rewind();
        if (file.FindSection("GLOBAL")) {
            while (!file.IsEOF()) {
                file.GetName();
                file.AssignString("BASEPATH", basePath);
            }
        }
        file.rewind();
        char* section;
        while ((section = file.FindNextSection()) != 0) {
            makeLower(section);
            if (func_0025C288(course, section)) {
                while (!file.IsEOF()) {
                    char* name = file.GetName();
                    if (stricmp_(name, "MAIN") == 0) {
                        file.AssignString("MAIN", value);
                        sprintf(path, "%s%s", basePath, value);
                        BANK_SyncLoad(1, path, 0x10);
                    } else if (stricmp_(name, "BANK") == 0) {
                        file.AssignString("BANK", value);
                        sprintf(path, "%s%s", basePath, value);
                        BANK_SyncLoad(2, path, 0x10);
                    } else if (stricmp_(name, "CROWD") == 0) {
                        file.AssignString("CROWD", value);
                        sprintf(path, "%s%s", basePath, value);
                        BANK_SyncLoad(3, path, 0x10);
                    } else if (stricmp_(name, "SWAP") == 0) {
                        file.AssignString("SWAP", value);
                        sprintf(path, "%s%s", basePath, value);
                        libc__strcpy_newlib_(BankNames[NumBankNames++], path);
                    } else {
                        BXAUDIO_ASSERT(0, 0x5C5);
                    }
                }
            }
        }
    }
    ResumeAudio();
    UnloadLoadingScreenBank();
    if (gGameData.getMode() == 6) {
        cBoarder* rider = reinterpret_cast<tAudioUnknownGame2C*>(D_002852F8.getGame()->LessonMan)->Unknown40;
        switch (reinterpret_cast<tAudioRiderCharacter*>(rider->Entry)->Unknown24) {
        default:
        case 3:
        case 5:
            BANK_SyncLoad(5, "|data\\audio\\Mac_WarmUp.bnk", 0);
            break;
        case 4:
            BANK_SyncLoad(5, "|data\\audio\\Moby_WarmUp.bnk", 0);
            break;
        case 2:
            BANK_SyncLoad(5, "|data\\audio\\Jurgen_WarmUp.bnk", 0);
            break;
        case 6:
            BANK_SyncLoad(5, "|data\\audio\\JP_WarmUp.bnk", 0);
            break;
        case 1:
            BANK_SyncLoad(5, "|data\\audio\\KaoriWrmUp.bnk", 0);
            break;
        }
        int skip = (SndRand() & 0x7FFF) * 0x15 / 0x7FFF;
        while (skip != 0) {
            MUSIC_NextSong();
            skip--;
        }
        StartMusic();
        SetControl(BXrand() % 100);
    } else {
        int skip = (SndRand() & 0x7FFF) * 0x15 / 0x7FFF;
        while (skip != 0) {
            MUSIC_NextSong();
            skip--;
        }
        StartMusic();
        MUSIC_Pause();
        StartAmbience(0);
    }
    SetAudioUpdateState(2);
}
#endif

INCLUDE_ASM("sound/bxaudio", InGamePurge__8cBXAudio);
#ifdef SKIP_ASM
// Ends a course's sound: stops everything, unloads the course's banks and shuts the speech down.
void cBXAudio::InGamePurge()
{
    StopAllRiderSounds();
    FreeBoardPrograms();
    SetAudioUpdateState(0);
    StopAmbience();
    MUSIC_Stop();
    STREAM_Destroy(2);
    ASYNCSYS_CancelCurrent();
    BANK_UnLoad(5);
    BANK_UnLoad(6);
    BANK_UnLoad(4);
    BANK_UnLoad(3);
    BANK_UnLoad(2);
    while (BANKMONITOR_GetHandle(UnknownA4220)) {
        SYNCTASK_run(0);
        Update(1.0f / 60.0f);
    }
    BANK_UnLoad(1);
    SPEECH_Deinit();
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", RestartEvent__8cBXAudio);
#ifdef SKIP_ASM
// Restarts a course's sound.
void cBXAudio::RestartEvent()
{
    SetAudioUpdateState(5);
    StopAllRiderSounds();
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cBankSys::Play2DCallback));
    BANKMONITOR_DestroyAll();
    StopAmbience();
    gpBXAudio->STREAM_Purge(2);
    gpBXAudio->ClearAndPurge(0);
    gpBXAudio->ClearAndPurge(1);
    gpBXAudio->STREAM_SetBaseVolume(2, 0x7F);
    gpBXAudio->STREAM_SetBaseVolume(0, 0x7F);
    gpBXAudio->STREAM_SetBaseVolume(3, 0x7F);
    ResumeAudio();
    if (gGameData.getMode() != 6) {
        MUSIC_Stop();
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            MUSIC_NextSong();
        }
        StartMusic();
        MUSIC_Pause();
    }
    switch (gGameData.getMode()) {
    case 4:
    case 5:
        SetAudioUpdateState(2);
        StartAmbience(1);
        break;
    }
    if (mTurboRef > 0) {
        BANKMONITOR_StopHandle(Unknown8BB70);
    }
    mTurboRef = 0;
    PlayHistoryTimeout(1);
    PlayHistoryAdd(1, 0, mCounter + 3000, 0);
}
#endif

INCLUDE_ASM("sound/bxaudio", SetMasterVolume__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::SetMasterVolume(float value)
{
    Unknown8B6D8 = BXAUDIO_CLAMP(value, 0.0f, 1.0f);
    SNDmastervol(static_cast<signed char>(Unknown8B6D8 * 127.0f));
}
#endif

INCLUDE_ASM("sound/bxaudio", SetMusicVolume__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::SetMusicVolume(float value)
{
    Unknown8B6DC = BXAUDIO_CLAMP(value, 0.0f, 1.0f);
    updateVolume();
}
#endif

INCLUDE_ASM("sound/bxaudio", SetSpeechVolume__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::SetSpeechVolume(float value)
{
    Unknown8B6E0 = BXAUDIO_CLAMP(value, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", SetSpeechAmount__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::SetSpeechAmount(float value)
{
    Unknown8B6E4 = BXAUDIO_CLAMP(value, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", IncMasterVolume__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::IncMasterVolume()
{
    SetMasterVolume(Unknown8B6D8 + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", IncMusicVolume__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::IncMusicVolume()
{
    SetMusicVolume(Unknown8B6DC + 1.0f / 11.0f);
    updateVolume();
}
#endif

INCLUDE_ASM("sound/bxaudio", IncSpeechVolume__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::IncSpeechVolume()
{
    SetSpeechVolume(Unknown8B6E0 + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", IncSpeechAmount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::IncSpeechAmount()
{
    SetSpeechAmount(Unknown8B6E4 + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", DecMasterVolume__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::DecMasterVolume()
{
    SetMasterVolume(Unknown8B6D8 - 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", DecMusicVolume__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::DecMusicVolume()
{
    SetMusicVolume(Unknown8B6DC - 1.0f / 11.0f);
    updateVolume();
}
#endif

INCLUDE_ASM("sound/bxaudio", DecSpeechVolume__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::DecSpeechVolume()
{
    SetSpeechVolume(Unknown8B6E0 - 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", DecSpeechAmount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::DecSpeechAmount()
{
    SetSpeechAmount(Unknown8B6E4 - 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFrontEndSelect__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFrontEndSelect()
{
    SFX_Play2D(0, 0x14);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFrontEndForward__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFrontEndForward()
{
    SFX_Play2D(0, 0x20);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFrontEndBack__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFrontEndBack()
{
    SFX_Play2D(0, 0x20);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayCharacterMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayCharacterMove()
{
    BANKMONITOR_StopHandle(UnknownA4224);
    UnknownA4224 = SFX_Play2D(0, 0x11);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayValueLimit__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayValueLimit()
{
    SFX_Play2D(0, 0x12);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayValueChange__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayValueChange()
{
    SFX_Play2D(0, 0x14);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayListMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayListMove()
{
    SFX_Play2D(0, 0x14);
}
#endif

INCLUDE_ASM("sound/bxaudio", GetCurrSetVolume__8cBXAudioi);
#ifdef SKIP_ASM
float cBXAudio::GetCurrSetVolume(int which)
{
    switch (which) {
    case 2:
        return Unknown8B6D8;
    case 3:
        return Unknown8B6E0;
    case 4:
        return Unknown8B6E4;
    case 5:
        return Unknown8B6DC;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayVolumeSample__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::PlayVolumeSample(int value)
{
    switch (value) {
    case 1:
    case 2:
        PlayVolumeSample(3);
        PlayVolumeSample(4);
        PlayVolumeSample(5);
        break;
    case 3:
        SFX_Begin(0, 0x15);
        OPTS_VolControl(&Unknown8B6E0);
        SFX_End();
        break;
    case 4:
        SFX_Begin(0, 0x14);
        OPTS_VolControl(&Unknown8B6E4);
        SFX_End();
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayVolumeTick__8cBXAudioi);
#ifdef SKIP_ASM
// Plays the menu's tick, at the volume setting being changed.
void cBXAudio::PlayVolumeTick(int which)
{
    switch (which) {
    case 2:
        SFX_Begin(1, 0x7C);
        SFX_End();
        break;
    case 3:
        SFX_Begin(1, 0x7C);
        OPTS_VolControl(&Unknown8B6E0);
        SFX_End();
        break;
    case 4:
        SFX_Begin(1, 0x7C);
        OPTS_VolControl(&Unknown8B6E4);
        SFX_End();
        break;
    case 5:
        SFX_Begin(1, 0x7C);
        OPTS_VolControl(&Unknown8B6DC);
        SFX_End();
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuSelect__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuSelect()
{
    SFX_Begin(1, 0x7C);
    OPTS_VolControl(&Unknown8B6E4);
    OPTS_Bend(0x5C);
    UnknownA4220 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuMove()
{
    SFX_Begin(1, 0x7C);
    OPTS_VolControl(&Unknown8B6E4);
    UnknownA4220 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuBack__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuBack()
{
    SFX_Begin(1, 0x7C);
    OPTS_VolControl(&Unknown8B6E4);
    OPTS_Bend(0x18);
    UnknownA4220 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReplayPanelMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayReplayPanelMove()
{
    SFX_Begin(1, 0x7D);
    OPTS_VolControl(&Unknown8B6E4);
    UnknownA4220 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReplayCameraChange__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayReplayCameraChange()
{
    SFX_Begin(1, 0x7F);
    OPTS_VolControl(&Unknown8B6E4);
    UnknownA4220 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadLoadingScreenBank__8cBXAudio);
#ifdef SKIP_ASM
// Loads the loading screen's bank (bank 4) into the loop bank's buffer, waits for it and plays its first sound.
void cBXAudio::LoadLoadingScreenBank()
{
    ASYNCSYS_QueueLoad("|data\\audio\\loadscreen.bnk", 4, mLoopBank, sizeof(mLoopBank));
    while (cBankManager::mBank[4].mBankStatus == LOADING) {
        SYNCTASK_run(0);
        Update(1.0f / 60.0f);
    }
    SFX_Begin(4, 0);
    OPTS_VolControl(&Unknown8B6DC);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", UnloadLoadingScreenBank__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::UnloadLoadingScreenBank()
{
    ASYNCSYS_Cancel(4);
    BANK_UnLoad(4);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartPreraceAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartPreraceAmbience()
{
    SetAudioUpdateState(4);
}
#endif

INCLUDE_ASM("sound/bxaudio", EndPreraceAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::EndPreraceAmbience()
{
    STREAM_Queue(2, 1000, 0x10, 0);
    SetAudioUpdateState(5);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartAmbience__8cBXAudioi);
#ifdef SKIP_ASM
// 98.49%: checked against the assembly; the behaviour is the same; the order of the track's load and the store before
// it
// Starts the music: the song's bank named for the course, a stream for it and the first tracks.
void cBXAudio::StartAmbience(int flag)
{
    char name[0x40];
    int course = reinterpret_cast<tAudioGameCourse*>(D_002852F8.getGame())->Unknown08;
    libc__strcpy_newlib_(name, getModelEntryName(&D_002852F8.ModelNames, course));
    makeLower(name);
    FileParser file("data/config/intromus.inf", 0x10);
    char path[0x40];
    char value[0x40];
    int SongFileFound = 0;
    char* section;
    while ((section = file.FindNextSection()) != 0) {
        makeLower(section);
        if (func_0025C288(name, section) && !file.IsEOF()) {
            if (stricmp_(file.GetName(), "SONG") == 0) {
                file.AssignString("SONG", value);
                SongFileFound = 1;
                sprintf(path, "data/audio/%s", value);
            }
            break;
        }
    }
    if (!SongFileFound) {
        return;
    }
    BXAUDIO_ASSERT(SongFileFound, 0x7D1);
    STREAM_Create(2, &Unknown8B6DC, 0x10, 0x20000);
    STREAM_SetBigFile(2, path);
    int track = gGameData.Roster.Track;
    UnknownA421C = 0;
    if (track != 9) {
        if (flag == 0) {
            int first = (SndRand() & 0x7FFF) * 3 / 0x7FFF;
            int second = (SndRand() & 0x7FFF) * (5 - first) / 0x7FFF + first + 1;
            STREAM_Queue(2, 0x3E8, first, 0);
            STREAM_Queue(2, 0x3E8, second, 0);
            for (int i = 0; i < 2; i++) {
                STREAM_Queue(2, 0x3E8, (SndRand() & 0x7FFF) * 4 / 0x7FFF + 4, 0);
            }
        } else {
            STREAM_Queue(2, 0x3E8, (SndRand() & 0x7FFF) * 4 / 0x7FFF + 4, 0);
        }
    }
    SPEECH_SetSync(0, 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", StopAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopAmbience()
{
    STREAM_Destroy(2);
    SPEECH_SetSync(0, 0);
    if (AmbienceMem) {
        REAL__MEM_free(AmbienceMem);
    }
    AmbienceMem = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", StartMusic__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartMusic()
{
    MUSIC_Play(0, 6, &Unknown8B6DC);
    sendUrgentEvent(0);
    SetControl(0x50);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartEvent__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartEvent()
{
    mAudioPaused = 0;
    SetAudioUpdateState(6);
    StopAllRiderSounds();
    StopAmbience();
    if (gGameData.Roster.Mode == 6) {
        SetControl(BXrand() % 100);
    } else {
        if (ReplayMode()) {
            StartMusic();
        } else {
            sendUrgentEvent(0);
        }
        MUSIC_Resume();
    }
    BeginAllRiderSound();
    SayEventStart();
}
#endif

INCLUDE_ASM("sound/bxaudio", OnAnimStarted__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::OnAnimStarted(int event)
{
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayRiderPatch__8cBXAudioP8cBoarderUc);
#ifdef SKIP_ASM
// Plays one of a rider's sounds: below 0x80 a patch of bank 1 at the rider, else (but for 0xFF) a patch of bank 5.
void cBXAudio::PlayRiderPatch(cBoarder* rider, unsigned char sound)
{
    if (static_cast<signed char>(sound) >= 0) {
        SFX_Begin(1, sound);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Vanish(45.0f);
        SFX_End();
    } else if (sound < 0xFF) {
        SFX_Begin(5, sound - 0x80);
        OPTS_VolControl(&Unknown8B6E0);
        Unknown8BB40 = SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001FD340__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_001FD340()
{
    BANKMONITOR_StopHandle(Unknown8BB40);
}
#endif

INCLUDE_ASM("sound/bxaudio", PauseAudio__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PauseAudio()
{
    if (mAudioPaused == 0) {
        mAudioPaused = 1;
        cMonitor::mPaused = 1;
        BANKMONITOR_Pause();
        MUSIC_Pause();
        STREAM_Pause();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPauseSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPauseSound()
{
    SFX_Play2D(1, 0x7E);
}
#endif

INCLUDE_ASM("sound/bxaudio", ResumeAudio__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::ResumeAudio()
{
    if (mAudioPaused) {
        mAudioPaused = 0;
        STREAM_Resume();
        MUSIC_Resume();
        BANKMONITOR_Resume();
        cMonitor::mPaused = 0;
        BANKMONITOR_CameraChange();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryExists__8cBXAudioi);
#ifdef SKIP_ASM
int cBXAudio::PlayHistoryExists(int instance)
{
    int used = mPlayHistory.Used();
    for (int i = 0; i < used; i += 4) {
        if (instance == mPlayHistory.Peek(i)) {
            int handle = mPlayHistory.Peek(i + 1);
            if (handle == 0 || BANKMONITOR_GetHandle(handle)) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryUpdate__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayHistoryUpdate()
{
    int count = mPlayHistory.Used();
    for (int i = 0; i < count; i++) {
        int instance = mPlayHistory.Pop();
        int handle = mPlayHistory.Pop();
        int time = mPlayHistory.Pop();
        int stop = mPlayHistory.Pop();
        if (handle != 0 && !BANKMONITOR_GetHandle(handle)) {
            continue;
        }
        if (mCounter < time) {
            mPlayHistory.Push(instance);
            mPlayHistory.Push(handle);
            mPlayHistory.Push(time);
            mPlayHistory.Push(stop);
        } else if (stop) {
            BANKMONITOR_StopHandle(handle);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryAdd__8cBXAudioiiii);
#ifdef SKIP_ASM
void cBXAudio::PlayHistoryAdd(int instance, int handle, int time, int stop)
{
    if (mPlayHistory.Full()) {
        mPlayHistory.Pop();
        BANKMONITOR_StopHandle(mPlayHistory.Pop());
        mPlayHistory.Pop();
        mPlayHistory.Pop();
    }
    mPlayHistory.Push(instance);
    mPlayHistory.Push(handle);
    mPlayHistory.Push(time);
    mPlayHistory.Push(stop);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryTimeout__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::PlayHistoryTimeout(int instance)
{
    int count = mPlayHistory.Used(); // as retail: not divided by the 4 words of an entry
    for (int i = 0; i < count; i++) {
        int entryInstance = mPlayHistory.Pop();
        int handle = mPlayHistory.Pop();
        int time = mPlayHistory.Pop();
        int stop = mPlayHistory.Pop();
        if (instance == entryInstance) {
            if (stop) {
                BANKMONITOR_StopHandle(handle);
            }
        } else {
            mPlayHistory.Push(entryInstance);
            mPlayHistory.Push(handle);
            mPlayHistory.Push(time);
            mPlayHistory.Push(stop);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001FDF10__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_001FDF10(int value)
{
    if (value == 7) {
        MUSIC_Event(7);
        SetControl(99);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001FDF58__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_001FDF58(int value)
{
    value++;
    if (value > 7) {
        value = 7;
    }
    if (value < 1) {
        value = 1;
    }
    MUSIC_Event(value);
    SetControl(99);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001FDFA0__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_001FDFA0(int value)
{
    int patch = SNDOPTS_MAX(SNDOPTS_MIN(value + 0x50, 0x51), 0x50);
    SFX_Begin(2, patch);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", RiderCollision__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// Two riders bump into each other: louder the faster they go together.
void cBXAudio::RiderCollision(cBoarder* rider, cBoarder* other)
{
    const t4Vector& pos = rider->Position;
    if (!CameraInRange(pos, 45.0f) || !InCameraView(pos, 45.0f)) {
        return;
    }
    if (!PlayHistoryExists(reinterpret_cast<int>(rider))) {
        int vol = interpolateSoundCurve(3, static_cast<int>(rider->Unknown160 + other->Unknown160));
        SFX_Begin(1, 0x52);
        OPTS_Vol(vol);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Vanish(45.0f);
        OPTS_Viewport(GetClosestCamera(&rider->Position));
        OPTS_Position(&rider->Position);
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(rider), handle, mCounter + 50, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WallCollision__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WallCollision(cBoarder* rider)
{
    if (!PlayHistoryExists(reinterpret_cast<int>(rider))) {
        SFX_Begin(1, 0x51);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Vanish(45.0f);
        OPTS_Viewport(GetClosestCamera(&rider->Position));
        OPTS_Position(&rider->Position);
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(rider), handle, mCounter + 50, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", SayRiderWipeout__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// The rider is passed on; cBXAudio::SayWipeout is in sound/bxspeech.
void cBXAudio::SayRiderWipeout(cBoarder* rider)
{
    SayWipeout(rider);
}
#endif

INCLUDE_ASM("sound/bxaudio", WorldSound__8cBXAudioP15tInstanceRecordi);
#ifdef SKIP_ASM
// 95.66%: checked against the assembly; the behaviour is the same; the registers and order of the position's four
// loads
void cBXAudio::WorldSound(tInstanceRecord* inst, int sound)
{
    if (PlayHistoryExists(reinterpret_cast<int>(inst))) {
        return;
    }
    const t4Matrix& transform = checkAligned(inst->m_fmTransform);
    t4Vector pos(transform.Rows[3].Vector.X, transform.Rows[3].Vector.Y, transform.Rows[3].Vector.Z,
                 transform.Rows[3].Vector.W);
    SFX_Begin(2, sound);
    OPTS_VolControl(&Unknown8B6E4);
    OPTS_Position(&pos);
    OPTS_StaticPos();
    OPTS_Vanish(100.0f);
    OPTS_Viewport(GetClosestCamera(&pos));
    int handle = SFX_End();
    PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + 50, 0);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_001FEAF8__8cBXAudioP15tInstanceRecordi);
#ifdef SKIP_ASM
void cBXAudio::func_001FEAF8(tInstanceRecord* inst, int sound)
{
    cControllerNode* node = inst->m_pActiveNode;
    if (node) {
        node->getBounds();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", CountdownBeep__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::CountdownBeep()
{
    SFX_Play2D(1, 0x4E);
}
#endif

INCLUDE_ASM("sound/bxaudio", Punch__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
void cBXAudio::Punch(cBoarder* puncher, cBoarder* victim)
{
    if (GetFocusRider() == puncher) {
        int now = D_002852F8.Unknown6DC;
        if (now - gLastPunchSoundTick > 120) {
            SFX_Begin(1, 0x5B);
            OPTS_VolControl(&Unknown8B6E4);
            SFX_End();
            gLastPunchSoundTick = now;
            SayBumped(victim, 2.0f);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", CollisionSound__8cBXAudioP8cBoarderP15tInstanceRecord);
#ifdef SKIP_ASM
// A rider hits an instance that has a collision sound.
void cBXAudio::CollisionSound(cBoarder* rider, tInstanceRecord* inst)
{
    if (inst->UnknownF6 < 0) {
        return;
    }
    if (GetFocusRider() == rider) {
        SayCollision(rider);
    }
    if (!CameraInRange(rider->Position, 45.0f)) {
        return;
    }
    if (!PlayHistoryExists(reinterpret_cast<int>(inst))) {
        int vol = interpolateSoundCurve(2, static_cast<int>(~rider->Velocity));
        vol = SNDOPTS_MAX(SNDOPTS_MIN(vol, 127), 0);
        SFX_Begin(2, inst->UnknownF6 % 1000);
        OPTS_Vol(vol);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_StaticPos();
        OPTS_Vanish(45.0f);
        if (inst->UnknownF6 >= 2000) {
            OPTS_Radius(45.0f);
        }
        int handle = SFX_End();
        // A sound numbered from 1000 is kept for ten more seconds and stopped then.
        bool isShort = inst->UnknownF6 < 1000;
        int counter = mCounter;
        PlayHistoryAdd(reinterpret_cast<int>(inst), handle, !isShort ? counter + 1050 : counter + 50, !isShort);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayLiftSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// The surface's sound for the player's landing (unnamed), louder the harder the board digs in.
void cBXAudio::PlayLiftSound(cBoarder* rider)
{
    if (rider->Driver != kDriver_Player) {
        return;
    }
    int vol = BXAUDIO_CLAMP(BXAUDIO_SCALE(GetSlipSpeed(rider), 1000), 64, 127);
    SFX_Begin(1, Surface(rider) * kBoardSoundsPerSurface + kBoardSound_Lift);
    OPTS_Vol(vol);
    OPTS_VolControl(&Unknown8B6E4);
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Lift__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// The rider takes off: the speech's remark for a long jump, then the surface's sound.
void cBXAudio::Lift(cBoarder* rider)
{
    if (rider->AirPredictor.getUnknown44() > 2.0f) {
        SayLift(rider);
    }
    if (rider->Driver != 1) {
        return;
    }
    int vol = BXAUDIO_CLAMP(BXAUDIO_SCALE(GetSlipSpeed(rider), 1000), 64, 127);
    SFX_Begin(1, Surface(rider) * kBoardSoundsPerSurface + kBoardSound_Lift);
    OPTS_Vol(vol);
    OPTS_VolControl(&Unknown8B6E4);
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Land__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::Land(cBoarder* rider)
{
    if (rider->Driver != kDriver_Player && !CameraInRange(rider->Position, 45.0f)) {
        return;
    }
    int curve = 0;
    if (rider->Driver != kDriver_Player) {
        curve = 1;
    }
    int vol = interpolateSoundCurve(curve, static_cast<int>(rider->LastLandSpeed));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int patch;
    if (rider->Driver == kDriver_Player) {
        patch = Surface(rider) * kBoardSoundsPerSurface + kBoardSound_PlayerLand;
    } else {
        patch = Surface(rider) * kBoardSoundsPerSurface + kBoardSound_AILand;
    }
    SFX_Begin(1, patch);
    OPTS_Vol(vol);
    OPTS_VolControl(&Unknown8B6E4);
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFlipWindUp__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::PlayFlipWindUp(cBoarder* rider)
{
    if (rider->Driver == 1) {
        SFX_Begin(1, 0x6E);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlaySpinWindUp__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::PlaySpinWindUp(cBoarder* rider)
{
    if (rider->Driver == 1) {
        SFX_Begin(1, 0x6F);
        OPTS_VolControl(&Unknown8B6E4);
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", Tweak__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::Tweak(cBoarder* rider)
{
}
#endif

INCLUDE_ASM("sound/bxaudio", FadeRiderSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::FadeRiderSound(cBoarder* rider)
{
    int handle = RiderSoundHandles[rider->AIIndex];
    if (handle != -1) {
        cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle);
        if (instance) {
            instance->Fade(0.1f, -1);
        }
        RiderSoundHandles[rider->AIIndex] = -1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00200AA8__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00200AA8(int piece)
{
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayBoostSectionFull__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayBoostSectionFull()
{
    SFX_Begin(1, 0x69);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReset__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayReset()
{
    SFX_Begin(1, 0x7B);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
    STREAM_Purge(3);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTrickLandedSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayTrickLandedSound()
{
    SFX_Begin(6, 0x40);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTrickGoalSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayTrickGoalSound()
{
    MONITOR_Create(250, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), &Unknown8B6E4, 1, 0x5F, 0x7F, 0);
    MONITOR_Create(500, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), &Unknown8B6E4, 1, 0x5F, 0x7F, 0);
    MONITOR_Create(750, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), &Unknown8B6E4, 1, 0x5F, 0x7F, 0);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFlipbookOpen__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFlipbookOpen()
{
    SFX_Begin(0, 0x40);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", StartTurboUseCheck__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::StartTurboUseCheck(cBoarder* rider)
{
    if (ReplayMode() != 0) {
        return;
    }
    if (rider->Driver == kDriver_Player) {
        MONITOR_Create(500, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), &Unknown8B6E4, 1, 0x6B, 0x7F,
                       0);
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        if (mTurboRef == 0) {
            MONITOR_Create(3000, reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck), rider, 0, 0, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboUseCheck__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cBXAudio::TurboUseCheck(cMonitorInstance* Inst)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    if (mTurboRef == 0 && rider->BoostPowerBar > 0.875f) {
        SayTurboUse(rider);
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboOn__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// A player's rider starts to use the turbo: the sound for how much there is, and a second one on request.
void cBXAudio::TurboOn(cBoarder* rider, int flag)
{
    if (ReplayMode() != 0) {
        return;
    }
    if (rider->Driver == 1) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        int patch = 0x7A;
        if (rider->BoostPowerBar > 0.66599226f) {
            patch = 0x78;
        } else if (rider->BoostPowerBar > 0.33362994f) {
            patch = 0x79;
        }
        if (mTurboRef == 0) {
            SFX_Begin(1, patch);
            OPTS_VolControl(&Unknown8B6E4);
            Unknown8BB70 = SFX_End();
        }
        if (flag) {
            SFX_Begin(1, patch - 0x30);
            OPTS_VolControl(&Unknown8B6E4);
            SFX_End();
        }
        mTurboRef++;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboOff__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::TurboOff(cBoarder* rider)
{
    if (ReplayMode() != 0) {
        return;
    }
    if (rider->Driver == 1) {
        mTurboRef--;
        BXAUDIO_ASSERT(mTurboRef >= 0, 0xAEA);
        if (mTurboRef == 0) {
            BANKMONITOR_StopHandle(Unknown8BB70);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboDeny__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::TurboDeny(cBoarder* rider)
{
    if (rider->Driver == 1) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        SFX_Begin(1, 0x6C);
        OPTS_VolControl(&Unknown8B6E4);
        SFX_End();
        SayTurboDeny();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFinishSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::PlayFinishSound(cBoarder* rider)
{
    if (!PlayHistoryExists(0) && rider->Driver == 1) {
        SFX_Begin(1, 0x6D);
        OPTS_VolControl(&Unknown8B6E4);
        int handle = SFX_End();
        PlayHistoryAdd(0, handle, mCounter + 200, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMultiplierSound__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::PlayMultiplierSound(float value)
{
    int patch = 0x74;
    if (value >= 3.0f) {
        patch = 0x75;
    }
    if (value >= 5.0f) {
        patch = 0x76;
    }
    SFX_Begin(1, patch);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTimeBonusSound__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::PlayTimeBonusSound(float value)
{
    int patch = 0x71;
    if (value >= 5.0f) {
        patch = 0x72;
    }
    if (value >= 10.0f) {
        patch = 0x73;
    }
    SFX_Begin(1, patch);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPointsCount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPointsCount()
{
    SFX_Begin(1, 0x4D);
    OPTS_VolControl(&Unknown8B6E4);
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", CheerFinish__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::CheerFinish(cBoarder* rider)
{
}
#endif

INCLUDE_ASM("sound/bxaudio", ClearBankUse__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::ClearBankUse()
{
    for (int i = 15; i >= 0; i--) {
        BankLoaded[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", FillBankNames__8cBXAudioPc);
#ifdef SKIP_ASM
void cBXAudio::FillBankNames(char* names)
{
    int i;
    for (i = 0; i < NumBankNames; i++) {
        libc__strcpy_newlib_(names + i * 0x40, BankNames[i]);
    }
    for (i = NumBankNames; i < 16; i++) {
        sprintf(&names[i * 0x40], "Unused bank %d", i);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayEmitterSound__8cBXAudioP13tAudioEmitter);
#ifdef SKIP_ASM
// 99.12%: checked against the assembly; the behaviour is the same; the order of a shift and a constant before the
// queued bank's flag is set
// Plays an emitter's sound, and returns its handle, or -1. Banks from 0x84 are loaded the first time one is wanted.
int cBXAudio::PlayEmitterSound(tAudioEmitter* emitter)
{
    int bank = emitter->Unknown38;
    if (bank >= 0x80) {
        int index = bank - 0x84;
        bank = 4;
        if (BankLoaded[index] == 0) {
            switch (cBankManager::mBank[4].mBankStatus) {
            case EMPTY:
            case USED:
                ClearBankUse();
                BANK_UnLoad(4);
                break;
            case LOADING:
                return -1;
            }
        }
        switch (BANK_Status(bank)) {
        case USED: {
            SFX_Begin(bank, emitter->Unknown3A);
            OPTS_Vol(emitter->Unknown55);
            if (emitter->isPlaced()) {
                OPTS_Position(emitter);
                OPTS_Vanish(emitter->Unknown50 / 100.0f);
            }
            OPTS_VolControl(&Unknown8B6E4);
            return SFX_End();
        }
        case EMPTY:
            BankLoaded[index] = 1;
            ASYNCSYS_QueueLoad(BankNames[index], 4, Unknown8BB78, 0x186A0);
            break;
        case LOADING:
            return -1;
        }
    } else {
        SFX_Begin(bank, emitter->Unknown3A);
        OPTS_Vol(emitter->Unknown55);
        if (emitter->isPlaced()) {
            OPTS_Position(emitter);
            OPTS_Vanish(emitter->Unknown50 / 100.0f);
        }
        OPTS_VolControl(&Unknown8B6E4);
        return SFX_End();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetSlipSpeed__FP8cBoarder);
#ifdef SKIP_ASM
int GetSlipSpeed(cBoarder* rider)
{
    int value = EA::Math::floatToInt(rider->SlipDir * rider->Velocity);
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetDigForce__FP8cBoarder);
#ifdef SKIP_ASM
int GetDigForce(cBoarder* rider)
{
    int value = EA::Math::floatToInt(rider->DigForce);
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetLeanAmount__FP8cBoarder);
#ifdef SKIP_ASM
int GetLeanAmount(cBoarder* rider)
{
    int value = EA::Math::floatToInt(rider->Lean.X * 127.0f);
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetBoardAmount__FP8cBoarder);
#ifdef SKIP_ASM
int GetBoardAmount(cBoarder* rider)
{
    int a = GetSlipSpeed(rider);
    int b = GetDigForce(rider);
    return (a >> 2) + (b << 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", GetBendAmount__FP8cBoarder);
#ifdef SKIP_ASM
int GetBendAmount(cBoarder* rider)
{
    int a = GetBoardAmount(rider);
    return a + GetSlipSpeed(rider);
}
#endif

INCLUDE_ASM("sound/bxaudio", CompileBoardProgram__FP10tBoardProgP10FileParserPCcT2);
#ifdef SKIP_ASM
// Descriptive name: appends an int to a sound program, low byte first.
static inline void emitInt(tBoardProg* program, int value)
{
    for (int i = 0; i < 4; i++) {
        program->Code[program->CodePos++] = value;
        value >>= 8;
    }
}

// Compiles the surface's section for the given sound into a byte program (RunBoardProgram runs it).
tBoardProg* CompileBoardProgram(tBoardProg* program, FileParser* file, const char* surface, const char* sound)
{
    unsigned char code[0x400];
    program->CodePos = 0;
    program->StackDepth = 0;
    file->rewind();
    program->Code = code;
    file->FindSection(surface);
    file->FindSection(sound);
    while (!file->IsEOF()) {
        char* name = file->GetName();
        if (stricmp_("LOAD", name) == 0) {
            program->Code[program->CodePos++] = 0;
            name = file->GetName();
            if (stricmp_("SLIP", name) == 0) {
                program->Code[program->CodePos++] = 0;
            } else if (stricmp_("DIG", name) == 0) {
                program->Code[program->CodePos++] = 1;
            } else if (stricmp_("LEAN", name) == 0) {
                program->Code[program->CodePos++] = 2;
            } else if (stricmp_("BOARD", name) == 0) {
                program->Code[program->CodePos++] = 3;
            } else if (stricmp_("BEND", name) == 0) {
                program->Code[program->CodePos++] = 4;
            }
        } else if (stricmp_("LOADCONST", name) == 0) {
            program->Code[program->CodePos++] = 1;
            emitInt(program, file->GetInt());
        } else if (stricmp_("MAP", name) == 0) {
            program->Code[program->CodePos++] = 2;
            emitInt(program, file->GetInt());
        } else if (stricmp_("SQUARE", name) == 0) {
            program->Code[program->CodePos++] = 3;
        } else if (stricmp_("SQRT", name) == 0) {
            program->Code[program->CodePos++] = 4;
        } else if (stricmp_("LOG", name) == 0) {
            program->Code[program->CodePos++] = 5;
        } else if (stricmp_("ADD", name) == 0) {
            program->Code[program->CodePos++] = 6;
            emitInt(program, file->GetInt());
        } else if (stricmp_("SUB", name) == 0) {
            program->Code[program->CodePos++] = 7;
            emitInt(program, file->GetInt());
        } else if (stricmp_("MUL", name) == 0) {
            program->Code[program->CodePos++] = 8;
            emitInt(program, file->GetInt());
        } else if (stricmp_("DIV", name) == 0) {
            program->Code[program->CodePos++] = 9;
            emitInt(program, file->GetInt());
        } else if (stricmp_("NEG", name) == 0) {
            program->Code[program->CodePos++] = 10;
        } else if (stricmp_("ABS", name) == 0) {
            program->Code[program->CodePos++] = 11;
        } else if (stricmp_("BOUND", name) == 0) {
            program->Code[program->CodePos++] = 12;
            emitInt(program, file->GetInt());
            emitInt(program, file->GetInt());
        } else if (stricmp_("PUSH", name) == 0) {
            program->Code[program->CodePos++] = 13;
        } else if (stricmp_("POP", name) == 0) {
            program->Code[program->CodePos++] = 14;
        } else if (stricmp_("SADD", name) == 0) {
            program->Code[program->CodePos++] = 15;
        } else if (stricmp_("SSUB", name) == 0) {
            program->Code[program->CodePos++] = 16;
        } else if (stricmp_("SMUL", name) == 0) {
            program->Code[program->CodePos++] = 17;
        } else if (stricmp_("SDIV", name) == 0) {
            program->Code[program->CodePos++] = 18;
        } else if (stricmp_("ASSIGNVOL", name) == 0) {
            program->Code[program->CodePos++] = 19;
        } else if (stricmp_("ASSIGNBEND", name) == 0) {
            program->Code[program->CodePos++] = 20;
        }
    }
    program->Code[program->CodePos++] = 0x7F;
    unsigned char* block = new ("BoardProg", 0) unsigned char[program->CodePos];
    func_0025A55C(block, code, program->CodePos);
    program->Code = block;
    return program;
}
#endif

INCLUDE_ASM("sound/bxaudio", RunBoardProgram__FP10tBoardProgP8cBoarderPiT2);
#ifdef SKIP_ASM
// 99.00%: checked against the assembly; the behaviour is the same; one extra register copy of the program's code
// pointer, and the two result pointers sit in each other's registers; agrees with retail when run (500 trials, 100% covered).
// Descriptive name: reads the int emitInt wrote.
static inline int readInt(tBoardProg* program)
{
    int value = 0;
    for (int i = 0; i < 4; i++) {
        value |= program->Code[program->CodePos++] << (i * 8);
    }
    return value;
}

// Descriptive name: puts a value on the program's stack.
static inline void push(tBoardProg* program, int value)
{
    program->Stack[program->StackDepth++] = value;
}

// Descriptive name: takes the last value off the program's stack.
static inline int pop(tBoardProg* program)
{
    return program->Stack[--program->StackDepth];
}

// Runs a surface's sound program (CompileBoardProgram compiles it) for the rider, giving the volume and the bend.
void RunBoardProgram(tBoardProg* program, cBoarder* rider, int* vol, int* bend)
{
    int value;
    int done = 0;
    program->CodePos = 0;
    program->StackDepth = 0;
    while (!done) {
        switch (program->Code[program->CodePos++]) {
        case BOARD_OP_LOAD:
            switch (program->Code[program->CodePos++]) {
            case 0:
                program->Value = GetSlipSpeed(rider);
                break;
            case 1:
                program->Value = GetDigForce(rider);
                break;
            case 2:
                program->Value = GetLeanAmount(rider);
                break;
            case 3:
                program->Value = GetBoardAmount(rider);
                break;
            case 4:
                program->Value = GetBendAmount(rider);
                break;
            }
            break;
        case BOARD_OP_LOAD_CONST:
            program->Value = readInt(program);
            break;
        case BOARD_OP_MAP: {
            int range = readInt(program);
            program->Value = BXAUDIO_SCALE(program->Value, range);
            break;
        }
        case BOARD_OP_SQUARE:
            program->Value = program->Value * program->Value;
            break;
        case BOARD_OP_SQRT:
            program->Value = EA::Math::floatToInt(EA::Math::fSqrt(static_cast<float>(program->Value)));
            break;
        case BOARD_OP_LOG:
            break;
        case BOARD_OP_ADD:
            program->Value += readInt(program);
            break;
        case BOARD_OP_SUB:
            program->Value -= readInt(program);
            break;
        case BOARD_OP_MUL:
            program->Value *= readInt(program);
            break;
        case BOARD_OP_DIV:
            program->Value /= readInt(program);
            break;
        case BOARD_OP_NEG:
            program->Value = -program->Value;
            break;
        case BOARD_OP_ABS:
            value = program->Value;
            if (value < 0) {
                program->Value = -value;
            }
            break;
        case BOARD_OP_BOUND: {
            int low = readInt(program);
            value = program->Value;
            int high = readInt(program);
            program->Value = BXAUDIO_CLAMP(value, low, high);
            break;
        }
        case BOARD_OP_PUSH:
            push(program, program->Value);
            break;
        case BOARD_OP_POP:
            program->Value = pop(program);
            break;
        case BOARD_OP_SADD: {
            int a = pop(program);
            int b = pop(program);
            push(program, a + b);
            break;
        }
        case BOARD_OP_SSUB: {
            int a = pop(program);
            int b = pop(program);
            push(program, a - b);
            break;
        }
        case BOARD_OP_SMUL: {
            int a = pop(program);
            int b = pop(program);
            push(program, a * b);
            break;
        }
        case BOARD_OP_SDIV: {
            int a = pop(program);
            int b = pop(program);
            push(program, a / b);
            break;
        }
        case BOARD_OP_ASSIGN_VOL:
            *vol = program->Value;
            break;
        case BOARD_OP_ASSIGN_BEND:
            *bend = program->Value;
            break;
        case BOARD_OP_END:
            done = 1;
            break;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleWind__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// Sets the wind's volume from how fast the focused rider goes.
void cBXAudio::HandleWind(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = GetFocusRider();
    if (gWindFadesMusic == 0) {
        int vol = interpolateSoundCurve(4, GetSlipSpeed(rider));
        vol = SNDOPTS_MAX(SNDOPTS_MIN(vol, 127), 0);
        mWindVolume = vol / 127.0f * Unknown8B6E4;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleChatter__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleChatter(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int vol = 0;
    int pitch = 0x40;
    if (rider->MotionState == MS_Ground) {
        int speed = GetSlipSpeed(rider);
        vol = interpolateSoundCurve(5, speed);
        pitch = interpolateSoundCurve(6, speed);
    }
    Inst->mBaseVol = vol;
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleGlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The player's glide sound: tells the rider's landing and take-off apart by the change of his motion state, then
// sets the volume and the bend from the surface's program.
void cBXAudio::HandleGlide(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int state = rider->MotionState;
    if (state != rider->SoundMotionState) {
        rider->SoundMotionState = state;
        switch (state) {
        case 1:
            if (rider->AirPredictor.getUnknown44() > 0.5f && GetFocusRider() == rider) {
                MUSIC_StartBeatMonitor();
            }
            Lift(rider);
            break;
        case 2:
        case 3:
            if (rider->ControlState != 0x14) {
                Land(rider);
            }
            MUSIC_StopBeatMonitor();
            break;
        default:
            MUSIC_StopBeatMonitor();
            break;
        }
    }
    int vol = 0;
    int pitch = 0x40;
    if (state != MS_Air) {
        int surface = Surface(rider);
        if (surface != rider->GlideSurface) {
            rider->GlideSurface = surface;
            Inst->Reset();
            BeginGlide(rider, surface);
        } else {
            RunBoardProgram(&GlidePrograms[surface], rider, &vol, &pitch);
        }
    }
    Inst->mBaseVol = vol;
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleAIGlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleAIGlide(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int state = rider->MotionState;
    if (state != rider->SoundMotionState) {
        rider->SoundMotionState = state;
        switch (state) {
        case 1:
            if (rider->AirPredictor.getUnknown44() > 0.5f && GetFocusRider() == rider) {
                MUSIC_StartBeatMonitor();
            }
            Lift(rider);
            break;
        case 2:
        case 3:
            if (rider->ControlState != 0x14) {
                Land(rider);
            }
            break;
        }
    }
    int vol = 0;
    int pitch = 0x40;
    if (state < MS_Static) {
        if (state >= MS_Ground) {
            int surface = Surface(rider);
            if (surface != rider->GlideSurface) {
                rider->GlideSurface = surface;
                Inst->Reset();
                BeginGlide(rider, Surface(rider));
            }
            RunBoardProgram(&AIGlidePrograms[Surface(rider)], rider, &vol, &pitch);
        }
    }
    Inst->mBaseVol = vol;
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleCarve__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleCarve(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int vol = 0;
    int pitch = 0x40;
    if (rider->MotionState != MS_Air) {
        int surface = Surface(rider);
        if (surface != rider->CarveSurface) {
            rider->CarveSurface = surface;
            Inst->Reset();
            BeginCarve(rider, Surface(rider));
        }
        RunBoardProgram(&CarvePrograms[Surface(rider)], rider, &vol, &pitch);
    }
    Inst->mBaseVol = vol;
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateJumpFade__8cBXAudio);
#ifdef SKIP_ASM
// Fades the music out, and the wind in, while the focused rider is on a long jump.
void cBXAudio::UpdateJumpFade()
{
    cBoarder* rider = GetFocusRider();
    float airTime = rider->MotionState == 1 ? rider->AirPredictor.getUnknown44() : 0.0f;
    BeatVolume = 16.0f / 127.0f;
    gWindFadesMusic = 0;
    cReplay* replay = getReplay();
    if ((replay == 0 || replay->AutoReplay == 0) && airTime > 0.5f) {
        const int lowest = 0x10;
        cAirPredictor* jump = &rider->AirPredictor;
        float time = jump->CurAirTime;
        float fadeEnd = jump->ApexTimeLeft * 0.5f;
        fadeEnd += time;
        gWindFadesMusic = 1;
        float level = (1.0f - (1.0f - lowest / 127.0f) * airTime * 0.5f) * 127.0f;
        level = BXAUDIO_CLAMP(level, lowest, 127.0f);
        if (time < fadeEnd) {
            float part = time / fadeEnd;
            float fade = 127.0f - (127 - lowest) * part;
            signed char vol = static_cast<signed char>(BXAUDIO_CLAMP(fade, lowest, 127.0f));
            BeatVolume = (127 - (vol - lowest)) / 127.0f;
            fade = 127.0f - (127.0f - level) * part;
            vol = static_cast<signed char>(BXAUDIO_CLAMP(fade, level, 127.0f));
            mWindVolume = (127 - vol) / 127.0f;
            MUSIC_SetVolume(vol);
        } else {
            mWindVolume = (127.0f - level) / 127.0f;
            MUSIC_SetVolume(static_cast<signed char>(level));
            BeatVolume = 1.0f;
        }
        mWindVolume *= Unknown8B6E4;
    } else {
        MUSIC_SetVolume(127);
    }
    BeatVolume *= Unknown8B6DC;
}
#endif

INCLUDE_ASM("sound/bxaudio", Unknown_2__8cBXAudioiPCcT2i);
#ifdef SKIP_ASM
void cBXAudio::Unknown_2(int passed, const char* test, const char* file, int line)
{
}
#endif

INCLUDE_ASM("sound/bxaudio", PrevPreset__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PrevPreset()
{
    if (mPreset == 0) {
        mPreset = 5;
    } else {
        mPreset--;
    }
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/bxaudio", NextPreset__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::NextPreset()
{
    if (++mPreset == 6) {
        mPreset = 0;
    }
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/bxaudio", SetPreset__8cBXAudioi);
#ifdef SKIP_ASM
// Applies one of the six fixed volume presets and remembers it (SSX 3's SetPreset).
void cBXAudio::SetPreset(int mode)
{
    const float kLevel = 10.0f / 11.0f;
    mPreset = mode;
    switch (mode) {
    case 0:
        SetMusicVolume(kLevel);
        SetSpeechVolume(kLevel);
        SetSpeechAmount(kLevel);
        break;
    case 1:
        SetMusicVolume(kLevel);
        SetSpeechVolume(0.0f);
        SetSpeechAmount(kLevel);
        break;
    case 2:
        SetMusicVolume(0.0f);
        SetSpeechVolume(kLevel);
        SetSpeechAmount(kLevel);
        break;
    case 3:
        SetMusicVolume(0.0f);
        SetSpeechVolume(0.0f);
        SetSpeechAmount(kLevel);
        break;
    case 4:
        SetMusicVolume(kLevel);
        SetSpeechVolume(0.0f);
        SetSpeechAmount(0.0f);
        break;
    case 5:
        SetMusicVolume(0.0f);
        SetSpeechVolume(0.0f);
        SetSpeechAmount(0.0f);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", ReplayMode__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::ReplayMode()
{
    cReplay* replay = getReplay();
    if (replay != 0 && replay->isPlayback()) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", _GLOBAL_$I$SSXAUDIO_Init__Fv);
#ifdef SKIP_ASM
// 98%: the same code. Emitted for the statics of ui/overlaycolours.h; splat leaves the address of the third
// as raw numbers in retail's listing, which the checker can't pair with OverlayYellow.
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/bxaudio", allowTrickSpeech__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::allowTrickSpeech()
{
    NumTrickNamesSaid = 0;
    Unknown8BB3C = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", SetRailSurface__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SetRailSurface(int value)
{
    RailSurface = value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetAudioUpdateState__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::GetAudioUpdateState()
{
    return mAudioUpdateState;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetPresetPtr__8cBXAudio);
#ifdef SKIP_ASM
int* cBXAudio::GetPresetPtr()
{
    return &mPreset;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetSpeechAmountPtr__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::GetSpeechAmountPtr()
{
    return &Unknown8B6E4;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetSpeechVolumePtr__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::GetSpeechVolumePtr()
{
    return &Unknown8B6E0;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetMusicVolumePtr__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::GetMusicVolumePtr()
{
    return &Unknown8B6DC;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetMasterVolumePtr__8cBXAudio);
#ifdef SKIP_ASM
float* cBXAudio::GetMasterVolumePtr()
{
    return &Unknown8B6D8;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetSpeechAmount__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::GetSpeechAmount()
{
    return Unknown8B6E4;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetSpeechVolume__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::GetSpeechVolume()
{
    return Unknown8B6E0;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetMusicVolume__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::GetMusicVolume()
{
    return Unknown8B6DC;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetMasterVolume__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::GetMasterVolume()
{
    return Unknown8B6D8;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetPreset__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::GetPreset()
{
    return mPreset;
}
#endif

INCLUDE_ASM("sound/bxaudio", SndRand__8cBXAudio);
#ifdef SKIP_ASM
unsigned int cBXAudio::SndRand()
{
    return BXrand();
}
#endif

INCLUDE_ASM("sound/bxaudio", _$_10tBoardProg);
#ifdef SKIP_ASM
tBoardProg::~tBoardProg()
{
    delete Code;
}
#endif

INCLUDE_ASM("sound/bxaudio", _$_19tAudioUnknown2044C8);
#ifdef SKIP_ASM
// Frees what the object at 0x4 holds: a destructor of a class this file's headers don't have.
tAudioUnknown2044C8::~tAudioUnknown2044C8()
{
    delete[] Unknown04;
}
#endif

INCLUDE_ASM("sound/bxaudio", SetPitchBend__20cBankMonitorInstancei);
#ifdef SKIP_ASM
// Bends the sound's pitch (Tricky's func_0021E7E0, without the critical section).
void cBankMonitorInstance::SetPitchBend(int bend)
{
    SNDpitchbend(mHandle, bend);
}
#endif

INCLUDE_ASM("sound/bxaudio", bxAudioFreeBlock__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in).
void bxAudioFreeBlock(void* block)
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

INCLUDE_ASM("sound/bxaudio", bxAudioFreeArray__FPv);
#ifdef SKIP_ASM
// The same code as operator delete (the block goes back to the pool it lies in).
void bxAudioFreeArray(void* block)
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

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
float gMusicVolumeScale = 1.0f;

int gWindFadesMusic = 0;

cBXAudio* gpBXAudio = 0;
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int gLastPunchSoundTick = 0;
#endif
