#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaytextcolours.h"
#endif
#include "ai/boarderhandler.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "bxassert.h"
#include "main/game.h"
#include "math/vector.h"
#include "realmem.h"
#include "replay/frame.h"
#include "replay/replay.h"
#include "ui/overlaycolours.h"

// The pad rumble (object/broadphasebox).
#include "input/input.h"
#include "math/eamath.h"
#include "ai/boardercmd.h"
#include "ui/overlayman.h"

class cPadRumble {
public:
    cPadRumble(cPadDevice* pad);

    char Unknown00[8];
    void addHit(const t4Vector& velocity, const t4Vector& normal);
    void addAmount(float amount);
    void update();
};

class cBoarder;

// The words of the rider's roster entry that pick his buttons (descriptive name).
struct tPadEntryView {
    char Unknown00[0x2C];
    int Unknown2C;
    char Unknown30[0x14];
    int Unknown44;
    char Unknown48[0x10];
    int Unknown58;
};
static inline const tPadEntryView* padEntry(const cBoarder* rider)
{
    return reinterpret_cast<const tPadEntryView*>(rider->Entry);
}
extern int kTrickInputs[][3][15]; // the button rows, by board kind and control layout

// Descriptive name: the control and the command of one frame, for whoever asks the rider for them.
struct tPadRecord {
    int Control; // eControlState
    eMotionState Motion;
    tControlCmd Cmd;
};
extern "C" int inputCheckExact(cInput* input, int button);
extern "C" int isAny(cInput* input, int button);
extern "C" int inputCheckExactPressed(cInput* input, int button);
extern "C" int isAnyPressed(cInput* input, int button);

