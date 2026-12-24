#include "common.h"
#include "main/memcard.h"
#include "string.h"
#include "bxassert.h"
#include "realmem.h"

#ifdef SKIP_ASM
// The text of a string id (the second argument is not set at these calls).
unsigned short* loadString(int id) asm("func_0019A998__Fii");
void func_0019A8A8(unsigned short* dest, const unsigned short* format, ...);
unsigned short* func_0019A830(unsigned short* dest, const char* src);
extern "C" int func_0025B630(char* dest, const char* format, ...); // sprintf
extern "C" int func_0023B924_(void* data, int size) asm("func_0023B924"); // a checksum of the block
extern "C" void func_00152F20(void* settings);
extern "C" char* libc__strcpy_newlib_(char* dest, const char* src);
// The settings object (util/menu and the sound units declare their own parts of it too).
struct tMemCardSettings {
    char Unknown0000[0x4];
    char Unknown0004[0x1274]; // what the save holds
};
// What the save holds: its last two words mark and check it.
struct tMemCardSettingsBlock {
    char Unknown0000[0x126C];
    int Checksum;
    int Magic;
};
extern tMemCardSettings D_0027A598;
struct tMemCardTrack {
    char Unknown000[0x274];
    int Unknown274; // the track
};
extern tMemCardTrack D_0027B810;
struct tMemCardTrackName {
    char Unknown00[8];
    const char* Unknown08;
    char Unknown0C[0xC];
};
extern tMemCardTrackName D_0027E140[];
#endif

