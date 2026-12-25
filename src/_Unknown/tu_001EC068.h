// Descriptive file name (the real one isn't known).
#ifndef UNKNOWN_TU_001EC068_H
#define UNKNOWN_TU_001EC068_H

#include "math/matrix.h"
#include "math/vector.h"

// The base of the classes here: its vtable pointer follows one word (D_002BBEC8 is its vtable).
struct tUnknown1EF740 {
    tUnknown1EF740() { Unknown00 = 0; }
    virtual ~tUnknown1EF740();
    int Unknown00;
};

// One of the two clip lists of a skeleton (vtable D_002BBD98, size 0x1D4). Only what the rider model's
// constructor needs: 22 entries with an empty constructor, their place and size not known.
struct tUnknownListEntry {
    tUnknownListEntry() {}
    int Unknown0;
};
struct tUnknown1EAAF0 {
    tUnknown1EAAF0(); // in line; ai/boarder defines it
    virtual void func_001EAE18();
    void func_001EADD0();
    tUnknownListEntry Entries[22];
    char Unknown58[0x1D0 - 22 * 4];
};
// A skeleton's animation (descriptive name; 0x3A8 bytes), and what is posed with it (0x250 bytes).
struct tRiderModelSkeleton {
    tRiderModelSkeleton(); // in line; ai/boarder defines it
    tUnknown1EAAF0 First;
    tUnknown1EAAF0 Second;
};
struct tRiderModelScale {
    void set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
    float x, y, z;
};
struct tRiderModelPose {
    tRiderModelPose(); // in line; ai/boarder defines it
    tUnknownListEntry Entries[22];
    char Unknown058[0x23C - 22 * 4];
    int Unknown23C;
    tRiderModelScale Unknown240;
    tRiderModelSkeleton* Unknown24C;
};

struct tUnknown1EF560Owner;
struct tUnknown1EE3E8Vector;

// The rider's model object (at 0x6CC of the rider; vtable D_002BBE18, pool number in Unknown00).
struct tUnknown1EE3E8 : tUnknown1EF740 {
    tUnknown1EE3E8(); // in line in the rider's constructor; ai/boarder defines it
    virtual ~tUnknown1EE3E8();
    void func_001EE430();
    void func_001EE5C8(int count);
    t4Vector func_001EF058(int item, int index, const t4Matrix* matrices);
    void func_001EEE40(const float* scale);
    void func_001EED60(int flag);
    tUnknown1EF560Owner* func_001EE6A0(int index);
    void func_001EE738(void* dest, int unused, int index);
    void func_001EE750(int index, int slot);
    void func_001EE798(int slot);
    void func_001EEE30();
    void func_001EE960(const char* data, void* object);
    void func_001EE6C0(char* data);
    void func_001EE7D8(char* data);
    void func_001EEAB0(int index);
    void func_001EF0B0(int arg);
    // The vtable's slots after the destructor, in retail's order.
    virtual void func_001EF2F8(int pool);
    virtual void func_001EEF48(int arg);
    virtual void func_001EEFD0(int arg);
    virtual void func_001EE480();
    void func_001EF088(int arg);
    void func_001EF098(int arg);
    void func_001EF0A8(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    char* func_001EF238();
    int func_001EF240();
    void func_001EF248(int value);
    int func_001EF250();
    int func_001EF258();
    int func_001EF268(int index);
    int func_001EF280(int index);
    void func_001EF298(int a, int b);
    void func_001EF2C0();
    void func_001EF2C8();
    int func_001EF2D8();
    char* func_001EF2E0(int index);
    void func_001EE548();
    void func_001EE588();
    tRiderModelSkeleton Unknown0008[17]; // 0x8
    tRiderModelPose Unknown3E30[17]; // 0x3E30
    int Unknown6580;
    tUnknown1EF560Owner* Unknown6584;
    int Unknown6588[17];
    int Unknown65CC[17];
    int Unknown6610;
    int Unknown6614;
    char* Unknown6618;
};

#endif /* UNKNOWN_TU_001EC068_H */
