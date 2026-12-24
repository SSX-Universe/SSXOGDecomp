// tCamData methods (the camera shot data; not a menu). Evidence: the names on its functions.
#include "common.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
struct tUnknown162448Data {
    char Unknown0[0x38];
    float Unknown38;
    char Unknown3C[0x28];
    float Unknown64;
    char Unknown68[0x28];
    float Unknown90;
};
struct cUnknown162448 {
    char Unknown0[0x118];
    tUnknown162448Data* Unknown118;
    void func_00162448(float a, float b, float c);
};
#endif

INCLUDE_ASM("_Unknown/tu_00160D98", func_00160D98__8tCamDataP8tCamShotP10tCamTargeti);

INCLUDE_ASM("_Unknown/tu_00160D98", func_00161B68);

INCLUDE_ASM("_Unknown/tu_00160D98", func_00161ED8);

INCLUDE_ASM("_Unknown/tu_00160D98", func_00162448__14cUnknown162448fff);
#ifdef SKIP_ASM
void cUnknown162448::func_00162448(float a, float b, float c)
{
    Unknown118->Unknown38 = a;
    Unknown118->Unknown64 = b;
    Unknown118->Unknown90 = c;
}
#endif

INCLUDE_ASM("_Unknown/tu_00160D98", _GLOBAL_$I$func_00162448__14cUnknown162448fff);
