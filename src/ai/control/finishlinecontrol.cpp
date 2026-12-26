#include "common.h"
#include "ai/boarderanim.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "replay/replay.h"
#include "bxassert.h"
#include "bx/appman.h"
#include "main/game.h"
#include "ui/overlayman.h"
#include "ui/overlaytextcolours.h"
#include "main/gametable.h"
#include "sound/asyncsys.h"
#include "camera/camera.h"
#include "ui/overlays.h"
#endif

#ifdef SKIP_ASM
extern cGameData gGameData;
extern int gReplayCameraRider;
extern cBxCamera gReplayCamera;
extern "C" void putAtDistance__8cBoarderffi(cBoarder* rider, float first, float second);
extern "C" void playFinishHoldClip(cFinishLineControl* control);
int getShowoffMedal(int value, int track);
// Descriptive names.
static inline tRaceRoster& getRace(cGameData& table) { return table.Roster; }
static inline cReplay* getReplay()
{
    cGame* game = gApplication.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}
static inline bool isPlayback(const cReplay* replay) { return replay->State && replay->State < 0xA; }
int playGoodFinishClip(cFinishLineControl& control, int rider);
int playBadFinishClip(cFinishLineControl& control, int rider);
extern int kFinishClips[];
extern int kRiderFinishClipMasks[];

