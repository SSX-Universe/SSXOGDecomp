// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), reworked for this game:
// cControllerNode, cDeadNode, cCounterNode, their vtables and the members of tInstanceRecord, tMakeDeadData and
// tMakeCounterData that object/counternode uses are checked against its code here. The other records
// (tScriptRider, tScriptPose, tModelMesh, tModelRecord, the rest of tInstanceRecord) are Tricky's and unchecked.
// Placeholder names carry this game's addresses.
#ifndef OBJECT_COUNTERNODE_H
#define OBJECT_COUNTERNODE_H

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"
#include "bx/bxobjnode.h"
#include "object/materialrecord.h"
#include "replay/recordheader.h"

// Descriptive name: whether a node is of a type (scriptnode.cpp and railmannode.cpp test it the same way).
inline bool isNodeType(const cBxTypeObjNode* node, int type) { return node->ObjNodeType == type; }

class cControllerNode;
struct tScriptRider;
struct tCollideInfo;

// A rider the script follows: a cBoarder, as far as the nodes need him (unnamed; the game's rider list holds them).
// The index is at 0x390 in this game
// (object/scriptnode writes it to the replay from there); Tricky has it at 0x460.
struct tScriptRider {
    /* 0x000 */ char Skipped000[0xE0];
    /* 0x0E0 */ float Speed; // what a script's speed test reads
    /* 0x0E4 */ char Skipped0E4[0x1A0];
    /* 0x284 */ int WantsReset; // cBoarder::IsResetFree: kScript_ResetRider sets it
    /* 0x288 */ char Skipped288[0x108];
    /* 0x390 */ int Index; // written to the replay in place of the pointer
};
// The pose a script starts from or ends at (unnamed, 0x40 bytes); one pointer in it is made relative when saved.
// It is SSX 3's tCollideInfo (position, direction, reflection and speed of a hit). Tricky's layout, not checked here.
struct tScriptPose {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ t4Vector Direct; // a hit's direction
    /* 0x20 */ t4Vector Reflect; // and where it goes on to
    /* 0x30 */ void* SphereTree; // of what was hit; in a tCollideInfo the speed is here
};

// Descriptive names (SSX Tricky's): what tMakeDeadData asks for.
enum tMakeDeadType {
    kMakeDead_Remove = 0, // ends its node, and the instance is as it started
    kMakeDead_Expire = 1,
    kMakeDead_Dead = 2, // out of use for good (cDeadNode)
    kMakeDead_DeadAndStopped = 3
};

// What a script gives to make a node starts with the script command itself (tScriptCommand of object/scriptnode.h, with its
// first number). Descriptive names.
struct tMakeNodeData {
    /* 0x00 */ short CommandType;
    /* 0x02 */ unsigned short CommandSize;
    /* 0x04 */ int NodeKind;
};

// What a script asks for to take an instance out of the world or put it back (SSX 3 name). Tricky has the
// type at 0xC.
struct tMakeDeadData : tMakeNodeData {
    /* 0x08 */ int Type; // a tMakeDeadType
};

struct tMeshQuadRecord;

#include "object/instanceid.h"
#include "object/nodesignals.h"

// One mesh of a model. Size 0x18. Tricky's layout, not checked here.
struct tModelMesh {
    /* 0x00 */ int Parent; // the parent mesh, -1 for none
    /* 0x04 */ tMeshQuadRecord* Data; // 0 for none
    /* 0x08 */ char Unknown08[8]; // nothing reads it
    /* 0x10 */ struct tAnimRecord* Anim; // its animation, 0 for none
    /* 0x14 */ const t4Matrix* Matrix; // its place when it has no animation, 0 for none
};

// A model, as far as the controller nodes use it (the SSX 3 decomp's tModelRecord has a resource ID, then the
// mesh count, then the mesh table). Tricky's layout, not checked here.
struct tModelRecord {
    /* 0x0 */ int Length;
    /* 0x4 */ int m_iNumMeshes;
    union {
        /* 0x8 */ int m_iMeshes; // an offset until the course is resolved
        /* 0x8 */ tModelMesh* m_Meshes;
    };
    /* 0xC */ tMaterialBlockRecord* Materials; // not checked
    /* 0x10 */ int Flags; // flags; bit 0: a crowd
    /* 0x14 */ float AnimTime; // the length of its animation in 30ths of a second
    /* 0x18 */ t3Vector Scale; // the scale of the packed vertices
};