// The replay, asked through the game with its check.
static inline cReplay* getReplay()
{
    cGame* game = gApplication.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

// The player's saved state, at 0x890. Size 0xC.
struct tPlayerState {
    /* 0x0 */ int StateSize;
    /* 0x4 */ int StateMarker;
    /* 0x8 */ int RandomGrab; // descriptive name: the grab chosen while kIS_RandomGrab is held
};

// This game's layout of the human player's rider handler, as far as used here (SSX Tricky's cPlayer; its header
// isn't written for this game).
float fCos(float angle); // the cosine

class cPlayer : public cBoarderHandler {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // The rider himself, the handler's virtual base (descriptive name).
    cBoarder* Rider() { return this; }
    void setInput(cInput* input);
    void updateSpeedScale();
    bool isEventAhead(int type, float ahead);
    virtual void update();
    virtual void getControlCmd(tControlCmd* cmd);
    virtual void rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void rumble(float value);
    virtual void beginHighlight();
    virtual void setTrickScore(float value);
    virtual void endHighlight();
    virtual void clearHighlights();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    cHighlight* getHighlight(int index);
    bool hasHighlight(int index);
    cInput* getInput();

    /* 0x890 */ tPlayerState State;
    /* 0x89C */ int Unknown89C;
    /* 0x8A0 */ cInput* Input;
    /* 0x8A4 */ cPadRumble* Rumble;
    /* 0x8A8 */ void* ReplayCache;
    /* 0x8AC */ cHighlightRecorder* Snapshots;
};
#endif

INCLUDE_ASM("ai/player", __7cPlayerii);
#ifdef SKIP_ASM
cPlayer::cPlayer(int bucket) : cBoarderHandler(bucket)
{
    if (gApplication.getGame()->Replay) {
        ReplayCache = gApplication.getGame()->Replay->addCache();
        Snapshots = gApplication.getGame()->Replay->addSnapShot(gApplication.getGame()->AI->NumberOfPlayersAllocated);
    } else {
        ReplayCache = 0;
        Snapshots = 0;
    }
    Driver = tUnknown41C_1;
}
#endif

INCLUDE_ASM("ai/player", _$_7cPlayer);
#ifdef SKIP_ASM
cPlayer::~cPlayer()
{
    if (ReplayCache) {
        gApplication.getGame()->Replay->removeCache(static_cast<cReplayCache*>(ReplayCache));
    }
    if (Snapshots) {
        gApplication.getGame()->Replay->removeSnapShot(Snapshots);
    }
    delete Rumble;
}
#endif

INCLUDE_ASM("ai/player", getControlCmd__7cPlayerP11tControlCmd);
#ifdef SKIP_ASM
// Descriptive names: take a grab over into the command if its buttons are held.
#define readGrab(command, grab) if (inputCheckExact(Input, grab)) { cmd->command.GrabID = grab; }
#define readGrabPressed(grab) if (inputCheckExact(Input, grab)) { cmd->NaturalAirCmd.GrabPressed = 1; }

// Reads the pad into the frame's command, for the control the rider is in.
void cPlayer::getControlCmd(tControlCmd* cmd)
{
    MEM_fill(cmd, 0, sizeof(tControlCmd));
    tPadRecord* record = reinterpret_cast<tPadRecord*>(Rider()->getInputRecord());
    if (record) {
        MEM_fill(record, 0, sizeof(tPadRecord));
        int control = ControlState;
        record->Motion = MotionState;
        record->Control = control;
    } else if (gApplication.getGame()->OverlayMan->isInputBlocked() &&
               (!gApplication.getGame()->Replay || !gApplication.getGame()->Replay->AutoReplay)) {
        if (ControlState == CS_Spin || ControlState == CS_Air) {
            cmd->SpinCmd.GrabID = kIS_NoGrab;
        }
        ASSERT(getReplay() == 0 || getReplay()->EndReplay);
        return;
    }
    switch (ControlState) {
    case CS_Void:
    case CS_FinishLine:
    case CS_Gate2Base:
    case CS_ResetWait:
        break;
    case CS_Bump:
    case CS_Cruise:
    case CS_ChangeFakie:
    case CS_FakieCruise:
    case CS_LandHard:
    case CS_LandNormal:
    case CS_GetupFromSit: {
        float scale = 31.0f;
        updateSpeedScale();
        cmd->CruiseCmd.CruiseTurn = static_cast<int>(Input->getAxis(kISAxis_Turn) * scale);
        cmd->CruiseCmd.JumpPressed = inputCheckExactPressed(Input, kIS_Antic);
        cmd->CruiseCmd.JumpHeld = inputCheckExact(Input, kIS_Antic);
        cmd->CruiseCmd.AutoPop = inputCheckExact(Input, kIS_AutoPop);
        cmd->CruiseCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        cmd->CruiseCmd.BoostHeld = isAny(Input, kIS_Modifier);
        cmd->CruiseCmd.BoostPressed = isAnyPressed(Input, kIS_Modifier);
        cmd->CruiseCmd.CruiseBrake = static_cast<int>(Input->getAxis(kISAxis_Brake) * scale);
        cmd->CruiseCmd.CruiseCrouch = static_cast<int>(Input->getAxis(kISAxis_Crouch) * scale);
        cmd->CruiseCmd.ShoveLeft = inputCheckExact(Input, kIS_ShoveLeft) || Input->getAxis(kISAxis_Shove) > 0.0f;
        cmd->CruiseCmd.ShoveRight = inputCheckExact(Input, kIS_ShoveRight) || Input->getAxis(kISAxis_Shove) < 0.0f;
        State.RandomGrab = kIS_NoGrab;
        break;
    }
    case CS_Railslide: {
        float scale = 31.0f;
        updateSpeedScale();
        cmd->RailslideCmd.RailBalance = static_cast<int>(Input->getAxis(kISAxis_Turn) * scale);
        cmd->RailslideCmd.CruiseCrouch = static_cast<int>(Input->getAxis(kISAxis_Crouch) * scale);
        cmd->RailslideCmd.RailSpin = static_cast<int>(Input->getAxis(kISAxis_RailSpin) * scale);
        cmd->RailslideCmd.JumpPressed = inputCheckExactPressed(Input, kIS_Antic);
        cmd->RailslideCmd.JumpHeld = inputCheckExact(Input, kIS_Antic);
        cmd->RailslideCmd.AutoPop = inputCheckExact(Input, kIS_AutoPop);
        cmd->RailslideCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        cmd->RailslideCmd.SpinMode = isAny(Input, kIS_RailSpinMode);
        cmd->RailslideCmd.BoostHeld = isAny(Input, kIS_Modifier);
        break;
    }
    case CS_Prewind: {
        float scale = 31.0f;
        cmd->PrewindCmd.PrewindTurn = static_cast<int>(Input->getAxis(kISAxis_PrewindTurn) * scale);
        cmd->PrewindCmd.PrewindSpin = static_cast<int>(Input->getAxis(kISAxis_PrewindSpin) * scale);
        cmd->PrewindCmd.PrewindFlip = static_cast<int>(Input->getAxis(kISAxis_PrewindFlip) * scale);
        cmd->PrewindCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        cmd->PrewindCmd.JumpHeld = inputCheckExact(Input, kIS_Antic);
        cmd->PrewindCmd.JumpAbort = inputCheckExact(Input, kIS_AnticAbort);
        cmd->PrewindCmd.BoostHeld = isAny(Input, kIS_Modifier);
        break;
    }
    case CS_Jump:
        cmd->PrewindCmd.JumpHeld = inputCheckExact(Input, kIS_Antic);
        cmd->PrewindCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        break;
    case CS_Spin:
        cmd->SpinCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        cmd->SpinCmd.Tweak = inputCheckExact(Input, kIS_Tweak);
        cmd->SpinCmd.LateSpinMode = inputCheckExact(Input, kIS_LateSpinMode);
        cmd->SpinCmd.Spin = static_cast<int>(Input->getAxis(kISAxis_Spin) * 31.0f);
        cmd->SpinCmd.Flip = static_cast<int>(Input->getAxis(kISAxis_Flip) * 31.0f);
        cmd->SpinCmd.LateSpin = static_cast<int>(Input->getAxis(kISAxis_LateSpin));
        cmd->SpinCmd.LateFlip = static_cast<int>(Input->getAxis(kISAxis_LateFlip));
        cmd->SpinCmd.GrabID = kIS_NoGrab;
        cmd->SpinCmd.RandomGrab = inputCheckExact(Input, kIS_RandomGrab);
        if (!cmd->SpinCmd.RandomGrab) {
            readGrab(SpinCmd, kIS_CanadianBacon);
            readGrab(SpinCmd, kIS_ChickenSalad);
            readGrab(SpinCmd, kIS_Crail);
            readGrab(SpinCmd, kIS_Cross);
            readGrab(SpinCmd, kIS_Experimental);
            readGrab(SpinCmd, kIS_FlyingSquirrel);
            readGrab(SpinCmd, kIS_Iguana);
            readGrab(SpinCmd, kIS_Indy);
            readGrab(SpinCmd, kIS_Japan);
            readGrab(SpinCmd, kIS_Lein);
            readGrab(SpinCmd, kIS_Melancholy);
            readGrab(SpinCmd, kIS_Method);
            readGrab(SpinCmd, kIS_Mute);
            readGrab(SpinCmd, kIS_Nosegrab);
            readGrab(SpinCmd, kIS_Nuclear);
            readGrab(SpinCmd, kIS_RoastBeef);
            readGrab(SpinCmd, kIS_Rocket);
            readGrab(SpinCmd, kIS_Seatbelt);
            readGrab(SpinCmd, kIS_Skunk);
            readGrab(SpinCmd, kIS_Slob);
            readGrab(SpinCmd, kIS_Spaghetti);
            readGrab(SpinCmd, kIS_Stiffy);
            readGrab(SpinCmd, kIS_Stalefish);
            readGrab(SpinCmd, kIS_Stalemaskey);
            readGrab(SpinCmd, kIS_SwissCheese);
            readGrab(SpinCmd, kIS_Tailgrab);
        }
        break;
    case CS_Air:
        cmd->AirCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        cmd->AirCmd.Tweak = inputCheckExact(Input, kIS_Tweak);
        cmd->AirCmd.LateSpinMode = inputCheckExact(Input, kIS_LateSpinMode);
        cmd->AirCmd.ShoveLeft = Input->getAxis(kISAxis_Shove) > 0.0f;
        cmd->AirCmd.ShoveRight = Input->getAxis(kISAxis_Shove) < 0.0f;
        cmd->AirCmd.AirTurn = static_cast<int>(Input->getAxis(kISAxis_AirTurn) * 31.0f);
        cmd->AirCmd.AirTilt = static_cast<int>(Input->getAxis(kISAxis_AirTilt) * 31.0f);
        cmd->AirCmd.LateSpin = static_cast<int>(Input->getAxis(kISAxis_LateSpin));
        cmd->AirCmd.LateFlip = static_cast<int>(Input->getAxis(kISAxis_LateFlip));
        cmd->AirCmd.GrabID = kIS_NoGrab;
        cmd->AirCmd.RandomGrab = inputCheckExact(Input, kIS_RandomGrab);
        if (!cmd->AirCmd.RandomGrab) {
            readGrab(AirCmd, kIS_CanadianBacon);
            readGrab(AirCmd, kIS_ChickenSalad);
            readGrab(AirCmd, kIS_Crail);
            readGrab(AirCmd, kIS_Cross);
            readGrab(AirCmd, kIS_Experimental);
            readGrab(AirCmd, kIS_FlyingSquirrel);
            readGrab(AirCmd, kIS_Iguana);
            readGrab(AirCmd, kIS_Indy);
            readGrab(AirCmd, kIS_Japan);
            readGrab(AirCmd, kIS_Lein);
            readGrab(AirCmd, kIS_Melancholy);
            readGrab(AirCmd, kIS_Method);
            readGrab(AirCmd, kIS_Mute);
            readGrab(AirCmd, kIS_Nosegrab);
            readGrab(AirCmd, kIS_Nuclear);
            readGrab(AirCmd, kIS_RoastBeef);
            readGrab(AirCmd, kIS_Rocket);
            readGrab(AirCmd, kIS_Seatbelt);
            readGrab(AirCmd, kIS_Skunk);
            readGrab(AirCmd, kIS_Slob);
            readGrab(AirCmd, kIS_Spaghetti);
            readGrab(AirCmd, kIS_Stiffy);
            readGrab(AirCmd, kIS_Stalefish);
            readGrab(AirCmd, kIS_Stalemaskey);
            readGrab(AirCmd, kIS_SwissCheese);
            readGrab(AirCmd, kIS_Tailgrab);
        }
        break;
    case CS_NaturalAir: {
        float scale = 31.0f;
        cmd->NaturalAirCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        cmd->NaturalAirCmd.CruiseTurn = static_cast<int>(Input->getAxis(kISAxis_Turn) * scale);
        cmd->NaturalAirCmd.PrewindSpin = static_cast<int>(Input->getAxis(kISAxis_PrewindSpin) * scale);
        cmd->NaturalAirCmd.PrewindFlip = static_cast<int>(Input->getAxis(kISAxis_PrewindFlip) * scale);
        cmd->NaturalAirCmd.CruiseCrouch = static_cast<int>(Input->getAxis(kISAxis_Crouch) * scale);
        State.RandomGrab = kIS_NoGrab;
        if (inputCheckExact(Input, kIS_RandomGrab)) {
            cmd->NaturalAirCmd.GrabPressed = 1;
        } else {
            readGrabPressed(kIS_CanadianBacon);
            readGrabPressed(kIS_ChickenSalad);
            readGrabPressed(kIS_Crail);
            readGrabPressed(kIS_Cross);
            readGrabPressed(kIS_Experimental);
            readGrabPressed(kIS_FlyingSquirrel);
            readGrabPressed(kIS_Iguana);
            readGrabPressed(kIS_Indy);
            readGrabPressed(kIS_Japan);
            readGrabPressed(kIS_Lein);
            readGrabPressed(kIS_Melancholy);
            readGrabPressed(kIS_Method);
            readGrabPressed(kIS_Mute);
            readGrabPressed(kIS_Nosegrab);
            readGrabPressed(kIS_Nuclear);
            readGrabPressed(kIS_RoastBeef);
            readGrabPressed(kIS_Rocket);
            readGrabPressed(kIS_Seatbelt);
            readGrabPressed(kIS_Skunk);
            readGrabPressed(kIS_Slob);
            readGrabPressed(kIS_Spaghetti);
            readGrabPressed(kIS_Stiffy);
            readGrabPressed(kIS_Stalefish);
            readGrabPressed(kIS_Stalemaskey);
            readGrabPressed(kIS_SwissCheese);
            readGrabPressed(kIS_Tailgrab);
        }
        break;
    }
    case CS_Wipeout:
        cmd->WipeoutCmd.AirTurn = static_cast<int>(Input->getAxis(kISAxis_AirTurn) * 31.0f);
        cmd->WipeoutCmd.AirTilt = static_cast<int>(Input->getAxis(kISAxis_AirTilt) * 31.0f);
        cmd->WipeoutCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        break;
    case CS_WipeoutRecover:
        cmd->WipeoutCmd.Reset = inputCheckExactPressed(Input, kIS_Reset);
        break;
    case CS_GateAnticipate:
    case CS_GateLaunch:
    case CS_SitAndWait:
        cmd->GateCmd.Anticipate = static_cast<int>(Input->getAxis(kISAxis_GateRock) * 31.0f);
        break;
    case CS_LessonWait:
        cmd->LessonWaitCmd.Continue = isAnyPressed(Input, kIS_LessonWait);
        break;
    }
    if (ReplayCache &&
        !static_cast<cReplayCache*>(ReplayCache)->updateControlCmd(*cmd)) {
        return;
    }
    if (record) {
        record->Cmd = *cmd;
    }
    switch (ControlState) {
    case CS_Spin:
        if (cmd->SpinCmd.RandomGrab) {
            if (State.RandomGrab == kIS_NoGrab) {
                State.RandomGrab = Rider()->chooseBasicGrab();
            }
            cmd->SpinCmd.GrabID = State.RandomGrab;
        } else {
            State.RandomGrab = kIS_NoGrab;
        }
        cmd->SpinCmd.RandomGrab = 0;
        break;
    case CS_Air:
        if (cmd->AirCmd.RandomGrab) {
            if (State.RandomGrab == kIS_NoGrab) {
                State.RandomGrab = Rider()->chooseBasicGrab();
            }
            cmd->AirCmd.GrabID = State.RandomGrab;
        } else {
            State.RandomGrab = kIS_NoGrab;
        }
        cmd->AirCmd.RandomGrab = 0;
        break;
    }
}
#endif

INCLUDE_ASM("ai/player", setInput__7cPlayerP6cInput);
#ifdef SKIP_ASM
// 99.4% (12 bytes long): the parser's destructor is this file's copy func_00135A38 in retail; the empty inline one of
// input/input.h comes out as a call by its own name.
// Sets up the player's pad from a button map file, and the rumble with it.
// behaviour_diff: the one call that differs is the parser's destructor, described above (same code, other name).
void cPlayer::setInput(cInput* input)
{
    // Every combination of the shoulder buttons, in the order of the button map's grabs.
    int buttons[] = {
        PAD_LSHIFT2,
        PAD_RSHIFT,
        PAD_RSHIFT2,
        PAD_LSHIFT,
        PAD_RSHIFT | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT2,
        PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT,
        PAD_RSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT | PAD_RSHIFT2,
        PAD_RSHIFT | PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_SHOULDERS,
        0,
    };
    cPadConfigParser parser;

    Input = input;
    if (parser.loadFile(padEntry(Rider())->Unknown58)) {
        int* row = kTrickInputs[padEntry(Rider())->Unknown44][padEntry(Rider())->Unknown2C];
        for (int i = 0; buttons[i] != 0; i++) {
            Input->setButtons(row[i], parser.getBoolGrabButtons(i), parser.getBoolGrabOthers(i));
        }
        setMappedButtons(Input, parser, kIS_AllShift);
        setMappedButtons(Input, parser, kIS_Antic);
        setMappedButtons(Input, parser, kIS_AnticAbort);
        setMappedButtons(Input, parser, kIS_AutoPop);
        setMappedButtons(Input, parser, kIS_Boost);
        setMappedButtons(Input, parser, kIS_CameraToggle);
        setMappedButtons(Input, parser, kIS_CameraReverse);
        setMappedButtons(Input, parser, kIS_DismissLeft);
        setMappedButtons(Input, parser, kIS_DismissRight);
        setMappedButtons(Input, parser, kIS_Modifier);
        setMappedButtons(Input, parser, kIS_Tweak);
        setMappedButtons(Input, parser, kIS_LateSpinMode);
        setMappedButtons(Input, parser, kIS_RailSpinMode);
        setMappedButtons(Input, parser, kIS_RandomGrab);
        setMappedButtons(Input, parser, kIS_Reset);
        setMappedButtons(Input, parser, kIS_StartRace);
        setMappedButtons(Input, parser, kIS_TauntLeft);
        setMappedButtons(Input, parser, kIS_TauntRight);
        setMappedButtons(Input, parser, kIS_ShoveLeft);
        setMappedButtons(Input, parser, kIS_ShoveRight);
        setMappedButtons(Input, parser, kIS_LessonWait);
        setMappedAxis(Input, parser, kISAxis_Brake);
        setMappedAxis(Input, parser, kISAxis_Crouch);
        setMappedAxis(Input, parser, kISAxis_Spin);
        setMappedAxis(Input, parser, kISAxis_Flip);
        setMappedAxis(Input, parser, kISAxis_Turn);
        setMappedAxis(Input, parser, kISAxis_Shove);
        setMappedAxis(Input, parser, kISAxis_RailSpin);
        setMappedAxis(Input, parser, kISAxis_LateSpin);
        setMappedAxis(Input, parser, kISAxis_LateFlip);
        setMappedAxis(Input, parser, kISAxis_AirTurn);
        setMappedAxis(Input, parser, kISAxis_AirTilt);
        setMappedAxis(Input, parser, kISAxis_PrewindTurn);
        setMappedAxis(Input, parser, kISAxis_PrewindSpin);
        setMappedAxis(Input, parser, kISAxis_PrewindFlip);
        setMappedAxis(Input, parser, kISAxis_GateRock);
    }
    ASSERT(Rumble == 0);
    Rumble = new ("Vibration", 0) cPadRumble(Input->Pad);
}
#endif

INCLUDE_ASM("ai/player", updateSpeedScale__7cPlayer);
#ifdef SKIP_ASM
// Speeds the player up when a rival is ahead of him.
void cPlayer::updateSpeedScale()
{
    float value = 1.0f;
    if (CheckID >= 0) {
        tOpponentInfo* slot = &Slots[CheckID];
        ASSERT(LoCheckOffset < HiCheckOffset);
        float ahead = slot->XYDist * fCos(slot->Theta - PathHeading + 3.1415927f);
        if (ahead < LoCheckOffset) {
            value += (ahead - LoCheckOffset) / LoCheckOffset;
            value *= 1.1792631f;
        }
    }
    updateTimeWarp(bracket(1.0f, value, 1.1657194f));
}
#endif
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Descriptive name: a value kept inside a range, as in tu_0015F060.cpp and ai/computer.cpp.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
// Changes the rider's speed by how close the rider of the slot in use is, and in which direction.
void cPlayer::updateSpeedScale()
{
    float scale = 1.0f;
    if (Unknown100 >= 0) {
        tOpponentInfo& slot = Slots[Unknown100];
        float amount = slot.Unknown00 * func_00250E98(slot.Unknown04 - Unknown370 + 3.1415927f);
        if (amount < Unknown104) {
            scale += (amount - Unknown104) / Unknown104;
            scale *= 1.0940528f;
        }
    }
    func_0011CFF0(clamp(scale, 1.0f, 1.1657194f));
}
#endif

INCLUDE_ASM("ai/player", isEventAhead__7cPlayerif);
#ifdef SKIP_ASM
// Whether an event of the given type lies ahead on the player's AI path.
bool cPlayer::isEventAhead(int type, float ahead)
{
    tPathEventNode** list;
    int typeMask = 0;
    int count = Rider()->AIPath->getEventsInRange(Rider()->PrevPathParam, Rider()->PathParam + ahead, &list, &typeMask, 0);
    for (int i = 0; i < count; i++) {
        if (*reinterpret_cast<int*>(list[i]) == type) {
            return true;
        }
    }
    return false;
}
#endif
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
bool cPlayer::isEventAhead(int type, float distance)
{
    tPathEventNode** events;
    int typeMask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + distance, &events,
                                                       &typeMask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == type) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/player", rumbleOnHit__7cPlayerRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cPlayer::rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Rider()->cBoarder::rumbleOnHit(position, a, b);
    cReplay* replay = getReplay();
    if (!replay || !replay->isPlayback()) {
        Rumble->addHit(a, b);
    }
}
#endif

