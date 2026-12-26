#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"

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
        if (Unknown1DC == kRSM_Fakie) {
            Unknown1DC = kRSM_Riding;
        } else if (Unknown1DC == kRSM_Riding) {
            Unknown1DC = kRSM_Fakie;
        }
    }
    if (Unknown1DC == kRSM_BS) {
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
        Unknown46C0.startBackwardFast(0x257, 0, 5);
    } else if (Unknown1DC == kRSM_FS) {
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
        Unknown46C0.startBackwardFast(0x256, 0, 5);
    } else if (Unknown1DC == kRSM_Fakie) {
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
        Unknown46C0.startBackwardFast(0x255, 0, 5);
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
        Unknown46C0.startBackwardFast(0x254, 0, 5);
    }
    func_00106DC0(this);
}
#endif
#endif
#endif

INCLUDE_ASM("ai/control/railslidecontrol", gainFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::RailTurn = 0;
    TurnedAngle = 0;
    float heading = Unknown6CF4->HeadingOffset;
    getScoring()->evSpin(0);
    IsJumpHeld = 0;
    Brake.clear();
    if (RailslideMode == kRSM_FS) {
        rotateOrientation(Up, -1.5707964f);
        if (IsRidingFakie) {
            if (BoardKind == 2) {
                Unknown6CF4->setHeadingOffset(heading + 1.5707964f);
            } else {
                IsRidingFakie = 0;
                Unknown6CF4->setHeadingOffset(heading - 1.5707964f);
                Unknown6CF4->IsFlipped = kFalse;
            }
            RailslideMode = kRSM_BS;
            Unknown6CF4->play(kAID_RS_BSANTIC, 0, 5);
        } else {
            Unknown6CF4->setHeadingOffset(heading - 1.5707964f);
            Unknown6CF4->play(kAID_RS_FSANTIC, 0, 5);
        }
    } else if (RailslideMode == kRSM_BS) {
        rotateOrientation(Up, 1.5707964f);
        if (IsRidingFakie) {
            if (BoardKind == 2) {
                Unknown6CF4->setHeadingOffset(heading - 1.5707964f);
            } else {
                IsRidingFakie = 0;
                Unknown6CF4->setHeadingOffset(heading + 1.5707964f);
                Unknown6CF4->IsFlipped = kFalse;
            }
            RailslideMode = kRSM_FS;
            Unknown6CF4->play(kAID_RS_FSANTIC, 0, 5);
        } else {
            Unknown6CF4->setHeadingOffset(heading + 1.5707964f);
            Unknown6CF4->play(kAID_RS_BSANTIC, 0, 5);
        }
    } else {
        Unknown6CF4->play(kAID_RS_CYCLEBASE, 0, 5);
    }
}

#endif

