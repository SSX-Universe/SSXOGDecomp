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
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// The input word of a frame, as each of the rider's control states packs it. ai/computer.cpp has the
// computer riders' view of the same word.
union tComputerInput {
    struct {
        unsigned int Unknown0 : 1;
        int Unknown1 : 6;
        int Unknown7 : 6;
        unsigned int Unknown13 : 19;
    } Ground;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        int Unknown5 : 6;
        int Unknown11 : 6;
        int Unknown17 : 6;
        int Unknown23 : 2;
        int Unknown25 : 2;
        unsigned int Unknown27 : 5;
    } Air;
    struct {
        int Unknown0 : 6;
        unsigned int Unknown6 : 26;
    } Rail;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        int Unknown2 : 6;
        int Unknown8 : 6;
        int Unknown14 : 6;
        int Unknown20 : 6;
        int Unknown26 : 2;
        int Unknown28 : 2;
        unsigned int Unknown30 : 2;
    } Prewind;
    struct {
        unsigned int Unknown0 : 8;
        unsigned int Unknown8 : 1;
        unsigned int Unknown9 : 1;
        unsigned int Unknown10 : 1;
        unsigned int Unknown11 : 1;
        int Unknown12 : 2;
        int Unknown14 : 2;
        int Unknown16 : 2;
        int Unknown18 : 2;
        int Unknown20 : 2;
        int Unknown22 : 2;
        int Unknown24 : 2;
        int Unknown26 : 2;
        unsigned int Unknown28 : 4;
    } Spin;
};

// Descriptive name: the control state and input of one frame, for whoever asks the rider for them. Size 0xC.
struct tBoarderInputRecord {
    /* 0x0 */ int Unknown0; // the rider's Unknown428, its control state
    /* 0x4 */ int Unknown4; // the rider's Unknown424
    /* 0x8 */ tComputerInput Unknown8;
};

// Descriptive name: the direction of an axis that is over half way out: -1, 0 or 1.
static inline int axisDirection(float value)
{
    return value < -0.5f ? -1 : (0.5f < value ? 1 : 0);
}