// Descriptive names (SSX Tricky's): bits of tInstanceRecord::m_iFlags. The low half is the state while the course is
// played, the high half the one it starts with.
enum tInstanceFlags {
    INST_DRAWN_BY_COURSE = 0x2, // drawn with the other models of its group
    INST_DRAWN_BY_NODE = 0x4,   // drawn by the node that drives it
    INST_CAN_BE_HIT = 0x20,
    INST_HIT_BY_NODE = 0x40,   // set in place of it when the node looks for the hits
    INST_SOLID = 0x80,         // it pushes back a rider who hits it
    INST_COLLISION = 0xF0,     // all the bits about hits
    INST_GROUP_ACTIVE = 0x100, // its group is near a rider
    INST_FIRST_FENCE = 0x200,  // the wave of a hit fence doesn't go past it
    INST_LAST_FENCE = 0x400,
    INST_STOPPED = 0x800,          // its emitters give nothing, and its spline path ends
    INST_START_SHIFT = 16,         // moves the high half to the low one
    INST_START_FLAGS = 0xFFFF0000, // the high half
};

// Descriptive names: what an instance is tested against when something may hit it (instanceIntersect). Any other number
// means that nothing can.
enum tCollisionMethod {
    kCollision_Mesh = 1, // its polygons
    kCollision_Box = 2, // the boxes of its model's meshes
    kCollision_SphereTree = 3
};

// A world instance, as far as the controller nodes use it (the SSX 3 decomp's tInstanceRecord). Checked here:
// m_iFlags at 0xE8 and m_pActiveNode at 0x100 (Tricky has the node at 0xE4). Everything else is Tricky's
// layout up to 0xE4 and unknown after the flags.
struct tInstanceRecord {
    /* 0x00 */ t4Matrix m_fmTransform;
    // Its lights. The renderer takes the address of the first for both (tLightMats). Descriptive names.
    /* 0x40 */ t4Matrix LightMats; // the directions, a column each
    /* 0x80 */ t4Matrix LightColours; // the colours; the last row is the ambient light
    // An ID or offset in the file, a pointer once the course is resolved (a union in SSX 3 too: m_ModelID, m_pModel).
    union {
        /* 0xC0 */ int m_iModel;
        /* 0xC0 */ tModelRecord* m_Model;
        /* 0xC0 */ tInstanceId Id; // this game: what getSphereTreeInfo finds the collision trees with
    };
    // The neighbours of a fence, as ids (Tricky has pointers here).
    /* 0xC4 */ tInstanceId PrevInstance; // descriptive name
    /* 0xC8 */ tInstanceId NextInstance; // descriptive name
    // The box is at 0xD0 here (SSX Tricky: 0xCC): object/railmannode's constructors pass it from there.
    /* 0xCC */ int ModelIndex; // in the course's table of models; descriptive name
    /* 0xD0 */ t3Vector m_fvMin; // the bounding box
    /* 0xDC */ t3Vector m_fvMax;
    /* 0xE8 */ int m_iFlags; // tInstanceFlags
    // 0xF4 to 0xF7 are SSX Tricky's members, not checked in this game.
    /* 0xEC */ float Mass; // 0 for one that can't move; checked, and so is Elasticity (cBoarder::doObjectCollision)
    /* 0xF0 */ short CollisionMethod; // tCollisionMethod
    /* 0xF2 */ short PolyMeshIndex; // the index of its collision meshes, for kCollision_Mesh
    /* 0xF4 */ short CollisionIndex; // the index of its collision trees (cCourseData::getSphereTreeInfo)
    // The instance's collision sound, or negative: a patch of bank 2, plus 1000 or 2000 (cBXAudio::CollisionSound)
    /* 0xF6 */ short CollisionSound;
    /* 0xF8 */ float Elasticity; // how much of the speed a hit gives back; descriptive name
    // Bit fields: retail tests the surface with nor.
    /* 0xFC */ int ScriptSet : 16; // the index of its scripts in the course's (getWScriptHeaderId), or negative
    /* 0xFE */ int SurfaceType : 16; // an eSurfaceType when riders can ride on it, or -1
    /* 0x100 */ cControllerNode* m_pActiveNode; // the node driving the instance

