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

// The frame's input word as the control states pack it (this game's layout), and the record of it that a rider who
// asks for one gets. Field names are descriptive or the offset in bits.
union tPadInput {
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Jump : 1;
        unsigned int Release : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        unsigned int Unknown5 : 1;
        unsigned int Unknown6 : 1;
        unsigned int Unknown7 : 1;
        int Spin : 6;
        int LeanX : 6;
        int LeanY : 6;
    } Air;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Jump : 1;
        unsigned int Release : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        unsigned int Unknown5 : 1;
        int Spin : 6;
        int LeanX : 6;
        int Flip : 6;
    } Prewind;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        int Unknown4 : 6;
        int Unknown10 : 6;
        int Unknown16 : 6;
    } Rail;
    struct {
        unsigned char Trick;
        unsigned int Unknown8 : 1;
        unsigned int Unknown9 : 1;
        unsigned int Unknown10 : 1;
        unsigned int Grab : 1;
        int Unknown12 : 6;
        int Unknown18 : 6;
        int Unknown24 : 2;
        int Unknown26 : 2;
    } Spin;
    struct {
        unsigned char Trick;
        unsigned int Unknown8 : 1;
        unsigned int Unknown9 : 1;
        unsigned int Unknown10 : 1;
        unsigned int Unknown11 : 1;
        unsigned int Unknown12 : 1;
        unsigned int Grab : 1;
        int Unknown14 : 6;
        int Unknown20 : 6;
        int Unknown26 : 2;
        int Unknown28 : 2;
    } Trick;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        int Unknown2 : 6;
        int Unknown8 : 6;
        int Unknown14 : 6;
        int Unknown20 : 6;
    } Grind;
    struct {
        unsigned int Unknown0 : 1;
        int Unknown1 : 6;
        int Unknown7 : 6;
    } Wipeout;
    struct {
        int Unknown0 : 6;
    } Slide;
};
struct tPadRecord {
    int Control;
    int Motion;
    tPadInput Input;
};
extern "C" int inputCheckExact(cInput* input, int button); // pressed
extern "C" int isAny(cInput* input, int button);
extern "C" int inputCheckExactPressed(cInput* input, int button); // held
extern "C" int isAnyPressed(cInput* input, int button);

// The replay, asked through the game with its check.
static inline cReplay* getReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

// The player's saved state, at 0x890. Size 0xC.
struct tPlayerState {
    /* 0x0 */ int StateSize;
    /* 0x4 */ int StateMarker;
    /* 0x8 */ int Unknown08;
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
    virtual void getControlCmd(tComputerInput* input);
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
    if (D_002852F8.getGame()->Replay) {
        ReplayCache = D_002852F8.getGame()->Replay->addCache();
        Snapshots = D_002852F8.getGame()->Replay->addSnapShot(D_002852F8.getGame()->AI->NumberOfPlayersAllocated);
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
        D_002852F8.getGame()->Replay->removeCache(static_cast<cReplayCache*>(ReplayCache));
    }
    if (Snapshots) {
        D_002852F8.getGame()->Replay->removeSnapShot(Snapshots);
    }
    delete Rumble;
}
#endif

