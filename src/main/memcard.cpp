#include "common.h"
#include "main/memcard.h"
#include "string.h"
#include "bxassert.h"
#include "realmem.h"
#include "bx/appman.h"

#ifdef SKIP_ASM
#include "main/gametable.h"
#include "ui/overlaytextcolours.h"
// The text of a string id (the second argument is not set at these calls).
unsigned short* func_0019A998(int id); // the text of a string id
void func_0019A8A8(unsigned short* dest, const unsigned short* format, ...);
unsigned short* func_0019A830(unsigned short* dest, const char* src);
extern "C" int func_0025B630(char* dest, const char* format, ...); // sprintf
extern "C" int func_0023B924(const void* data, int size); // a checksum of the block
class cUnknownTextTable;
const unsigned short* func_00234E80(cUnknownTextTable* table, int id); // the text of a string id
unsigned short* func_0019A7F8(unsigned short* dest, const unsigned short* src); // copies a 16-bit string
extern "C" char* libc__strcpy_newlib_(char* dest, const char* src);
// What the save holds: its last two words mark and check it.
struct tMemCardSettingsBlock {
    char Unknown0000[0x126C];
    int Checksum;
    int Magic;
};
extern tAIUnknownTable D_0027A598;
extern tAIUnknownRoster D_0027B810;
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
    Unknown40 = 0.01667f;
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
        libc__strcpy_newlib_(name, D_0027E140[D_0027B810.Track].Unknown08);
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
    func_0019A8A8(text, func_0019A998(0xA5), Unknown16C->Device + 1);
    func_001DC470(text);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8908__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8908()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0xA5), Unknown16C->Device + 1);
    func_001DC470(text);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8960__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8960()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x7F), Unknown0E8);
    func_001DC478(text, func_0019A998(0x77), func_0019A998(0x78), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D89E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D89E8()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x81), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D8A50__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8A50()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x81), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D8AB8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8AB8()
{
    func_001DC478(func_0019A998(0x83), func_0019A998(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8B28__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8B28()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(func_0019A998(0x9E), func_0019A998(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, func_0019A998(0x93), Unknown16C->Device + 1);
        func_001DC478(text, func_0019A998(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D8C08__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8C08()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x80), Unknown0E8);
    func_001DC478(text, func_0019A998(0x77), func_0019A998(0x78), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8C90__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8C90()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x85), Unknown16C->Device + 1);
    func_001DC478(text, func_0019A998(0x86), func_0019A998(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8D20__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8D20()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x9A), Unknown16C->Device + 1);
    func_001DC478(text, func_0019A998(0x86), func_0019A998(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8DB0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8DB0()
{
    if (Unknown16C->Device != 0) {
        func_001DC470(func_0019A998(0x90));
    } else {
        func_001DC470(func_0019A998(0x8F));
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D8E40__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8E40()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x8E), Unknown16C->Device + 1);
    func_001DC470(text);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8E98__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8E98()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x89), Unknown16C->Device + 1);
    func_001DC478(text, func_0019A998(0x77), func_0019A998(0x79), 0);
}
#endif

INCLUDE_ASM("main/memcard", func_001D8F28__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8F28()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x8A), Unknown16C->Device + 1);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D8F98__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D8F98()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(func_0019A998(0x9E), func_0019A998(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, func_0019A998(0x94), Unknown16C->Device + 1);
        func_001DC478(text, func_0019A998(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D9078__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9078()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0x75), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D90E0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D90E0()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(func_0019A998(0x9E), func_0019A998(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, func_0019A998(0x92), Unknown16C->Device + 1);
        func_001DC478(text, func_0019A998(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D91C0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D91C0()
{
    func_001DC478(func_0019A998(0x82), func_0019A998(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D9230__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9230()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0xAA), Unknown0E8);
    func_001DC470(text);
    func_001DC458();
}
#endif

INCLUDE_ASM("main/memcard", func_001D9298__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9298()
{
    if (Unknown16C->GetResult(Unknown16C->Device) == -10) {
        func_001DC478(func_0019A998(0x9E), func_0019A998(0x9B), 0, 1);
    } else {
        unsigned short text[0x100];
        func_0019A8A8(text, func_0019A998(0x95), Unknown16C->Device + 1);
        func_001DC478(text, func_0019A998(0x9B), 0, 1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D9378__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9378()
{
    func_001DC478(func_0019A998(0x9D), func_0019A998(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D93E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D93E8()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0xAD), Unknown16C->Device + 1, cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize));
    func_001DC478(text, func_0019A998(0x9B), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D9488__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9488()
{
    unsigned short text[0x100];
    func_0019A8A8(text, func_0019A998(0xAD), Unknown16C->Device + 1, cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize));
    func_001DC478(text, func_0019A998(0x86), func_0019A998(0x79), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D9538__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9538(int index)
{
    Unknown48[index][0] = 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001D9548__17cMCOverlayManageriPUs);
// 95.6%: the last two calls are laid out slightly differently
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9548(int slot, unsigned short* title)
{
    if (static_cast<unsigned int>(Unknown44 - 2) < 2 || Unknown44 == 7) {
        func_0019A830(title, "");
    } else if (!Unknown16C->IsAvailable(Unknown16C->Device) || Unknown16C->IsInvalid(Unknown16C->Device)) {
        func_0019A830(title, "");
    } else if (Unknown04 != 0) {
        Unknown16C->GetTitleString(slot, title);
    } else {
        if (Unknown16C->IsFileSlotDisabled(slot)) {
            func_0019A7F8(title, func_00234E80(static_cast<cUnknownTextTable*>(D_002852F8.Unknown50), 0x7E));
        } else {
            Unknown16C->GetTitleString(slot, title);
        }
        ASSERT(Unknown16C != 0);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D9670__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9670(int state)
{
    switch (state) {
    case 1:
        Unknown16C->CleanUp();
        break;
    case 3:
        Unknown2C = 0;
        Unknown16C->CheckDevice();
        break;
    case 21:
        // func_001DC2E8, in line.
        ASSERT(Unknown30 < 15);
        Unknown12C[Unknown30++] = Unknown44;
        break;
    case 2:
    case 6:
        Unknown2C = 0;
        Unknown34 = 30;
        break;
    case 7:
        Unknown2C = 0;
        Unknown08 = 0;
        Unknown34 = 30;
        Unknown16C->GetDir();
        break;
    case 12:
        Unknown16C->Format();
        break;
    case 14:
        func_001D87E8(Unknown2C);
        Unknown38 = 0.0f;
        Unknown20 = 0x1FB88;
        Unknown16C->Unknown28 = 0;
        Unknown16C->Unknown2C = 0;
        Unknown16C->CreateFileSlot(Unknown2C);
        break;
    case 15:
        func_001DC4C0();
        break;
    case 27:
        Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
        Unknown16C->Unknown30 = 0;
        Unknown24 = 0x1FB88;
        Unknown38 = 0.0f;
        func_001DC4A0();
        Unknown16C->StartFileSlotRead(Unknown2C);
        break;
    case 28:
        func_001DC498();
        break;
    case 22:
        Unknown34 = 30;
        break;
    case 23:
        Unknown16C->DeleteFileSlot(Unknown2C);
        break;
    case 17:
        Unknown16C->func_00213018(Unknown2C);
        Unknown1C = 1;
        break;
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 16:
    case 18:
    case 19:
    case 20:
    case 24:
    case 25:
    case 26:
    case 29:
    case 30:
    case 31:
        break;
    }
    Unknown44 = state;
}
#endif

INCLUDE_ASM("main/memcard", func_001D9840__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9840()
{
    ASSERT(Unknown16C == 0);
    Unknown16C = new ("MemCard", 0) cPS2MemCard;
    Unknown40 = 0.01667f;
    Unknown3C = 0;
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001D98B8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D98B8()
{
    delete Unknown16C;
    Unknown16C = 0;
}
#endif

INCLUDE_ASM("main/memcard", func_001D98F0__17cMCOverlayManager);
#ifdef SKIP_ASM
// 90.7%: 24 bytes shorter; the early case's place and some registers differ (checked against the assembly)
// The dialogue's update: fades its text in and out, follows the card (and the chosen slot), then runs the state and
// shows it.
void cMCOverlayManager::func_001D98F0()
{
    if (Unknown44 == 1) {
        func_001DC3E8();
        func_001DC3E0();
        return;
    }
    Unknown3C += Unknown40;
    float limit;
    bool past;
    if (Unknown40 < 0.0f) {
        limit = 0.2f;
        past = Unknown3C < limit;
    } else {
        limit = 1.0f;
        past = limit < Unknown3C;
    }
    if (past) {
        Unknown3C = limit;
        Unknown40 = -Unknown40;
    }
    Unknown0C = 0;
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown18 = 0;
    if (Unknown16C->IsBusy() || (Unknown44 != 0x12 && Unknown44 != 0x20 && Unknown44 != 0x19)) {
        Unknown16C->Update();
        if (Unknown44 == 8 || Unknown44 == 0x1A) {
            Unknown18 = 1;
            int usable = 0;
            if (Unknown16C->IsAvailable(Unknown16C->Device) && !Unknown16C->IsFileSlotBroken(Unknown2C)) {
                if (!Unknown16C->IsFileSlotDisabled(Unknown2C)) {
                    usable = 1;
                }
            }
            Unknown0C = usable;
            int filled = 0;
            if (Unknown16C->IsFormatted(Unknown16C->Device) && Unknown16C->HasFileName(Unknown2C)
                && !Unknown16C->IsFileSlotBroken(Unknown2C)) {
                filled = static_cast<int>(Unknown16C->IsFileSlotDisabled(Unknown2C)) == 0;
            }
            Unknown10 = filled;
            if (Unknown44 == 0x1A) {
                Unknown14 = 0;
            } else {
                Unknown14 = Unknown16C->HasFileName(Unknown2C);
            }
        }
        if (Unknown16C->CardChanged(Unknown16C->Device)) {
            Unknown16C->ClearCardChanged();
            Unknown08 = 1;
        }
    }
    switch (Unknown44) {
    case 2:
        func_001DA170();
        break;
    case 3:
        func_001DA198();
        break;
    case 4:
        func_001DA2B8();
        break;
    case 5:
        func_001DA598();
        break;
    case 6:
        func_001DA780();
        break;
    case 7:
        func_001DA7A8();
        break;
    case 11:
        func_001DA948();
        break;
    case 12:
        func_001DAA48();
        break;
    case 13:
        func_001DAAB0();
        break;
    case 17:
        func_001DAD88();
        break;
    case 18:
        func_001DAB60();
        break;
    case 19:
        func_001DAC10();
        break;
    case 20:
        func_001DACC0();
        break;
    case 14:
        func_001DAE38();
        break;
    case 15:
        func_001DAEE0();
        break;
    case 8:
        func_001DB018();
        break;
    case 16:
        func_001DB4D0();
        break;
    case 30:
        func_001DB5E8();
        break;
    case 31:
        func_001DB610();
        break;
    case 32:
        func_001DB538();
        break;
    case 27:
        func_001DB6B0();
        break;
    case 28:
        func_001DB760();
        break;
    case 26:
        func_001DB8C0();
        break;
    case 29:
        func_001DBC40();
        break;
    case 21:
        func_001DBCA8();
        break;
    case 22:
        func_001DBDD0();
        break;
    case 23:
        func_001DBDF8();
        break;
    case 24:
        func_001DBF10();
        break;
    case 25:
        func_001DBE60();
        break;
    case 10:
        func_001DBFC0();
        break;
    }
    switch (Unknown44) {
    case 0:
        break;
    case 1:
    case 8:
    case 9:
    case 16:
    case 26:
    case 29:
        func_001DC3E8();
        func_001DC3E0();
        break;
    case 6:
    case 12:
    case 15:
    case 22:
    case 23:
    case 28:
        func_001DC3E0();
        break;
    case 2:
    case 3:
    case 7:
        func_001DC3E0();
    case 4:
    case 5:
    case 10:
    case 11:
    case 13:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 24:
    case 25:
    case 31:
    case 32:
        func_001DC3E8();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D9D78__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D9D78()
{
    if (Unknown04 != 0) {
        func_001DC468();
    } else {
        func_001DC3D8();
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D9DC8__17cMCOverlayManager);
#ifdef SKIP_ASM
// Does what the state asks for (read from the jump table).
void cMCOverlayManager::func_001D9DC8()
{
    switch (Unknown44) {
    case 2:
        func_001D9D78();
        func_001D8908();
        break;
    case 3:
        func_001D9D78();
        break;
    case 8:
        func_001DC468();
        break;
    case 26:
        func_001DC3D8();
        break;
    case 4:
        func_001D9D78();
        func_001D8C90();
        break;
    case 5:
        func_001D9D78();
        func_001D8D20();
        break;
    case 6:
        func_001D9D78();
        func_001D8DB0();
        break;
    case 11:
        func_001DC468();
        func_001D8E98();
        break;
    case 12:
        func_001DC468();
        func_001D8F28();
        break;
    case 13:
        func_001DC468();
        func_001D8F98();
        break;
    case 18:
        func_001DC468();
        func_001D90E0();
        break;
    case 19:
        func_001DC468();
        func_001D93E8();
        break;
    case 20:
        func_001DC468();
        func_001D9488();
        break;
    case 14:
    case 15:
    case 16:
        func_001DC468();
        func_001D9078();
        break;
    case 17:
        func_001DC468();
        func_001D91C0();
        break;
    case 32:
        Unknown34 = 0;
        func_001DC3D8();
        func_001D9298();
        break;
    case 27:
    case 28:
    case 29:
        Unknown34 = 0x78;
        func_001DC3D8();
        func_001D9230();
        break;
    case 30:
        func_001DC3D8();
        func_001D9230();
        break;
    case 31:
        Unknown34 = 0;
        func_001DC3D8();
        func_001D9378();
        break;
    case 7:
        func_001D9D78();
        func_001D8E40();
        break;
    case 10:
        func_001DC468();
        func_001D8C08();
        break;
    case 21:
        func_001D9D78();
        func_001D8960();
        break;
    case 22:
        func_001D9D78();
        func_001D89E8();
        break;
    case 23:
        func_001D9D78();
        func_001D8A50();
        break;
    case 24:
        func_001D9D78();
        func_001D8AB8();
        break;
    case 25:
        func_001D9D78();
        func_001D8B28();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA170__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DA170()
{
    if (Unknown34-- <= 0) {
        func_001D9670(0x3);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA198__17cMCOverlayManager);
#ifdef SKIP_ASM
// Picks the screen once the cards have been looked at.
void cMCOverlayManager::func_001DA198()
{
    if (!Unknown16C->IsBusy()) {
        if (!Unknown16C->func_00212088()) {
            if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                func_001D9670(5);
            } else {
                func_001D9670(4);
            }
        } else {
            if (Unknown16C->Unknown58 && !Unknown16C->IsAvailable(Unknown16C->Device)) {
                Unknown16C->func_00210F40(Unknown16C->Device == 0);
            }
            if (Unknown04) {
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    func_001D9670(7);
                } else {
                    func_001D9670(8);
                }
            } else if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                func_001D9670(7);
            } else {
                func_001D9670(0x1A);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA2B8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DA2B8()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x20) {
            func_001DC448();
            func_001D9670(1);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(2);
        } else {
            func_001DA380(1);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA380__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DA380(int choice)
{
    if (!Unknown16C->IsAvailable(Unknown16C->Device)) {
        if (Unknown16C->Unknown58) {
            if (Unknown16C->IsAvailable(Unknown16C->Device == 0)) {
                Unknown16C->func_00210F40(Unknown16C->Device == 0);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    func_001D9670(7);
                } else if (Unknown04) {
                    func_001D9670(8);
                } else {
                    func_001D9670(0x1A);
                }
            } else if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                func_001D9670(5);
            } else if (Unknown16C->IsInvalid(Unknown16C->Device == 0)) {
                Unknown16C->func_00210F40(Unknown16C->Device == 0);
                func_001D9670(5);
            } else if (Unknown44 != 4) {
                func_001D9670(4);
            }
        } else if (Unknown16C->IsInvalid(Unknown16C->Device)) {
            func_001D9670(5);
        } else if (Unknown44 != 4) {
            func_001D9670(4);
        }
    } else if (Unknown16C->IsFormatted(Unknown16C->Device)) {
        if (choice) {
            func_001D9670(7);
        }
    } else if (Unknown04) {
        func_001D9670(8);
    } else {
        func_001D9670(0x1A);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA598__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DA598()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x20) {
            func_001DC448();
            func_001D9670(1);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(2);
        } else if (!Unknown16C->IsAvailable(Unknown16C->Device)) {
            if (Unknown16C->Unknown58) {
                if (Unknown16C->IsAvailable(Unknown16C->Device == 0)) {
                    Unknown16C->func_00210F40(Unknown16C->Device == 0);
                    if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                        func_001D9670(7);
                    } else if (Unknown04) {
                        func_001D9670(8);
                    } else {
                        func_001D9670(0x1A);
                    }
                } else if (!Unknown16C->IsInvalid(Unknown16C->Device)) {
                    func_001D9670(4);
                }
            } else if (!Unknown16C->IsInvalid(Unknown16C->Device)) {
                func_001D9670(4);
            }
        } else if (Unknown16C->IsFormatted(Unknown16C->Device)) {
            func_001D9670(7);
        } else if (Unknown04) {
            func_001D9670(8);
        } else {
            func_001D9670(0x1A);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA780__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DA780()
{
    if (Unknown34-- <= 0) {
        func_001D9670(0x2);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA7A8__17cMCOverlayManager);
#ifdef SKIP_ASM
// Once the countdown is over, picks the screen for the card in the slot.
void cMCOverlayManager::func_001DA7A8()
{
    if (Unknown34-- <= 0 && !Unknown16C->IsBusy()) {
        if (Unknown08) {
            func_001D9670(7);
            return;
        }
        if (Unknown04) {
            if (Unknown16C->IsAvailable(Unknown16C->Device)) {
                if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                    func_001D9670(4);
                    return;
                }
                if (!Unknown16C->GetNumFiles()
                    && cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize)
                           > Unknown16C->GetFreeSpace(Unknown16C->Device)) {
                    func_001D9670(0x14);
                    return;
                }
            } else {
                func_001D9670(4);
                return;
            }
            func_001D9670(8);
        } else {
            if (Unknown16C->IsAvailable(Unknown16C->Device)) {
                if (Unknown16C->IsInvalid(Unknown16C->Device)) {
                    func_001D9670(4);
                    return;
                }
            } else {
                func_001D9670(4);
                return;
            }
            func_001D9670(0x1A);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DA948__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DA948()
{
    if (Unknown16C->GetResult(Unknown16C->Device) != 0 && Unknown16C->GetResult(Unknown16C->Device) != -2) {
        func_001DC460();
        func_001D9670(0xD);
    } else if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x800) {
            func_001DC448();
            func_001D9670(8);
        } else if (buttons & 0x20) {
            func_001DC450();
            func_001D9670(0xC);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DAA48__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DAA48()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            func_001D9670(0xD);
        } else {
            func_001D9670(0xE);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DAAB0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DAAB0()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x80) {
            func_001DC450();
            func_001D9670(8);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(8);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DAB60__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DAB60()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x80) {
            func_001DC450();
            func_001D9670(7);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DAC10__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DAC10()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x80) {
            func_001DC450();
            func_001D9670(8);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(8);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DACC0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DACC0()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(2);
        } else if (buttons & 0x20) {
            func_001DC448();
            func_001D9670(1);
        } else {
            func_001DA380(0);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DAD88__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DAD88()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x80) {
            func_001DC450();
            func_001D9670(1);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(1);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DAE38__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DAE38()
{
    Unknown38 = static_cast<float>(Unknown16C->Unknown28) / static_cast<float>(Unknown28);
    if (Unknown16C->IsWriteWaiting() == true) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            func_001D9670(0x12);
        } else {
            func_001D9670(0xF);
        }
    } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        func_001D9670(0x12);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DAEE0__17cMCOverlayManager);
// 92%: retail tail-jumps to func_001DC0C8 where this calls it
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DAEE0()
{
    Unknown38 = static_cast<float>(Unknown16C->Unknown28) / static_cast<float>(Unknown28);
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        func_001D9670(0x12);
        func_001DC4A8();
    } else {
        bool waiting = Unknown16C->IsWriteWaiting();
        if (waiting == true) {
            if (Unknown20 < Unknown28) {
                if (!func_001DC4B8(Unknown28 - Unknown20)) {
                    func_001DC0C8();
                }
            } else {
                func_001DC398();
                func_001DC4B0();
                func_001D9670(0x10);
            }
        } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            waiting = false;
            func_001DC4A8();
            func_001D9670(0x12);
        }
        ASSERT(waiting);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB018__17cMCOverlayManager);
#ifdef SKIP_ASM
// The slot screen's update: follows the card's state, then the buttons (save, load, the card and the slot chosen).
void cMCOverlayManager::func_001DB018()
{
    if (Unknown16C->IsBusy()) {
        return;
    }
    int buttons = func_001DC460();
    if (!Unknown16C->func_00212088()) {
        func_001D9670(2);
        return;
    }
    if (Unknown16C->Unknown58 != 0 && !Unknown16C->IsAvailable(Unknown16C->Device)) {
        Unknown16C->func_00210F40(Unknown16C->Device < 1u);
        func_001D9670(6);
        return;
    }
    if (Unknown16C->IsInvalid(Unknown16C->Device)) {
        func_001D9670(5);
        return;
    }
    if (Unknown08 && Unknown16C->IsFormatted(Unknown16C->Device)) {
        func_001D9670(7);
        return;
    }
    if (!Unknown16C->GetNumFiles() && Unknown16C->IsFormatted(Unknown16C->Device)) {
        int size = cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize);
        if (Unknown16C->GetFreeSpace(Unknown16C->Device) < size) {
            func_001D9670(0x14);
            return;
        }
    }
    if (buttons & 0x20) {
        func_001DC448();
        func_001D9670(1);
    } else if (buttons & 0x800) {
        if (!Unknown16C->func_00211E80(Unknown16C->Device) && Unknown0C) {
            func_001DC450();
            if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                if (!Unknown16C->HasFileName(Unknown2C)) {
                    int size = cPS2MemCard::SpaceRequired(Unknown16C->SaveDataSize);
                    if (Unknown16C->GetFreeSpace(Unknown16C->Device) < size) {
                        func_001D9670(0x13);
                        return;
                    }
                }
                if (Unknown16C->HasFileName(Unknown2C)) {
                    Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
                    func_001D9670(0xA);
                } else {
                    func_001D9670(0xE);
                }
            } else {
                func_001D9670(0xB);
            }
        }
    } else if (buttons & 0x40) {
        if (!Unknown16C->func_00211E80(Unknown16C->Device) && Unknown14) {
            func_001DC450();
            Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
            func_001D9670(0x15);
        }
    } else if (buttons & 0x100008) {
        func_001DC418();
        if (Unknown16C->Device > 0) {
            int device = Unknown16C->Device - 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->func_00210F40(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    func_001D9670(7);
                }
            }
        }
    } else if (buttons & 0x80004) {
        func_001DC418();
        if (Unknown16C->Device <= 0) {
            int device = Unknown16C->Device + 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->func_00210F40(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    func_001D9670(7);
                }
            }
        }
    } else if (buttons & 0x20001) {
        if (Unknown2C > 0) {
            func_001DC440();
            Unknown2C--;
        } else {
            func_001DC3F0();
        }
    } else if (buttons & 0x40002) {
        if (Unknown2C < Unknown16C->MaxFiles - 1) {
            func_001DC440();
            Unknown2C++;
        } else {
            func_001DC3F0();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB4D0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DB4D0()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            func_001D9670(0x12);
        } else {
            func_001D9670(0x11);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB538__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DB538()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x80) {
            func_001DC450();
            func_001D9670(7);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB5E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DB5E8()
{
    if (Unknown34-- <= 0) {
        func_001D9670(0x1F);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB610__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DB610()
{
    int buttons = func_001DC460();
    if (buttons & 0x80) {
        func_001DC450();
        func_001D9670(1);
    } else if (buttons & 0x800) {
        func_001DC450();
        func_001D9670(1);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB6B0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DB6B0()
{
    if (Unknown16C->IsReadWaiting() == true) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            func_001D9670(0x20);
            func_001DC480();
        } else {
            func_001D9670(0x1C);
        }
    } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        func_001D9670(0x20);
        func_001DC480();
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB760__17cMCOverlayManager);
// 86%: retail tail-jumps to func_001DC130 twice where this calls it
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DB760()
{
    Unknown38 = static_cast<float>(Unknown16C->GetDataSize()) / static_cast<float>(Unknown28);
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        func_001D9670(0x20);
        func_001DC480();
    } else {
        bool waiting = Unknown16C->IsReadWaiting();
        if (waiting == true) {
            if (Unknown24 < Unknown28) {
                if (!func_001DC490(Unknown28 - Unknown24)) {
                    func_001DC130();
                }
            } else if (!func_001DC488()) {
                func_001DC130();
            } else {
                func_001DC338();
                func_001D9670(0x1D);
            }
        } else if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            waiting = false;
            func_001DC480();
            func_001D9670(0x20);
        }
        ASSERT(waiting);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DB8C0__17cMCOverlayManager);
#ifdef SKIP_ASM
// The load screen's update: as the slot screen's, without the free space checks.
void cMCOverlayManager::func_001DB8C0()
{
    if (Unknown16C->IsBusy()) {
        return;
    }
    int buttons = func_001DC460();
    if (!Unknown16C->func_00212088()) {
        func_001D9670(2);
        return;
    }
    if (Unknown16C->Unknown58 != 0 && !Unknown16C->IsAvailable(Unknown16C->Device)) {
        Unknown16C->func_00210F40(Unknown16C->Device < 1u);
        func_001D9670(6);
        return;
    }
    if (Unknown16C->IsInvalid(Unknown16C->Device)) {
        func_001D9670(5);
        return;
    }
    if (Unknown08 && Unknown16C->IsFormatted(Unknown16C->Device)) {
        func_001D9670(7);
        return;
    }
    if (buttons & 0x20) {
        func_001DC448();
        func_001D9670(1);
    } else if (buttons & 0x800) {
        if (!Unknown16C->func_00211E80(Unknown16C->Device) && Unknown10) {
            func_001DC450();
            if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                func_001D9670(0x1B);
            }
        }
    } else if (buttons & 0x40) {
        if (!Unknown16C->func_00211E80(Unknown16C->Device) && Unknown14) {
            func_001DC450();
            Unknown16C->GetTitleString(Unknown2C, Unknown0E8);
            func_001D9670(0x15);
        }
    } else if (buttons & 0x100008) {
        func_001DC418();
        if (Unknown16C->Device > 0) {
            int device = Unknown16C->Device - 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->func_00210F40(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    func_001D9670(7);
                }
            }
        }
    } else if (buttons & 0x80004) {
        func_001DC418();
        if (Unknown16C->Device <= 0) {
            int device = Unknown16C->Device + 1;
            if (Unknown16C->IsAvailable(device)) {
                Unknown16C->func_00210F40(device);
                if (Unknown16C->IsFormatted(Unknown16C->Device)) {
                    func_001D9670(7);
                }
            }
        }
    } else if (buttons & 0x20001) {
        if (Unknown2C > 0) {
            func_001DC440();
            Unknown2C--;
        } else {
            func_001DC3F0();
        }
    } else if (buttons & 0x40002) {
        if (Unknown2C < Unknown16C->MaxFiles - 1) {
            func_001DC440();
            Unknown2C++;
        } else {
            func_001DC3F0();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DBC40__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DBC40()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            func_001D9670(0x20);
        } else {
            func_001D9670(0x1E);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DBCA8__17cMCOverlayManager);
// 97%: in the first pop retail stores the new depth one instruction later
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DBCA8()
{
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        func_001DC460();
        ASSERT(Unknown30 > 0);
        Unknown44 = Unknown12C[--Unknown30];
        func_001D9670(0x19);
    } else if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x20) {
            func_001DC448();
            ASSERT(Unknown30 > 0);
            Unknown44 = Unknown12C[--Unknown30];
        } else if (buttons & 0x800) {
            func_001DC450();
            ASSERT(Unknown30 > 0);
            Unknown44 = Unknown12C[--Unknown30];
            func_001D9670(0x16);
        }
        ASSERT(0);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DBDD0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DBDD0()
{
    if (Unknown34-- <= 0) {
        func_001D9670(0x17);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DBDF8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DBDF8()
{
    if (!Unknown16C->IsBusy()) {
        if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
            func_001D9670(0x19);
        } else {
            func_001D9670(0x18);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DBE60__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DBE60()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x80) {
            func_001DC450();
            func_001D9670(7);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DBF10__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DBF10()
{
    if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x80) {
            func_001DC450();
            func_001D9670(7);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(7);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001DBFC0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001DBFC0()
{
    if (Unknown16C->GetResult(Unknown16C->Device) != 0) {
        func_001DC460();
        func_001D9670(0x12);
    } else if (!Unknown16C->IsBusy()) {
        int buttons = func_001DC460();
        if (buttons & 0x20) {
            func_001DC448();
            func_001D9670(8);
        } else if (buttons & 0x800) {
            func_001DC450();
            func_001D9670(0xE);
        }
        ASSERT(0);
    }
}
#endif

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
    D_0027A598.func_00152F20();
    tMemCardSettingsBlock* block = reinterpret_cast<tMemCardSettingsBlock*>(&D_0027A598.Unknown0004);
    block->Checksum = 0;
    block->Magic = 0x12300003;
    block->Checksum = func_0023B924(block, 0x1274);
    func_001DC0A8(reinterpret_cast<char*>(block), 0x1274);
}
#endif

INCLUDE_ASM("main/memcard", _GLOBAL_$I$__17cMCOverlayManager);
// Not decompiled: a static initialiser of the overlay colours.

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

INCLUDE_ASM("main/memcard", func_001DC490__17cMCOverlayManageri);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001DC490(int remaining)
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

INCLUDE_ASM("main/memcard", func_001DC4B8__17cMCOverlayManageri);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001DC4B8(int remaining)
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