INCLUDE_ASM("ai/player", rumble__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::rumble(float amount)
{
    cReplay* replay = getReplay();
    if (!replay || !replay->isPlayback()) {
        Rumble->addAmount(amount);
    }
}
#endif

INCLUDE_ASM("ai/player", update__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::update()
{
    Rider()->cBoarder::update();
    cReplay* replay = getReplay();
    if (!replay || !replay->isPlayback()) {
        Rumble->update();
    }
}
#endif

INCLUDE_ASM("ai/player", writeToReplayFrame__7cPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPlayer::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::writeToReplayFrame(data);
    tPlayerState* state = &State;
    state->StateSize = sizeof(tPlayerState);
    state->StateMarker = 0xDEADBF11;
    data->write(reinterpret_cast<const char*>(state), sizeof(tPlayerState));
}
#endif

INCLUDE_ASM("ai/player", readFromReplayFrame__7cPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPlayer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&State), sizeof(tPlayerState));
    ASSERT(State.StateSize == sizeof(tPlayerState));
}
#endif

INCLUDE_ASM("ai/player", _GLOBAL_$I$__7cPlayerii);

INCLUDE_ASM("ai/player", getHighlight__7cPlayeri);
#ifdef SKIP_ASM
cHighlight* cPlayer::getHighlight(int index)
{
    if (Snapshots) {
        return Snapshots->Highlights[index];
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/player", hasHighlight__7cPlayeri);
#ifdef SKIP_ASM
bool cPlayer::hasHighlight(int index)
{
    if (Snapshots) {
        cHighlight* slot = Snapshots->Highlights[index];
        return slot && slot->Frame;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/player", clearHighlights__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::clearHighlights()
{
    if (Snapshots) {
        Snapshots->reset();
    }
}
#endif

INCLUDE_ASM("ai/player", endHighlight__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::endHighlight()
{
    if (Snapshots) {
        Snapshots->end();
    }
}
#endif

INCLUDE_ASM("ai/player", setTrickScore__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::setTrickScore(float value)
{
    if (Snapshots) {
        cHighlight* slot = Snapshots->HeldFrame;
        if (slot) {
            slot->Unknown08 = value;
        }
    }
}
#endif

INCLUDE_ASM("ai/player", beginHighlight__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::beginHighlight()
{
    if (Snapshots) {
        Snapshots->begin();
    }
}
#endif

INCLUDE_ASM("ai/player", getInput__7cPlayer);
#ifdef SKIP_ASM
cInput* cPlayer::getInput()
{
    return Input;
}
#endif

INCLUDE_ASM("ai/player", func_00135A08__Fv);
#ifdef SKIP_ASM
int func_00135A08()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/player", func_00135A10__Fv);
#ifdef SKIP_ASM
int func_00135A10()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/player", func_00135A18__Fv);
#ifdef SKIP_ASM
void func_00135A18()
{
}
#endif

INCLUDE_ASM("ai/player", func_00135A20__Fv);
#ifdef SKIP_ASM
void func_00135A20()
{
}
#endif

INCLUDE_ASM("ai/player", func_00135A28__Fv);
#ifdef SKIP_ASM
void func_00135A28()
{
}
#endif

INCLUDE_ASM("ai/player", func_00135A30__Fv);
#ifdef SKIP_ASM
void func_00135A30()
{
}
#endif

INCLUDE_ASM("ai/player", _$_16cPadConfigParser);

INCLUDE_ASM("ai/player", playerFreeBlock__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void playerFreeBlock(void* block)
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
