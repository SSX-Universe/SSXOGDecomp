#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ui/overlaytextcolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", gainFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::gainFocus(int previous)
{
    endHighlight();
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", update__15cWipeOutControlRC11tControlCmd);
#ifdef SKIP_ASM
// The player's stick rolls the body a little.
void cWipeOutControl::update(const tControlCmd& cmd)
{
    float second = cmd.WipeoutCmd.getAirTurn();
    float first = cmd.WipeoutCmd.getAirTilt();
    cWipeOutMotion& motion = *Handler;
    motion.cWipeoutMotionState::InputFlip = first;
    motion.cWipeoutMotionState::InputRoll = second;
    if (cmd.WipeoutCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.WipeoutCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", update__22cWipeOutRecoverControlRC11tControlCmd);
#ifdef SKIP_ASM
// Rides on when he is up.
void cWipeOutRecoverControl::update(const tControlCmd& cmd)
{
    int anim = RiderAnim->CurrentAnimID;
    if (anim == kAID_RL_BASECYCLEFAST || anim == kAID_J_2GO) {
        setControlState(CS_Cruise);
        setMotionState(MS_Ground);
    } else if (anim == kAID_R_FAKIECRUISE) {
        setControlState(CS_FakieCruise);
        setMotionState(MS_Ground);
    }
    if (cmd.WipeoutCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.WipeoutCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__22cWipeOutRecoverControli);
#ifdef SKIP_ASM
// Rides on straight.
void cWipeOutRecoverControl::loseFocus(int next)
{
    Lean.clear();
    Crouch.clear();
    Brake.clear();
    LeanOffset.clear();
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", _GLOBAL_$I$gainFocus__15cWipeOutControli);
