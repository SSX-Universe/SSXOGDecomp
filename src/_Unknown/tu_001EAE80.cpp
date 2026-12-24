#include "common.h"
#ifdef SKIP_ASM
#include "string.h"
struct tUnknown1EB0C0 {
    tUnknown1EB0C0();
    void func_001EB0C0();
    int Unknown00;
    char Unknown04[0x34];
    int Unknown38[10];
};
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAE80);

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAED8);

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAF88);

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EAFD8);

INCLUDE_ASM("_Unknown/tu_001EAE80", __14tUnknown1EB0C0);
#ifdef SKIP_ASM
tUnknown1EB0C0::tUnknown1EB0C0()
{
    func_001EB0C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EB070);

INCLUDE_ASM("_Unknown/tu_001EAE80", func_001EB0C0__14tUnknown1EB0C0);
#ifdef SKIP_ASM
void tUnknown1EB0C0::func_001EB0C0()
{
    Unknown00 = 0;
    MEM_fill(Unknown38, -1, sizeof(Unknown38));
}
#endif
