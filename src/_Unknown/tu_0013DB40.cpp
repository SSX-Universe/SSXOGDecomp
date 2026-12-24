#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"

// The rail slide's command as this game lays it out (descriptive names): the sticks start at bit 6.
struct tRailCmdView {
    unsigned int Reset : 1;
    unsigned int Unknown1 : 1;
    unsigned int Unknown2 : 1;
    unsigned int Unknown3 : 1;
    unsigned int Unknown4 : 1;
    unsigned int Unknown5 : 1;
    int Turn : 6;
    int Unknown12 : 6;
    int Unknown18 : 6;
    int bit(int n) const { return (*reinterpret_cast<const int*>(this) >> n) & 1; }
    float getTurn() const { return Turn / 31.0f; }
    float getUnknown12() const { return Unknown12 / 31.0f; }
    float getUnknown18() const { return Unknown18 / 31.0f; }
};

void func_00106DC0(cBoarder* rider); // empty (_Unknown/unk_00106DC0)


#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__17cRailSlideControli (_Unknown/tu_00106DC8): no function of this game is paired with it
#ifdef SKIP_ASM
// 85.6% (108 bytes short): our compiler joins the heading and clip tails that retail keeps apart.
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::Unknown08 = 0;
    Unknown0C = 0;
    Unknown5820.func_00155E00(0);
    func_00126C78(0.0f);
    Unknown10 = 0;
    Unknown1F0.RateSlide(0.0f, 3.3333333f);
    Unknown46C0.func_0015F050();
    if (Unknown420 == 2 && Unknown464->Unknown40) {
        if (Unknown1DC == 2) {
            Unknown1DC = 1;
        } else if (Unknown1DC == 1) {
            Unknown1DC = 2;
        }
    }
    if (Unknown1DC == 4) {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.func_0015EEF8(3.1415927f);
            }
            func_00128E90(Unknown1A0, -1.5707964f);
            Unknown46C0.func_0015EEF8(1.5707964f);
            Unknown46C0.setHeadingOffset(-1.5707964f);
        } else {
            if (Unknown420 == 2) {
                if (Unknown1B4) {
                    func_00107FC8();
                    Unknown46C0.func_0015EEF8(3.1415927f);
                }
            } else if (Unknown1B4) {
                func_00107FC8();
            }
            func_00128E90(Unknown1A0, 1.5707964f);
            Unknown46C0.func_0015EEF8(1.5707964f);
            Unknown46C0.setHeadingOffset(1.5707964f);
        }
        Unknown46C0.func_001514E0(0x257, 0, 5);
    } else if (Unknown1DC == 3) {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.func_0015EEF8(3.1415927f);
            }
            func_00128E90(Unknown1A0, 1.5707964f);
            Unknown46C0.func_0015EEF8(-1.5707964f);
            Unknown46C0.setHeadingOffset(1.5707964f);
        } else {
            if (Unknown420 == 2) {
                if (Unknown1B4) {
                    func_00107FC8();
                    Unknown46C0.func_0015EEF8(3.1415927f);
                }
            } else if (Unknown1B4) {
                func_00107FC8();
            }
            func_00128E90(Unknown1A0, -1.5707964f);
            Unknown46C0.func_0015EEF8(-1.5707964f);
            Unknown46C0.setHeadingOffset(-1.5707964f);
        }
        Unknown46C0.func_001514E0(0x256, 0, 5);
    } else if (Unknown1DC == 2) {
        if (Unknown420 == 2) {
            if (Unknown464->Unknown40) {
                if (Unknown1B4) {
                    func_00107FC8();
                    Unknown46C0.setUnknown014(1);
                    Unknown46C0.func_0015EEF8(3.1415927f);
                    Unknown46C0.setHeadingOffset(0.0f);
                }
            } else if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.setUnknown014(0);
                Unknown46C0.func_0015EEF8(3.1415927f);
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
        } else if (!Unknown1B4) {
            func_00107FC8();
            Unknown46C0.func_0015EEF8(3.1415927f);
            Unknown46C0.setHeadingOffset(3.1415927f);
        }
        Unknown46C0.func_001514E0(0x255, 0, 5);
    } else {
        if (Unknown420 == 2 && Unknown464->Unknown40) {
            if (!Unknown1B4) {
                func_00107FC8();
                Unknown46C0.func_0015EEF8(3.1415927f);
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
        } else if (Unknown1B4) {
            func_00107FC8();
            Unknown46C0.func_0015EEF8(3.1415927f);
            Unknown46C0.setHeadingOffset(0.0f);
        }
        Unknown46C0.func_001514E0(0x254, 0, 5);
    }
    func_00106DC0(this);
}
#endif
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", gainFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::Unknown08 = 0;
    Unknown0C = 0;
    float heading = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown18;
    getScoring()->func_00136FF0(0);
    Unknown10 = 0;
    Unknown1FC.clear();
    if (Unknown1DC == 3) {
        func_001129E8(Unknown1A0, -1.5707964f);
        if (Unknown1B4) {
            if (Unknown420 == 2) {
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(heading + 1.5707964f);
            } else {
                cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
                Unknown1B4 = 0;
                player->Unknown0C = 0;
                player->setHeadingOffset(heading - 1.5707964f);
            }
            Unknown1DC = 4;
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x97, 0, 5);
        } else {
            reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(heading - 1.5707964f);
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x96, 0, 5);
        }
    } else if (Unknown1DC == 4) {
        func_001129E8(Unknown1A0, 1.5707964f);
        if (Unknown1B4) {
            if (Unknown420 == 2) {
                reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(heading - 1.5707964f);
            } else {
                cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
                Unknown1B4 = 0;
                player->Unknown0C = 0;
                player->setHeadingOffset(heading + 1.5707964f);
            }
            Unknown1DC = 3;
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x96, 0, 5);
        } else {
            reinterpret_cast<cUnknown151980*>(Unknown6CF4)->setHeadingOffset(heading + 1.5707964f);
            func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x97, 0, 5);
        }
    } else {
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x94, 0, 5);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", update__17cRailSlideControlRC11tControlCmd);
#ifdef SKIP_ASM
void cRailSlideControl::update(const tControlCmd& cmd)
{
    const tRailCmdView& stick = reinterpret_cast<const tRailCmdView&>(cmd);
    func_001099F0(stick.bit(5), false);
    float turn = stick.getTurn();
    if (Unknown10) {
        Unknown10 = stick.Unknown1 || stick.Unknown2;
    } else if (stick.Unknown1) {
        Unknown10 = 1;
    }
    if (cRailSlideControlState::Unknown08 == 0) {
        if (stick.Unknown4 || stick.getUnknown18() != 0.0f) {
            float value = stick.getUnknown18();
            if (value != 0.0f) {
                turn = value;
            }
            func_001112F8(0.0f);
            if (Unknown208.X == 0.0f && turn != 0.0f) {
                func_0013E220(this, 0.0f < turn);
            }
        } else {
            func_001111F0(turn);
            func_001112F8(stick.getUnknown12());
            if (Unknown10 || stick.Unknown3) {
                Unknown5AE0->setUnknown08(stick.bit(3));
                func_0010B330(0xE);
            }
        }
    } else if (reinterpret_cast<cUnknown151980*>(Unknown6CF4)->func_00150F10()) {
        func_0013E120();
    }
    if (stick.Reset) {
        func_00107070(101.46069f);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's loseFocus__17cRailSlideControli (_Unknown/tu_00106DC8): no function of this game is paired with it
#ifdef SKIP_ASM
void cRailSlideControl::loseFocus(int next)
{
    func_0011D038(false, false);
    func_0013E120();
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", loseFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::loseFocus(int next)
{
    func_001099F0(false, false);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", func_0013E120__17cRailSlideControl);
#ifdef SKIP_ASM
// 95.2%: retail loads the constant 1 after the player pointer (case 4).
void cRailSlideControl::func_0013E120()
{
    switch (cRailSlideControlState::Unknown08) {
    case 3:
        Unknown1DC = 1;
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x94, 0, 5);
        break;
    case 4:
        if (Unknown420 == 2) {
            Unknown1B4 ^= 1;
        } else {
            cUnknown151980* player = reinterpret_cast<cUnknown151980*>(Unknown6CF4);
            Unknown1B4 = 1;
            player->Unknown0C = 1;
        }
        Unknown1DC = 2;
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x95, 0, 5);
        break;
    case 2:
        Unknown1DC = 3;
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x96, 0, 5);
        break;
    case 1:
        Unknown1DC = 4;
        func_0014CD18(reinterpret_cast<int>(Unknown6CF4), 0x97, 0, 5);
        break;
    case 0:
        break;
    }
    cRailSlideControlState::Unknown08 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", func_0013E220);
#ifdef SKIP_ASM
// 99.6%: retail holds the new step in v1 at the join of each switch, ours in v0.
// Turns the rider a quarter round on the rail, to one side or the other.
void func_0013E220(cRailSlideControl* control, bool side)
{
    cUnknown151980* player = reinterpret_cast<cUnknown151980*>(control->Unknown6CF4);
    float heading = player->Unknown18;
    if (control->Unknown420 == 2) {
        int foot = reinterpret_cast<tRiderEntryView*>(control->Unknown464)->Unknown28;
        if (foot) {
            side = !side;
        }
        if (control->Unknown1B4 != foot) {
            control->Unknown1B4 ^= 1;
        }
    } else if (control->Unknown1B4) {
        player->Unknown0C = 0;
        control->Unknown1B4 = 0;
    }
    if (side) {
        reinterpret_cast<cUnknown151980*>(control->Unknown6CF4)->setHeadingOffset(heading - 1.5707964f);
        control->Unknown0C -= 0x5A;
        control->getScoring()->func_00136FF0(control->Unknown0C);
        switch (control->Unknown1DC) {
        case 0:
        case 1:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x98, 0, 5);
            control->cRailSlideControlState::Unknown08 = 2;
            break;
        case 2:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x9B, 0, 5);
            control->cRailSlideControlState::Unknown08 = 1;
            break;
        case 3:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x9D, 0, 5);
            control->cRailSlideControlState::Unknown08 = 4;
            break;
        case 4:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x9E, 0, 5);
            control->cRailSlideControlState::Unknown08 = 3;
            break;
        }
    } else {
        reinterpret_cast<cUnknown151980*>(control->Unknown6CF4)->setHeadingOffset(heading + 1.5707964f);
        control->Unknown0C += 0x5A;
        control->getScoring()->func_00136FF0(control->Unknown0C);
        switch (control->Unknown1DC) {
        case 0:
        case 1:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x9A, 0, 5);
            control->cRailSlideControlState::Unknown08 = 1;
            break;
        case 2:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x99, 0, 5);
            control->cRailSlideControlState::Unknown08 = 2;
            break;
        case 3:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x9C, 0, 5);
            control->cRailSlideControlState::Unknown08 = 3;
            break;
        case 4:
            func_0014CD18(reinterpret_cast<int>(control->Unknown6CF4), 0x9F, 0, 5);
            control->cRailSlideControlState::Unknown08 = 4;
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", writeToReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideControlState& state = *this;
    state.StateMarker = 0xDEADBF14;
    state.StateSize = sizeof(cRailSlideControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cRailSlideControlState));
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's readFromReplayFrame__17cRailSlideControlP14cBxReplayFrame (_Unknown/tu_00107730): no function of this game is paired with it
#ifdef SKIP_ASM
void cRailSlideControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cRailSlideControlState));
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", readFromReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideControlState*>(this)), sizeof(cRailSlideControlState));
    ASSERT(cRailSlideControlState::StateSize == sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0013DB40", _GLOBAL_$I$gainFocus__17cRailSlideControli);
