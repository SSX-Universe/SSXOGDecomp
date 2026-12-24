// The memory card screen: a 26-slot vtable (0x2B0358) over cMCOverlayManager, allocated as "FEMCOverlay". SSX
// Tricky's fe/fe3dstatemcoverlay (cFEStateMCOverlay) by role and slot order.
#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "render/unknown295e90.h"
#include "sound/bxaudio.h"
#include "main/memcard.h"
#include "fe/fe3dscreen.h"
#include "main/gametable.h"
extern tAIUnknownTable D_0027A598;
#include "bxassert.h"
#include "util/bxps2memcard.h"
extern "C" int func_0023B924(const void* data, int size);
extern char* D_0027BEF4[];
extern "C" void func_001D98F0(cMCOverlayManager* overlay);
static inline bool stateIs(int state, int value) { return state == value; }
void func_0016C040(cPS2MemCard* card, unsigned short* out);
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", __14cFE3DMCOverlayP11tFE3DModuleP11cFE3DScreenii);
#ifdef SKIP_ASM
// 76%: the same stores; the saved registers and the order of the two switches' cases differ.
cFE3DMCOverlay::cFE3DMCOverlay(tFE3DModule* module, cFE3DScreen* screen, int mode, int saving)
{
    Unknown174 = module;
    Unknown178 = screen;
    Unknown184 = 0;
    Unknown180 = 0;
    Unknown190 = mode;
    Unknown188 = 0;
    Unknown4198 = 0;
    Unknown17C = &module->Unknown400;
    Unknown18C = screen->func_0016C598(0);
    func_001D9840();
    if (saving) {
        switch (mode) {
        case 1:
            Unknown16C->SaveDataSize = 0x1274;
            Unknown28 = 0x20DFC;
            Unknown194 = 0xB1;
            break;
        }
        func_001D87A8(mode);
    } else {
        switch (mode) {
        case 0:
            Unknown16C->SaveDataSize = 0x110000;
            Unknown28 = 0x12FB88;
            Unknown194 = 0xB2;
            break;
        case 1:
            Unknown16C->SaveDataSize = 0x1274;
            Unknown28 = 0x20DFC;
            Unknown194 = 0xB0;
            break;
        }
        Unknown00 = mode;
        Unknown16C->func_00210ED8(mode);
        Unknown04 = 0;
    }
    func_001D98F0(this);
    func_001DC3C8();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", _$_14cFE3DMCOverlay);
#ifdef SKIP_ASM
cFE3DMCOverlay::~cFE3DMCOverlay()
{
    func_001D98B8();
    Unknown178->func_0016C598(Unknown18C);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AED0__14cFE3DMCOverlay);
#ifdef SKIP_ASM
int cFE3DMCOverlay::func_0016AED0()
{
    return Unknown178->func_001703B8(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AEF0__FPCi);
#ifdef SKIP_ASM
int func_0016AEF0(const int* object)
{
    return object[0x184 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AEF8__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016AEF8()
{
    if (Unknown190 == 1) {
        cMCOverlayManager::func_001DB610();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF18__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016AF18()
{
    ASSERT(Unknown2C < 0 || Unknown2C < Unknown16C->MaxFiles);
    func_001D98F0(this);
    if (stateIs(Unknown44, 1)) {
        Unknown180 = 1;
    } else if (stateIs(Unknown44, 0x1F) && Unknown190 != 1) {
        Unknown184 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF90__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016AF90()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AF98__14cFE3DMCOverlayi);
#ifdef SKIP_ASM
// 65%: the same stores; the saved registers and the order of the two switches' cases differ.
void cFE3DMCOverlay::func_0016AF98(int arg)
{
    int layer = D_002913B0.Unknown14;
    func_001D9DC8();
    D_00295E90.func_0011ED18(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016AFD8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B110);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B2D8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B3D8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B6D0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B800);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016B9A0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BAB0);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BBB8);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BC88__Fv);
#ifdef SKIP_ASM
void func_0016BC88()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BC90__14cFE3DMCOverlayPCUsT1T1i);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016BC90(const unsigned short* a, const unsigned short* b, const unsigned short* c, int d)
{
    Unknown178->func_0016C6F0(reinterpret_cast<cFont*>(&Unknown174->Unknown400), a, b, c, d);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BCC0__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016BCC0()
{
    Unknown178->func_0016CB78();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BCC8__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 46%: the same stores; the saved registers and the order of the two switches' cases differ.
int cFE3DMCOverlay::func_0016BCC8()
{
    if (!Unknown190) {
        D_0027A598.func_00156DA8();
    } else {
        return 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BCE8__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016BCE8()
{
    switch (Unknown190) {
    case 1:
        MEM_fill(Unknown419C, 0, 0x1274);
        func_001DC110(Unknown419C, 0x1274);
        break;
    case 0:
        Unknown4198 = D_0027BEF4[0];
        Unknown188 = 1;
        func_001DC110(Unknown4198, 0x290);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BD88__14cFE3DMCOverlayi);
#ifdef SKIP_ASM
// 77%: the same stores; the saved registers and the order of the two switches' cases differ.
int cFE3DMCOverlay::func_0016BD88(int size)
{
    if (Unknown190 == 0) {
        if (Unknown188) {
            char* header = Unknown4198;
            Unknown188 = 0;
            int checksum = *reinterpret_cast<int*>(header + 0x288);
            *reinterpret_cast<int*>(header + 0x288) = 0;
            if (func_0023B924(header, 0x290) != checksum) {
                return 0;
            }
            Unknown4198 += 0x290;
        } else {
            int checksum = Unknown198;
            Unknown198 = 0;
            if (func_0023B924(&Unknown198, 0x4000) != checksum) {
                return 0;
            }
            MEM_copy(Unknown4198, Unknown1A0, Unknown19C);
            Unknown4198 += Unknown19C;
        }
        if (size > 0) {
            func_001DC110(reinterpret_cast<char*>(&Unknown198), size < 0x4001 ? size : 0x4000);
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BE70__14cFE3DMCOverlay);
#ifdef SKIP_ASM
int cFE3DMCOverlay::func_0016BE70()
{
    switch (Unknown190) {
    case 1: {
        int checksum = Unknown5408;
        Unknown5408 = 0;
        if (func_0023B924(Unknown419C, 0x1274) != checksum) {
            return 0;
        }
        ASSERT(Unknown540C == 0x12300003);
        tAIUnknownTable& table = D_0027A598;
        MEM_copy(reinterpret_cast<char*>(&table) + 4, Unknown419C, 0x1274);
        table.func_00152FC8();
        break;
    }
    case 0:
        D_0027A598.func_00156E18();
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF18__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 46%: the same stores; the saved registers and the order of the two switches' cases differ.
int cFE3DMCOverlay::func_0016BF18()
{
    if (!Unknown190) {
        D_0027A598.func_00156DE8();
    } else {
        return 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF38__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016BF38()
{
    switch (Unknown190) {
    case 0:
        break;
    case 1:
        func_001DC178();
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF60__Fv);
#ifdef SKIP_ASM
int func_0016BF60()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF68__14cFE3DMCOverlay);
#ifdef SKIP_ASM
// 81%: the same stores; the saved registers and the order of the two switches' cases differ.
int cFE3DMCOverlay::func_0016BF68()
{
    if (Unknown190) {
        return 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BF80__14cFE3DMCOverlay);
#ifdef SKIP_ASM
void cFE3DMCOverlay::func_0016BF80()
{
    switch (Unknown190) {
    case 0:
        break;
    case 1:
        D_0027A598.func_00152FC8();
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFA8__Fv);
#ifdef SKIP_ASM
void func_0016BFA8()
{
    D_002C56E8->func_001FAEA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFB0__Fv);
#ifdef SKIP_ASM
void func_0016BFB0()
{
    D_002C56E8->func_001FAEA0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFB8__Fv);
#ifdef SKIP_ASM
void func_0016BFB8()
{
    D_002C56E8->func_001FAFE0();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016BFC0__Fv);
#ifdef SKIP_ASM
void func_0016BFC0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", _GLOBAL_$I$func_0016AEF0__FPCi);

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C020__Fv);
#ifdef SKIP_ASM
void func_0016C020()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C028__FP17cMCOverlayManager);
#ifdef SKIP_ASM
void func_0016C028(cMCOverlayManager* manager)
{
    manager->cMCOverlayManager::func_001D9078();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C030__FP17cMCOverlayManager);
#ifdef SKIP_ASM
void func_0016C030(cMCOverlayManager* manager)
{
    manager->cMCOverlayManager::func_001D9230();
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C038__FPCi);
#ifdef SKIP_ASM
int func_0016C038(const int* object)
{
    return object[0x180 / 4];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C040__FP11cPS2MemCardPUs);
#ifdef SKIP_ASM
void func_0016C040(cPS2MemCard* card, unsigned short* out)
{
    card->GetStatus(card->Device, out);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C050__FP14cUnknown295E90ii);
#ifdef SKIP_ASM
void func_0016C050(cUnknown295E90* graphics, int textureId, int context)
{
    if (textureId < 0) {
        D_002913B0.func_001C5048(-1, context);
    } else {
        D_002913B0.func_001C5048(textureId, context);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C070__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0016C070(cUnknown295E90* graphics, int layer)
{
    D_002913B0.func_001C52E8(layer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016AD28", func_0016C080__FP14cUnknown295E90i);
#ifdef SKIP_ASM
void func_0016C080(cUnknown295E90* graphics, int value)
{
    D_002913B0.func_001C5148(value, 1);
}
#endif
