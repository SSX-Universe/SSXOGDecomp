#include "common.h"
#ifdef SKIP_ASM
#include "string.h"
#include "bxassert.h"
#include "realmem.h"
#include "filesys.h"
#include "main/loadmodules.h"
#include "main/gametable.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "render/font.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "camera/camera.h"
#include "util/menu.h"
#include "ui/overlayman.h"
#include "ui/overlays.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "render/ps2graphicsman.h"
#include "ui/textblock.h"
#include "animation/boardermodel.h"
#include "path/pathsys.h"
#include "ai/riderplayer.h"
#include "ai/ai.h"
#include "ai/boarder.h"
#include "ai/ridersequenceinfo.h"
#include "ai/player.h"
#include "main/game.h"
#include "main/gametable.h"
#include "main/lessonman.h"
#include "animation/animbank.h"
#include "ui/overlaycolours.h"
#include "ui/overlaytextcolours.h"
#include "main/textids.h"

// The unit of the lesson manager (descriptive file name; the real one isn't known).

extern cMenuSys gMenuSystem;
extern cPathSys gPaths;
extern cGameData gGameData;
// Descriptive names, for each of the four riders that greet in a lesson: the clips of the start and of the finish.
extern int gMacIntroClips[2];
extern int gMobyIntroClips[2];
extern int gJPIntroClips[2];
extern int gJurgenIntroClips[2];
extern const int kMacFinishClips[3];
extern const int kMobyFinishClips[3];
extern const int kJPFinishClips[3];
extern const int kJurgenFinishClips[3];

const unsigned short* LOCALE_getstr(cTextTable* table, int id);
int getUnquotedString(int id);
void setLightMats(tLightMats* mats, const t4Vector& ambient, const t4Vector& direction0, const t4Vector& colour0,
                   const t4Vector& direction1, const t4Vector& colour1, const t4Vector& direction2,
                   const t4Vector& colour2);
void resetWorld(cAIWorld* world);

// Descriptive names, all these inlines.
static inline int characterOf(cBoarder* rider)
{
    return rider->Entry->RiderRecord;
}

static inline cAnimPlayer* playerOf(cBoarder* rider)
{
    return rider->RiderAnim;
}

static inline cPlayer* humanPlayer()
{
    return gApplication.getGame()->AI->Players[0];
}

// The second rider of the race being set up: the one in the corner of the screen.
static inline tRosterEntry* lessonDemonstrator(cGameData* table)
{
    return &table->Roster.Players[1];
}

static inline cBackdropOverlay* backdrop()
{
    return static_cast<cBackdropOverlay*>(gApplication.getGame()->OverlayMan->getLessonOverlay());
}

extern "C" {
void drawPicture(cScreenOverlay* overlay, int picture, float x, float y, int flags, float width, float height);
void drawTitledList(cScreenOverlay* overlay, const unsigned short* title, const unsigned short** lines, int count,
                   int selected, int picture, float x, float y);
void PopViewport(cGraphicsMan* graphics);
extern "C" void lessonManApplyView(cGraphicsMan* graphics);
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar);
}
void setViewFromAngles(cGraphicsMan* graphics, const t4Vector& position, float pitch, float yaw, float roll);

void drawLessonBackdrop(cLessonMan* man, cScreenOverlay* overlay);
void drawIntro(cLessonMan* man, cScreenOverlay* overlay);
void drawStart(cLessonMan* man, cScreenOverlay* overlay);
void drawWait(cLessonMan* man, cScreenOverlay* overlay);
void drawEnd(cLessonMan* man, cScreenOverlay* overlay);
void drawMenu(cLessonMan* man);

#endif

INCLUDE_ASM("main/lessonman", init__11tLessonAnim);
#ifdef SKIP_ASM
// Puts the animation back to its start (the constructor's part, by its place).
void tLessonAnim::init()
{
    reset();
}
#endif

INCLUDE_ASM("main/lessonman", reset__11tLessonAnim);
#ifdef SKIP_ASM
// Puts the animation back to its start: hidden, at the first frame.
void tLessonAnim::reset()
{
    Time = 0.0f;
    Frame = 0;
    State = kLessonAnim_Hidden;
}
#endif

