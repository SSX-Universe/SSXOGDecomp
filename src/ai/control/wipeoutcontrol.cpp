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
void cWipeOutControl::update(const tControlCmd& cmd)
{
    float second = cmd.WipeOutCmd.getUnknown1();
    float first = cmd.WipeOutCmd.getUnknown7();
    cWipeOutMotion& motion = *Unknown5AE0;
    motion.cWipeoutMotionState::Unknown14 = first;
    motion.cWipeoutMotionState::Unknown18 = second;
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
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
void cWipeOutRecoverControl::update(const tControlCmd& cmd)
{
    int anim = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    if (anim == 0x34 || anim == 0x50) {
        setControlState(3);
        setMotionState(2);
    } else if (anim == 0x37) {
        setControlState(5);
        setMotionState(2);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        resetToPath(101.46069f);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__22cWipeOutRecoverControli);
#ifdef SKIP_ASM
void cWipeOutRecoverControl::loseFocus(int next)
{
    Unknown214.clear();
    Unknown208.clear();
    Unknown1FC.clear();
    Unknown244.clear();
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", _GLOBAL_$I$gainFocus__15cWipeOutControli);