INCLUDE_ASM("main/memcard", __17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::cMCOverlayManager()
{
    Unknown04 = 0;
    Unknown44 = 0;
    Unknown2C = 0;
    Unknown38 = 0;
    Unknown30 = 0;
    Unknown34 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown18 = 0;
    Unknown28 = 0;
    Unknown20 = 0;
    Unknown1C = 0;
    Unknown3C = 0;
    Unknown00 = 1;
    Unknown40 = 1.0f / 60.0f;
    MEM_fill(Unknown0E8, 0, 0x42);
    Unknown16C = 0;
    for (int i = 0; i < 4; i++) {
        func_001D9538(i);
    }
}
#endif

INCLUDE_ASM("main/memcard", _$_17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::~cMCOverlayManager()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001D87A8__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D87A8(int mode)
{
    ASSERT(Unknown16C != 0);
    Unknown00 = mode;
    Unknown16C->func_00210ED8(mode);
    Unknown04 = 1;
}
#endif

INCLUDE_ASM("main/memcard", func_001D87E8__17cMCOverlayManageri);
// 96.9%: the track index and the table address come out in each other's registers
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D87E8(int slot)
{
    ASSERT(Unknown16C != 0);
    char title[0x40];
    if (Unknown00 == 0) {
        char name[0x10];
        libc__strcpy_newlib_(name, D_0027E140[D_0027B810.Unknown274].Unknown08);
        func_0025B630(title, "SSX Replay%d %s", slot + 1, name);
    } else {
        strcpy(title, "SSX Game/Options");
    }
    Unknown16C->SetTitleString(title);
    func_0019A830(Unknown0E8, title);
}
#endif

INCLUDE_ASM("main/memcard", func_001D88B0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D88B0()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0xA5), Unknown16C->Device + 1);
    func_001DC470(text);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8908__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8908()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0xA5), Unknown16C->Device + 1);
    func_001DC470(text);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8960__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8960()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x7F), Unknown0E8);
    func_001DC478(text, loadString(0x77), loadString(0x78), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D89E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D89E8()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x81), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D8A50__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8A50()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x81), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D8AB8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8AB8()
{
    func_001DC478(loadString(0x83), loadString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8B28__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8B28()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(loadString(0x9E), loadString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, loadString(0x93), Unknown16C->Device + 1);
        func_001DC478(text, loadString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D8C08__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8C08()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x80), Unknown0E8);
    func_001DC478(text, loadString(0x77), loadString(0x78), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8C90__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8C90()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x85), Unknown16C->Device + 1);
    func_001DC478(text, loadString(0x86), loadString(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8D20__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8D20()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x9A), Unknown16C->Device + 1);
    func_001DC478(text, loadString(0x86), loadString(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8DB0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8DB0()
{
    if (Unknown16C->Device != 0) {
        func_001DC470(loadString(0x90));
    } else {
        func_001DC470(loadString(0x8F));
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D8E40__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8E40()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x8E), Unknown16C->Device + 1);
    func_001DC470(text);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8E98__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8E98()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x89), Unknown16C->Device + 1);
    func_001DC478(text, loadString(0x77), loadString(0x79), 0);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8F28__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8F28()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x8A), Unknown16C->Device + 1);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D8F98__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8F98()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(loadString(0x9E), loadString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, loadString(0x94), Unknown16C->Device + 1);
        func_001DC478(text, loadString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D9078__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9078()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0x75), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D90E0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D90E0()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(loadString(0x9E), loadString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, loadString(0x92), Unknown16C->Device + 1);
        func_001DC478(text, loadString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D91C0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D91C0()
{
    func_001DC478(loadString(0x82), loadString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D9230__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9230()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0xAA), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D9298__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9298()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(loadString(0x9E), loadString(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, loadString(0x95), Unknown16C->Device + 1);
        func_001DC478(text, loadString(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D9378__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9378()
{
    func_001DC478(loadString(0x9D), loadString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D93E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D93E8()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0xAD), Unknown16C->Device + 1, cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize));
    func_001DC478(text, loadString(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D9488__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9488()
{
    unsigned short text[0x100];
    func_0019A8A8(text, loadString(0xAD), Unknown16C->Device + 1, cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize));
    func_001DC478(text, loadString(0x86), loadString(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D9538__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9538(int index)
{
    Unknown48[index][0] = 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001D9548);

INCLUDE_ASM("main/memcard", func_001D9670__17cMCOverlayManageri);

INCLUDE_ASM("main/memcard", func_001D9840);

INCLUDE_ASM("main/memcard", func_001D98B8);

INCLUDE_ASM("main/memcard", func_001D98F0);

INCLUDE_ASM("main/memcard", func_001D9D78);

INCLUDE_ASM("main/memcard", func_001D9DC8);

INCLUDE_ASM("main/memcard", func_001DA170);

INCLUDE_ASM("main/memcard", func_001DA198);

INCLUDE_ASM("main/memcard", func_001DA2B8);

INCLUDE_ASM("main/memcard", func_001DA380);

INCLUDE_ASM("main/memcard", func_001DA598);

INCLUDE_ASM("main/memcard", func_001DA780);

INCLUDE_ASM("main/memcard", func_001DA7A8);

INCLUDE_ASM("main/memcard", func_001DA948);

INCLUDE_ASM("main/memcard", func_001DAA48);

INCLUDE_ASM("main/memcard", func_001DAAB0);

INCLUDE_ASM("main/memcard", func_001DAB60);

INCLUDE_ASM("main/memcard", func_001DAC10);

INCLUDE_ASM("main/memcard", func_001DACC0);

INCLUDE_ASM("main/memcard", func_001DAD88);

INCLUDE_ASM("main/memcard", func_001DAE38);

INCLUDE_ASM("main/memcard", func_001DAEE0);

INCLUDE_ASM("main/memcard", func_001DB018);

INCLUDE_ASM("main/memcard", func_001DB4D0);

INCLUDE_ASM("main/memcard", func_001DB538);

INCLUDE_ASM("main/memcard", func_001DB5E8);

INCLUDE_ASM("main/memcard", func_001DB610);

INCLUDE_ASM("main/memcard", func_001DB6B0);

INCLUDE_ASM("main/memcard", func_001DB760);

INCLUDE_ASM("main/memcard", func_001DB8C0);

INCLUDE_ASM("main/memcard", func_001DBC40);

INCLUDE_ASM("main/memcard", func_001DBCA8);

INCLUDE_ASM("main/memcard", func_001DBDD0);

INCLUDE_ASM("main/memcard", func_001DBDF8);

INCLUDE_ASM("main/memcard", func_001DBE60);

INCLUDE_ASM("main/memcard", func_001DBF10);

INCLUDE_ASM("main/memcard", func_001DBFC0);

INCLUDE_ASM("main/memcard", func_001DC0A8__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC0A8(char* data, int size)
{
    Unknown20 += size;
    Unknown16C->WriteData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", func_001DC0C8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC0C8()
{
    Unknown16C->SetWriteFailed();
    func_001D9670(0x12);
    func_001DC4A8();
}
#endif

INCLUDE_ASM("main/memcard", func_001DC110__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC110(char* data, int size)
{
    Unknown24 += size;
    Unknown16C->ReadData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", func_001DC130__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC130()
{
    Unknown16C->SetReadFailed();
    func_001D9670(0x20);
    func_001DC480();
}
#endif

INCLUDE_ASM("main/memcard", func_001DC178__17cMCOverlayManager);
// 99.2%: the marker word is built in another register
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC178()
{
    func_00152F20(&D_0027A598);
    tMemCardSettingsBlock* block = reinterpret_cast<tMemCardSettingsBlock*>(D_0027A598.Unknown0004);
    block->Checksum = 0;
    block->Magic = 0x12300003;
    block->Checksum = func_0023B924_(block, 0x1274);
    func_001DC0A8(reinterpret_cast<char*>(block), 0x1274);
}
#endif

INCLUDE_ASM("main/memcard", func_001DC1E0);

INCLUDE_ASM("main/memcard", func_001DC2C8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC2C8()
{
    Unknown30--;
    Unknown44 = Unknown12C[Unknown30];
}
#endif

INCLUDE_ASM("main/memcard", func_001DC2E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC2E8()
{
    ASSERT(Unknown30 < 15);
    Unknown12C[Unknown30++] = Unknown44;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC310__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC310()
{
    Unknown16C->CleanUp();
}
#endif

INCLUDE_ASM("main/memcard", func_001DC318__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC318(int size)
{
    ASSERT(Unknown16C != 0);
    Unknown16C->SaveDataSize = size;
    Unknown28 = size + 0x1FB88;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC338__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC338()
{
    Unknown16C->SetReadClose();
}
#endif

INCLUDE_ASM("main/memcard", func_001DC340__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC340(int mode)
{
    ASSERT(Unknown16C != 0);
    Unknown00 = mode;
    Unknown16C->func_00210ED8(mode);
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC378__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC378(int size)
{
    ASSERT(Unknown16C != 0);
    Unknown16C->SaveDataSize = size;
    Unknown28 = size + 0x1FB88;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC398__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC398()
{
    Unknown16C->SetWriteClose();
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3A0__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001DC3A0()
{
    return Unknown1C;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3A8__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::func_001DC3A8()
{
    return Unknown44 == 0x1F;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3B8__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::func_001DC3B8()
{
    return Unknown44 == 1;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3C8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC3C8()
{
    Unknown1C = 0;
    func_001D9670(3);
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3D8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC3D8()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3E0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC3E0()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC3E8()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC3F0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC3F0()
{
    func_001DC450();
}
#endif

INCLUDE_ASM("main/memcard", func_001DC418__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC418()
{
    func_001DC440();
}
#endif

INCLUDE_ASM("main/memcard", func_001DC440__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC440()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC448__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC448()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC450__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC450()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC458__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC458()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC460__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001DC460()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC468__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC468()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC470__17cMCOverlayManagerPCUs);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC470(const unsigned short* text)
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC478__17cMCOverlayManagerPCUsT1T1i);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC478(const unsigned short* text, const unsigned short* first,
                                      const unsigned short* second, int flag)
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC480__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC480()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC488__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001DC488()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC490__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001DC490()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC498__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC498()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC4A0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC4A0()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC4A8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC4A8()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC4B0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC4B0()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC4B8__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001DC4B8()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001DC4C0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DC4C0()
{
}
#endif

INCLUDE_ASM("main/memcard", func_001DC4C8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001DC4C8(void* block)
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