// 99.8%: the order and registers of the loads and stores that fill the record.
// Reads the pad into the frame's input word, for the control state the rider is in (SSX 3's getControlCmd).
void cPlayer::func_00133930(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tComputerInput));
    tBoarderInputRecord* record = reinterpret_cast<tBoarderInputRecord*>(func_00122FC8());
    if (record) {
        MEM_fill(record, 0, sizeof(tBoarderInputRecord));
        record->Unknown4 = Unknown424;
        record->Unknown0 = Unknown428;
    } else if (D_00337C58->Unknown730->Unknown38->func_001A77A8() &&
               (!D_00337C58->Unknown730->Unknown40 || !D_00337C58->Unknown730->Unknown40->AutoReplay)) {
        if (Unknown428 == 0x10) {
            input->Spin.Unknown0 = 0x1A;
        }
        return;
    }
    if (D_00337C58->Unknown730->LessonMan) {
        D_00337C58->Unknown730->LessonMan->func_0014B7C8();
    }
    switch (Unknown428) {
    case 1:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 11:
    case 12:
    case 18: {
        float scale = 31.0f;
        func_001354F0();
        input->Air.Unknown5 = static_cast<int>(Unknown870->func_001797F8(4) * scale);
        input->Air.Unknown1 = Unknown870->func_001797A8(0x1B);
        input->Air.Unknown2 = Unknown870->func_00179758(0x1B);
        input->Air.Unknown0 = Unknown870->func_001797A8(0x25);
        input->Air.Unknown3 = Unknown870->func_00179780(0x1D);
        input->Air.Unknown4 = Unknown870->func_001797D0(0x1D);
        input->Air.Unknown17 = static_cast<int>(Unknown870->func_001797F8(0) * scale);
        input->Air.Unknown11 = static_cast<int>(Unknown870->func_001797F8(1) * scale);
        if (Unknown870->func_00179758(0x26)) {
            input->Air.Unknown23 = axisDirection(-1.0f);
        } else if (Unknown870->func_00179758(0x27)) {
            input->Air.Unknown23 = axisDirection(1.0f);
        } else {
            input->Air.Unknown23 = axisDirection(Unknown870->func_001797F8(5));
        }
        input->Air.Unknown25 = axisDirection(Unknown870->func_001797F8(6));
        cPlayerState::Unknown08 = 0x1A;
        break;
    }
    case 15: {
        float scale = 31.0f;
        func_001354F0();
        input->Air.Unknown5 = static_cast<int>(Unknown870->func_001797F8(4) * scale);
        input->Air.Unknown11 = static_cast<int>(Unknown870->func_001797F8(1) * scale);
        input->Air.Unknown17 = static_cast<int>(Unknown870->func_001797F8(7) * scale);
        input->Air.Unknown1 = Unknown870->func_001797A8(0x1B);
        input->Air.Unknown2 = Unknown870->func_00179758(0x1B);
        input->Air.Unknown0 = Unknown870->func_001797A8(0x25);
        input->Air.Unknown3 = Unknown870->func_00179780(0x22);
        input->Air.Unknown4 = Unknown870->func_00179780(0x1D);
        break;
    }
    case 14: {
        float scale = 31.0f;
        input->Air.Unknown17 = static_cast<int>(Unknown870->func_001797F8(12) * scale);
        input->Air.Unknown5 = static_cast<int>(Unknown870->func_001797F8(13) * scale);
        input->Air.Unknown11 = static_cast<int>(Unknown870->func_001797F8(14) * scale);
        input->Air.Unknown0 = Unknown870->func_001797A8(0x25);
        input->Air.Unknown1 = Unknown870->func_00179758(0x1B);
        input->Air.Unknown2 = Unknown870->func_00179758(0x1C);
        input->Air.Unknown3 = Unknown870->func_00179780(0x1D);
        input->Air.Unknown4 = Unknown870->func_00179780(0x23);
        break;
    }
    case 10:
        input->Air.Unknown1 = Unknown870->func_00179758(0x1B);
        input->Air.Unknown0 = Unknown870->func_001797A8(0x25);
        break;
    case 16:
        input->Spin.Unknown8 = Unknown870->func_001797A8(0x25);
        input->Spin.Unknown9 = Unknown870->func_00179780(0x20);
        input->Spin.Unknown10 = Unknown870->func_00179780(0x21);
        input->Spin.Unknown12 = axisDirection(Unknown870->func_001797F8(2));
        input->Spin.Unknown14 = axisDirection(Unknown870->func_001797F8(3));
        input->Spin.Unknown16 = axisDirection(Unknown870->func_001797F8(8));
        input->Spin.Unknown18 = axisDirection(Unknown870->func_001797F8(9));
        input->Spin.Unknown20 = axisDirection(Unknown870->func_001797F8(10));
        input->Spin.Unknown22 = axisDirection(Unknown870->func_001797F8(11));
        input->Spin.Unknown0 = 0x1A;
        input->Spin.Unknown11 = Unknown870->func_00179758(0x24);
        if (Unknown870->func_00179758(0x26)) {
            input->Spin.Unknown24 = axisDirection(-1.0f);
        } else if (Unknown870->func_00179758(0x27)) {
            input->Spin.Unknown24 = axisDirection(1.0f);
        } else {
            input->Spin.Unknown24 = axisDirection(Unknown870->func_001797F8(5));
        }
        input->Spin.Unknown26 = axisDirection(Unknown870->func_001797F8(6));
        if (!input->Spin.Unknown11) {
            if (Unknown870->func_00179758(0)) {
                input->Spin.Unknown0 = 0;
            }
            if (Unknown870->func_00179758(1)) {
                input->Spin.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(2)) {
                input->Spin.Unknown0 = 2;
            }
            if (Unknown870->func_00179758(3)) {
                input->Spin.Unknown0 = 3;
            }
            if (Unknown870->func_00179758(4)) {
                input->Spin.Unknown0 = 4;
            }
            if (Unknown870->func_00179758(5)) {
                input->Spin.Unknown0 = 5;
            }
            if (Unknown870->func_00179758(6)) {
                input->Spin.Unknown0 = 6;
            }
            if (Unknown870->func_00179758(7)) {
                input->Spin.Unknown0 = 7;
            }
            if (Unknown870->func_00179758(8)) {
                input->Spin.Unknown0 = 8;
            }
            if (Unknown870->func_00179758(9)) {
                input->Spin.Unknown0 = 9;
            }
            if (Unknown870->func_00179758(10)) {
                input->Spin.Unknown0 = 10;
            }
            if (Unknown870->func_00179758(11)) {
                input->Spin.Unknown0 = 11;
            }
            if (Unknown870->func_00179758(12)) {
                input->Spin.Unknown0 = 12;
            }
            if (Unknown870->func_00179758(13)) {
                input->Spin.Unknown0 = 13;
            }
            if (Unknown870->func_00179758(14)) {
                input->Spin.Unknown0 = 14;
            }
            if (Unknown870->func_00179758(15)) {
                input->Spin.Unknown0 = 15;
            }
            if (Unknown870->func_00179758(16)) {
                input->Spin.Unknown0 = 16;
            }
            if (Unknown870->func_00179758(17)) {
                input->Spin.Unknown0 = 17;
            }
            if (Unknown870->func_00179758(18)) {
                input->Spin.Unknown0 = 18;
            }
            if (Unknown870->func_00179758(19)) {
                input->Spin.Unknown0 = 19;
            }
            if (Unknown870->func_00179758(20)) {
                input->Spin.Unknown0 = 20;
            }
            if (Unknown870->func_00179758(21)) {
                input->Spin.Unknown0 = 21;
            }
            if (Unknown870->func_00179758(22)) {
                input->Spin.Unknown0 = 22;
            }
            if (Unknown870->func_00179758(23)) {
                input->Spin.Unknown0 = 23;
            }
            if (Unknown870->func_00179758(24)) {
                input->Spin.Unknown0 = 24;
            }
            if (Unknown870->func_00179758(25)) {
                input->Spin.Unknown0 = 25;
            }
        }
        break;
    case 13: {
        float scale = 31.0f;
        input->Prewind.Unknown1 = Unknown870->func_001797A8(0x25);
        input->Prewind.Unknown8 = static_cast<int>(Unknown870->func_001797F8(4) * scale);
        input->Prewind.Unknown14 = static_cast<int>(Unknown870->func_001797F8(13) * scale);
        input->Prewind.Unknown20 = static_cast<int>(Unknown870->func_001797F8(14) * scale);
        input->Prewind.Unknown2 = static_cast<int>(Unknown870->func_001797F8(1) * scale);
        if (Unknown870->func_00179758(0x26)) {
            input->Prewind.Unknown26 = axisDirection(-1.0f);
        } else if (Unknown870->func_00179758(0x27)) {
            input->Prewind.Unknown26 = axisDirection(1.0f);
        } else {
            input->Prewind.Unknown26 = axisDirection(Unknown870->func_001797F8(5));
        }
        input->Prewind.Unknown28 = axisDirection(Unknown870->func_001797F8(6));
        cPlayerState::Unknown08 = 0x1A;
        if (Unknown870->func_00179758(0x24)) {
            input->Prewind.Unknown0 = 1;
        } else {
            if (Unknown870->func_00179758(0)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(1)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(2)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(3)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(4)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(5)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(6)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(7)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(8)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(9)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(10)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(11)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(12)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(13)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(14)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(15)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(16)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(17)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(18)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(19)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(20)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(21)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(22)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(23)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(24)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->func_00179758(25)) {
                input->Prewind.Unknown0 = 1;
            }
        }
        break;
    }
    case 19: {
        float scale = 31.0f;
        input->Ground.Unknown1 = static_cast<int>(Unknown870->func_001797F8(10) * scale);
        input->Ground.Unknown7 = static_cast<int>(Unknown870->func_001797F8(11) * scale);
        input->Ground.Unknown0 = Unknown870->func_001797A8(0x25);
        break;
    }
    case 20:
        input->Ground.Unknown0 = Unknown870->func_001797A8(0x25);
        break;
    case 8:
    case 9:
    case 17:
        input->Rail.Unknown0 = static_cast<int>(Unknown870->func_001797F8(15) * 31.0f);
        break;
    case 21:
        input->Ground.Unknown0 = Unknown870->func_001797D0(0x28);
        break;
    case 22:
        break;
    }
    if (D_00337C58->Unknown730->LessonMan) {
        D_00337C58->Unknown730->LessonMan->func_0014B8A8(input);
        D_00337C58->Unknown730->LessonMan->func_0014B958();
    }
    if (ReplayCache && !ReplayCache->updateControlCmd(*reinterpret_cast<tControlCmd*>(input))) {
        return;
    }
    if (record) {
        record->Unknown8 = *input;
    }
    if (Unknown428 == 0x10) {
        if (input->Spin.Unknown11) {
            if (cPlayerState::Unknown08 == 0x1A) {
                cPlayerState::Unknown08 = func_0011D3D8();
            }
            input->Spin.Unknown0 = cPlayerState::Unknown08;
        } else {
            cPlayerState::Unknown08 = 0x1A;
        }
        input->Spin.Unknown11 = 0;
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