INCLUDE_ASM("ai/player", getControlCmd__7cPlayerP14tComputerInput);
#ifdef SKIP_ASM
// 99.9%: only the two loads that start the record are in the other order.
// Reads the pad into the frame's input word, for the control state the rider is in (SSX 3's getControlCmd).
void cPlayer::getControlCmd(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tPadInput));
    tPadInput* word = reinterpret_cast<tPadInput*>(input);
    tPadRecord* record = reinterpret_cast<tPadRecord*>(Rider()->getInputRecord());
    if (record) {
        MEM_fill(record, 0, sizeof(tPadRecord));
        int motion = MotionState;
        record->Control = ControlState;
        record->Motion = motion;
    } else if (D_002852F8.getGame()->OverlayMan->isInputBlocked() &&
               (!D_002852F8.getGame()->Replay || !D_002852F8.getGame()->Replay->AutoReplay)) {
        if (ControlState == 0x10 || ControlState == 0x13) {
            word->Spin.Trick = kIS_NoGrab;
        }
        ASSERT(getReplay() == 0 || getReplay()->EndReplay);
        return;
    }
    switch (ControlState) {
    case 1:
    case 6:
    case 7:
    case 23:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 11:
    case 12:
    case 18: {
        float scale = 31.0f;
        updateSpeedScale();
        word->Air.Spin = static_cast<int>(Input->getAxis(4) * scale);
        word->Air.Jump = inputCheckExactPressed(Input, 28);
        word->Air.Release = inputCheckExact(Input, 28);
        word->Air.Unknown3 = inputCheckExact(Input, 30);
        word->Air.Unknown0 = inputCheckExactPressed(Input, 41);
        word->Air.Unknown4 = isAny(Input, 36);
        word->Air.Unknown5 = isAnyPressed(Input, 36);
        word->Air.LeanY = static_cast<int>(Input->getAxis(0) * scale);
        word->Air.LeanX = static_cast<int>(Input->getAxis(1) * scale);
        word->Air.Unknown6 = inputCheckExact(Input, 45) || Input->getAxis(5) > 0.0f;
        word->Air.Unknown7 = inputCheckExact(Input, 46) || Input->getAxis(5) < 0.0f;
        State.Unknown08 = kIS_NoGrab;
        break;
    }
    case 15: {
        float scale = 31.0f;
        updateSpeedScale();
        word->Prewind.Spin = static_cast<int>(Input->getAxis(4) * scale);
        word->Prewind.LeanX = static_cast<int>(Input->getAxis(1) * scale);
        word->Prewind.Flip = static_cast<int>(Input->getAxis(6) * scale);
        word->Prewind.Jump = inputCheckExactPressed(Input, 28);
        word->Prewind.Release = inputCheckExact(Input, 28);
        word->Prewind.Unknown3 = inputCheckExact(Input, 30);
        word->Prewind.Unknown0 = inputCheckExactPressed(Input, 41);
        word->Prewind.Unknown4 = isAny(Input, 39);
        word->Prewind.Unknown5 = isAny(Input, 36);
        break;
    }
    case 14: {
        float scale = 31.0f;
        word->Rail.Unknown16 = static_cast<int>(Input->getAxis(11) * scale);
        word->Rail.Unknown4 = static_cast<int>(Input->getAxis(12) * scale);
        word->Rail.Unknown10 = static_cast<int>(Input->getAxis(13) * scale);
        word->Rail.Unknown0 = inputCheckExactPressed(Input, 41);
        word->Rail.Unknown1 = inputCheckExact(Input, 28);
        word->Rail.Unknown2 = inputCheckExact(Input, 29);
        word->Rail.Unknown3 = isAny(Input, 36);
        break;
    }
    case 10:
        word->Rail.Unknown1 = inputCheckExact(Input, 28);
        word->Rail.Unknown0 = inputCheckExactPressed(Input, 41);
        break;
    case 16:
        word->Spin.Unknown8 = inputCheckExactPressed(Input, 41);
        word->Spin.Unknown9 = inputCheckExact(Input, 37);
        word->Spin.Unknown10 = inputCheckExact(Input, 38);
        word->Spin.Unknown12 = static_cast<int>(Input->getAxis(2) * 31.0f);
        word->Spin.Unknown18 = static_cast<int>(Input->getAxis(3) * 31.0f);
        word->Spin.Unknown24 = static_cast<int>(Input->getAxis(7));
        word->Spin.Unknown26 = static_cast<int>(Input->getAxis(8));
        word->Spin.Trick = 0x1A;
        word->Spin.Grab = inputCheckExact(Input, 40);
        if (!word->Spin.Grab) {
            if (inputCheckExact(Input, 0)) {
                word->Spin.Trick = 0;
            }
            if (inputCheckExact(Input, 1)) {
                word->Spin.Trick = 1;
            }
            if (inputCheckExact(Input, 2)) {
                word->Spin.Trick = 2;
            }
            if (inputCheckExact(Input, 3)) {
                word->Spin.Trick = 3;
            }
            if (inputCheckExact(Input, 4)) {
                word->Spin.Trick = 4;
            }
            if (inputCheckExact(Input, 5)) {
                word->Spin.Trick = 5;
            }
            if (inputCheckExact(Input, 6)) {
                word->Spin.Trick = 6;
            }
            if (inputCheckExact(Input, 7)) {
                word->Spin.Trick = 7;
            }
            if (inputCheckExact(Input, 8)) {
                word->Spin.Trick = 8;
            }
            if (inputCheckExact(Input, 9)) {
                word->Spin.Trick = 9;
            }
            if (inputCheckExact(Input, 10)) {
                word->Spin.Trick = 10;
            }
            if (inputCheckExact(Input, 11)) {
                word->Spin.Trick = 11;
            }
            if (inputCheckExact(Input, 12)) {
                word->Spin.Trick = 12;
            }
            if (inputCheckExact(Input, 13)) {
                word->Spin.Trick = 13;
            }
            if (inputCheckExact(Input, 14)) {
                word->Spin.Trick = 14;
            }
            if (inputCheckExact(Input, 15)) {
                word->Spin.Trick = 15;
            }
            if (inputCheckExact(Input, 16)) {
                word->Spin.Trick = 16;
            }
            if (inputCheckExact(Input, 17)) {
                word->Spin.Trick = 17;
            }
            if (inputCheckExact(Input, 18)) {
                word->Spin.Trick = 18;
            }
            if (inputCheckExact(Input, 19)) {
                word->Spin.Trick = 19;
            }
            if (inputCheckExact(Input, 20)) {
                word->Spin.Trick = 20;
            }
            if (inputCheckExact(Input, 21)) {
                word->Spin.Trick = 21;
            }
            if (inputCheckExact(Input, 22)) {
                word->Spin.Trick = 22;
            }
            if (inputCheckExact(Input, 23)) {
                word->Spin.Trick = 23;
            }
            if (inputCheckExact(Input, 24)) {
                word->Spin.Trick = 24;
            }
            if (inputCheckExact(Input, 25)) {
                word->Spin.Trick = 25;
            }
        }
        break;
    case 19:
        word->Trick.Unknown8 = inputCheckExactPressed(Input, 41);
        word->Trick.Unknown9 = inputCheckExact(Input, 37);
        word->Trick.Unknown10 = inputCheckExact(Input, 38);
        word->Trick.Unknown11 = Input->getAxis(5) > 0.0f;
        word->Trick.Unknown12 = Input->getAxis(5) < 0.0f;
        word->Trick.Unknown14 = static_cast<int>(Input->getAxis(9) * 31.0f);
        word->Trick.Unknown20 = static_cast<int>(Input->getAxis(10) * 31.0f);
        word->Trick.Unknown26 = static_cast<int>(Input->getAxis(7));
        word->Trick.Unknown28 = static_cast<int>(Input->getAxis(8));
        word->Trick.Trick = 0x1A;
        word->Trick.Grab = inputCheckExact(Input, 40);
        if (!word->Trick.Grab) {
            if (inputCheckExact(Input, 0)) {
                word->Trick.Trick = 0;
            }
            if (inputCheckExact(Input, 1)) {
                word->Trick.Trick = 1;
            }
            if (inputCheckExact(Input, 2)) {
                word->Trick.Trick = 2;
            }
            if (inputCheckExact(Input, 3)) {
                word->Trick.Trick = 3;
            }
            if (inputCheckExact(Input, 4)) {
                word->Trick.Trick = 4;
            }
            if (inputCheckExact(Input, 5)) {
                word->Trick.Trick = 5;
            }
            if (inputCheckExact(Input, 6)) {
                word->Trick.Trick = 6;
            }
            if (inputCheckExact(Input, 7)) {
                word->Trick.Trick = 7;
            }
            if (inputCheckExact(Input, 8)) {
                word->Trick.Trick = 8;
            }
            if (inputCheckExact(Input, 9)) {
                word->Trick.Trick = 9;
            }
            if (inputCheckExact(Input, 10)) {
                word->Trick.Trick = 10;
            }
            if (inputCheckExact(Input, 11)) {
                word->Trick.Trick = 11;
            }
            if (inputCheckExact(Input, 12)) {
                word->Trick.Trick = 12;
            }
            if (inputCheckExact(Input, 13)) {
                word->Trick.Trick = 13;
            }
            if (inputCheckExact(Input, 14)) {
                word->Trick.Trick = 14;
            }
            if (inputCheckExact(Input, 15)) {
                word->Trick.Trick = 15;
            }
            if (inputCheckExact(Input, 16)) {
                word->Trick.Trick = 16;
            }
            if (inputCheckExact(Input, 17)) {
                word->Trick.Trick = 17;
            }
            if (inputCheckExact(Input, 18)) {
                word->Trick.Trick = 18;
            }
            if (inputCheckExact(Input, 19)) {
                word->Trick.Trick = 19;
            }
            if (inputCheckExact(Input, 20)) {
                word->Trick.Trick = 20;
            }
            if (inputCheckExact(Input, 21)) {
                word->Trick.Trick = 21;
            }
            if (inputCheckExact(Input, 22)) {
                word->Trick.Trick = 22;
            }
            if (inputCheckExact(Input, 23)) {
                word->Trick.Trick = 23;
            }
            if (inputCheckExact(Input, 24)) {
                word->Trick.Trick = 24;
            }
            if (inputCheckExact(Input, 25)) {
                word->Trick.Trick = 25;
            }
        }
        break;
    case 13: {
        float scale = 31.0f;
        word->Grind.Unknown1 = inputCheckExactPressed(Input, 41);
        word->Grind.Unknown8 = static_cast<int>(Input->getAxis(4) * scale);
        word->Grind.Unknown14 = static_cast<int>(Input->getAxis(12) * scale);
        word->Grind.Unknown20 = static_cast<int>(Input->getAxis(13) * scale);
        word->Grind.Unknown2 = static_cast<int>(Input->getAxis(1) * scale);
        State.Unknown08 = 0x1A;
        if (inputCheckExact(Input, 40)) {
            word->Grind.Unknown0 = 1;
        } else {
            if (inputCheckExact(Input, 0)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 1)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 2)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 3)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 4)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 5)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 6)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 7)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 8)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 9)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 10)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 11)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 12)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 13)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 14)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 15)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 16)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 17)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 18)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 19)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 20)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 21)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 22)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 23)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 24)) {
                word->Grind.Unknown0 = 1;
            }
            if (inputCheckExact(Input, 25)) {
                word->Grind.Unknown0 = 1;
            }
        }
        break;
    }
    case 20:
        word->Wipeout.Unknown1 = static_cast<int>(Input->getAxis(9) * 31.0f);
        word->Wipeout.Unknown7 = static_cast<int>(Input->getAxis(10) * 31.0f);
        word->Wipeout.Unknown0 = inputCheckExactPressed(Input, 41);
        break;
    case 21:
        word->Wipeout.Unknown0 = inputCheckExactPressed(Input, 41);
        break;
    case 8:
    case 9:
    case 17:
        word->Slide.Unknown0 = static_cast<int>(Input->getAxis(14) * 31.0f);
        break;
    case 22:
        word->Wipeout.Unknown0 = isAnyPressed(Input, 47);
        break;
    }
    if (ReplayCache &&
        !static_cast<cReplayCache*>(ReplayCache)->updateControlCmd(*reinterpret_cast<tControlCmd*>(input))) {
        return;
    }
    if (record) {
        record->Input = *word;
    }
    switch (ControlState) {
    case 0x10:
        if (word->Spin.Grab) {
            if (State.Unknown08 == 0x1A) {
                State.Unknown08 = Rider()->chooseBasicGrab();
            }
            word->Spin.Trick = State.Unknown08;
        } else {
            State.Unknown08 = kIS_NoGrab;
        }
        word->Spin.Grab = 0;
        break;
    case 0x13:
        if (word->Trick.Grab) {
            if (State.Unknown08 == 0x1A) {
                State.Unknown08 = Rider()->chooseBasicGrab();
            }
            word->Trick.Trick = State.Unknown08;
        } else {
            State.Unknown08 = 0x1A;
        }
        word->Trick.Grab = 0;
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
    int buttons[] = { 0x1000, 0x400, 0x2000, 0x200, 0x2400, 0x1200, 0x2200, 0x3000,
                      0x600, 0x1400, 0x2600, 0x3400, 0x1600, 0x3200, 0x3600, 0 };
    cPadConfigParser parser;

    Input = input;
    if (parser.loadFile(padEntry(Rider())->Unknown58)) {
        int* row = kTrickInputs[padEntry(Rider())->Unknown44][padEntry(Rider())->Unknown2C];
        for (int i = 0; buttons[i] != 0; i++) {
            Input->setButtons(row[i], parser.getBoolGrabButtons(i), parser.getBoolGrabOthers(i));
        }
        Input->setButtons(27, parser.getBoolButtons(0), parser.getBoolOthers(0));
        Input->setButtons(28, parser.getBoolButtons(1), parser.getBoolOthers(1));
        Input->setButtons(29, parser.getBoolButtons(2), parser.getBoolOthers(2));
        Input->setButtons(30, parser.getBoolButtons(3), parser.getBoolOthers(3));
        Input->setButtons(31, parser.getBoolButtons(4), parser.getBoolOthers(4));
        Input->setButtons(32, parser.getBoolButtons(5), parser.getBoolOthers(5));
        Input->setButtons(33, parser.getBoolButtons(6), parser.getBoolOthers(6));
        Input->setButtons(34, parser.getBoolButtons(7), parser.getBoolOthers(7));
        Input->setButtons(35, parser.getBoolButtons(8), parser.getBoolOthers(8));
        Input->setButtons(36, parser.getBoolButtons(9), parser.getBoolOthers(9));
        Input->setButtons(37, parser.getBoolButtons(10), parser.getBoolOthers(10));
        Input->setButtons(38, parser.getBoolButtons(11), parser.getBoolOthers(11));
        Input->setButtons(39, parser.getBoolButtons(12), parser.getBoolOthers(12));
        Input->setButtons(40, parser.getBoolButtons(13), parser.getBoolOthers(13));
        Input->setButtons(41, parser.getBoolButtons(14), parser.getBoolOthers(14));
        Input->setButtons(42, parser.getBoolButtons(15), parser.getBoolOthers(15));
        Input->setButtons(43, parser.getBoolButtons(16), parser.getBoolOthers(16));
        Input->setButtons(44, parser.getBoolButtons(17), parser.getBoolOthers(17));
        Input->setButtons(45, parser.getBoolButtons(18), parser.getBoolOthers(18));
        Input->setButtons(46, parser.getBoolButtons(19), parser.getBoolOthers(19));
        Input->setButtons(47, parser.getBoolButtons(20), parser.getBoolOthers(20));
        Input->setAxis(0, parser.getAnalogInputs(0), parser.getAnalogInverted(0));
        Input->setAxis(1, parser.getAnalogInputs(1), parser.getAnalogInverted(1));
        Input->setAxis(2, parser.getAnalogInputs(2), parser.getAnalogInverted(2));
        Input->setAxis(3, parser.getAnalogInputs(3), parser.getAnalogInverted(3));
        Input->setAxis(4, parser.getAnalogInputs(4), parser.getAnalogInverted(4));
        Input->setAxis(5, parser.getAnalogInputs(5), parser.getAnalogInverted(5));
        Input->setAxis(6, parser.getAnalogInputs(6), parser.getAnalogInverted(6));
        Input->setAxis(7, parser.getAnalogInputs(7), parser.getAnalogInverted(7));
        Input->setAxis(8, parser.getAnalogInputs(8), parser.getAnalogInverted(8));
        Input->setAxis(9, parser.getAnalogInputs(9), parser.getAnalogInverted(9));
        Input->setAxis(10, parser.getAnalogInputs(10), parser.getAnalogInverted(10));
        Input->setAxis(11, parser.getAnalogInputs(11), parser.getAnalogInverted(11));
        Input->setAxis(12, parser.getAnalogInputs(12), parser.getAnalogInverted(12));
        Input->setAxis(13, parser.getAnalogInputs(13), parser.getAnalogInverted(13));
        Input->setAxis(14, parser.getAnalogInputs(14), parser.getAnalogInverted(14));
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
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
