#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#include "ai/riderplayer.h"
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", gainFocus__15cWipeOutControli);
#ifdef SKIP_ASM
// 91.5%: retail calls the virtual at vtable offset 0x88 (boarder.h has func_0010DB80 at 0x98) with no argument.
void cWipeOutControl::gainFocus(int previous)
{
    func_0010DB80();
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", update__15cWipeOutControlRC11tControlCmd);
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
        func_00107070(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", loseFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", update__22cWipeOutRecoverControlRC11tControlCmd);
#ifdef SKIP_ASM
void cWipeOutRecoverControl::update(const tControlCmd& cmd)
{
    int anim = reinterpret_cast<cUnknown151980*>(Unknown6CF4)->Unknown08;
    if (anim == 0x34 || anim == 0x50) {
        func_0010B330(3);
        func_0010B340(2);
    } else if (anim == 0x37) {
        func_0010B330(5);
        func_0010B340(2);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00107070(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", loseFocus__22cWipeOutRecoverControli);
#ifdef SKIP_ASM
void cWipeOutRecoverControl::loseFocus(int next)
{
    Unknown214.clear();
    Unknown208.clear();
    Unknown1FC.clear();
    Unknown244.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", func_0013E758);
