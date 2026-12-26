// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24; its _Unknown/tu_00198810.h),
// reworked for this game: the classes' virtual functions follow this game's vtables (0x002B5598 cAnimObjectNode,
// 0x002B54A0 cAnimDeltaNode, 0x002B53A8 cAnimComboNode, 0x002B52B0 cAnimTexFlipNode) and placeholder names carry
// this game's addresses. object/railmannode includes it too.
#ifndef UNKNOWN_TU_0019CC48_H
#define UNKNOWN_TU_0019CC48_H

// Inline functions have out-of-line copies in this unit (#pragma implementation in the .cpp).
#pragma interface

#include "replay/recordheader.h"
#include "common.h"
#include "bxassert.h"
#include "object/broadphasebox.h"
#include "bx/appman.h"
#include "object/railmannode.h"
#include "render/ps2graphicsman.h"
#include "render/graphicsman.h"
#include "object/objunknown346488.h"

// Descriptive names (SSX Tricky's): what an animated object does when its animation ends.
enum tAnimObjectType {
    kAnimObject_Once = 0,
    kAnimObject_Again = 1,
    kAnimObject_BackAndForth = 2
};

// Descriptive name: the value of tAnimObjectData::Dir for playing backwards; with any other the animation plays forwards.
enum { kAnimDir_Backwards = 4 };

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
    /* 0x1C */ float ScriptInterval; // seconds between two runs of the instance's script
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
void setLightMats(tLightMats* lights, const t4Vector& ambient, const t4Vector& direction0, const t4Vector& colour0,
                   const t4Vector& direction1, const t4Vector& colour1, const t4Vector& direction2,
                   const t4Vector& colour2);

// This game's animation frame of one mesh: 0x70 bytes and no virtual functions (Tricky's cMeshAnimFrame, 0xD0 bytes
// with a vtable, is in object/keyframeanim.h). Placeholder name, after its constructor's address.
// A frame's matrix. Retail copies one with eight ld/sd pairs, so the type is 8-byte aligned, unlike t4Matrix
// (16-byte aligned, copied with lq/sq). Descriptive name.
struct __attribute__((aligned(8))) tFrameMatrix {
    tFrameMatrix() {} // an array of them is made with an empty loop
    float M[4][4];
};

struct tAnimFrameChannel;
struct tAnimFrameSegment;

class cUnknown1D7DF0 {
public:
    cUnknown1D7DF0() { init(); }
    cUnknown1D7DF0(const tAnimRecord* record, float time);
    ~cUnknown1D7DF0(); // inline in retail: every file that deletes frames has a copy (0x0016A558 is the first)
    void init(); // clears the segment numbers
    void evaluate(const tAnimRecord* record, float time); // moves it to a time of the animation
    void transform(const tFrameMatrix* matrix);
    tAnimFrameSegment* nextSegment(int& seg, const tAnimFrameChannel* channel, float time);
    void writeToReplayFrame(cBxReplayFrame* data); // writes it
    void readFromReplayFrame(cBxReplayFrame* data); // reads it

    /* 0x00 */ int StateSize; // the replay record's header
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Seg[9]; // each present channel's current segment
    /* 0x2C */ char Unknown2C[0x4];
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
    /* 0x0 */ int Model; // a tAnimModel *, kept as a number (the loads are ordered as those of an int)
    /* 0x4 */ int Unknown4;
};
// The world's tables (gCourseData) in this game, as far as this unit reads them (descriptive name;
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
inline tWorldTables& worldTables() { return *reinterpret_cast<tWorldTables*>(&gCourseData); }

// Animating course objects. The state precedes the controller in each replay constructor.
class cAnimObjectNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ short AnimType; // SSX 3's names from here on: 2 plays back and forth, 1 starts again, 0 plays once
    /* 0x0C */ int AnimActive;
    /* 0x10 */ int AnimComplete;
    /* 0x14 */ int Delay; // ticks
    /* 0x18 */ int ScriptInterval; // ticks between two runs of the instance's script, below zero for no limit
    /* 0x1C */ int ScriptDelay; // ticks left of them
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
    /* 0xC8 */ t3Vector Rotation;
};

class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start, int flag);
    cAnimObjectNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
    virtual void update();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float arg);
    virtual void onCollide(const tScriptPose* start, const tScriptPose* end, tScriptRider* rider);
    void updateBounds();
    // Counts down the ticks until the instance's script may run again. Descriptive name: Tricky has it out of
    // line (func_00199030); this game has no copy.
    void tickScriptDelay()
    {
        if (ScriptInterval >= 0 && ScriptDelay > 0) {
            ScriptDelay--;
        }
    }
    virtual void loseFocus();
    virtual void cacheFrame();
    virtual void drawInstance(const t4Matrix* transform, int flag);
    tFrameMatrix* getFrameMatrix(int index);
    void setBoundsPose(const t4Vector& center, const t3Vector& value);
    virtual tAnimObjectBounds* getBounds();
    virtual int hasBounds(); // whether it has bounds
    virtual void setPosition(const t4Vector& center, const t3Vector& value);
    // Whether the instance is in view.
    bool isInView()
    {
        if (worldTables().getRecordC(*reinterpret_cast<unsigned short*>(&Instance->m_iModel))->Unknown24 == 0) {
            return false;
        }
        t4Vector min(Instance->m_fvMin, 1.0f);
        t4Vector max(Instance->m_fvMax, 1.0f);
        return gGraphicsMan.ClipBoxToView(min, max) != 1;
    }
    void createFrames(); // makes the frames of the meshes that have an animation
    // Descriptive name: the instance's model.
    static tAnimModel* getModel(int index)
    {
        return reinterpret_cast<tAnimModel*>(worldTables().Models[index].Model);
    }
    virtual void makeBounds(); // makes the bounds
    virtual void getTransform(t4Matrix* out); // slot 28: where its bounds put it

    /* 0x5C */ int TimerTick;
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
    virtual void cacheFrame();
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
    virtual void render();
    virtual void drawInstance(const t4Matrix* transform, int flag);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x80 */ cTexFlip Flip;
};

#endif /* UNKNOWN_TU_0019CC48_H */
