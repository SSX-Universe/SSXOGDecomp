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
};
#include "realmem.h"
#include "string.h"
#include "sound/bxaudio.h"
#include "camera/camera.h"
extern cBXAudio* D_002C56E8;
// The camera director as these functions see it (descriptive name); its animations are 0x40 apart.
struct cUnknownDirector {
    int Unknown00, Unknown04, Unknown08;
    char Unknown0C[4];
    int Unknown10, Unknown14;
    char Unknown18[0x10];
    int Unknown28, Unknown2C;
    char Unknown30[8];
    int Unknown38, Unknown3C;
    char Unknown40[0x10];
    int Unknown50;
    char Unknown54[0x180];
    int Unknown1D4;
    char Unknown1D8[0x28];
    int Unknown200;
    char Unknown204[0xC];
    struct tSlot { // a CamAnimation
        char Unknown00[0x10];
        int Unknown10;
        char Unknown14[0x2C];
    } Unknown210[8];
    int Unknown410, Unknown414, Unknown418;
};
extern int D_002C473C;
extern char D_0027FEA0[];
extern char D_0027ECC0[];
void func_0015C9D0(cUnknownDirector* director);
void func_0015D890(cUnknownDirector* director);
void func_0015DA98(cUnknownDirector* director, const char* name);
void func_0015EA60(cUnknownDirector* director);
void func_0015F258(cUnknownDirector* director);
void func_0015F278(void* camera, int value);
extern "C" void func_0015F150(struct cUnknown15F150* camera, int value);
extern int D_002C46B4;
extern int D_002C46B8;
extern int D_002C46C0;
struct cUnknown15F150 {
    int Unknown0, Unknown4;
    char Unknown8[0x410];
    int Unknown418;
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

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBB0__FPc);
#ifdef SKIP_ASM
// 52%: the same loop; retail keeps the flag and the address in other registers.
char* func_0015BBB0(char* camera)
{
    while (D_002C473C) {
        if (camera == D_0027FEA0) {
            break;
        }
        camera = D_0027FEA0;
    }
    return camera + 0x41C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBD8__14cUnknown15BBD8);
#ifdef SKIP_ASM
char* cUnknown15BBD8::func_0015BBD8()
{
    return reinterpret_cast<char*>(this) + 0x41C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BBE0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BCA8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015BD28);
#ifdef SKIP_ASM
extern "C" int func_0015BD28(cUnknown15BD28* camera)
{
    return camera->UnknownA4C;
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

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C980);
#ifdef SKIP_ASM
extern "C" void func_0015C980()
{
    D_002C46B4 = 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C990);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C9A8__FP16cUnknownDirector);
#ifdef SKIP_ASM
void func_0015C9A8(cUnknownDirector* director)
{
    if (!director->Unknown28 && !director->Unknown1D4) {
        func_0015C9D0(director);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015C9D0__FP16cUnknownDirector);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015CA68);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D0C0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D600);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D7B8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D890__FP16cUnknownDirector);
#ifdef SKIP_ASM
void func_0015D890(cUnknownDirector* director)
{
    if (director->Unknown1D4 == 1) {
        func_0015F258(director);
    }
    director->Unknown1D4 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015D8D0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA00__FP16cUnknownDirectorPCc);
#ifdef SKIP_ASM
// 82%: the same stores; their order around the calls differs.
void func_0015DA00(cUnknownDirector* director, const char* name)
{
    func_0015D890(director);
    func_0015EA60(director);
    director->Unknown08 = 0;
    director->Unknown14 = 0;
    director->Unknown2C = 0;
    director->Unknown410 = 0;
    func_0015DA98(director, name);
    director->Unknown28 = 1;
    director->Unknown38 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA60);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DA98__FP16cUnknownDirectorPCc);
#ifdef SKIP_ASM
// 99%: the same code; the library's strcpy has another symbol name in retail.
void func_0015DA98(cUnknownDirector* director, const char* name)
{
    director->Unknown3C = 0;
    strcpy(director->Unknown40, name);
    director->Unknown50 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DAC8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015DB48);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015E1C8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015E500);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EA60__FP16cUnknownDirector);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EB90__FP16cUnknownDirector);
#ifdef SKIP_ASM
// 73%: the same loop; the animation's address is formed differently.
void func_0015EB90(cUnknownDirector* director)
{
    if (director->Unknown200) {
        for (int i = 0; i < 8; i++) {
            if (director->Unknown210[i].Unknown10) {
                reinterpret_cast<CamAnimation*>(&director->Unknown210[i])->func_001602F0();
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015EBE8);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F100__FP16cUnknownDirector);
#ifdef SKIP_ASM
void func_0015F100(cUnknownDirector* director)
{
    if (!director->Unknown28 && director->Unknown418 != 1) {
        if (++director->Unknown418 >= 7) {
            director->Unknown418 = 2;
        }
        if (director->Unknown418 == 3) {
            director->Unknown418 = 4;
        }
        director->Unknown00 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F150);
#ifdef SKIP_ASM
extern "C" void func_0015F150(cUnknown15F150* camera, int value)
{
    if (value != camera->Unknown418) {
        camera->Unknown0 = 1;
        camera->Unknown4 = 1;
    }
    camera->Unknown418 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F170__FP16cUnknownDirectori);
#ifdef SKIP_ASM
void func_0015F170(cUnknownDirector* director, int value)
{
    if (!director->Unknown28 && !D_002C473C) {
        if (value == 1 && director->Unknown418 != value) {
            director->Unknown10 = director->Unknown418;
            director->Unknown14 = 0;
            func_0015F150(reinterpret_cast<cUnknown15F150*>(director), 1);
        } else if (!value && director->Unknown418 == 1) {
            func_0015F150(reinterpret_cast<cUnknown15F150*>(director), director->Unknown10);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F1D0__Fv);
#ifdef SKIP_ASM
void func_0015F1D0()
{
    func_0015F278(&D_0027ECC0, 2);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F258__FP16cUnknownDirector);
#ifdef SKIP_ASM
// 99%: the same code; the two stores come out in another order.
void func_0015F258(cUnknownDirector* director)
{
    director->Unknown04 = 1;
    director->Unknown00 = 1;
    D_002C56E8->BANKMONITOR_CameraChange();
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F270__14cUnknown15F150);
#ifdef SKIP_ASM
int cUnknown15F150::func_0015F270()
{
    return Unknown418;
}
#endif

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F278__FPvi);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F338);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F340);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F348);

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_9CamCamera);

INCLUDE_ASM("_Unknown/tu_0015AA48", _$_14cOfflineObject);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F380);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F3B0);

INCLUDE_ASM("_Unknown/tu_0015AA48", func_0015F3E0__FPv);
#ifdef SKIP_ASM
void func_0015F3E0(void* block)
{
    if (isInPool(&D_00298590, block)) {
        func_002108C0(&D_00298590, block);
    } else if (isInPool(&D_0028AC20, block)) {
        func_002108C0(&D_0028AC20, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
