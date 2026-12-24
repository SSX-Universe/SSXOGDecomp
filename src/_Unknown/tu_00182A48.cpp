// cPS2Device (9-slot vtable 0x2B3358; input, not a menu). Evidence: its constructor's name and vtable.
#include "common.h"

#ifdef SKIP_ASM
// The members used by the functions below; the constructor's class.
struct cPS2Device {
    char Unknown0[0x44];
    int Unknown44, Unknown48;
    char Unknown4C[0x28];
    char Unknown74, Unknown75;
    char Unknown76[6];
    int Unknown7C, Unknown80;
    void func_001833B0(int a, int b);
    void func_00183438(int state);
    int func_00183460(unsigned int button);
};
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", __10cPS2Deviceiiii);

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182B18);

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182B68__Fv);
#ifdef SKIP_ASM
int func_00182B68()
{
    return 0x2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00182B70);

INCLUDE_ASM("_Unknown/tu_00182A48", func_00183080);

INCLUDE_ASM("_Unknown/tu_00182A48", func_00183088);

INCLUDE_ASM("_Unknown/tu_00182A48", func_001833B0__10cPS2Deviceii);
#ifdef SKIP_ASM
void cPS2Device::func_001833B0(int a, int b)
{
    if (Unknown44) {
        Unknown7C = 1;
        Unknown80 = b;
        Unknown74 = a;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_001833D0);

INCLUDE_ASM("_Unknown/tu_00182A48", func_00183438__10cPS2Devicei);
#ifdef SKIP_ASM
void cPS2Device::func_00183438(int state)
{
    if (Unknown44 != state) {
        Unknown44 = state;
        Unknown7C = 1;
        Unknown75 = 0;
        Unknown74 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00183460__10cPS2DeviceUi);
#ifdef SKIP_ASM
int cPS2Device::func_00183460(unsigned int button)
{
    int result = 0;
    if (Unknown48 && button < 0xE && button != 7) {
        result = button != 8;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00182A48", func_00183490);