    // Descriptive name: where the transform puts the origin.
    t4Vector getPosition() const
    {
        t4Vector position = m_fmTransform.Rows[3];
        return position;
    }
};

// An object driven by the world's scripts. Size 0x2C. Virtual order from the retail vtable (0x002A8C98): slots
// 12-28 are new, one more than in Tricky (the last).
class cControllerNode : public cBxSortObjNode {
public:
    cControllerNode(const int bucket, const int type, tInstanceRecord* inst);
    cControllerNode(const int bucket, cBxReplayFrame* data);
    virtual ~cControllerNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual int isIdle() { return 0; }  // slot 12
    virtual void goIdle() {}
    virtual void wakeUp() {}
    virtual int canWakeUp() { return 1; }
    virtual int hasBounds() { return 0; }
    // Slot 11 of cBxTypeObjNode. It returns the instance; the base declares an int.
    virtual int getInstance() { return reinterpret_cast<int>(Instance); }
    virtual void func_00122C70() {} // empty in every class; no known caller
    // A rider hit it. Tricky has the rider first.
    virtual void onCollide(const tScriptPose* start, const tScriptPose* end, tScriptRider* rider) {}
    // Something rolled into it.
    virtual void bump(const tCollideInfo* collide, const tCollideInfo* hit) { wakeUp(); }
    virtual void func_00122C38() {} // the same
    virtual void makeBounds() {}
    virtual void expire(const bool runscript);
    virtual void loseFocus();
    virtual void signal(int signal, float arg);
    virtual void setPosition(const t4Vector& center, const t3Vector& value) {}
    virtual void addScriptData(struct tMakeNodeData* data) {} // slot 26: more script data for the node
    virtual struct tAnimObjectBounds* getBounds() { return 0; } // the bounds of an animated object; 0 here
    virtual void getTransform(t4Matrix* out) {} // slot 28: the node's transform; Tricky's vtable ends before it
    void makeThisDead();
    void setActiveNode(tInstanceRecord* inst);
    void clearActiveNode(tInstanceRecord* inst);
    bool runExpireScript();
    float intersectInstance(void* input, void* output);

    /* 0x28 */ tInstanceRecord* Instance; // the world instance it drives
};

// An instance taken out of the world (Tricky's RTTI name).
class cDeadNode : public cControllerNode {
public:
    cDeadNode(tInstanceRecord* inst, int flag);
    virtual ~cDeadNode();
    virtual void expire(const bool runscript) {}
    virtual void loseFocus() {}
    virtual void signal(int signal, float arg) {}
};

void makeDead(tInstanceRecord* inst, const tMakeDeadData* data);

// A counter node's saved state, written to the replay as one block. Size 0x10.
class cCounterNodeState : public cReplayRecordHeader {
public:
    // StateSize is 0x10 and StateMarker 0xDEADBEFE when written.
    /* 0x08 */ short Count;
    /* 0x0A */ short Counted; // a bit for each signal argument 1-4 that was counted
    /* 0x0C */ int Timeout; // ticks until it expires
};

// Tricky has both members 4 bytes further on.
struct tMakeCounterData : tMakeNodeData {
    /* 0x08 */ int StartCount;
    /* 0x0C */ float Timeout;
};

// An object that counts the signals it receives. The controller node comes first (vtable pointer at 8) and the
// state is at 0x2C.
class cCounterNode : public cControllerNode, private cCounterNodeState {
public:
    virtual ~cCounterNode() {}
    cCounterNode(const int bucket, tInstanceRecord* inst, tMakeCounterData* data);
    virtual void update();
    cCounterNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);
    void signal(int signal, float arg);
    void expire(const bool runscript);
    void loseFocus();
};

#endif /* OBJECT_COUNTERNODE_H */
