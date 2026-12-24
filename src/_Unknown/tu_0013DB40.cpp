#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"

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

INCLUDE_ASM("_Unknown/tu_0013DB40", func_0013E120__17cRailSlideControl);
#if 0 // SSX Tricky's source: does not compile against this game's headers yet
void cRailSlideControl::func_0013E120()
{
    switch (cRailSlideControlState::Unknown08) {
    case 0:
        break;
    case 3:
        Unknown1DC = 1;
        Unknown46C0.func_001514E0(0x254, 0, 5);
        break;
    case 4:
        if (Unknown420 == 2) {
            if (Unknown464->Unknown40) {
                Unknown1B4 = 0;
            } else {
                Unknown1B4 = 1;
            }
        } else {
            Unknown1B4 = 1;
            Unknown46C0.Unknown014 = 1;
        }
        Unknown1DC = 2;
        Unknown46C0.func_001514E0(0x255, 0, 5);
        break;
    case 2:
        Unknown1DC = 3;
        Unknown46C0.func_001514E0(0x256, 0, 5);
        break;
    case 1:
        Unknown1DC = 4;
        Unknown46C0.func_001514E0(0x257, 0, 5);
        break;
    }
    func_00106DC0(this);
    cRailSlideControlState::Unknown08 = 0;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00107730__17cRailSlideControli (_Unknown/tu_00107730): no function of this game is paired with it
#ifdef SKIP_ASM
void cRailSlideControl::func_00107730(int arg)
{
    if (Unknown420 == 2 && Unknown464->Unknown40) {
        arg ^= 1;
    }
    if (arg) {
        Unknown46C0.func_0015EEF8(-1.5707964f);
        Unknown0C -= 90;
        Unknown5820.func_00155E00(Unknown0C);
        func_00106DC0(this);
        switch (Unknown1DC) {
        case 1:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(1.5707964f);
            } else {
                Unknown46C0.setHeadingOffset(-1.5707964f);
            }
            Unknown46C0.func_001514E0(0x258, 0, 5);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 2:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown1B4 = 1;
                Unknown46C0.setHeadingOffset(-1.5707964f);
            } else {
                Unknown1B4 = 0;
                Unknown46C0.setUnknown014(0);
                Unknown46C0.func_0015EF48(0);
                Unknown46C0.setHeadingOffset(1.5707964f);
            }
            Unknown46C0.func_001514E0(0x25B, 0, 5);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 3:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(0.0f);
            } else {
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
            Unknown46C0.func_001514E0(0x25D, 0, 5);
            cRailSlideControlState::Unknown08 = 4;
            break;
        case 4:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(3.1415927f);
            } else {
                Unknown46C0.setHeadingOffset(0.0f);
            }
            Unknown46C0.func_001514E0(0x25E, 0, 5);
            cRailSlideControlState::Unknown08 = 3;
            break;
        }
    } else {
        Unknown46C0.func_0015EEF8(1.5707964f);
        Unknown0C += 90;
        Unknown5820.func_00155E00(Unknown0C);
        func_00106DC0(this);
        switch (Unknown1DC) {
        case 1:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(-1.5707964f);
            } else {
                Unknown46C0.setHeadingOffset(1.5707964f);
            }
            Unknown46C0.func_001514E0(0x25A, 0, 5);
            cRailSlideControlState::Unknown08 = 1;
            break;
        case 2:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown1B4 = 1;
                Unknown46C0.setHeadingOffset(1.5707964f);
            } else {
                Unknown1B4 = 0;
                Unknown46C0.setUnknown014(0);
                Unknown46C0.func_0015EF48(0);
                Unknown46C0.setHeadingOffset(-1.5707964f);
            }
            Unknown46C0.func_001514E0(0x259, 0, 5);
            cRailSlideControlState::Unknown08 = 2;
            break;
        case 3:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(3.1415927f);
            } else {
                Unknown46C0.setHeadingOffset(0.0f);
            }
            Unknown46C0.func_001514E0(0x25C, 0, 5);
            cRailSlideControlState::Unknown08 = 3;
            break;
        case 4:
            if (Unknown420 == 2 && Unknown464->Unknown40) {
                Unknown46C0.setHeadingOffset(0.0f);
            } else {
                Unknown46C0.setHeadingOffset(3.1415927f);
            }
            Unknown46C0.func_001514E0(0x25F, 0, 5);
            cRailSlideControlState::Unknown08 = 4;
            break;
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00107FC8__17cRailSlideControl (_Unknown/tu_00107730): no function of this game is paired with it
#ifdef SKIP_ASM
void cRailSlideControl::func_00107FC8()
{
    Unknown1B4 ^= 1;
    func_00128E90(Unknown1A0, 3.1415927f);
    cBoarder* rider = this;
    rider->Unknown214.X = -rider->Unknown214.X;
    rider->Unknown46C0.Unknown014 = rider->Unknown1B4;
    rider->Unknown244.X = -rider->Unknown244.X;
    rider->Unknown280 = -rider->Unknown280;
    rider->Unknown27C = -rider->Unknown27C;
}
#endif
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
