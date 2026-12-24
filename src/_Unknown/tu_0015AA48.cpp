// Camera director (not a menu): picks between CamCamera, CamScene, CamAnimation and CamRegion ("replay cam",
// "chase near", "chase far", "manual target", the riders' names). Evidence: strings, calls.
#include "common.h"

#ifdef SKIP_ASM
struct cUnknown15BBD8 {
    char* func_0015BBD8();
};
struct cUnknown15BD28 {
    char Unknown0[0xA4C];
    int UnknownA4C;
    int func_0015BD28();
};
extern int D_002C46B4;
extern int D_002C46B8;
extern int D_002C46C0;
struct cUnknown15F150 {
    int Unknown0, Unknown4;
    char Unknown8[0x410];
    int Unknown418;
    void func_0015F150(int value);
    int func_0015F270();
};
struct cUnknown15F250 {
    char Unknown0[0x30];
    int Unknown30;
    int func_0015F250();
};
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015AA48);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015B6F8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015B910);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015B980);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBB0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBD8__14cUnknown15BBD8);
#ifdef SKIP_ASM
char* cUnknown15BBD8::func_0015BBD8()
{
    return reinterpret_cast<char*>(this) + 0x41C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBE0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BCA8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BD28__14cUnknown15BD28);
#ifdef SKIP_ASM
int cUnknown15BD28::func_0015BD28()
{
    return UnknownA4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BD30);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BEC0__Fff);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BF40);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C650);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C8C0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C970__Fv);
#ifdef SKIP_ASM
void func_0015C970()
{
    D_002C46C0 = 0;
    D_002C46B8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C980__Fv);
#ifdef SKIP_ASM
void func_0015C980()
{
    D_002C46B4 = 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C990);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C9A8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C9D0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015CA68);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D0C0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D600);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D7B8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D890);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D8D0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA00);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA60);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA98);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DAC8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DB48);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015E1C8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015E500);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EA60);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EB90);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EBE8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F100);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F150__14cUnknown15F150i);
#ifdef SKIP_ASM
void cUnknown15F150::func_0015F150(int value)
{
    if (value != Unknown418) {
        Unknown0 = 1;
        Unknown4 = 1;
    }
    Unknown418 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F170);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F1D0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F1E0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F240);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F248);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F250__14cUnknown15F250);
#ifdef SKIP_ASM
int cUnknown15F250::func_0015F250()
{
    return Unknown30;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F258);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F270__14cUnknown15F150);
#ifdef SKIP_ASM
int cUnknown15F150::func_0015F270()
{
    return Unknown418;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F278);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F338);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F340);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F348);

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_9CamCamera);

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_14cOfflineObject);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F380);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F3B0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F3E0);