unsigned int _AIrand();
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isFinishWaitOver__18cFinishLineControl);
#ifdef SKIP_ASM
// Whether he has stood for a while: four seconds since the line.
int cFinishLineControl::isFinishWaitOver()
{
    return cFinishLineControlState::FinishState > cFinishLineControlState::kFinish_Stop && FinishFrames > 240;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", isReactionDone__18cFinishLineControl);
#ifdef SKIP_ASM
// Whether he has shown how he took his place.
int cFinishLineControl::isReactionDone()
{
    return cFinishLineControlState::FinishState == cFinishLineControlState::kFinish_Hold;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__18cFinishLineControli);
#ifdef SKIP_ASM
// Brakes first if he is fast.
void cFinishLineControl::gainFocus(int previous)
{
    ASSERT(previous != 3);
    if (Speed > 277.77777f) {
        cFinishLineControlState::FinishState = cFinishLineControlState::kFinish_Brake;
    } else {
        cFinishLineControlState::FinishState = cFinishLineControlState::kFinish_Stop;
    }
    FinishFrames = 0;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__18cFinishLineControlRC11tControlCmd);
#ifdef SKIP_ASM
// What a rider does after the line: slows down, stops, and shows how he took his place.
void cFinishLineControl::update(const tControlCmd& cmd)
{
    FinishFrames++;
    bool isLate = FinishFrames > 300;
    switch (cFinishLineControlState::FinishState) {
    case cFinishLineControlState::kFinish_Brake:
        setupCrouchBrake(0.0f, 1.0f);
        if (isLate || EA::Math::fAbs(Brake.X) == 1.0f || Speed < 277.77777f) {
            setupLean(0.0f);
            cFinishLineControlState::FinishState = cFinishLineControlState::kFinish_Stop;
        }
        break;
    case cFinishLineControlState::kFinish_Stop:
        moveCrouch(0.0f);
        setupLean(0.0f);
        moveBrake(0.0f);
        Velocity *= 0.93f;
        Speed *= 0.93f;
        if (isLate || (Brake.X == 0.0f && Lean.X == 0.0f)) {
            RiderAnim->play(kAID_R_CRUISE2FINISH, 0, kClipPoint_Start);
            cFinishLineControlState::FinishState = cFinishLineControlState::kFinish_StandUp;
            Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
            Speed = 0.0f;
        }
        break;
    case cFinishLineControlState::kFinish_StandUp:
        Velocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
        Speed = 0.0f;
        if (isLate || RiderAnim->isClipFinished()) {
            tRaceRoster& race = getRace(gGameData);
            int mode = race.Mode;
            if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
                if (getShowoffMedal(getRaceStats().Score,
                                  race.Track) == kMedalNone) {
                    playBadFinishClip(*this, Entry->TrickSet);
                } else {
                    playGoodFinishClip(*this, Entry->TrickSet);
                }
            } else {
                if (RaceRanking < (getRace(gGameData).NumPlayers + 1) / 2) {
                    playGoodFinishClip(*this, Entry->TrickSet);
                } else {
                    playBadFinishClip(*this, Entry->TrickSet);
                }
            }
            setMotionState(MS_Static);
            cFinishLineControlState::FinishState = cFinishLineControlState::kFinish_Reaction;
        }
        break;
    case cFinishLineControlState::kFinish_Reaction:
        if (RiderAnim->isClipFinished()) {
            playFinishHoldClip(this);
            cFinishLineControlState::FinishState = cFinishLineControlState::kFinish_Hold;
        }
        break;
    case cFinishLineControlState::kFinish_Hold:
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", playGoodFinishClip__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Whether the rider has the clip.
static inline int riderHasClip(int rider, int line)
{
    ASSERT(line >= 0);
    return (kRiderFinishClipMasks[rider] >> line) & 1;
}

// Plays one of the clips the rider has, picked at random: the seven for a good result: a medal, or a place in the first half.
int playGoodFinishClip(cFinishLineControl& control, int rider)
{
    int clip = _AIrand() % 7;
    while (!riderHasClip(rider, clip)) {
        clip++;
        if (clip == 7) {
            clip = 0;
        }
    }
    return control.RiderAnim->play(kFinishClips[clip], 0, kClipPoint_Start);
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", playBadFinishClip__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Plays one of the clips the rider has, picked at random: the ones after the seven, for a bad result.
int playBadFinishClip(cFinishLineControl& control, int rider)
{
    int clip = _AIrand() % 9 + 7;
    while (!riderHasClip(rider, clip)) {
        clip++;
        if (clip == 9) {
            clip = 7;
        }
    }
    return control.RiderAnim->play(kFinishClips[clip], 0, kClipPoint_Start);
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", playBadFinishClip2__FR18cFinishLineControli);
#ifdef SKIP_ASM
// Plays one of the clips the rider has, picked at random: four of the bad result's; nothing calls it.
int playBadFinishClip2(cFinishLineControl& control, int rider)
{
    int clip = (_AIrand() & 3) + 9;
    while (!riderHasClip(rider, clip)) {
        clip++;
        if (clip == 4) {
            clip = 9;
        }
    }
    return control.RiderAnim->play(kFinishClips[clip], 0, kClipPoint_Start);
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", playFinishHoldClip);
#ifdef SKIP_ASM
// Starts the second half of the pose he holds at the finish.
extern "C" void playFinishHoldClip(cFinishLineControl* control)
{
    switch (control->RiderAnim->CurrentAnimID) {
    case kAID_Finish0To:
        control->RiderAnim->play(kAID_Finish0Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish1To:
        control->RiderAnim->play(kAID_Finish1Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish2To:
        control->RiderAnim->play(kAID_Finish2Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish3To:
        control->RiderAnim->play(kAID_Finish3Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish4To:
        control->RiderAnim->play(kAID_Finish4Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish5To:
        control->RiderAnim->play(kAID_Finish5Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish6To:
        control->RiderAnim->play(kAID_Finish6Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish7To:
        control->RiderAnim->play(kAID_Finish7Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish8To:
        control->RiderAnim->play(kAID_Finish8Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish9To:
        control->RiderAnim->play(kAID_Finish9Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish10To:
        control->RiderAnim->play(kAID_Finish10Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish11To:
        control->RiderAnim->play(kAID_Finish11Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish12To:
        control->RiderAnim->play(kAID_Finish12Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish13To:
        control->RiderAnim->play(kAID_Finish13Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish14To:
        control->RiderAnim->play(kAID_Finish14Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish15To:
        control->RiderAnim->play(kAID_Finish15Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish16To:
        control->RiderAnim->play(kAID_Finish16Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish17To:
        control->RiderAnim->play(kAID_Finish17Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish18To:
        control->RiderAnim->play(kAID_Finish18Hold, 0, kClipPoint_Start);
        break;
    case kAID_Finish19To:
        control->RiderAnim->play(kAID_Finish19Hold, 0, kClipPoint_Start);
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", writeToReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes its state to a frame of the replay.
void cFinishLineControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cFinishLineControlState& state = *this;
    state.StateMarker = 0xDEADBF0A;
    state.StateSize = sizeof(cFinishLineControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", readFromReplayFrame__18cFinishLineControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads its state back from a frame of the replay.
void cFinishLineControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cFinishLineControlState*>(this)), sizeof(cFinishLineControlState));
    ASSERT(cFinishLineControlState::StateSize == sizeof(cFinishLineControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__12cVoidControlRC11tControlCmd);
#ifdef SKIP_ASM
void cVoidControl::update(const tControlCmd& cmd)
{
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", loseFocus__17cResetWaitControli);
#ifdef SKIP_ASM
// Shows the rider again, and takes the black off the view.
void cResetWaitControl::loseFocus(int next)
{
    Opacity = 1.0f;
    FadeAlpha = 0.0f;
    if (ViewIndex >= 0) {
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayBlackFade, ViewIndex);
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", gainFocus__17cResetWaitControli);
#ifdef SKIP_ASM
void cResetWaitControl::gainFocus(int previous)
{
    cResetWaitControlState::WaitSec = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", update__17cResetWaitControlRC11tControlCmd);
#ifdef SKIP_ASM
// Fades the rider and then his player's picture out, and puts him back after 0.8 seconds, which ends the control
// (loseFocus shows both again at once).
void cResetWaitControl::update(const tControlCmd& cmd)
{
    cResetWaitControlState::WaitSec += 1.0f / 60.0f;
    Opacity = bracket(0.0f, (0.5f - cResetWaitControlState::WaitSec) * 2.0f, 1.0f);
    if (cResetWaitControlState::WaitSec > 0.2f) {
        if (ViewIndex >= 0) {
            gApplication.getGame()->OverlayMan->showOverlay(kOverlayBlackFade, ViewIndex);
        }
        FadeAlpha = bracket(0.0f, 1.0f - (0.5f - cResetWaitControlState::WaitSec) / 0.3f, 1.0f);
    }
    if (cResetWaitControlState::WaitSec > 0.8f) {
        cReplay* replay = getReplay();
        if (replay) {
            if (isPlayback(replay) && gReplayCameraRider == AIIndex) {
                if (isScriptPlaying(&gReplayCamera) || gReplayCamera.IsWaiting) {
                    stopScript(&gReplayCamera);
                }
                if (isScriptPlaying(gApplication.getGame()->Views[0].Camera) ||
                    gApplication.getGame()->Views[0].Camera->IsWaiting) {
                    stopScript(gApplication.getGame()->Views[0].Camera);
                }
            }
        }
        if (ResetDistanceLeft < 0.0f) {
            putAtPath(ResetHeight);
        } else {
            putAtDistance__8cBoarderffi(this, ResetDistanceLeft, ResetHeight);
        }
    }
    if (gApplication.getGame()->Replay && gApplication.getGame()->Replay->AutoReplay) {
        FadeAlpha = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", writeToReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes its state to a frame of the replay.
void cResetWaitControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cResetWaitControlState& state = *this;
    state.StateMarker = 0xDEADBF0B;
    state.StateSize = sizeof(cResetWaitControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", readFromReplayFrame__17cResetWaitControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads its state back from a frame of the replay.
void cResetWaitControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cResetWaitControlState*>(this)), sizeof(cResetWaitControlState));
    ASSERT(cResetWaitControlState::StateSize == sizeof(cResetWaitControlState));
}
#endif

INCLUDE_ASM("ai/control/finishlinecontrol", _GLOBAL_$I$isFinishWaitOver__18cFinishLineControl);

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int kFinishClips[20] = {
    kAID_Finish0To, kAID_Finish1To, kAID_Finish2To, kAID_Finish3To, kAID_Finish4To,
    kAID_Finish5To, kAID_Finish6To, kAID_Finish7To, kAID_Finish8To, kAID_Finish9To,
    kAID_Finish10To, kAID_Finish11To, kAID_Finish12To, kAID_Finish13To, kAID_Finish14To,
    kAID_Finish15To, kAID_Finish16To, kAID_Finish17To, kAID_Finish18To, kAID_Finish19To,
};

// A bit for each of kFinishClips's lines that a rider has.
int kRiderFinishClipMasks[8] = { 0xF7FBF, 0xF7FEB, 0xF7FBB, 0xFFFFF, 0xFFFFF, 0xF7FEF, 0xFFFFF, 0xF7FEB };
#endif