INCLUDE_ASM("main/lessonman", update__11tLessonAnim);
#ifdef SKIP_ASM
// Steps the animation by a frame of the game and picks the picture for the time.
void tLessonAnim::update()
{
    switch (State) {
    case kLessonAnim_Hidden:
        Time = 0.0f;
        Frame = 0;
        break;
    case kLessonAnim_Shown:
        Frame = NumFrames - 1;
        Time = Duration;
        break;
    case kLessonAnim_Appearing:
        Time += 1.0f / 60.0f;
        if (Time >= Duration) {
            Time = Duration;
            State = kLessonAnim_Shown;
        }
        Frame = static_cast<int>(EA::Math::fFloor(Time / Duration * (NumFrames - 1)));
        ASSERT(Frame >= 0 && Frame < NumFrames);
        break;
    case kLessonAnim_Disappearing:
        Time -= 1.0f / 60.0f;
        if (Time <= 0.0f) {
            Time = 0.0f;
            State = kLessonAnim_Hidden;
        }
        Frame = static_cast<int>(EA::Math::fFloor(Time / Duration * (NumFrames - 1)));
        ASSERT(Frame >= 0 && Frame < NumFrames);
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", play__11tLessonAnim);
#ifdef SKIP_ASM
// Makes the picture appear, unless it is shown already.
void tLessonAnim::play()
{
    if (State != kLessonAnim_Shown) {
        State = kLessonAnim_Appearing;
    }
}
#endif

INCLUDE_ASM("main/lessonman", playBackwards__11tLessonAnim);
#ifdef SKIP_ASM
// Makes the picture disappear, unless it is hidden already.
void tLessonAnim::playBackwards()
{
    if (State != kLessonAnim_Hidden) {
        State = kLessonAnim_Disappearing;
    }
}
#endif

INCLUDE_ASM("main/lessonman", draw__11tLessonAnimP14cScreenOverlayff);
#ifdef SKIP_ASM
// Draws the animation's picture for its frame, unless it is hidden.
void tLessonAnim::draw(cScreenOverlay* overlay, float x, float y)
{
    if (State != kLessonAnim_Hidden) {
        drawPicture(overlay, Frames[Frame], x + X, y + Y, Flags, 1.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("main/lessonman", draw__14tLessonAnimSetP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws every lit part of the controller.
void tLessonAnimSet::draw(cScreenOverlay* overlay)
{
    for (int i = 0; i < kNumLessonButtons; i++) {
        Anims[i]->draw(overlay, X, Y);
    }
}
#endif

INCLUDE_ASM("main/lessonman", playCue__11cLessonCuesi);
#ifdef SKIP_ASM
// Starts a cue, unless it is the one being said: picks one of its lines at random, says it and starts its scripts.
void cLessonCues::playCue(int cue)
{
    if (Current != cue) {
        Current = cue;
        if (static_cast<unsigned int>(cue) < kNumLessonCues) {
            tLessonCueList& list = kLessonCueLists[cue];
            tLessonCue& entry = list.Cues[BXrand() % list.Count];
            gpBXAudio->SayLessonLine(entry.Speech);
            Script.stopAll();
            for (int i = 0; i < 4; i++) {
                if (entry.Scripts[i]) {
                    Script.startScript(entry.Scripts[i]);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", __13cLessonScript);
#ifdef SKIP_ASM
// Starts with no script running.
cLessonScript::cLessonScript()
{
    init();
}
#endif

INCLUDE_ASM("main/lessonman", init__13cLessonScript);
#ifdef SKIP_ASM
// Puts everything back to the start.
void cLessonScript::init()
{
    reset();
}
#endif

INCLUDE_ASM("main/lessonman", reset__13cLessonScript);
#ifdef SKIP_ASM
// Stops every script and hides the controller at once.
void cLessonScript::reset()
{
    IsControllerShown = false;
    ShowsTop = false;
    FadeFrames = 0;
    MEM_fill(Tracks, 0, sizeof(Tracks));
    for (int i = 0; i < kNumLessonButtons; i++) {
        gLessonAnims.Anims[i]->reset();
    }
}
#endif

INCLUDE_ASM("main/lessonman", stopAll__13cLessonScript);
#ifdef SKIP_ASM
// The same as reset, written out again.
void cLessonScript::stopAll()
{
    IsControllerShown = false;
    ShowsTop = false;
    FadeFrames = 0;
    MEM_fill(Tracks, 0, sizeof(Tracks));
    for (int i = 0; i < kNumLessonButtons; i++) {
        gLessonAnims.Anims[i]->reset();
    }
}
#endif

INCLUDE_ASM("main/lessonman", startScript__13cLessonScriptPi);
#ifdef SKIP_ASM
// Runs a script in the first free track; without one it is left out.
void cLessonScript::startScript(int* script)
{
    for (int i = 0; i < kNumLessonTracks; i++) {
        if (!Tracks[i].Script) {
            Tracks[i].Script = script;
            Tracks[i].Wait = 0;
            Tracks[i].Pc = 0;
            Tracks[i].LoopPc = 0;
            Tracks[i].LoopCount = 0;
            return;
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", update__13cLessonScript);
#ifdef SKIP_ASM
// Steps the animations, then runs each script's commands up to its next wait.
void cLessonScript::update()
{
    for (int i = 0; i < kNumLessonButtons; i++) {
        gLessonAnims.Anims[i]->update();
    }
    tLessonTrack* track_ = Tracks;
    for (int i = 0; i < kNumLessonTracks; i++, track_++) {
        tLessonTrack& track = *track_;
        while (track.Script != 0) {
            ASSERT(track.Pc < 0x40);
            if (track.Wait > 0) {
                track.Wait--;
                break;
            }
            int command = track.Script[track.Pc];
            switch (command & kLessonCmd_Mask) {
            default:
                track.Script = 0;
                break;
            case kLessonCmd_Show:
                track.Pc++;
                playAnim(command & kLessonCmd_ArgMask);
                break;
            case kLessonCmd_Hide:
                track.Pc++;
                playAnimBackwards(command & kLessonCmd_ArgMask);
                break;
            case kLessonCmd_Wait:
                track.Pc++;
                track.Wait = track.Script[track.Pc++];
                break;
            case kLessonCmd_End:
                ASSERT(track.LoopPc == 0);
                ASSERT(track.LoopCount == 0);
                track.Script = 0;
                break;
            case kLessonCmd_ShowController:
                track.Pc++;
                ShowsTop = false;
                if (!IsControllerShown) {
                    IsControllerShown = true;
                    FadeFrames = kLessonFadeFrames - FadeFrames;
                    track.Wait = FadeFrames;
                }
                break;
            case kLessonCmd_ShowControllerTop:
                track.Pc++;
                ShowsTop = true;
                if (!IsControllerShown) {
                    IsControllerShown = true;
                    FadeFrames = kLessonFadeFrames - FadeFrames;
                    track.Wait = FadeFrames;
                }
                break;
            case kLessonCmd_HideController:
                track.Pc++;
                if (IsControllerShown != 0) {
                    IsControllerShown = false;
                    FadeFrames = kLessonFadeFrames - FadeFrames;
                    track.Wait = FadeFrames;
                }
                break;
            case kLessonCmd_Repeat:
                ASSERT(track.LoopPc == 0);
                ASSERT(track.LoopCount == 0);
                track.Pc++;
                track.LoopCount = track.Script[track.Pc++];
                ASSERT(static_cast<unsigned int>(track.LoopCount) < 0x32);
                track.LoopPc = track.Pc;
                break;
            case kLessonCmd_EndRepeat:
                ASSERT(track.LoopPc != 0);
                if (track.LoopCount > 0) {
                    track.Pc = track.LoopPc;
                    track.LoopCount--;
                } else {
                    track.LoopPc = 0;
                    track.Pc++;
                    track.LoopCount = 0;
                }
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", getAnimIndex__13cLessonScripti);
#ifdef SKIP_ASM
// The animation of a script's argument: two numbers stand for buttons that have a number already.
int cLessonScript::getAnimIndex(int anim)
{
    if (anim == kLessonButton_XToo) {
        anim = kLessonButton_X;
    } else if (anim == kLessonButton_SquareToo) {
        anim = kLessonButton_Square;
    }
    ASSERT(static_cast<unsigned int>(anim) < kNumLessonButtons);
    return anim;
}
#endif

INCLUDE_ASM("main/lessonman", playAnim__13cLessonScripti);
#ifdef SKIP_ASM
// Lights the button of a script's argument.
void cLessonScript::playAnim(int anim)
{
    int index = getAnimIndex(anim);
    gLessonAnims.play(index);
}
#endif

INCLUDE_ASM("main/lessonman", playAnimBackwards__13cLessonScripti);
#ifdef SKIP_ASM
// Puts out the button of a script's argument.
void cLessonScript::playAnimBackwards(int anim)
{
    int index = getAnimIndex(anim);
    gLessonAnims.playBackwards(index);
}
#endif

INCLUDE_ASM("main/lessonman", draw__13cLessonScriptP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the controller, faded while it comes or goes, with its lit buttons.
void cLessonScript::draw(cScreenOverlay* overlay)
{
    if (!IsControllerShown && FadeFrames <= 0) {
        return;
    }
    {
        gGraphicsMan.SetDrawLayer(0xE);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        float alpha = 1.0f;
        if (FadeFrames > 0) {
            FadeFrames--;
            alpha = FadeFrames / float(kLessonFadeFrames);
            if (IsControllerShown) {
                alpha = 1.0f - alpha;
            }
            if (1.0f < alpha) {
                alpha = 1.0f;
            } else if (alpha < 0.0f) {
                alpha = 0.0f;
            }
        }
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        if (ShowsTop) {
            drawPicture(overlay, PICTURE_LESSON_CONTROLLER_TOP, 20.0f, 20.0f, 0, 1.0f, 1.0f);
        } else {
            drawPicture(overlay, PICTURE_LESSON_CONTROLLER, 20.0f, 20.0f, 0, 1.0f, 1.0f);
        }
        gGraphicsMan.SetDrawLayer(0xF);
        gLessonAnims.draw(overlay);
    }
}
#endif

INCLUDE_ASM("main/lessonman", __10cLessonManP13cAsyncBdrLoadi);
#ifdef SKIP_ASM
// Makes the lesson, and the rider who is drawn in the corner of the screen: the race's second.
cLessonMan::cLessonMan(cAsyncBdrLoad* loader, int bucket) : cBxObjNode(bucket)
{
    reset();
    Font = gApplication.getGame()->MenuFont;
    cBoarder* rider = new ("HudBdr", 0) cBoarder;
    IsRiderShown = 0;
    Rider = rider;
    rider->setEntry(1, lessonDemonstrator(&gGameData));
    tBoarderLoadFlags flags;
    flags.setForFrontEnd();
    loadRiderNow(loader, Rider, 0, flags);
}
#endif

INCLUDE_ASM("main/lessonman", _$_10cLessonMan);
#ifdef SKIP_ASM
// Frees the rider and his model.
cLessonMan::~cLessonMan()
{
    Rider->dropModel();
    delete Rider;
}
#endif

INCLUDE_ASM("main/lessonman", func_0012FD90__10cLessonMan);
#ifdef SKIP_ASM
// Whether the lesson is in one of the states 2, 3, 5, 6 and 7: all but the first and the menu before it.
bool cLessonMan::func_0012FD90()
{
    switch (State) {
    case kLessonStateIntro:
    case kLessonStateStart:
    case kLessonStatePractice:
    case kLessonStateEnd:
    case kLessonStateExit:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("main/lessonman", reset__10cLessonMan);
#ifdef SKIP_ASM
// Puts the lesson back to its first state.
void cLessonMan::reset()
{
    PreviousState = kLessonStateNull;
    PreviousHandler = 0;
    State = kLessonStateNull;
    NextState = kLessonStateNull;
    CurrentHandler = 0;
    Cues.Script.init();
    Cues.Current = -1;
    IsFinished = 0;
    Selected = 0;
    NumChoices = 0;
    MEM_fill(Choices, 0, sizeof(Choices));
    setNextState(kLessonStateInit);
}
#endif

INCLUDE_ASM("main/lessonman", stopCues__10cLessonMan);
#ifdef SKIP_ASM
// Stops the cues and forgets that the finish line was crossed.
void cLessonMan::stopCues()
{
    IsFinished = 0;
    Cues.Script.reset();
    Cues.Current = -1;
}
#endif

INCLUDE_ASM("main/lessonman", update__10cLessonMan);
#ifdef SKIP_ASM
// Changes to the state asked for, then runs the state's handler; nothing while the game is paused or a menu is open.
void cLessonMan::update()
{
    if (gApplication.getGame()->OverlayMan->getPauseMenuOverlay()->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    if (NextState) {
        changeState(NextState);
        NextState = kLessonStateNull;
    }
    if (PreviousState != State) {
        if (PreviousHandler) {
            PreviousHandler->OnLoseState(*this);
        }
        CurrentHandler->OnGainState(*this);
        PreviousHandler = 0;
        PreviousState = State;
    }
    CurrentHandler->OnUpdate(*this);
}
#endif

INCLUDE_ASM("main/lessonman", setNextState__10cLessonMani);
#ifdef SKIP_ASM
// Asks for a state at the next update; leaving takes the lesson's overlay away at once.
void cLessonMan::setNextState(int state)
{
    if (state == kLessonStateExit) {
        gApplication.getGame()->OverlayMan->hideOverlay(kOverlayLesson, -1);
    }
    NextState = state;
}
#endif

INCLUDE_ASM("main/lessonman", changeState__10cLessonMani);
#ifdef SKIP_ASM
// Goes to a state now, with its handler. The number must be one of tLessonState's.
void cLessonMan::changeState(int state)
{
    if (state == State) {
        return;
    }
    PreviousState = State;
    PreviousHandler = CurrentHandler;
    switch (state) {
    case kLessonStateInit:
        State = kLessonStateInit;
        CurrentHandler = &InitHandler;
        break;
    case kLessonStateIntro:
        State = kLessonStateIntro;
        CurrentHandler = &IntroHandler;
        break;
    case kLessonStateStart:
        State = kLessonStateStart;
        CurrentHandler = &StartHandler;
        break;
    case kLessonStateWait:
        State = kLessonStateWait;
        CurrentHandler = &WaitHandler;
        break;
    case kLessonStatePractice:
        State = kLessonStatePractice;
        CurrentHandler = &PracticeHandler;
        break;
    case kLessonStateEnd:
        State = kLessonStateEnd;
        CurrentHandler = &EndHandler;
        break;
    case kLessonStateExit:
        State = kLessonStateExit;
        CurrentHandler = &ExitHandler;
        break;
    default:
        CurrentHandler = 0;
        State = kLessonStateNull;
        break;
    }
    ASSERT(CurrentHandler);
}
#endif

INCLUDE_ASM("main/lessonman", render__10cLessonMan);
#ifdef SKIP_ASM
// Draws the rider in a small view in the corner of the screen, with a light of his own.
void cLessonMan::render()
{
    if (IsRiderShown) {
        float width = gPS2GraphicsMan.FrameWidth;
        float height = gPS2GraphicsMan.FrameHeight;
        gGraphicsMan.pushView();
        gGraphicsMan.SetViewportWindow(width * 0.018565060570836067f, height * 0.1f, width * 0.2828017473220825f,
                                height * 0.3933350443840027f);
        lessonManSetViewportPerspective(&gGraphicsMan, 0.37021636962890625f, 10.0f, 100000.0f);
        gGraphicsMan.pushMatrix();
        t4Vector vector(73.99202728271484f, 8.805580139160156f, 121.15090942382812f, 1.0f);
        setViewFromAngles(&gGraphicsMan, vector, -0.005178770516067743f, -1.5723919868469238f, 0.0f);
        t4Matrix matrix;
        reinterpret_cast<tDrawMatrix*>(&matrix)->identity();
        tBlendedPose* pose = Rider->Model.Poses;
        t3Vector offset = pose->Scale.Vector.X * pose->Position;
        vector.Vector.X = offset.Vector.X;
        vector.Vector.Y = offset.Vector.Y;
        vector.Vector.Z = offset.Vector.Z;
        vector.Vector.W = 1.0f;
        matrix.translate(vector);
        Rider->Model.poseBody(&matrix);
        Rider->Model.poseMeshes(2);
        lessonManApplyView(&gGraphicsMan);
        int layer = gGraphicsMan.getDrawLayer();
        gGraphicsMan.SetBlendMode(GM_BLEND_OPAQUE);
        gGraphicsMan.SetDrawLayer(3);
        float level = 0.4f;
        float brightness = 1.0f;
        tLightMats lights;
        setLightMats(&lights, t4Vector(1.0f, level, level, level), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.707f, -0.707f, 0.0f, 0.0f),
                     t4Vector(0.0f, brightness, brightness, brightness), t4Vector(0.0f, 0.0f, 0.0f, 0.0f),
                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        gPS2GraphicsMan.SetLightMats(lights);
        Rider->Model.drawParts(0);
        Rider->Model.drawBlended();
        gGraphicsMan.SetDrawLayer(layer);
        gGraphicsMan.popMatrix();
        PopViewport(&gGraphicsMan);
        gPS2GraphicsMan.SetVu1Program(0, 0);
        lessonManApplyView(&gGraphicsMan);
    }
}

#endif

INCLUDE_ASM("main/lessonman", drawOverlay__10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the lesson's part of its overlay for the state, and a question of the overlay on top.
void cLessonMan::drawOverlay(cScreenOverlay* overlay)
{
    if (gApplication.getGame()->OverlayMan->getPauseMenuOverlay()->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    switch (State) {
    case kLessonStateIntro:
        drawIntro(this, overlay);
        break;
    case kLessonStateStart:
        drawStart(this, overlay);
        break;
    case kLessonStateWait:
        drawWait(this, overlay);
        break;
    case kLessonStatePractice:
        Cues.draw(overlay);
        break;
    case kLessonStateEnd:
        drawEnd(this, overlay);
        break;
    case kLessonStateExit:
        break;
    }
    if (backdrop()->MessageLines[0]) {
        gGraphicsMan.SetDrawLayer(0x11);
        gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
        gGraphicsMan.BoarderRenderSetTexture(-1, 1);
        gShapeRenderer.setColour(0.8f, 0.1f, 0.1f, 0.1f);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        gGraphicsMan.SetDrawLayer(0x12);
        backdrop()->drawPromptMessage();
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawController__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the controller while the player is on the course.
void drawController(cLessonMan* man, cScreenOverlay* overlay)
{
    if (gApplication.getGame()->OverlayMan->getPauseMenuOverlay()->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    switch (man->State) {
    case kLessonStateIntro:
    case kLessonStateStart:
    case kLessonStateWait:
        break;
    case kLessonStatePractice:
        man->Cues.draw(overlay);
        break;
    case kLessonStateEnd:
    case kLessonStateExit:
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawLessonResults);
#ifdef SKIP_ASM
// Empty.
extern "C" void drawLessonResults()
{
}
#endif

INCLUDE_ASM("main/lessonman", drawLessonBackdrop__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the backdrop of the lesson's texts: the title, a line and the disc.
void drawLessonBackdrop(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop();
    gGraphicsMan.SetDrawLayer(5);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 0.0f);
    drawPicture(overlay, PICTURE_LESSON_TITLE, 40.0f, 70.0f, PICTURE_FROM_BOTTOM, 1.0f, 1.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gGraphicsMan.BoarderRenderSetTexture(-1, 1);
    gGraphicsMan.SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.drawRect(100.0f, 78.5f, 500.0f, 3.0f);
    drawPicture(overlay, PICTURE_DISC, 100.0f, 80.0f, PICTURE_CENTRED, 0.5f, 0.5f);
}
#endif

INCLUDE_ASM("main/lessonman", drawIntro__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Empty: the intro has no text.
void drawIntro(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", drawStart__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Empty.
void drawStart(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", drawWait__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the text before the lesson and its menu.
void drawWait(cLessonMan* man, cScreenOverlay* overlay)
{
    drawLessonBackdrop(man, overlay);
    cFont* font = gApplication.getGame()->MenuFont;
    cTextBlock box;
    box.setFont(font);
    box.init();
    box.TextColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    box.setScale(1.1f, 1.1f);
    box.Centred = 1;
    box.RightAligned = 0;
    box.setRect(130.0f, 200.0f, 360.0f, 150.0f);
    box.addText(LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kLessonIntro));
    box.wrapText();
    box.draw();
    drawMenu(man);
}
#endif

INCLUDE_ASM("main/lessonman", drawEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the text after the lesson and its menu.
void drawEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    drawLessonBackdrop(man, overlay);
    cFont* font = gApplication.getGame()->MenuFont;
    cTextBlock box;
    box.setFont(font);
    box.init();
    box.TextColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    box.setScale(1.1f, 1.1f);
    box.Centred = 1;
    box.RightAligned = 0;
    box.setRect(130.0f, 200.0f, 360.0f, 150.0f);
    box.addText(LOCALE_getstr(static_cast<cTextTable*>(gApplication.TextTable), kLessonDone));
    box.wrapText();
    box.draw();
    drawMenu(man);
}
#endif

INCLUDE_ASM("main/lessonman", drawMenu__FP10cLessonMan);
#ifdef SKIP_ASM
// Draws the menu's choices, as far left as the longest needs, unless a question is open.
void drawMenu(cLessonMan* man)
{
    if (!backdrop()->MessageLines[0]) {
        gGraphicsMan.SetDrawLayer(0xF);
        float x = 490.0f;
        for (int i = 0; i < kMaxLessonChoices; i++) {
            if (man->Choices[i]) {
                float left = 640.0f - (man->Font->textExtent(man->Choices[i], 0, 1.0f) + 65.0f);
                if (left < x) {
                    x = left;
                }
            }
        }
        float height = 100.0f;
        if (man->NumChoices == 1) {
            height = 65.0f;
        }
        gGraphicsMan.SetDrawLayer(0x10);
        drawTitledList(backdrop(), 0, man->Choices, man->NumChoices, man->Selected, PICTURE_X, x, 480.0f - height);
    }
}
#endif

INCLUDE_ASM("main/lessonman", updateMenu__10cLessonMan);
#ifdef SKIP_ASM
// Moves the choice by the buttons just pressed and returns them; 0 while a question is open, whose yes leaves.
int cLessonMan::updateMenu()
{
    if (backdrop()->MessageLines[0]) {
        int answer = backdrop()->getMessageAnswer(-1);
        if (answer == ANSWER_NONE) {
            return 0;
        }
        if (answer == ANSWER_CANCEL) {
            return 0;
        }
        gApplication.getGame()->LessonMan->setNextState(kLessonStateExit);
        return 0;
    }
    cPadDevice* pad = humanPlayer()->Input->Pad;
    int pressed = pad->Buttons & ~pad->LastButtons;
    pad->LastButtons |= pad->Buttons & pressed;
    if (pressed & PAD_DPAD_UP) {
        if (Selected > 0) {
            backdrop()->playMoveSound();
            Selected--;
        }
    } else if (pressed & PAD_DPAD_DOWN) {
        if (Selected < NumChoices - 1) {
            backdrop()->playMoveSound();
            Selected++;
        }
    }
    return pressed;
}
#endif

INCLUDE_ASM("main/lessonman", clearWorld__10cLessonMan);
#ifdef SKIP_ASM
// Clears the course's objects and effects and puts the rider and the camera back.
void cLessonMan::clearWorld()
{
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(kBucket_Emitters);
    resetWorld(gApplication.getGame()->AIWorld);
    gApplication.getGame()->LessonMan->resetPlayer();
    restartView(gApplication.getGame()->Views[0].Camera);
}
#endif

INCLUDE_ASM("main/lessonman", resetPlayer__10cLessonMan);
#ifdef SKIP_ASM
// Puts the player back on the start of his path.
void cLessonMan::resetPlayer()
{
    cPlayer* player = humanPlayer();
    cPathSys* paths = &gPaths;
    cEventPath* first = paths->getMainPath();
    ASSERT(first);
    cAIPath* second = paths->getStartPath(0);
    player->setPaths(first, second);
    player->initAlways();
    player->putAtLessonGate();
}
#endif

INCLUDE_ASM("main/lessonman", playCue__10cLessonMani);
#ifdef SKIP_ASM
// Starts a cue by the number a path event gives, which counts from 1.
void cLessonMan::playCue(int cue)
{
    Cues.playCue(cue - 1);
}
#endif

INCLUDE_ASM("main/lessonman", onFinishLine__10cLessonMan);
#ifdef SKIP_ASM
// Notes that the rider crossed the finish line.
void cLessonMan::onFinishLine()
{
    if (!IsFinished) {
        FinishTime = 0.0f;
        IsFinished = 1;
    }
}
#endif

INCLUDE_ASM("main/lessonman", setupLessonEndMenu__10cLessonMan);
#ifdef SKIP_ASM
// Sets the two choices for the end of the lesson: go on, or do it again.
void cLessonMan::setupLessonEndMenu()
{
    Selected = 0;
    NumChoices = 2;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = getText(kOvOptionContinue);
    Choices[1] = getText(kOvOptionRestart);
}
#endif

INCLUDE_ASM("main/lessonman", setupWaitMenu__10cLessonMan);
#ifdef SKIP_ASM
// Sets the one choice for the menu before the lesson.
void cLessonMan::setupWaitMenu()
{
    Selected = 0;
    NumChoices = 1;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = getText(kOvOptionContinue);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonInitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Empty.
void cLessonInitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__19cLessonIntroHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Starts the camera's flight and the greeting of the rider; Kaori has none and isn't shown.
void cLessonIntroHandler::OnGainState(cLessonMan& man)
{
    cBxCamera* camera = gApplication.getGame()->Views[0].Camera;
    camera->startScript("RaceStart");
    man.stopCues();
    int clip;
    switch (characterOf(man.Rider)) {
    case kRiderMac:
    default:
        clip = gMacIntroClips[BXrand() & 1];
        break;
    case kRiderMoby:
        clip = gMobyIntroClips[BXrand() & 1];
        break;
    case kRiderJP:
        clip = gJPIntroClips[BXrand() & 1];
        break;
    case kRiderJurgen:
        clip = gJurgenIntroClips[BXrand() & 1];
        break;
    }
    man.Rider->RiderAnim->play(clip, 0, 5);
    if (characterOf(man.Rider) != kRiderKaori) {
        man.IsRiderShown = 1;
    }
    gApplication.getGame()->OverlayMan->showOverlay(kOverlayLesson, -1);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__19cLessonIntroHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Plays the greeting, then goes on.
void cLessonIntroHandler::OnUpdate(cLessonMan& man)
{
    man.Rider->RiderAnim->updateAnimation(1.0f);
    man.Rider->RiderAnim->expireAnimation();
    if (playerOf(man.Rider)->isClipFinished()) {
        man.IsRiderShown = 0;
        man.setNextState(kLessonStateStart);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__19cLessonStartHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Clears the cues.
void cLessonStartHandler::OnGainState(cLessonMan& man)
{
    man.Cues.Script.reset();
    man.Cues.Current = -1;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__19cLessonStartHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Waits for the end of the camera's flight.
void cLessonStartHandler::OnUpdate(cLessonMan& man)
{
    if (!isScriptPlaying(gApplication.getGame()->Views[0].Camera)) {
        man.setNextState(kLessonStateWait);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Opens the menu.
void cLessonWaitHandler::OnGainState(cLessonMan& man)
{
    man.setupWaitMenu();
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// X starts the lesson.
void cLessonWaitHandler::OnUpdate(cLessonMan& man)
{
    if (man.updateMenu() & PAD_X) {
        if (man.Selected == 0) {
            backdrop()->playConfirmSound();
            man.setNextState(kLessonStatePractice);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Swaps the text for the controller and starts the countdown.
void cLessonPracticeHandler::OnGainState(cLessonMan& man)
{
    gApplication.getGame()->OverlayMan->hideOverlay(kOverlayLesson, -1);
    gApplication.getGame()->OverlayMan->showOverlay(kOverlayLessonController, -1);
    gApplication.getGame()->AI->setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Runs the cues; from the finish line on the rider in the corner cheers, and the lesson ends after 8 seconds.
void cLessonPracticeHandler::OnUpdate(cLessonMan& man)
{
    man.Cues.update();
    if (man.IsFinished) {
        if (man.FinishTime == 0.0f) {
            int clip;
            switch (characterOf(man.Rider)) {
            case kRiderMac:
            default:
                clip = kMacFinishClips[BXrand() % 3];
                break;
            case kRiderMoby:
                clip = kMobyFinishClips[BXrand() % 3];
                break;
            case kRiderJP:
                clip = kJPFinishClips[BXrand() % 3];
                break;
            case kRiderJurgen:
                clip = kJurgenFinishClips[BXrand() % 3];
                break;
            }
            man.Rider->RiderAnim->play(clip, 0, 5);
            if (characterOf(man.Rider) != kRiderKaori) {
                man.IsRiderShown = 1;
            }
        } else if (playerOf(man.Rider)->isClipFinished()) {
            man.IsRiderShown = 0;
        } else {
            man.Rider->RiderAnim->updateAnimation(1.0f);
            man.Rider->RiderAnim->expireAnimation();
        }
        man.FinishTime += 1.0f / 60.0f;
        if (man.FinishTime >= 8.0f) {
            if (playerOf(man.Rider)->isClipFinished()) {
                man.IsRiderShown = 0;
                man.setNextState(kLessonStateEnd);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Empty.
void cLessonPracticeHandler::OnLoseState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Swaps the controller for the text, starts the camera of the end and opens the menu.
void cLessonEndHandler::OnGainState(cLessonMan& man)
{
    gApplication.getGame()->OverlayMan->showOverlay(kOverlayLesson, -1);
    gApplication.getGame()->OverlayMan->hideOverlay(kOverlayLessonController, -1);
    cBxCamera* camera = gApplication.getGame()->Views[0].Camera;
    camera->startScript("RaceEnd");
    gApplication.getGame()->AI->endLesson();
    cPlayer* player = humanPlayer();
    player->Input->Pad->Key = 0;
    player->doFinishEvent();
    man.setupLessonEndMenu();
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
// X does the lesson again, or leaves for the track screen.
void cLessonEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.updateMenu() & PAD_X) {
        if (man.Selected == 1) {
            backdrop()->playConfirmSound();
            man.clearWorld();
            gApplication.getGame()->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 0) {
            gGameData.NextModule = kNext_TrackSelect;
            backdrop()->playConfirmSound();
            gApplication.getGame()->LessonMan->setNextState(kLessonStateExit);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Empty.
void cLessonExitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Leaves the race and takes the lesson's overlays away.
void cLessonExitHandler::OnUpdate(cLessonMan& man)
{
    gApplication.getGame()->IsLeaving = true;
    gApplication.getGame()->OverlayMan->hideOverlay(kOverlayLesson, -1);
    gApplication.getGame()->OverlayMan->hideOverlay(kOverlayLessonController, -1);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Starts the lesson again from its intro.
void cRestartLessonHandler::OnGainState(cAI& ai)
{
    gApplication.getGame()->LessonMan->setNextState(kLessonStateIntro);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Starts loading the lesson's animation banks.
void cLoadLessonHandler::OnGainState(cAI& ai)
{
    gAnimBankMan.streamLessonBanks();
    ai.IsLoading = 1;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
// When all is loaded, puts the player at the start and begins the lesson.
void cLoadLessonHandler::OnUpdate(cAI& ai)
{
    ai.updateModelLoad(0);
    if (ai.IsLoading == 0) {
        gApplication.getGame()->LessonMan->resetPlayer();
        gApplication.getGame()->LessonMan->setNextState(kLessonStateIntro);
        ai.forceAIState(AIS_PreLesson);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Empty.
void cPreLessonHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Empty: the lesson's manager starts the countdown itself.
void cPreLessonHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Lets go of the player's buttons.
void cEndLessonHandler::OnGainState(cAI& ai)
{
    humanPlayer()->Input->Pad->Key = 0;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Counts the time.
void cEndLessonHandler::OnUpdate(cAI& ai)
{
    ai.EventTimer += 1.0f / 60.0f;
}
#endif

INCLUDE_ASM("main/lessonman", getText__10cLessonMani);
#ifdef SKIP_ASM
// The text with a number (a tTextId), in the game's language.
const unsigned short* cLessonMan::getText(int id)
{
    return reinterpret_cast<const unsigned short*>(getUnquotedString(id));
}
#endif

INCLUDE_ASM("main/lessonman", _GLOBAL_$I$init__11tLessonAnim);

INCLUDE_ASM("main/lessonman", lessonManSetTexture);
#ifdef SKIP_ASM
// This file's copies of the graphics manager's inlines, up to lessonManApplyView; only the last is called.
extern "C" void lessonManSetTexture(cGraphicsMan* graphics, int textureId, int context)
{
    if (textureId < 0) {
        gPS2GraphicsMan.SetTexture(-1, context);
    } else {
        gPS2GraphicsMan.SetTexture(textureId, context);
    }
}
#endif

INCLUDE_ASM("main/lessonman", lessonManSetDrawLayer);
#ifdef SKIP_ASM
// This file's copy of SetDrawLayer.
extern "C" void lessonManSetDrawLayer(cGraphicsMan* graphics, int layer)
{
    gPS2GraphicsMan.SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("main/lessonman", lessonManSetBlendMode);
#ifdef SKIP_ASM
// This file's copy of SetBlendMode.
extern "C" void lessonManSetBlendMode(cGraphicsMan* graphics, int value)
{
    gPS2GraphicsMan.SetBlendMode(value, 1);
}
#endif

INCLUDE_ASM("main/lessonman", lessonManApplyView);
#ifdef SKIP_ASM
// This file's copy of ApplyView: sends the view's matrix to the draw state.
extern "C" void lessonManApplyView(cGraphicsMan* graphics)
{
    gPS2GraphicsMan.ApplyView();
}
#endif

INCLUDE_ASM("main/lessonman", PopViewport);
#ifdef SKIP_ASM
// Goes back to the view before.
extern "C" void PopViewport(cGraphicsMan* graphics)
{
    ASSERT(graphics);
    ASSERT(graphics->mViewportStackIdx > 0);
    graphics->mViewportStackIdx--;
    cGraphicsMan::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    graphics->SetViewportWindow(view.X, view.Y, view.W, view.H);
    if (view.IsOrthographic == 0) {
        lessonManSetViewportPerspective(graphics, view.Fov, view.ZNear, view.ZFar);
    } else {
        float left = view.Left;
        float top = view.Top;
        float right = view.Right;
        float bottom = view.Bottom;
        float zNear = view.ZNear;
        float zFar = view.ZFar;
        cGraphicsMan::tView& current = graphics->ViewportStack[graphics->mViewportStackIdx];
        current.IsOrthographic = 1;
        current.Left = left;
        current.Top = top;
        current.Right = right;
        current.Bottom = bottom;
        current.ZNear = zNear;
        current.ZFar = zFar;
        gPS2GraphicsMan.SetViewportOrthographic(current.X, current.Y, current.W, current.H, current.ZNear, current.ZFar,
                                 current.Left, current.Top, current.Right, current.Bottom);
    }
}
#endif

INCLUDE_ASM("main/lessonman", lessonManSetViewportPerspective);
#ifdef SKIP_ASM
// This file's copy of the setter of the view's perspective.
extern "C" void lessonManSetViewportPerspective(cGraphicsMan* graphics, float fov, float zNear, float zFar)
{
    cGraphicsMan::tView& view = graphics->ViewportStack[graphics->mViewportStackIdx];
    view.IsOrthographic = 0;
    view.ZNear = zNear;
    view.ZFar = zFar;
    view.Fov = fov;
    gPS2GraphicsMan.SetViewportPerspective(view.X, view.Y, view.W, view.H, zNear, zFar, fov);
}
#endif

INCLUDE_ASM("main/lessonman", SetViewportWindow__12cGraphicsManffff);
#ifdef SKIP_ASM
// Sets the rectangle of the view in use.
void cGraphicsMan::SetViewportWindow(float x, float y, float w, float h)
{
    ViewportStack[mViewportStackIdx].X = x;
    ViewportStack[mViewportStackIdx].Y = y;
    ViewportStack[mViewportStackIdx].W = w;
    ViewportStack[mViewportStackIdx].H = h;
    gPS2GraphicsMan.SetViewportWindow(x, y, w, h);
}
#endif

INCLUDE_ASM("main/lessonman", showRider__10cLessonMani);
#ifdef SKIP_ASM
// Shows or hides the rider in the corner.
void cLessonMan::showRider(int show)
{
    IsRiderShown = show;
}
#endif

INCLUDE_ASM("main/lessonman", getCharacter__10cLessonMan);
#ifdef SKIP_ASM
// Which rider is in the corner, a tGameRider.
int cLessonMan::getCharacter()
{
    return characterOf(Rider);
}
#endif

INCLUDE_ASM("main/lessonman", isOffCourse__10cLessonMan);
#ifdef SKIP_ASM
// Whether the player is not on the course.
int cLessonMan::isOffCourse()
{
    return State != kLessonStatePractice;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonInitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Empty.
void cLessonInitHandler::OnUpdate(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__19cLessonStateHandlerR10cLessonMan);
#ifdef SKIP_ASM
// The default for the handlers without one: empty.
void cLessonStateHandler::OnLoseState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", draw__11cLessonCuesP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the controller.
void cLessonCues::draw(cScreenOverlay* overlay)
{
    Script.draw(overlay);
}
#endif

INCLUDE_ASM("main/lessonman", update__11cLessonCues);
#ifdef SKIP_ASM
// Runs the cue's scripts.
void cLessonCues::update()
{
    Script.update();
}
#endif

INCLUDE_ASM("main/lessonman", _$_11cLessonCues);
#ifdef SKIP_ASM
// Empty.
cLessonCues::~cLessonCues()
{
}
#endif

INCLUDE_ASM("main/lessonman", _$_13cLessonScript);
#ifdef SKIP_ASM
// Empty.
cLessonScript::~cLessonScript()
{
}
#endif

INCLUDE_ASM("main/lessonman", playBackwards__14tLessonAnimSeti);
#ifdef SKIP_ASM
// Puts out one part of the controller.
void tLessonAnimSet::playBackwards(int index)
{
    ASSERT(static_cast<unsigned int>(index) < kNumLessonButtons && Anims[index]);
    Anims[index]->playBackwards();
}
#endif

INCLUDE_ASM("main/lessonman", play__14tLessonAnimSeti);
#ifdef SKIP_ASM
// Lights one part of the controller.
void tLessonAnimSet::play(int index)
{
    ASSERT(static_cast<unsigned int>(index) < kNumLessonButtons && Anims[index]);
    Anims[index]->play();
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Empty.
void cRestartLessonHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Empty.
void cRestartLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Empty.
void cPreLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
// Empty.
void cLoadLessonHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", func_00131B60);
#ifdef SKIP_ASM
// Empty.
extern "C" void func_00131B60()
{
}
#endif

INCLUDE_ASM("main/lessonman", lessonManFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void lessonManFreeBlock(void* block)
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
// A tLessonAnim as it is written out, with room for eight frames (descriptive name).
struct tLessonAnimData {
    int NumFrames;
    float X;
    float Y;
    int Flags;
    float Duration;
    int Frame;
    int State;
    float Time;
    int Frames[8];
};
// The lit parts of the controller: where each one is drawn, from the corner of the controller's picture.
tLessonAnimData gLessonAnimUp = {
    1, 38.0f, 37.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_DPAD_UP },
};
tLessonAnimData gLessonAnimDown = {
    1, 38.0f, 68.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_DPAD_DOWN },
};
tLessonAnimData gLessonAnimLeft = {
    1, 22.0f, 54.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_DPAD_LEFT },
};
tLessonAnimData gLessonAnimRight = {
    1, 51.0f, 54.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_DPAD_RIGHT },
};
tLessonAnimData gLessonAnimSquare = {
    1, 179.0f, 54.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_SQUARE },
};
tLessonAnimData gLessonAnimTriangle = {
    1, 196.0f, 31.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_TRIANGLE },
};
tLessonAnimData gLessonAnimCircle = {
    1, 216.0f, 54.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_CIRCLE },
};
tLessonAnimData gLessonAnimX = {
    1, 196.0f, 75.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_X },
};
tLessonAnimData gLessonAnimShoulderRightUpper = {
    1, 192.0f, 12.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_SHOULDER_RIGHT_UPPER },
};
tLessonAnimData gLessonAnimShoulderLeftUpper = {
    1, 37.0f, 12.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_SHOULDER_LEFT_UPPER },
};
tLessonAnimData gLessonAnimShoulderRightLower = {
    1, 194.0f, 31.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_SHOULDER_RIGHT_LOWER },
};
tLessonAnimData gLessonAnimShoulderLeftLower = {
    1, 38.0f, 31.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_SHOULDER_LEFT_LOWER },
};
tLessonAnimData gLessonAnimStickUp = {
    1, 71.0f, 68.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_STICK_UP },
};
tLessonAnimData gLessonAnimStickDown = {
    1, 71.0f, 80.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_STICK_DOWN },
};
tLessonAnimData gLessonAnimStickLeft = {
    1, 55.0f, 79.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_STICK_LEFT },
};
tLessonAnimData gLessonAnimStickRight = {
    1, 75.0f, 79.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_STICK_RIGHT },
};
tLessonAnimData gLessonAnimSelect = {
    1, 95.0f, 51.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_SELECT },
};
tLessonAnimData gLessonAnimStart = {
    1, 144.0f, 51.0f, 0, 0.0f, 0, kLessonAnim_Hidden, 0.0f, { PICTURE_LESSON_START },
};
tLessonAnimSet gLessonAnims = {
    20.0f,
    20.0f,
    {
        reinterpret_cast<tLessonAnim*>(&gLessonAnimUp),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimDown),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimLeft),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimRight),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimSquare),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimTriangle),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimCircle),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimX),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimStickUp),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimStickDown),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimStickLeft),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimStickRight),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimSelect),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimStart),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimShoulderRightUpper),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimShoulderLeftUpper),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimShoulderRightLower),
        reinterpret_cast<tLessonAnim*>(&gLessonAnimShoulderLeftLower),
    }
};

// The picture scripts of the lines. The buttons light up and go out as the rider should press them.
int gLessonScriptStickLeftRight[18] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 5,
        kLessonCmd_Show | kLessonButton_StickLeft,
        kLessonCmd_Wait, 18,
        kLessonCmd_Hide | kLessonButton_StickLeft,
        kLessonCmd_Wait, 0,
        kLessonCmd_Show | kLessonButton_StickRight,
        kLessonCmd_Wait, 18,
        kLessonCmd_Hide | kLessonButton_StickRight,
        kLessonCmd_Wait, 0,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptStickUp[12] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 5,
        kLessonCmd_Show | kLessonButton_StickUp,
        kLessonCmd_Wait, 30,
        kLessonCmd_Hide | kLessonButton_StickUp,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptLeftAndRight[14] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 2,
        kLessonCmd_Show | kLessonButton_Left,
        kLessonCmd_Show | kLessonButton_Right,
        kLessonCmd_Wait, 30,
        kLessonCmd_Hide | kLessonButton_Left,
        kLessonCmd_Hide | kLessonButton_Right,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptTapX[12] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 3,
        kLessonCmd_Show | kLessonButton_XToo,
        kLessonCmd_Wait, 30,
        kLessonCmd_Hide | kLessonButton_XToo,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptHoldX[12] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 3,
        kLessonCmd_Show | kLessonButton_XToo,
        kLessonCmd_Wait, 120,
        kLessonCmd_Hide | kLessonButton_XToo,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptShoulders[18] = {
    kLessonCmd_ShowControllerTop,
    kLessonCmd_Repeat, 5,
        kLessonCmd_Show | kLessonButton_ShoulderRightUpper,
        kLessonCmd_Show | kLessonButton_ShoulderLeftUpper,
        kLessonCmd_Show | kLessonButton_ShoulderRightLower,
        kLessonCmd_Show | kLessonButton_ShoulderLeftLower,
        kLessonCmd_Wait, 30,
        kLessonCmd_Hide | kLessonButton_ShoulderRightUpper,
        kLessonCmd_Hide | kLessonButton_ShoulderLeftUpper,
        kLessonCmd_Hide | kLessonButton_ShoulderRightLower,
        kLessonCmd_Hide | kLessonButton_ShoulderLeftLower,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptShoulderPairs3[25] = {
    kLessonCmd_ShowControllerTop,
    kLessonCmd_Show | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_ShoulderRightLower,
    kLessonCmd_Show | kLessonButton_ShoulderLeftUpper,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_ShoulderRightLower,
    kLessonCmd_Hide | kLessonButton_ShoulderLeftUpper,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Show | kLessonButton_ShoulderLeftLower,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Hide | kLessonButton_ShoulderLeftLower,
    kLessonCmd_Wait, 30,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptShoulderPairs5[41] = {
    kLessonCmd_ShowControllerTop,
    kLessonCmd_Show | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Wait, 60,
    kLessonCmd_Hide | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_ShoulderRightLower,
    kLessonCmd_Show | kLessonButton_ShoulderLeftUpper,
    kLessonCmd_Wait, 60,
    kLessonCmd_Hide | kLessonButton_ShoulderRightLower,
    kLessonCmd_Hide | kLessonButton_ShoulderLeftUpper,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Show | kLessonButton_ShoulderLeftLower,
    kLessonCmd_Wait, 60,
    kLessonCmd_Hide | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Hide | kLessonButton_ShoulderLeftLower,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Show | kLessonButton_ShoulderRightLower,
    kLessonCmd_Wait, 60,
    kLessonCmd_Hide | kLessonButton_ShoulderRightUpper,
    kLessonCmd_Hide | kLessonButton_ShoulderRightLower,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_ShoulderLeftUpper,
    kLessonCmd_Show | kLessonButton_ShoulderLeftLower,
    kLessonCmd_Wait, 60,
    kLessonCmd_Hide | kLessonButton_ShoulderLeftUpper,
    kLessonCmd_Hide | kLessonButton_ShoulderLeftLower,
    kLessonCmd_Wait, 30,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptXWithLeftRight[23] = {
    kLessonCmd_ShowController,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Left,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Left,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Right,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Right,
    kLessonCmd_Wait, 30,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptXThenLeftRight[23] = {
    kLessonCmd_ShowController,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Left,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Left,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Right,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Right,
    kLessonCmd_Wait, 30,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptTapSquare[12] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 5,
        kLessonCmd_Show | kLessonButton_SquareToo,
        kLessonCmd_Wait, 30,
        kLessonCmd_Hide | kLessonButton_SquareToo,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptXWithUpDown[23] = {
    kLessonCmd_ShowController,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Up,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Up,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Down,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Down,
    kLessonCmd_Wait, 30,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptXWithUpLeft[18] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 2,
        kLessonCmd_Show | kLessonButton_XToo,
        kLessonCmd_Show | kLessonButton_Up,
        kLessonCmd_Show | kLessonButton_Left,
        kLessonCmd_Wait, 120,
        kLessonCmd_Hide | kLessonButton_XToo,
        kLessonCmd_Wait, 60,
        kLessonCmd_Hide | kLessonButton_Up,
        kLessonCmd_Hide | kLessonButton_Left,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptXWithDown[16] = {
    kLessonCmd_ShowController,
    kLessonCmd_Repeat, 2,
        kLessonCmd_Show | kLessonButton_XToo,
        kLessonCmd_Show | kLessonButton_Down,
        kLessonCmd_Wait, 120,
        kLessonCmd_Hide | kLessonButton_XToo,
        kLessonCmd_Wait, 120,
        kLessonCmd_Hide | kLessonButton_Down,
        kLessonCmd_Wait, 30,
    kLessonCmd_EndRepeat,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptXWithUpDownThenTurn[27] = {
    kLessonCmd_ShowController,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Up,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Hide | kLessonButton_Up,
    kLessonCmd_Show | kLessonButton_Left,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Left,
    kLessonCmd_Wait, 30,
    kLessonCmd_Show | kLessonButton_XToo,
    kLessonCmd_Show | kLessonButton_Down,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_XToo,
    kLessonCmd_Hide | kLessonButton_Down,
    kLessonCmd_Show | kLessonButton_Right,
    kLessonCmd_Wait, 120,
    kLessonCmd_Hide | kLessonButton_Right,
    kLessonCmd_Wait, 30,
    kLessonCmd_HideController,
    kLessonCmd_End,
};

int gLessonScriptNone[1] = {
    kLessonCmd_End,
};

// The lines of each cue: the speech and the picture script that goes with it.
tLessonCue gLessonCue1Lines[3] = {
    { 4, { gLessonScriptStickLeftRight, 0, 0, 0 } }, { 5, { gLessonScriptStickLeftRight, 0, 0, 0 } },
{ 6, { gLessonScriptStickLeftRight, 0, 0, 0 } },
};

tLessonCue gLessonCue2Lines[5] = {
    { 7, { gLessonScriptStickUp, 0, 0, 0 } }, { 8, { gLessonScriptStickUp, 0, 0, 0 } },
{ 9, { gLessonScriptNone, 0, 0, 0 } },
    { 10, { gLessonScriptNone, 0, 0, 0 } }, { 11, { gLessonScriptNone, 0, 0, 0 } },
};

tLessonCue gLessonCue3Lines[5] = {
    { 12, { gLessonScriptNone, 0, 0, 0 } }, { 13, { gLessonScriptLeftAndRight, 0, 0, 0 } },
{ 14, { gLessonScriptTapX, 0, 0, 0 } },
    { 15, { gLessonScriptTapX, 0, 0, 0 } }, { 16, { gLessonScriptNone, 0, 0, 0 } },
};

tLessonCue gLessonCue4Lines[1] = { { 17, { gLessonScriptLeftAndRight, 0, 0, 0 } } };

tLessonCue gLessonCue5Lines[3] = {
    { 18, { gLessonScriptTapX, 0, 0, 0 } }, { 19, { gLessonScriptHoldX, 0, 0, 0 } },
{ 20, { gLessonScriptHoldX, 0, 0, 0 } },
};

tLessonCue gLessonCue6Lines[3] = {
    { 21, { gLessonScriptShoulders, 0, 0, 0 } }, { 22, { gLessonScriptShoulderPairs3, 0, 0, 0 } },
{ 23, { gLessonScriptShoulderPairs5, 0, 0, 0 } },
};

tLessonCue gLessonCue7Lines[7] = {
    { 24, { gLessonScriptNone, 0, 0, 0 } }, { 25, { gLessonScriptXWithLeftRight, 0, 0, 0 } },
{ 26, { gLessonScriptNone, 0, 0, 0 } },
    { 27, { gLessonScriptNone, 0, 0, 0 } }, { 28, { gLessonScriptXThenLeftRight, 0, 0, 0 } },
{ 29, { gLessonScriptNone, 0, 0, 0 } },
    { 30, { gLessonScriptNone, 0, 0, 0 } },
};

tLessonCue gLessonCue8Lines[4] = {
    { 31, { gLessonScriptNone, 0, 0, 0 } }, { 32, { gLessonScriptTapSquare, 0, 0, 0 } },
{ 33, { gLessonScriptShoulders, 0, 0, 0 } },
    { 34, { gLessonScriptNone, 0, 0, 0 } },
};

tLessonCue gLessonCue9Lines[4] = {
    { 35, { gLessonScriptNone, 0, 0, 0 } }, { 36, { gLessonScriptXWithUpDownThenTurn, 0, 0, 0 } },
{ 37, { gLessonScriptNone, 0, 0, 0 } },
    { 38, { gLessonScriptXWithUpDown, 0, 0, 0 } },
};

tLessonCue gLessonCue10Lines[2] = { { 39, { gLessonScriptXWithUpLeft, 0, 0, 0 } },
                                   { 40, { gLessonScriptNone, 0, 0, 0 } } };

tLessonCue gLessonCue11Lines[2] = { { 41, { gLessonScriptXWithDown, 0, 0, 0 } },
                                   { 42, { gLessonScriptXWithUpDown, 0, 0, 0 } } };

tLessonCue gLessonCue12Lines[5] = {
    { 43, { gLessonScriptXWithUpLeft, 0, 0, 0 } }, { 44, { gLessonScriptShoulders, 0, 0, 0 } },
{ 45, { gLessonScriptNone, 0, 0, 0 } },
    { 46, { gLessonScriptNone, 0, 0, 0 } }, { 47, { gLessonScriptNone, 0, 0, 0 } },
};

// The cues by their number, less one, in the path events.
tLessonCueList kLessonCueLists[kNumLessonCues] = {
    { 3, gLessonCue1Lines }, { 5, gLessonCue2Lines }, { 5, gLessonCue3Lines }, { 1, gLessonCue4Lines },
{ 3, gLessonCue5Lines },
    { 3, gLessonCue6Lines }, { 7, gLessonCue7Lines }, { 4, gLessonCue8Lines }, { 4, gLessonCue9Lines },
{ 2, gLessonCue10Lines },
    { 2, gLessonCue11Lines }, { 5, gLessonCue12Lines },
};
#endif

#ifdef SKIP_ASM
// The clips he picks from at the start (animation ids without a known name).
int gMacIntroClips[2] = { kAID_MacLessonIntro1, kAID_MacLessonIntro2 };
int gMobyIntroClips[2] = { kAID_MobyLessonIntro1, kAID_MobyLessonIntro2 };
int gJPIntroClips[2] = { kAID_JPLessonIntro1, kAID_JPLessonIntro2 };
int gJurgenIntroClips[2] = { kAID_JurgenLessonIntro1, kAID_JurgenLessonIntro2 };
#endif

#ifdef SKIP_ASM
// The clips the rider in the corner picks from at the finish (animation ids without a known name).
const int kMacFinishClips[3] = { kAID_MacLessonFinish1, kAID_MacLessonFinish2, kAID_MacLessonFinish3 };
const int kMobyFinishClips[3] = { kAID_MobyLessonFinish1, kAID_MobyLessonFinish2, kAID_MobyLessonFinish3 };
const int kJPFinishClips[3] = { kAID_JPLessonFinish1, kAID_JPLessonFinish2, kAID_JPLessonFinish3 };
const int kJurgenFinishClips[3] = { kAID_JurgenLessonFinish1, kAID_JurgenLessonFinish2, kAID_JurgenLessonFinish3 };
#endif