INCLUDE_ASM("ai/control/railslidecontrol", update__17cRailSlideControlRC11tControlCmd);
#ifdef SKIP_ASM
void cRailSlideControl::update(const tControlCmd& cmd)
{
    setupBoostWarp(cmd.RailslideCmd.getBoostHeld(), false);
    float turn = cmd.RailslideCmd.getRailBalance();
    if (IsJumpHeld) {
        IsJumpHeld = cmd.RailslideCmd.JumpPressed || cmd.RailslideCmd.JumpHeld;
    } else if (cmd.RailslideCmd.JumpPressed) {
        IsJumpHeld = 1;
    }
    if (cRailSlideControlState::RailTurn == 0) {
        if (cmd.RailslideCmd.SpinMode || cmd.RailslideCmd.getRailSpin() != 0.0f) {
            float value = cmd.RailslideCmd.getRailSpin();
            if (value != 0.0f) {
                turn = value;
            }
            moveCrouch(0.0f);
            if (Crouch.X == 0.0f && turn != 0.0f) {
                turnOnRail(this, 0.0f < turn);
            }
        } else {
            setupRailBalance(turn);
            moveCrouch(cmd.RailslideCmd.getCruiseCrouch());
            if (IsJumpHeld || cmd.RailslideCmd.AutoPop) {
                Handler->setUnknown08(cmd.RailslideCmd.getAutoPop());
                setControlState(CS_Prewind);
            }
        }
    } else if (Unknown6CF4->isClipFinished()) {
        updateTurn();
    }
    if (cmd.RailslideCmd.Reset) {
        resetToPath(101.46069f);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's loseFocus__17cRailSlideControli (_Unknown/tu_00106DC8): no function of this game is paired with it
#ifdef SKIP_ASM
void cRailSlideControl::loseFocus(int next)
{
    func_0011D038(false, false);
    updateTurn();
}
#endif
#endif

INCLUDE_ASM("ai/control/railslidecontrol", loseFocus__17cRailSlideControli);
#ifdef SKIP_ASM
void cRailSlideControl::loseFocus(int next)
{
    setupBoostWarp(false, false);
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", updateTurn__17cRailSlideControl);
#ifdef SKIP_ASM

void cRailSlideControl::updateTurn()
{
    switch (cRailSlideControlState::RailTurn) {
    case 3:
        RailslideMode = kRSM_Riding;
        Unknown6CF4->play(kAID_RS_CYCLEBASE, 0, 5);
        break;
    case 4:
        if (BoardKind == 2) {
            IsRidingFakie ^= 1;
        } else {
            cRiderAnim* player = Unknown6CF4;
            IsRidingFakie = 1;
            player->IsFlipped = kTrue;
        }
        RailslideMode = kRSM_Fakie;
        Unknown6CF4->play(kAID_RS_FAKIE, 0, 5);
        break;
    case 2:
        RailslideMode = kRSM_FS;
        Unknown6CF4->play(kAID_RS_FSANTIC, 0, 5);
        break;
    case 1:
        RailslideMode = kRSM_BS;
        Unknown6CF4->play(kAID_RS_BSANTIC, 0, 5);
        break;
    case 0:
        break;
    }
    cRailSlideControlState::RailTurn = 0;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", turnOnRail);
#ifdef SKIP_ASM
// 99.6%: retail holds the new step in v1 at the join of each switch, ours in v0.
// Turns the rider a quarter round on the rail, to one side or the other.
void turnOnRail(cRailSlideControl* control, bool side)
{
    cRiderAnim* player = control->Unknown6CF4;
    float heading = player->HeadingOffset;
    if (control->BoardKind == 2) {
        int foot = reinterpret_cast<tRiderEntryView*>(control->Entry)->Unknown28;
        if (foot) {
            side = !side;
        }
        if (control->IsRidingFakie != foot) {
            control->IsRidingFakie ^= 1;
        }
    } else if (control->IsRidingFakie) {
        player->IsFlipped = kFalse;
        control->IsRidingFakie = 0;
    }
    if (side) {
        control->Unknown6CF4->setHeadingOffset(heading - 1.5707964f);
        control->TurnedAngle -= 0x5A;
        control->getScoring()->evSpin(control->TurnedAngle);
        switch (control->RailslideMode) {
        case 0:
        case 1:
            control->Unknown6CF4->play(kAID_RSR_REG2FS, 0, 5);
            control->cRailSlideControlState::RailTurn = 2;
            break;
        case 2:
            control->Unknown6CF4->play(kAID_RSR_FAKIE2BS, 0, 5);
            control->cRailSlideControlState::RailTurn = 1;
            break;
        case 3:
            control->Unknown6CF4->play(kAID_RSR_FS2FAKIE, 0, 5);
            control->cRailSlideControlState::RailTurn = 4;
            break;
        case 4:
            control->Unknown6CF4->play(kAID_RSR_BS2REG, 0, 5);
            control->cRailSlideControlState::RailTurn = 3;
            break;
        }
    } else {
        control->Unknown6CF4->setHeadingOffset(heading + 1.5707964f);
        control->TurnedAngle += 0x5A;
        control->getScoring()->evSpin(control->TurnedAngle);
        switch (control->RailslideMode) {
        case 0:
        case 1:
            control->Unknown6CF4->play(kAID_RSR_REG2BS, 0, 5);
            control->cRailSlideControlState::RailTurn = 1;
            break;
        case 2:
            control->Unknown6CF4->play(kAID_RSR_FAKIE2FS, 0, 5);
            control->cRailSlideControlState::RailTurn = 2;
            break;
        case 3:
            control->Unknown6CF4->play(kAID_RSR_FS2REG, 0, 5);
            control->cRailSlideControlState::RailTurn = 3;
            break;
        case 4:
            control->Unknown6CF4->play(kAID_RSR_BS2FAKIE, 0, 5);
            control->cRailSlideControlState::RailTurn = 4;
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", writeToReplayFrame__17cRailSlideControlP14cBxReplayFrame);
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

INCLUDE_ASM("ai/control/railslidecontrol", readFromReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailSlideControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideControlState*>(this)), sizeof(cRailSlideControlState));
    ASSERT(cRailSlideControlState::StateSize == sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", _GLOBAL_$I$gainFocus__17cRailSlideControli);
