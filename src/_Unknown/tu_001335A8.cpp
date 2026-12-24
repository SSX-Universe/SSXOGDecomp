#include "common.h"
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

// The pad rumble (_Unknown/tu_00132D30).
#include "input/input.h"
#include "math/eamath.h"
#include "ai/boardercmd.h"
#include "ui/overlayman.h"

class cUnknown133240 {
public:
    cUnknown133240(cPadDevice* pad);

    char Unknown00[8];
    void func_00133250(const t4Vector& velocity, const t4Vector& normal);
    void func_00133388(float amount);
    void func_00133498();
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
    return reinterpret_cast<const tPadEntryView*>(rider->Unknown464);
}
extern "C" void func_001816F8(cInput* input, int button, int value, int others);
extern "C" void func_00181718(cInput* input, int axis, int flags, int inverted);
extern int D_0027E248[][3][15]; // the button rows, by board kind and control layout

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
extern "C" int func_00181638(cInput* input, int button); // pressed
extern "C" int func_00181660(cInput* input, int button);
extern "C" int func_00181688(cInput* input, int button); // held
extern "C" int func_001816B0(cInput* input, int button);
extern "C" float func_001816D8(cInput* input, int axis);

// The replay, asked through the game with its check.
static inline cReplay* getReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Unknown40;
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
float func_00218328(float angle); // the cosine

