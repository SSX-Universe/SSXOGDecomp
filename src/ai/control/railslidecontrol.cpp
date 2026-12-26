#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#include "ai/riderscore.h"

void func_00106DC0(cBoarder* rider); // empty (_Unknown/unk_00106DC0)


#endif

INCLUDE_ASM("ai/control/railslidecontrol", gainFocus__17cRailSlideControli);
#ifdef SKIP_ASM
// Turns the board across the rail for a slide, from the way he rides.
void cRailSlideControl::gainFocus(int previous)
{
    cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_None;
    TurnedAngle = 0;
    float heading = RiderAnim->HeadingOffset;
    getScoring()->evSpin(0);
    IsJumpHeld = 0;
    Brake.clear();
    if (RailslideMode == kRSM_FS) {
        rotateOrientation(Up, -1.5707964f);
        if (IsRidingFakie) {
            if (BoardKind == kBoard_Alpine) {
                RiderAnim->setHeadingOffset(heading + 1.5707964f);
            } else {
                IsRidingFakie = 0;
                RiderAnim->setHeadingOffset(heading - 1.5707964f);
                RiderAnim->IsFlipped = kFalse;
            }
            RailslideMode = kRSM_BS;
            RiderAnim->play(kAID_RS_BSANTIC, 0, kClipPoint_Start);
        } else {
            RiderAnim->setHeadingOffset(heading - 1.5707964f);
            RiderAnim->play(kAID_RS_FSANTIC, 0, kClipPoint_Start);
        }
    } else if (RailslideMode == kRSM_BS) {
        rotateOrientation(Up, 1.5707964f);
        if (IsRidingFakie) {
            if (BoardKind == kBoard_Alpine) {
                RiderAnim->setHeadingOffset(heading - 1.5707964f);
            } else {
                IsRidingFakie = 0;
                RiderAnim->setHeadingOffset(heading + 1.5707964f);
                RiderAnim->IsFlipped = kFalse;
            }
            RailslideMode = kRSM_FS;
            RiderAnim->play(kAID_RS_FSANTIC, 0, kClipPoint_Start);
        } else {
            RiderAnim->setHeadingOffset(heading + 1.5707964f);
            RiderAnim->play(kAID_RS_BSANTIC, 0, kClipPoint_Start);
        }
    } else {
        RiderAnim->play(kAID_RS_CYCLEBASE, 0, kClipPoint_Start);
    }
}

#endif

INCLUDE_ASM("ai/control/railslidecontrol", update__17cRailSlideControlRC11tControlCmd);
#ifdef SKIP_ASM
// Balances, turns on the rail to another slide, or winds up for the jump off.
void cRailSlideControl::update(const tControlCmd& cmd)
{
    setupBoostWarp(cmd.RailslideCmd.getBoostHeld(), false);
    float turn = cmd.RailslideCmd.getRailBalance();
    if (IsJumpHeld) {
        IsJumpHeld = cmd.RailslideCmd.JumpPressed || cmd.RailslideCmd.JumpHeld;
    } else if (cmd.RailslideCmd.JumpPressed) {
        IsJumpHeld = 1;
    }
    if (cRailSlideControlState::RailTurn == cRailSlideControlState::kRailTurn_None) {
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
                Handler->setAutoPop(cmd.RailslideCmd.getAutoPop());
                setControlState(CS_Prewind);
            }
        }
    } else if (RiderAnim->isClipFinished()) {
        updateTurn();
    }
    if (cmd.RailslideCmd.Reset) {
        resetToPath(101.46069f);
    }
}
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
// Ends a turn on the rail: the slide it leads to.

void cRailSlideControl::updateTurn()
{
    switch (cRailSlideControlState::RailTurn) {
    case cRailSlideControlState::kRailTurn_ToRiding:
        RailslideMode = kRSM_Riding;
        RiderAnim->play(kAID_RS_CYCLEBASE, 0, kClipPoint_Start);
        break;
    case cRailSlideControlState::kRailTurn_ToFakie:
        if (BoardKind == kBoard_Alpine) {
            IsRidingFakie ^= 1;
        } else {
            cRiderAnim* player = RiderAnim;
            IsRidingFakie = 1;
            player->IsFlipped = kTrue;
        }
        RailslideMode = kRSM_Fakie;
        RiderAnim->play(kAID_RS_FAKIE, 0, kClipPoint_Start);
        break;
    case cRailSlideControlState::kRailTurn_ToFS:
        RailslideMode = kRSM_FS;
        RiderAnim->play(kAID_RS_FSANTIC, 0, kClipPoint_Start);
        break;
    case cRailSlideControlState::kRailTurn_ToBS:
        RailslideMode = kRSM_BS;
        RiderAnim->play(kAID_RS_BSANTIC, 0, kClipPoint_Start);
        break;
    case cRailSlideControlState::kRailTurn_None:
        break;
    }
    cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_None;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", turnOnRail);
#ifdef SKIP_ASM
// 99.6%: retail holds the new step in v1 at the join of each switch, ours in v0.
// Turns the rider a quarter round on the rail, to one side or the other.
void turnOnRail(cRailSlideControl* control, bool side)
{
    cRiderAnim* player = control->RiderAnim;
    float heading = player->HeadingOffset;
    if (control->BoardKind == kBoard_Alpine) {
        int foot = control->Entry->Goofy;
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
        control->RiderAnim->setHeadingOffset(heading - 1.5707964f);
        control->TurnedAngle -= 0x5A;
        control->getScoring()->evSpin(control->TurnedAngle);
        switch (control->RailslideMode) {
        case 0:
        case 1:
            control->RiderAnim->play(kAID_RSR_REG2FS, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToFS;
            break;
        case 2:
            control->RiderAnim->play(kAID_RSR_FAKIE2BS, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToBS;
            break;
        case 3:
            control->RiderAnim->play(kAID_RSR_FS2FAKIE, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToFakie;
            break;
        case 4:
            control->RiderAnim->play(kAID_RSR_BS2REG, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToRiding;
            break;
        }
    } else {
        control->RiderAnim->setHeadingOffset(heading + 1.5707964f);
        control->TurnedAngle += 0x5A;
        control->getScoring()->evSpin(control->TurnedAngle);
        switch (control->RailslideMode) {
        case 0:
        case 1:
            control->RiderAnim->play(kAID_RSR_REG2BS, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToBS;
            break;
        case 2:
            control->RiderAnim->play(kAID_RSR_FAKIE2FS, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToFS;
            break;
        case 3:
            control->RiderAnim->play(kAID_RSR_FS2REG, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToRiding;
            break;
        case 4:
            control->RiderAnim->play(kAID_RSR_BS2FAKIE, 0, kClipPoint_Start);
            control->cRailSlideControlState::RailTurn = cRailSlideControlState::kRailTurn_ToFakie;
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", writeToReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes its state to a frame of the replay.
void cRailSlideControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cRailSlideControlState& state = *this;
    state.StateMarker = 0xDEADBF14;
    state.StateSize = sizeof(cRailSlideControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", readFromReplayFrame__17cRailSlideControlP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads its state back from a frame of the replay.
void cRailSlideControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailSlideControlState*>(this)), sizeof(cRailSlideControlState));
    ASSERT(cRailSlideControlState::StateSize == sizeof(cRailSlideControlState));
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", _GLOBAL_$I$gainFocus__17cRailSlideControli);
