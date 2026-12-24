// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24; its _Unknown/tu_00198810.h),
// reworked for this game: the classes' virtual functions follow this game's vtables (0x002B5598 cAnimObjectNode,
// 0x002B54A0 cAnimDeltaNode, 0x002B53A8 cAnimComboNode, 0x002B52B0 cAnimTexFlipNode) and placeholder names carry
// this game's addresses. _Unknown/tu_00198810.h is the unreworked copy that object/railmannode still includes:
// don't include both.
#ifndef UNKNOWN_TU_0019CC48_H
#define UNKNOWN_TU_0019CC48_H

// Inline functions have out-of-line copies in this unit (#pragma implementation in the .cpp).
#pragma interface

// object/railmannode.h declares a table under Tricky's name D_00295E90; in this game that address is the graphics
// manager object, declared below. The stale declaration gets another name here until that header is corrected.
#define D_00295E90 D_00295E90_TrickyTable
#include "replay/recordheader.h"
#include "common.h"
#include "bxassert.h"
#include "object/broadphasebox.h"
#include "bx/appman.h"
#include "object/railmannode.h"
#include "render/ps2graphicsman.h"
#include "object/objunknown346488.h"
#undef D_00295E90

// What a script asks for to animate an object, in this game's layout (Tricky's has a 0xC-byte header, ints for
// the type and the direction, and times in 30ths of a second). Size 0x24.
struct tAnimObjectData {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ short Type;
    /* 0x0A */ short Dir; // 4 plays backwards
    /* 0x0C */ float FromTime; // below zero for the default
    /* 0x10 */ float ToTime; // below zero for the animation's own length
    /* 0x14 */ float Speed;
    /* 0x18 */ float SpeedRange;
    /* 0x1C */ float Unknown1C; // seconds between two runs of the instance's script
    /* 0x20 */ int RandomStart;
};

// The same for a combo node (descriptive member names).
struct tAnimComboData : tAnimObjectData {
    /* 0x24 */ float StartTime;
    /* 0x28 */ float EndTime;
    /* 0x2C */ float ComboSpeed;
    /* 0x30 */ int StopAtEnd; // below zero to keep the last frame
};

// The same for a texture flip node (descriptive member names).
struct tAnimTexFlipData : tAnimObjectData {
    /* 0x24 */ int StartTexture; // below zero for a random one, -2 for a random one at each flip
    /* 0x28 */ float FlipSpeed;  // flips a second
};

// render/lightman's functions for a model's lights. Column i of the first matrix is light i's direction, and the last
// row of the second, which has their colours, is the ambient colour.
void func_001BD888(tLightMats* lights, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2,
                   const t4Vector* colour2);
void func_001CE310(tLightMats* lights, const t4Matrix* transform); // turns the directions into the model's space

// This game's animation frame of one mesh: 0x70 bytes and no virtual functions (Tricky's cMeshAnimFrame, 0xD0 bytes
// with a vtable, is in object/keyframeanim.h). Placeholder name, after its constructor's address.
// A frame's matrix. Retail copies one with eight ld/sd pairs, so the type is 8-byte aligned, unlike t4Matrix
// (16-byte aligned, copied with lq/sq). Descriptive name.
struct __attribute__((aligned(8))) tFrameMatrix {
    tFrameMatrix() {} // an array of them is made with an empty loop
    float M[4][4];
};

class cUnknown1D7DF0 {
public:
    cUnknown1D7DF0();
    ~cUnknown1D7DF0(); // inline in retail: every file that deletes frames has a copy (0x0016A558 is the first)
    void func_001D7E00(const tAnimRecord* record, float time); // moves it to a time of the animation
    void func_001D84B0(const tFrameMatrix* matrix);
    void func_001D8668(cBxReplayFrame* data); // writes it
    void func_001D8690(cBxReplayFrame* data); // reads it

    /* 0x00 */ char Unknown00[0x30];
    /* 0x30 */ tFrameMatrix FrameMatrix;
};

// This game's model and mesh records, as far as this unit reads them (descriptive names; the tModelRecord and
// tModelMesh of object/counternode.h are Tricky's layouts). A model holds pointers to its meshes.
struct tAnimMesh {
    /* 0x00 */ int Parent; // the parent mesh, -1 for none
    /* 0x04 */ char Unknown04[0x18];
    /* 0x1C */ const tAnimRecord* Anim; // its animation, 0 for none
};
struct tAnimModel {
    /* 0x00 */ int NumMeshes;
    /* 0x04 */ char Unknown04[0x8];
    /* 0x0C */ float UnknownC; // the length of its animation
    /* 0x10 */ char Unknown10[0x14];
    /* 0x24 */ tAnimMesh* Meshes[1];
};
struct tAnimModelEntry {
    /* 0x0 */ tAnimModel* Model;
    /* 0x4 */ int Unknown4;
};
// The world's tables (D_00299CC8) in this game, as far as this unit reads them (descriptive name;
// object/objunknown346488.h has Tricky's layout).
struct tWorldRecordC {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int Unknown24; // an instance whose record has 0 here is not drawn
};
struct tWorldEntryC {
    /* 0x0 */ tWorldRecordC* Record;
    /* 0x4 */ int Unknown4;
};
struct tWorldTables {
    // The record an instance's halfword at 0xC0 picks, none for 0xFFFF.
    tWorldRecordC* getRecordC(int index)
    {
        if (index == 0xFFFF) {
            return 0;
        }
        ASSERT(index >= 0 && index < UnknownAE4);
        return UnknownC[index].Record;
    }

