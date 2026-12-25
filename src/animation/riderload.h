// The loading of the riders' parts and the making of their models (descriptive file name; animation/riderload).
#ifndef ANIMATION_RIDERLOAD_H
#define ANIMATION_RIDERLOAD_H

class cBoarder;
class cAsyncBigFile;
struct tUnknown1E8970Data;
struct tUnknown1EE3E8;
// A word of one-bit flags (descriptive names); nine are used.
struct tPartFlags {
    int F0 : 1;
    int F1 : 1;
    int F2 : 1;
    int F3 : 1;
    int F4 : 1;
    int F5 : 1;
    int F6 : 1;
    int F7 : 1;
    int F8 : 1;
    // Descriptive: a flag of the word by its number, as the loading functions test them.
    int isSet(int bit) const { return (*reinterpret_cast<const unsigned int*>(this) >> bit) & 1; }
    void func_001E93B8();
    void func_001E93D8();
    void func_001E93F0();
    void func_001E9428();
    void func_001E9448();
    void func_001E9480();
};
// The loader's first 0x10 bytes: its base, which the front end also makes on its own.
class tUnknown1E9478 {
public:
    tUnknown1E9478() {}
    virtual ~tUnknown1E9478() {}
    void func_001E9478();
    void func_001E94C8();
    void initRiderTextures(cBoarder* rider, int flag);
    tPartFlags Flags; // the vtable pointer follows it
};
// One of the eight slots (size 0x60; descriptive names).
struct tUnknown1E9538Slot {
    int State;
    cBoarder* Rider;
    int Kind;        // descriptive name
    tPartFlags Parts; // which parts; descriptive name
    int Ids[3];
    char* Handles[3];
    int MoreIds[7];
    char* MoreHandles[7];
};
// The loader (the AI manager's BoarderLoad). Size 0x310.
class tUnknown1E8970 : public tUnknown1E9478 {
public:
    void setFileManagers(cAsyncBigFile* mgr, cAsyncBigFile* moreMgr);
    void loadPartModel(int type, tUnknown1E8970Data* data, void* file, tUnknown1EE3E8* table, int* count);
    void createRiderModels(tUnknown1E9538Slot* slot);
    tUnknown1E8970();
    virtual ~tUnknown1E8970();
    void freeSlot(int index);
    int isSlotLoaded(int index);
    void finishLoad(int index);
    cAsyncBigFile* Mgr;
    cAsyncBigFile* MoreMgr;
    tUnknown1E9538Slot Slots[8];
};

extern "C" int queueRiderLoad(tUnknown1E8970* loader, cBoarder* rider, int kind, tPartFlags flags);
extern "C" void loadRiderNow(tUnknown1E8970* loader, cBoarder* rider, int kind, tPartFlags flags);

#endif /* ANIMATION_RIDERLOAD_H */
