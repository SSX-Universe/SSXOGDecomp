#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"

void func_00106DC0(cBoarder* rider); // empty (_Unknown/unk_00106DC0)


#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's gainFocus__17cRailSlideControli (_Unknown/tu_00106DC8): no function of this game is paired with it
#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_0013DB40", update__17cRailSlideControlRC11tControlCmd);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRailSlideControl::update(const tControlCmd& cmd)
{
    func_0011D038(cmd.CruiseCmd.Unknown4, false);
    float turn = cmd.CruiseCmd.getUnknown5();
    if (Unknown10) {
        Unknown10 = cmd.CruiseCmd.Unknown1 || cmd.CruiseCmd.Unknown2;
    } else if (cmd.CruiseCmd.Unknown1) {
        Unknown10 = 1;
    }
    if (cRailSlideControlState::Unknown08 == 0) {
        if (cmd.CruiseCmd.Unknown3 || cmd.CruiseCmd.getUnknown17() != 0.0f) {
            float value = cmd.CruiseCmd.getUnknown17();
            if (value != 0.0f) {
                turn = value;
            }
            func_00126C00(0.0f);
            if (Unknown208.X == 0.0f && turn != 0.0f) {
                func_00107730(turn > 0.0f);
            }
        } else {
            func_00126AC8(turn);
            func_00126C00(cmd.CruiseCmd.getUnknown11());
            if (Unknown10) {
                func_0011F608(0xE);
            }
        }
    } else if (Unknown46C0.func_0015FF40(0)) {
        func_0013E120();
    }
    if (cmd.CruiseCmd.Reset) {
        func_00118F10(101.46069f);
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

INCLUDE_ASM("_Unknown/tu_0013DB40", func_0013E528);