    /* 0x000 */ char Unknown000[0xC];
    /* 0x00C */ struct tWorldEntryC* UnknownC; // UnknownAE4 of them; the halfword at an instance's 0xC0 picks one
    /* 0x010 */ char Unknown010[0x8];
    /* 0x018 */ tAnimModelEntry* Models; // an instance's 0xCC picks one
    /* 0x01C */ char Unknown01C[0xAC8];
    /* 0xAE4 */ int UnknownAE4;
};
inline tWorldTables& worldTables() { return *reinterpret_cast<tWorldTables*>(&D_00299CC8); }

// The graphics manager object of this game (util/menu.cpp declares the same class for its own use): plain
// functions where Tricky's cPS2GraphicsMan has virtual ones. Nothing of the layout is known.
class cUnknown2913B0 {
public:
    void func_001C5238(int value, int value2, float f, int one);

    /* 0x00 */ char Unknown00[0x18];
};
extern cUnknown2913B0 D_002913B0;
class cUnknown295E90 {
public:
    void func_0019F5D0(int value, int value2, float f); // this unit's copy of the inline func_0011ED28
    void func_0011ED28(int value, int value2, float f); // Tricky's func_001E9478
    int func_001BE110(const t4Vector& min, const t4Vector& max); // clips a box; Tricky's func_001E1B10

    /* 0x00 */ char Unknown00[0x10];
};
extern cUnknown295E90 D_00295E90;

// Animating course objects. The state precedes the controller in each replay constructor.
class cAnimObjectNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ short AnimType; // SSX 3's names from here on: 2 plays back and forth, 1 starts again, 0 plays once
    /* 0x0C */ int AnimActive;
    /* 0x10 */ int AnimComplete;
    /* 0x14 */ int Delay; // ticks
    /* 0x18 */ int Unknown18; // ticks between two runs of the instance's script, below zero for no limit
    /* 0x1C */ int Unknown1C; // ticks left of them
    /* 0x20 */ float AnimSpeed;
    /* 0x24 */ float CurrTime;
    /* 0x28 */ float FromTime;
    /* 0x2C */ float ToTime;
};

// descriptive name
struct tAnimObjectBounds {
    /* 0x00 */ t4Vector Center;
    /* 0x10 */ t4Vector Extent;
    /* 0x20 */ t4Vector Min;
    /* 0x30 */ t4Vector Max;
    /* 0x40 */ cBroadPhaseBox Box;
    /* 0xC8 */ t3Vector UnknownC8;
};

class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start, int flag);
    cAnimObjectNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
    virtual void update();
    virtual void func_00186DC8();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float arg);
    virtual void func_00122C68(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void func_0019D2D0();
    // Counts down the ticks until the instance's script may run again. Descriptive name: Tricky has it out of
    // line (func_00199030); this game has no copy.
    void tickScriptDelay()
    {
        if (Unknown18 >= 0 && Unknown1C > 0) {
            Unknown1C--;
        }
    }
    virtual void loseFocus();
    virtual void func_0019D570();
    virtual void func_0019D688(const t4Matrix* transform, int flag);
    tFrameMatrix* func_0019E140(int index);
    void func_0019E598(const t4Vector& center, const t3Vector& value);
    virtual tAnimObjectBounds* func_00122C18();
    virtual int func_00122C80(); // whether it has bounds
    virtual void func_00122C28(const t4Vector& center, const t3Vector& value);
    // Whether the instance is in view.
    bool func_0019F2E8()
    {
        if (worldTables().getRecordC(*reinterpret_cast<unsigned short*>(&Instance->m_iModel))->Unknown24 == 0) {
            return false;
        }
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        return D_00295E90.func_001BE110(min, max) != 1;
    }
    void func_0019F3B8(); // makes the frames of the meshes that have an animation
    // Descriptive name: the instance's model.
    static tAnimModel* getModel(int index) { return worldTables().Models[index].Model; }
    virtual void func_00122C30(); // makes the bounds
    virtual void func_00122C10(); // slot 28; Tricky has no such function

    /* 0x5C */ int FrameCount;
    /* 0x60 */ cUnknown1D7DF0* Frames;
    /* 0x64 */ tAnimObjectBounds* Bounds;
};

class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimDeltaNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimDeltaNode();
    virtual void update();
    virtual void signal(int signal, float arg);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x68 */ float Delta;
};

class cAnimComboNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ float AnimSpeed2;
    /* 0x0C */ float CurrTime2;
    /* 0x10 */ float FromTime2;
    /* 0x14 */ float ToTime2;
    /* 0x18 */ char AnimActive2;
    /* 0x19 */ char AnimComplete2;
    /* 0x1A */ char Stop;
    /* 0x1B */ char StopInPlace;
};

class cAnimComboNode : private cAnimComboNodeState, public cAnimObjectNode {
public:
    cAnimComboNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimComboNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimComboNode();
    virtual void func_0019D570();
    virtual void signal(int signal, float arg);
    virtual void loseFocus();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x84 */ tFrameMatrix* ComboXform;
};

class cAnimTexFlipNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ float FlipTime; // flips at 1
    /* 0x0C */ float FlipStep;
    /* 0x10 */ int Texture;
    /* 0x14 */ int RandomTexture;
};

class cAnimTexFlipNode : private cAnimTexFlipNodeState, public cAnimObjectNode {
public:
    cAnimTexFlipNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimTexFlipNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimTexFlipNode();
    virtual void update();
    virtual void func_00186DC8();
    virtual void func_0019D688(const t4Matrix* transform, int flag);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x80 */ cTexFlip Flip;
};

#endif /* UNKNOWN_TU_0019CC48_H */