class cPlayer : public cBoarderHandler {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // The rider himself, the handler's virtual base (descriptive name).
    cBoarder* Rider() { return this; }
    void func_00133930(tComputerInput* input);
    void func_00134C40(cInput* input);
    void func_001354F0();
    bool func_001355D0(int type, float ahead);
    void func_00135668(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    void func_001356F8(float amount);
    virtual void update();
    virtual void func_0010DC60(tComputerInput* input);
    virtual void func_00107A40(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void func_00107A50(float value);
    virtual void func_0010DBA0();
    virtual void func_0010DB98(float value);
    virtual void func_0010DB90();
    virtual void func_0010DB88();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    cUnknown193A78* func_00135928(int index);
    bool func_00135948(int index);
    void func_00135980();
    void func_001359A0();
    void func_001359C0(float value);
    void func_001359E0(int value);
    cInput* func_00135A00();

    /* 0x890 */ tPlayerState State;
    /* 0x89C */ int Unknown89C;
    /* 0x8A0 */ cInput* Input;
    /* 0x8A4 */ cUnknown133240* Rumble;
    /* 0x8A8 */ void* ReplayCache;
    /* 0x8AC */ cUnknown193118* Snapshots;
};
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", __7cPlayerii);
#ifdef SKIP_ASM
cPlayer::cPlayer(int bucket) : cBoarderHandler(bucket)
{
    if (D_002852F8.getGame()->Unknown40) {
        ReplayCache = D_002852F8.getGame()->Unknown40->addCache();
        Snapshots = D_002852F8.getGame()->Unknown40->func_00195E20(D_002852F8.getGame()->Unknown1C->Unknown7C);
    } else {
        ReplayCache = 0;
        Snapshots = 0;
    }
    Unknown41C = tUnknown41C_1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", _$_7cPlayer);
#ifdef SKIP_ASM
cPlayer::~cPlayer()
{
    if (ReplayCache) {
        D_002852F8.getGame()->Unknown40->removeCache(static_cast<cReplayCache*>(ReplayCache));
    }
    if (Snapshots) {
        D_002852F8.getGame()->Unknown40->func_00195EC8(Snapshots);
    }
    delete Rumble;
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00133930__7cPlayerP14tComputerInput);
#ifdef SKIP_ASM
// 99%: the order of the two loads and stores that start the record, and a branch before the replay's assertion
// Reads the pad into the frame's input word, for the control state the rider is in (SSX 3's getControlCmd).
void cPlayer::func_00133930(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tPadInput));
    tPadInput* word = reinterpret_cast<tPadInput*>(input);
    tPadRecord* record = reinterpret_cast<tPadRecord*>(Rider()->func_0010DD78());
    if (record) {
        MEM_fill(record, 0, sizeof(tPadRecord));
        record->Control = Unknown428;
        record->Motion = Unknown424;
    } else if (D_002852F8.getGame()->Unknown38->func_001A3210() &&
               (!D_002852F8.getGame()->Unknown40 || !D_002852F8.getGame()->Unknown40->AutoReplay)) {
        if (Unknown428 == 0x10 || Unknown428 == 0x13) {
            word->Spin.Trick = 0x1A;
        }
        cReplay* replay = getReplay();
        ASSERT(replay == 0 || replay->EndReplay);
        return;
    }
    switch (Unknown428) {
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
        func_001354F0();
        word->Air.Spin = static_cast<int>(func_001816D8(Input, 4) * scale);
        word->Air.Jump = func_00181688(Input, 28);
        word->Air.Release = func_00181638(Input, 28);
        word->Air.Unknown3 = func_00181638(Input, 30);
        word->Air.Unknown0 = func_00181688(Input, 41);
        word->Air.Unknown4 = func_00181660(Input, 36);
        word->Air.Unknown5 = func_001816B0(Input, 36);
        word->Air.LeanY = static_cast<int>(func_001816D8(Input, 0) * scale);
        word->Air.LeanX = static_cast<int>(func_001816D8(Input, 1) * scale);
        word->Air.Unknown6 = func_00181638(Input, 45) || func_001816D8(Input, 5) > 0.0f;
        word->Air.Unknown7 = func_00181638(Input, 46) || func_001816D8(Input, 5) < 0.0f;
        State.Unknown08 = 0x1A;
        break;
    }
    case 15: {
        float scale = 31.0f;
        func_001354F0();
        word->Prewind.Spin = static_cast<int>(func_001816D8(Input, 4) * scale);
        word->Prewind.LeanX = static_cast<int>(func_001816D8(Input, 1) * scale);
        word->Prewind.Flip = static_cast<int>(func_001816D8(Input, 6) * scale);
        word->Prewind.Jump = func_00181688(Input, 28);
        word->Prewind.Release = func_00181638(Input, 28);
        word->Prewind.Unknown3 = func_00181638(Input, 30);
        word->Prewind.Unknown0 = func_00181688(Input, 41);
        word->Prewind.Unknown4 = func_00181660(Input, 39);
        word->Prewind.Unknown5 = func_00181660(Input, 36);
        break;
    }
    case 14: {
        float scale = 31.0f;
        word->Rail.Unknown16 = static_cast<int>(func_001816D8(Input, 11) * scale);
        word->Rail.Unknown4 = static_cast<int>(func_001816D8(Input, 12) * scale);
        word->Rail.Unknown10 = static_cast<int>(func_001816D8(Input, 13) * scale);
        word->Rail.Unknown0 = func_00181688(Input, 41);
        word->Rail.Unknown1 = func_00181638(Input, 28);
        word->Rail.Unknown2 = func_00181638(Input, 29);
        word->Rail.Unknown3 = func_00181660(Input, 36);
        break;
    }
    case 10:
        word->Rail.Unknown1 = func_00181638(Input, 28);
        word->Rail.Unknown0 = func_00181688(Input, 41);
        break;
    case 16:
        word->Spin.Unknown8 = func_00181688(Input, 41);
        word->Spin.Unknown9 = func_00181638(Input, 37);
        word->Spin.Unknown10 = func_00181638(Input, 38);
        word->Spin.Unknown12 = static_cast<int>(func_001816D8(Input, 2) * 31.0f);
        word->Spin.Unknown18 = static_cast<int>(func_001816D8(Input, 3) * 31.0f);
        word->Spin.Unknown24 = static_cast<int>(func_001816D8(Input, 7));
        word->Spin.Unknown26 = static_cast<int>(func_001816D8(Input, 8));
        word->Spin.Trick = 0x1A;
        word->Spin.Grab = func_00181638(Input, 40);
        if (!word->Spin.Grab) {
            if (func_00181638(Input, 0)) {
                word->Spin.Trick = 0;
            }
            if (func_00181638(Input, 1)) {
                word->Spin.Trick = 1;
            }
            if (func_00181638(Input, 2)) {
                word->Spin.Trick = 2;
            }
            if (func_00181638(Input, 3)) {
                word->Spin.Trick = 3;
            }
            if (func_00181638(Input, 4)) {
                word->Spin.Trick = 4;
            }
            if (func_00181638(Input, 5)) {
                word->Spin.Trick = 5;
            }
            if (func_00181638(Input, 6)) {
                word->Spin.Trick = 6;
            }
            if (func_00181638(Input, 7)) {
                word->Spin.Trick = 7;
            }
            if (func_00181638(Input, 8)) {
                word->Spin.Trick = 8;
            }
            if (func_00181638(Input, 9)) {
                word->Spin.Trick = 9;
            }
            if (func_00181638(Input, 10)) {
                word->Spin.Trick = 10;
            }
            if (func_00181638(Input, 11)) {
                word->Spin.Trick = 11;
            }
            if (func_00181638(Input, 12)) {
                word->Spin.Trick = 12;
            }
            if (func_00181638(Input, 13)) {
                word->Spin.Trick = 13;
            }
            if (func_00181638(Input, 14)) {
                word->Spin.Trick = 14;
            }
            if (func_00181638(Input, 15)) {
                word->Spin.Trick = 15;
            }
            if (func_00181638(Input, 16)) {
                word->Spin.Trick = 16;
            }
            if (func_00181638(Input, 17)) {
                word->Spin.Trick = 17;
            }
            if (func_00181638(Input, 18)) {
                word->Spin.Trick = 18;
            }
            if (func_00181638(Input, 19)) {
                word->Spin.Trick = 19;
            }
            if (func_00181638(Input, 20)) {
                word->Spin.Trick = 20;
            }
            if (func_00181638(Input, 21)) {
                word->Spin.Trick = 21;
            }
            if (func_00181638(Input, 22)) {
                word->Spin.Trick = 22;
            }
            if (func_00181638(Input, 23)) {
                word->Spin.Trick = 23;
            }
            if (func_00181638(Input, 24)) {
                word->Spin.Trick = 24;
            }
            if (func_00181638(Input, 25)) {
                word->Spin.Trick = 25;
            }
        }
        break;
    case 19:
        word->Trick.Unknown8 = func_00181688(Input, 41);
        word->Trick.Unknown9 = func_00181638(Input, 37);
        word->Trick.Unknown10 = func_00181638(Input, 38);
        word->Trick.Unknown11 = func_001816D8(Input, 5) > 0.0f;
        word->Trick.Unknown12 = func_001816D8(Input, 5) < 0.0f;
        word->Trick.Unknown14 = static_cast<int>(func_001816D8(Input, 9) * 31.0f);
        word->Trick.Unknown20 = static_cast<int>(func_001816D8(Input, 10) * 31.0f);
        word->Trick.Unknown26 = static_cast<int>(func_001816D8(Input, 7));
        word->Trick.Unknown28 = static_cast<int>(func_001816D8(Input, 8));
        word->Trick.Trick = 0x1A;
        word->Trick.Grab = func_00181638(Input, 40);
        if (!word->Trick.Grab) {
            if (func_00181638(Input, 0)) {
                word->Trick.Trick = 0;
            }
            if (func_00181638(Input, 1)) {
                word->Trick.Trick = 1;
            }
            if (func_00181638(Input, 2)) {
                word->Trick.Trick = 2;
            }
            if (func_00181638(Input, 3)) {
                word->Trick.Trick = 3;
            }
            if (func_00181638(Input, 4)) {
                word->Trick.Trick = 4;
            }
            if (func_00181638(Input, 5)) {
                word->Trick.Trick = 5;
            }
            if (func_00181638(Input, 6)) {
                word->Trick.Trick = 6;
            }
            if (func_00181638(Input, 7)) {
                word->Trick.Trick = 7;
            }
            if (func_00181638(Input, 8)) {
                word->Trick.Trick = 8;
            }
            if (func_00181638(Input, 9)) {
                word->Trick.Trick = 9;
            }
            if (func_00181638(Input, 10)) {
                word->Trick.Trick = 10;
            }
            if (func_00181638(Input, 11)) {
                word->Trick.Trick = 11;
            }
            if (func_00181638(Input, 12)) {
                word->Trick.Trick = 12;
            }
            if (func_00181638(Input, 13)) {
                word->Trick.Trick = 13;
            }
            if (func_00181638(Input, 14)) {
                word->Trick.Trick = 14;
            }
            if (func_00181638(Input, 15)) {
                word->Trick.Trick = 15;
            }
            if (func_00181638(Input, 16)) {
                word->Trick.Trick = 16;
            }
            if (func_00181638(Input, 17)) {
                word->Trick.Trick = 17;
            }
            if (func_00181638(Input, 18)) {
                word->Trick.Trick = 18;
            }
            if (func_00181638(Input, 19)) {
                word->Trick.Trick = 19;
            }
            if (func_00181638(Input, 20)) {
                word->Trick.Trick = 20;
            }
            if (func_00181638(Input, 21)) {
                word->Trick.Trick = 21;
            }
            if (func_00181638(Input, 22)) {
                word->Trick.Trick = 22;
            }
            if (func_00181638(Input, 23)) {
                word->Trick.Trick = 23;
            }
            if (func_00181638(Input, 24)) {
                word->Trick.Trick = 24;
            }
            if (func_00181638(Input, 25)) {
                word->Trick.Trick = 25;
            }
        }
        break;
    case 13: {
        float scale = 31.0f;
        word->Grind.Unknown1 = func_00181688(Input, 41);
        word->Grind.Unknown8 = static_cast<int>(func_001816D8(Input, 4) * scale);
        word->Grind.Unknown14 = static_cast<int>(func_001816D8(Input, 12) * scale);
        word->Grind.Unknown20 = static_cast<int>(func_001816D8(Input, 13) * scale);
        word->Grind.Unknown2 = static_cast<int>(func_001816D8(Input, 1) * scale);
        State.Unknown08 = 0x1A;
        if (func_00181638(Input, 40)) {
            word->Grind.Unknown0 = 1;
        } else {
            if (func_00181638(Input, 0)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 1)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 2)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 3)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 4)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 5)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 6)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 7)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 8)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 9)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 10)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 11)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 12)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 13)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 14)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 15)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 16)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 17)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 18)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 19)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 20)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 21)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 22)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 23)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 24)) {
                word->Grind.Unknown0 = 1;
            }
            if (func_00181638(Input, 25)) {
                word->Grind.Unknown0 = 1;
            }
        }
        break;
    }
    case 20:
        word->Wipeout.Unknown1 = static_cast<int>(func_001816D8(Input, 9) * 31.0f);
        word->Wipeout.Unknown7 = static_cast<int>(func_001816D8(Input, 10) * 31.0f);
        word->Wipeout.Unknown0 = func_00181688(Input, 41);
        break;
    case 21:
        word->Wipeout.Unknown0 = func_00181688(Input, 41);
        break;
    case 8:
    case 9:
    case 17:
        word->Slide.Unknown0 = static_cast<int>(func_001816D8(Input, 14) * 31.0f);
        break;
    case 22:
        word->Wipeout.Unknown0 = func_001816B0(Input, 47);
        break;
    }
    if (ReplayCache &&
        !static_cast<cReplayCache*>(ReplayCache)->updateControlCmd(*reinterpret_cast<tControlCmd*>(input))) {
        return;
    }
    if (record) {
        record->Input = *word;
    }
    switch (Unknown428) {
    case 0x10:
        if (word->Spin.Grab) {
            if (State.Unknown08 == 0x1A) {
                State.Unknown08 = Rider()->func_00109CC0();
            }
            word->Spin.Trick = State.Unknown08;
        } else {
            State.Unknown08 = 0x1A;
        }
        word->Spin.Grab = 0;
        break;
    case 0x13:
        if (word->Trick.Grab) {
            if (State.Unknown08 == 0x1A) {
                State.Unknown08 = Rider()->func_00109CC0();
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

INCLUDE_ASM("_Unknown/tu_001335A8", func_00134C40__7cPlayerP6cInput);
#ifdef SKIP_ASM
// 99.4% (12 bytes long): the parser's destructor is this file's copy func_00135A38 in retail; the empty inline one of
// input/input.h comes out as a call by its own name.
// Sets up the player's pad from a button map file, and the rumble with it.
void cPlayer::func_00134C40(cInput* input)
{
    int buttons[] = { 0x1000, 0x400, 0x2000, 0x200, 0x2400, 0x1200, 0x2200, 0x3000,
                      0x600, 0x1400, 0x2600, 0x3400, 0x1600, 0x3200, 0x3600, 0 };
    cInputParserUnknown parser;

    Input = input;
    if (parser.func_00181950(padEntry(Rider())->Unknown58)) {
        int* row = D_0027E248[padEntry(Rider())->Unknown44][padEntry(Rider())->Unknown2C];
        for (int i = 0; buttons[i] != 0; i++) {
            func_001816F8(Input, row[i], parser.func_00182000(i), parser.func_00182018(i));
        }
        func_001816F8(Input, 27, parser.func_00181EB0(0), parser.func_00181EC8(0));
        func_001816F8(Input, 28, parser.func_00181EB0(1), parser.func_00181EC8(1));
        func_001816F8(Input, 29, parser.func_00181EB0(2), parser.func_00181EC8(2));
        func_001816F8(Input, 30, parser.func_00181EB0(3), parser.func_00181EC8(3));
        func_001816F8(Input, 31, parser.func_00181EB0(4), parser.func_00181EC8(4));
        func_001816F8(Input, 32, parser.func_00181EB0(5), parser.func_00181EC8(5));
        func_001816F8(Input, 33, parser.func_00181EB0(6), parser.func_00181EC8(6));
        func_001816F8(Input, 34, parser.func_00181EB0(7), parser.func_00181EC8(7));
        func_001816F8(Input, 35, parser.func_00181EB0(8), parser.func_00181EC8(8));
        func_001816F8(Input, 36, parser.func_00181EB0(9), parser.func_00181EC8(9));
        func_001816F8(Input, 37, parser.func_00181EB0(10), parser.func_00181EC8(10));
        func_001816F8(Input, 38, parser.func_00181EB0(11), parser.func_00181EC8(11));
        func_001816F8(Input, 39, parser.func_00181EB0(12), parser.func_00181EC8(12));
        func_001816F8(Input, 40, parser.func_00181EB0(13), parser.func_00181EC8(13));
        func_001816F8(Input, 41, parser.func_00181EB0(14), parser.func_00181EC8(14));
        func_001816F8(Input, 42, parser.func_00181EB0(15), parser.func_00181EC8(15));
        func_001816F8(Input, 43, parser.func_00181EB0(16), parser.func_00181EC8(16));
        func_001816F8(Input, 44, parser.func_00181EB0(17), parser.func_00181EC8(17));
        func_001816F8(Input, 45, parser.func_00181EB0(18), parser.func_00181EC8(18));
        func_001816F8(Input, 46, parser.func_00181EB0(19), parser.func_00181EC8(19));
        func_001816F8(Input, 47, parser.func_00181EB0(20), parser.func_00181EC8(20));
        func_00181718(Input, 0, parser.func_00181FD0(0), parser.func_00181FE8(0));
        func_00181718(Input, 1, parser.func_00181FD0(1), parser.func_00181FE8(1));
        func_00181718(Input, 2, parser.func_00181FD0(2), parser.func_00181FE8(2));
        func_00181718(Input, 3, parser.func_00181FD0(3), parser.func_00181FE8(3));
        func_00181718(Input, 4, parser.func_00181FD0(4), parser.func_00181FE8(4));
        func_00181718(Input, 5, parser.func_00181FD0(5), parser.func_00181FE8(5));
        func_00181718(Input, 6, parser.func_00181FD0(6), parser.func_00181FE8(6));
        func_00181718(Input, 7, parser.func_00181FD0(7), parser.func_00181FE8(7));
        func_00181718(Input, 8, parser.func_00181FD0(8), parser.func_00181FE8(8));
        func_00181718(Input, 9, parser.func_00181FD0(9), parser.func_00181FE8(9));
        func_00181718(Input, 10, parser.func_00181FD0(10), parser.func_00181FE8(10));
        func_00181718(Input, 11, parser.func_00181FD0(11), parser.func_00181FE8(11));
        func_00181718(Input, 12, parser.func_00181FD0(12), parser.func_00181FE8(12));
        func_00181718(Input, 13, parser.func_00181FD0(13), parser.func_00181FE8(13));
        func_00181718(Input, 14, parser.func_00181FD0(14), parser.func_00181FE8(14));
    }
    ASSERT(Rumble == 0);
    Rumble = new ("Vibration", 0) cUnknown133240(Input->Pad);
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_001354F0__7cPlayer);
#ifdef SKIP_ASM
// 98.0%: the two registers of the last sum are the other way round.
// Speeds the player up when a rival is ahead of him.
void cPlayer::func_001354F0()
{
    float value = 1.0f;
    if (Unknown100 >= 0) {
        tAIUnknownSlot* slot = &Slots[Unknown100];
        ASSERT(Unknown104 < Unknown108);
        float ahead = slot->Unknown00 * func_00218328(slot->Unknown04 - Unknown370 + 3.1415927f);
        if (ahead < Unknown104) {
            value = ((ahead - Unknown104) / Unknown104 + value) * 1.1792631f;
        }
    }
    func_001099B0(bracket(1.0f, value, 1.1657194f));
}
#endif
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// Descriptive name: a value kept inside a range, as in tu_0015F060.cpp and ai/computer.cpp.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
// Changes the rider's speed by how close the rider of the slot in use is, and in which direction.
void cPlayer::func_001354F0()
{
    float scale = 1.0f;
    if (Unknown100 >= 0) {
        tAIUnknownSlot& slot = Slots[Unknown100];
        float amount = slot.Unknown00 * func_00250E98(slot.Unknown04 - Unknown370 + 3.1415927f);
        if (amount < Unknown104) {
            scale += (amount - Unknown104) / Unknown104;
            scale *= 1.0940528f;
        }
    }
    func_0011CFF0(clamp(scale, 1.0f, 1.1657194f));
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_001355D0__7cPlayerif);
#ifdef SKIP_ASM
// Whether an event of the given type lies ahead on the player's AI path.
bool cPlayer::func_001355D0(int type, float ahead)
{
    tPathEventNode** list;
    int typeMask = 0;
    int count = Rider()->Unknown57A4->getEventsInRange(Rider()->Unknown340, Rider()->Unknown344 + ahead, &list, &typeMask, 0);
    for (int i = 0; i < count; i++) {
        if (*reinterpret_cast<int*>(list[i]) == type) {
            return true;
        }
    }
    return false;
}
#endif
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
bool cPlayer::func_001355D0(int type, float distance)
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

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135668__7cPlayerRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cPlayer::func_00135668(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Rider()->cBoarder::func_00107A40(position, a, b);
    cReplay* replay = getReplay();
    if (!replay || !replay->isPlayback()) {
        Rumble->func_00133250(a, b);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_001356F8__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::func_001356F8(float amount)
{
    cReplay* replay = getReplay();
    if (!replay || !replay->isPlayback()) {
        Rumble->func_00133388(amount);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", update__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::update()
{
    Rider()->cBoarder::update();
    cReplay* replay = getReplay();
    if (!replay || !replay->isPlayback()) {
        Rumble->func_00133498();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", writeToReplayFrame__7cPlayerP14cBxReplayFrame);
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

INCLUDE_ASM("_Unknown/tu_001335A8", readFromReplayFrame__7cPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPlayer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&State), sizeof(tPlayerState));
    ASSERT(State.StateSize == sizeof(tPlayerState));
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135840);

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135928__7cPlayeri);
#ifdef SKIP_ASM
cUnknown193A78* cPlayer::func_00135928(int index)
{
    if (Snapshots) {
        return Snapshots->Unknown0C[index];
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135948__7cPlayeri);
#ifdef SKIP_ASM
bool cPlayer::func_00135948(int index)
{
    if (Snapshots) {
        cUnknown193A78* slot = Snapshots->Unknown0C[index];
        return slot && slot->Unknown00;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135980__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_00135980()
{
    if (Snapshots) {
        Snapshots->func_001981F8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_001359A0__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_001359A0()
{
    if (Snapshots) {
        Snapshots->func_00198398();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_001359C0__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::func_001359C0(float value)
{
    if (Snapshots) {
        cUnknown193A78* slot = Snapshots->Unknown08;
        if (slot) {
            slot->Unknown08 = value;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_001359E0__7cPlayeri);
#ifdef SKIP_ASM
void cPlayer::func_001359E0(int value)
{
    if (Snapshots) {
        Snapshots->func_00198338();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A00__7cPlayer);
#ifdef SKIP_ASM
cInput* cPlayer::func_00135A00()
{
    return Input;
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A08__Fv);
#ifdef SKIP_ASM
int func_00135A08()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A10__Fv);
#ifdef SKIP_ASM
int func_00135A10()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A18__Fv);
#ifdef SKIP_ASM
void func_00135A18()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A20__Fv);
#ifdef SKIP_ASM
void func_00135A20()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A28__Fv);
#ifdef SKIP_ASM
void func_00135A28()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A30__Fv);
#ifdef SKIP_ASM
void func_00135A30()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A38);

INCLUDE_ASM("_Unknown/tu_001335A8", func_00135A58__FPv);
#ifdef SKIP_ASM
// This file's copy of the memory header's inline that frees a block.
void func_00135A58(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
