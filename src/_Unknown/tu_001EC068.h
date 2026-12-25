// Descriptive file name (the real one isn't known).
#ifndef UNKNOWN_TU_001EC068_H
#define UNKNOWN_TU_001EC068_H

#include "math/matrix.h"
#include "math/vector.h"
#include "animation/animblend.h"

// The base of the classes here: its vtable pointer follows one word (D_002BBEC8 is its vtable).
struct tUnknown1EF740 {
    tUnknown1EF740() { Unknown00 = 0; }
    virtual ~tUnknown1EF740();
    virtual void func_001EF738(int pool); // keeps the pool
    virtual void addTextureTags(int arg) = 0;
    virtual void resolveTextures(int arg) = 0;
    int Unknown00;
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
    char Unknown058[0x230 - 22 * 4];
    float Offset[3]; // added to the model's place, times the scale (descriptive name)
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
    void createOwners(int count);
    t4Vector func_001EF058(int item, int index, const t4Matrix* matrices);
    void setScale(const float* scale);
    void func_001EED60(int flag);
    tUnknown1EF560Owner* getOwner(int index);
    void copyMatrix(void* dest, int unused, int index);
    void func_001EE750(int index, int slot);
    void func_001EE798(int slot);
    void func_001EEE30();
    void func_001EE960(const char* data, void* object);
    void setMatrixData(char* data);
    void sendMatrices(char* data);
    void func_001EEAB0(int index);
    void func_001EF0B0(int arg);
    // The vtable's slots after the destructor, in retail's order.
    virtual void func_001EF738(int pool);
    virtual void addTextureTags(int arg);
    virtual void resolveTextures(int arg);
    virtual void func_001EE480();
    void func_001EF088(const t4Matrix* matrix);
    void func_001EF098(const t4Matrix* matrix);
    void func_001EF0A8(const t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    char* getMatrixData();
    int getNumOwners();
    void func_001EF248(int value);
    int func_001EF250();
    int func_001EF258();
    int func_001EF268(int index);
    int func_001EF280(int index);
    void func_001EF298(int a, int b);
    void clearInUse();
    void setInUse();
    int isInUse();
    char* func_001EF2E0(int index);
    void func_001EE548();
    void func_001EE588();
    tRiderModelSkeleton Unknown0008[17]; // 0x8
    tRiderModelPose Unknown3E30[17]; // 0x3E30
    int InUse;
    tUnknown1EF560Owner* Owners;
    int Unknown6588[17];
    int Unknown65CC[17];
    int NumOwners;
    int Unknown6614;
    char* MatrixData;
};

#endif /* UNKNOWN_TU_001EC068_H */
