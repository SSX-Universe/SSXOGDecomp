// The memory card overlay manager (SSX Tricky's cMCOverlayManager, src/main/memcard.cpp there, is the same class one
// year on). This game's layout and virtual functions are written from its assembly; the class name is Tricky's.
#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

#include "common.h"
#include "util/bxps2memcard.h"

// Size 0x174. The virtual functions are declared in the order of the retail vtable (0x002B7A00); their names are
// this game's addresses.
class cMCOverlayManager {
public:
    cMCOverlayManager();

    void func_001D87A8(int mode);
    void func_001D87E8(int slot);
    void func_001D88B0();
    void func_001D8908();
    void func_001D8960();
    void func_001D89E8();
    void func_001D8A50();
    void func_001D8AB8();
    void func_001D8B28();
    void func_001D8C08();
    void func_001D8C90();
    void func_001D8D20();
    void func_001D8DB0();
    void func_001D8E40();
    void func_001D8E98();
    void func_001D8F28();
    void func_001D8F98();
    void func_001D90E0();
    void func_001D91C0();
    void func_001D9298();
    void func_001D9378();
    void func_001D93E8();
    void func_001D9488();
    void func_001D9538(int index);
    void func_001D9548(int slot, unsigned short* title); // the text of a save slot
    void func_001D9840();
    void func_001D98B8();
    void func_001D9D78();
    void func_001D9DC8(); // does what the current state asks for
    void func_001DA170();
    void func_001DA780();
    void func_001DAA48();
    void func_001DAAB0();
    void func_001DAE38();
    void func_001DB4D0();
    void func_001DA198();
    void func_001DA598();
    void func_001DA7A8();
    void func_001DA2B8();
    void func_001DA380(int choice);
    void func_001DA948();
    void func_001DAB60();
    void func_001DAC10();
    void func_001DACC0();
    void func_001DAD88();
    void func_001DAEE0();
    void func_001D98F0(); // the update
    void func_001DB018();
    void func_001DB8C0();
    void func_001DB538();
    void func_001DB6B0();
    void func_001DB760();
    void func_001DBCA8();
    void func_001DBE60();
    void func_001DBF10();
    void func_001DBFC0();
    void func_001DB5E8();
    void func_001DBC40();
    void func_001DBDD0();
    void func_001DBDF8();
    void func_001D9670(int state);
    void func_001DC0A8(char* data, int size);
    void func_001DC0C8();
    void func_001DC110(char* data, int size);
    void func_001DC130();
    void func_001DC178();
    void func_001DC2C8();
    void func_001DC2E8();
    void func_001DC310();
    void func_001DC318(int size);
    void func_001DC338();
    void func_001DC340(int mode);
    void func_001DC378(int size);
    void func_001DC398();
    int func_001DC3A0();
    bool func_001DC3A8();
    bool func_001DC3B8();
    void func_001DC3C8();

    virtual ~cMCOverlayManager();
    virtual void func_001DC4C0();
    virtual int callbackWriteUpdate(int remaining); // writes the next part
    virtual void callbackWriteEnd();
    virtual void func_001DC4A8(); // the write failed
    virtual void func_001DC4A0();
    virtual void func_001DC498();
    virtual int func_001DC490(int remaining); // reads the next part
    virtual int func_001DC488();
    virtual void func_001DC480(); // the read failed
    // Shows a question with up to two answers.
    virtual void func_001DC478(const unsigned short* text, const unsigned short* first, const unsigned short* second,
                               int flag);
    virtual void func_001DC470(const unsigned short* text); // shows a message
    virtual void func_001DC468();
    virtual void func_001D9078();
    virtual int func_001DC460();
    virtual void func_001DC458();
    virtual void func_001DC450();
    virtual void func_001DC448();
    virtual void func_001DC440();
    virtual void func_001DC418();
    virtual void func_001DC3F0();
    virtual void func_001DC3E8();
    virtual void func_001DC3E0();
    virtual void func_001DC3D8();
    virtual void func_001D9230();
    virtual void func_001DB610();

    /* 0x000 */ int Unknown00; // the card's use: func_00210ED8's argument
    /* 0x004 */ int Unknown04;
    /* 0x008 */ int Unknown08;
    /* 0x00C */ int Unknown0C;
    /* 0x010 */ int mCanSaveTo;
    /* 0x014 */ int mCanLoadFrom;
    /* 0x018 */ int mCanDelete;
    /* 0x01C */ int mCanCancel;
    /* 0x020 */ int Unknown20; // bytes written
    /* 0x024 */ int Unknown24; // bytes read
    /* 0x028 */ int Unknown28;
    /* 0x02C */ int Unknown2C;
    /* 0x030 */ int Unknown30; // the depth of the state stack
    /* 0x034 */ int Unknown34;
    /* 0x038 */ float Unknown38; // the transfer's progress
    /* 0x03C */ float Unknown3C; // the alpha its text is drawn with
    /* 0x040 */ float Unknown40;
    /* 0x044 */ int Unknown44; // the state
    /* 0x048 */ char Unknown48[4][0x20];
    /* 0x0C8 */ char Unknown0C8[0x20];
    /* 0x0E8 */ unsigned short Unknown0E8[0x21]; // the save's title
    /* 0x12A */ char Unknown12A[2];
    /* 0x12C */ int Unknown12C[0x10]; // the state stack
    /* 0x16C */ cPS2MemCard* Unknown16C;
};

#endif /* MAIN_MEMCARD_H */
