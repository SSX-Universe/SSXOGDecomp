#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "ui/overlaycolours.h"
#include "bxassert.h"
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", gainFocus__15cWipeOutControli);
#ifdef SKIP_ASM
// 91.5%: 2 rows differ only in constants or offsets, 1 row differs in code (44 bytes for 48); the control classes
//   and the rider in src/ai/ still have SSX Tricky's layout.
void cWipeOutControl::gainFocus(int previous)
{
    func_0010DB80();
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's update__15cWipeOutControlRC11tControlCmd (_Unknown/tu_00108110): no function of this game is paired with it
#ifdef SKIP_ASM
void cWipeOutControl::update(const tControlCmd& cmd)
{
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", update__15cWipeOutControlRC11tControlCmd);

INCLUDE_ASM("_Unknown/tu_0013E580", loseFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", update__22cWipeOutRecoverControlRC11tControlCmd);
#ifdef SKIP_ASM
// 84.5%: 3 rows differ only in constants or offsets, 3 rows differ in registers, 6 rows differ in symbols, 8 rows
//   differ in code (216 bytes for 200); the control classes and the rider in src/ai/ still have SSX Tricky's layout.
void cWipeOutRecoverControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_001512F0(0);
    if (id == 0x1FF || id == 0x221) {
        func_0010B330(3);
        func_0010B340(2);
    } else if (id == 0x202) {
        func_0010B330(5);
        func_0010B340(2);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00107070(101.46069f);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's loseFocus__22cWipeOutRecoverControli (_Unknown/tu_00108110): no function of this game is paired with it
#ifdef SKIP_ASM
void cWipeOutRecoverControl::loseFocus(int next)
{
    func_0011F3F8(1);
}
#endif
#endif

INCLUDE_ASM("_Unknown/tu_0013E580", loseFocus__22cWipeOutRecoverControli);

INCLUDE_ASM("_Unknown/tu_0013E580", func_0013E758);
