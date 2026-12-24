// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef OBJECT_RAILMANNODE_H
#define OBJECT_RAILMANNODE_H

// The classes stand in the order of retail's type-info functions (0x149218-0x14AA10, written last class first), and the type
// info is written at the end of object/railmannode (#pragma implementation there).
#pragma interface

#include "replay/recordheader.h"
#include "math/vector2.h"
#include "render/particle.h"
#include "common.h"
#include "math/matrix3.h"
#include "object/counternode.h"
#include "object/keyframeanim.h"
#include "ai/airefman.h"
#include "object/nodereplay.h"
#include "object/broadphasebox.h"
#include "intersect/tree.h"
#include "math/vector2.h"
#include "object/materialrecord.h"
#include "object/rigidbody.h"
#include "object/objunknown346488.h"
#include "video/videostreamman.h"

class cBoarder;
class cGridMesh;

// A particle effect's parameters (SSX 3's tParticleData, which adds three members at the end; PSP names). Size 0xCC.
struct tParticleData {
    /* 0x00 */ int NumParticles;
    /* 0x04 */ int NumBlur;
    /* 0x08 */ float Duration; // negative plays forever
    /* 0x0C */ float Damp;
    /* 0x10 */ float Size;
    /* 0x14 */ float Life;
    /* 0x18 */ float SizeR;
    /* 0x1C */ float LifeR;
    /* 0x20 */ float BlurStep;
    /* 0x24 */ float OffX;
    /* 0x28 */ float OffY;
    /* 0x2C */ float OffZ;
    /* 0x30 */ float R0X;
    /* 0x34 */ float R0Y;
    /* 0x38 */ float R0Z;
    /* 0x3C */ float R1X;
    /* 0x40 */ float R1Y;
    /* 0x44 */ float R1Z;
    /* 0x48 */ float VelX;
    /* 0x4C */ float VelY;
    /* 0x50 */ float VelZ;
    /* 0x54 */ float R0VX;
    /* 0x58 */ float R0VY;
    /* 0x5C */ float R0VZ;
    /* 0x60 */ float R1VX;
    /* 0x64 */ float R1VY;
    /* 0x68 */ float R1VZ;
    /* 0x6C */ float R2VX;
    /* 0x70 */ float R2VY;
    /* 0x74 */ float R2VZ;
    /* 0x78 */ float ForceX;
    /* 0x7C */ float ForceY;
    /* 0x80 */ float ForceZ;
    /* 0x84 */ float StartColA;
    /* 0x88 */ float StartColR;
    /* 0x8C */ float StartColG;
    /* 0x90 */ float StartColB;
    /* 0x94 */ float EndColA;
    /* 0x98 */ float EndColR;
    /* 0x9C */ float EndColG;
    /* 0xA0 */ float EndColB;
    /* 0xA4 */ float R0A;
    /* 0xA8 */ float R0R;
    /* 0xAC */ float R0G;
    /* 0xB0 */ float R0B;
    /* 0xB4 */ float R1A;
    /* 0xB8 */ float R1R;
    /* 0xBC */ float R1G;
    /* 0xC0 */ float R1B;
    /* 0xC4 */ int TextureId;
    /* 0xC8 */ int BlendMode;
};

// The words every script's node data starts with (descriptive name). 8 bytes in this game (0xC in SSX Tricky), so
// every tMake...Data below is 4 bytes lower than Tricky's; checked only where a constructor matches.
struct tMakeNodeData {
    /* 0x00 */ char Unknown00[8];
};

// What a script asks for to make a particle or emitter node (descriptive name).
struct tMakeParticleData : tMakeNodeData, tParticleData {
};

// The same effect is embedded at the end of all three emitter types. Only the fields used
// by signal handling and replay are known.
// descriptive name
class tNodeEffect {
public:
    tNodeEffect();
    ~tNodeEffect();
    void func_001DFB38(const t4Matrix& transform, const tParticleData* data); // sets the effect up
    void func_001E01A8(float value);
    void func_001E0200();
    void func_001E0298();
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x000 */ float Unknown00;
    /* 0x004 */ int TextureId; // this and BlendMode are SSX 3's names (cStaticEmitter)
    /* 0x008 */ int BlendMode;
    /* 0x00C */ char Unknown0C[4];
    /* 0x010 */ tParticleEmitter Emitter;
    /* 0x150 */ tBoundBox BoundBox;
};

// Keeps the rails of the loaded sections. Only what decompiled code uses is declared; the virtuals are not
// declared yet (cBxSortObjNode in retail has about 90 slots, and the functions below are some of them).
// One rail the rail manager tracks. Size 0x4.
struct tRailInfo {
    /* 0x0 */ short Unknown0; // -1 when the slot is free
    /* 0x2 */ short Unknown2;
};

// What a rail's id leads to in the game's table of reference-counted objects (the unnamed D_00299CC8); only the
// flags are used. Size 0x28.
struct tRailResource {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ unsigned short Flags; // bit 0: the rail is on
    /* 0x26 */ unsigned short SavedFlags; // what a rail node puts back when it goes
};
tRailResource* func_00223368(cAIUnknownRefMan* man, int id);

void func_00149198();
void func_001458E0(); // loads the crowd's pictures and gives every crowd instance a random one

// The crowd's 16 materials, one per picture of data/textures/crowd.ssh.
extern tMaterialRecord D_0031D4B8[16];
extern int D_0031D370;
void func_00145AE8();

// What hits a node (SSX 3's, with the PSP names).
struct tCollideInfo {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ t4Vector Direct;
    /* 0x20 */ t4Vector Reflect;
    /* 0x30 */ float Vel;
};

void func_0012F1F8(t4Vector& a, const t4Vector& b); // a += b for a direction, out of line
tquat func_0012F0F8(const tquat& a, const tquat& b); // this file's copy of the quaternion product

struct tMakeRollerData;

// The classes below are the other node classes of this file. Their bases are from the __tf functions the
// vtables name (cZBoostNode and the others derive from cControllerNode, the tube-end and random boost nodes from
// cBoostNode, cUVScrollTexFlipNode from cUVScrollNode). Only what decompiled code uses is declared.

// A roller node's saved state. Size 0x90.
class cRollerNodeState : public cReplayRecordHeader { // size 0x90, marker 0xDEADBF05 when written
public:
    /* 0x08 */ float StateUnknown08;
    /* 0x0C */ float Mass;             // PSP name
    /* 0x10 */ float Elast;            // PSP name
    /* 0x14 */ float ViscousDrag;      // PSP name
    /* 0x18 */ float ContactElastic;   // PSP name
    /* 0x1C */ float ContactFriction;  // PSP name
    /* 0x20 */ float StopContactSpeed; // PSP name
    /* 0x24 */ float Life;             // PSP name
    /* 0x28 */ float HitFrequency;     // PSP name
    /* 0x30 */ t4Vector StateUnknown30;
    /* 0x40 */ t3Matrix InvBodyMOI; // PSP name
    /* 0x64 */ char StateUnknown64[0xC];
    /* 0x70 */ t4Vector StateUnknown70; // the instance's origin from the body's centre
    /* 0x80 */ int StateUnknown80; // a flag
    /* 0x84 */ char StateUnknown84[0xC];
};

// What a roller starts with (SSX 3's tAddRollerData has the mass and the elasticity). Size 0x24 or more.
struct tMakeRollerData {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ float Mass;
    /* 0x0C */ float Elast;
    /* 0x10 */ int Unknown14;
    /* 0x14 */ float VelocityX; // with no velocity the hit sets it off
    /* 0x18 */ float VelocityY;
    /* 0x1C */ float VelocityZ;
};

// A node that rolls an instance (RTTI: cRollerNodeState, cControllerNode; SSX 3's cRollerModifier is the nearest
// class). Only what decompiled code uses is declared.
class cRollerNode : public cControllerNode, public cRigidBody, private cRollerNodeState {
public:
    cRollerNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* collide,
                const tScriptPose* end, tMakeRollerData* data);
    cRollerNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRollerNode();
    virtual void update();
    virtual void func_00186DC8(); // SSX 3's render
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual int func_00122CA0();
    virtual void func_00122C98();
    virtual void func_00122C90();
    void expire(const bool runscript);
    virtual void loseFocus();
    // Sends it off with a velocity (nothing in SSX 3 is like it).
    void func_0013DBE8(t4Vector& velocity);
    // SSX 3's name: the hit of a rider that sets it off.
    void Collision(const tCollideInfo* info, const tScriptPose* intersect);
    tPose func_00125438();                      // where the instance is
    void updateMOI();                           // SSX 3's name: turns the inverse inertia with the body
    void func_00125AC0(const t4Vector& offset); // moves the body, its spheres and its box
    void func_00125B30();                       // the hits with the terrain and the instances
    void func_001260D0(cControllerNode* node);  // the hit with another instance
    void func_001261F8(cBoarder* rider);        // set off by a rider, or by 0
    void func_00126378(cRollerNode* other);     // the hit with another roller
    float func_0012F078();
    float func_0012F080();
    bxSphereTree* func_0012F088();

    /* 0x150 */ bxSphereTree Unknown150;
    /* 0x2A0 */ t4Vector Unknown2A0;
    /* 0x2B0 */ t4Vector Unknown2B0;
    /* 0x2C0 */ cBroadPhaseBox Unknown2C0;
};

// A timer node's saved state. Size 0x10.
class cTimerNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
};

// What a script asks for to make a timer node (descriptive name).
struct tMakeTimerData : tMakeNodeData {
    /* 0x08 */ float Unknown0C; // seconds
    /* 0x0C */ float Unknown10; // seconds
};

// A node that runs two timers (RTTI: cTimerNodeState, cControllerNode).
class cTimerNode : public cControllerNode, private cTimerNodeState {
public:
    virtual ~cTimerNode();
    cTimerNode(const int bucket, tInstanceRecord* inst, tMakeTimerData* data);
    cTimerNode(const int bucket, cBxReplayFrame* data);
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A rail node's saved state. Size 0x14.
// The rail a rail node switches, as the script data has it (descriptive name). Copied whole, unaligned. Size 0x4.
struct tRailNodeRail {
    /* 0x0 */ short Unknown0;
    /* 0x2 */ unsigned short Rail; // its id
};

class cRailNodeState : public cReplayRecordHeader { // size 0x14, marker 0xDEADBF13 when written
public:
    /* 0x08 */ tRailNodeRail StateRail;
    /* 0x0C */ int StateTime; // timer ticks until it expires
    /* 0x10 */ int StateUnknown10; // not used
};

// What a script asks for to make a rail node (descriptive name).
struct tMakeRailData : tMakeNodeData {
    /* 0x08 */ tRailNodeRail Rail;
    /* 0x0C */ int Enable;
    /* 0x10 */ float Time; // seconds
};

// A node that switches a rail on or off and expires (RTTI: cRailNodeState, cControllerNode).
class cRailNode : public cControllerNode, private cRailNodeState {
public:
    cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data);
    cRailNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailNode();
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    void func_00127188(); // switches the rail on
    void func_001271B8(); // switches it off
    void writeToReplayFrame(cBxReplayFrame* data);
};

// A boost node's saved state. Size 0x40.
class cBoostNodeState : public cReplayRecordHeader { // size 0x40, marker 0xDEADBEFA when written
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector Boost; // the direction it pushes
    /* 0x20 */ float MaxSpeed; // negative for type 2
    /* 0x24 */ float Drag; // below 0 the node drags instead of boosting
    /* 0x28 */ int BoostTime; // timer ticks
    /* 0x2C */ int Time;
    /* 0x30 */ int Type;
    /* 0x34 */ char StateUnknown34[0xC];
};

// What a script asks for to make a boost node (SSX 3's tMakeBoostData with the type a short at 0xC).
struct tMakeBoostData {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ short Type;
    /* 0x0C */ float BoostTime;
    /* 0x10 */ float Drag;
    /* 0x14 */ float MaxSpeed;
    /* 0x18 */ float BoostX;
    /* 0x1C */ float BoostY;
    /* 0x20 */ float BoostZ;
};

// Size 0x100.
class cBoostNode : public cControllerNode, public cBoostNodeState {
public:
    cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data);
    cBoostNode(const int bucket, cBxReplayFrame* data);
    ~cBoostNode();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    // The names of slots 27 to 29 are SSX 3's.
    virtual void applyBoost(cBoarder* rider);
    virtual void boostStart();
    virtual void boostEnd();
    virtual void update();

    /* 0x70 */ cBroadPhaseBox Unknown70;
};

class cLapBoostNodeState : public cReplayRecordHeader { // size 0x40, marker 0xDEADBF0D when written
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ float StateMaxSpeed; // SSX 3's MaxSpeed and Drag (cBoostNode)
    /* 0x24 */ float StateDrag;
    /* 0x28 */ short StateUnknown28[6]; // Unknown114 of each rider when the node was made
    /* 0x34 */ short StateUnknown34[6]; // one for each rider
};

// What a script asks for to make a lap boost node (descriptive name).
struct tMakeLapBoostData : tMakeNodeData {
    /* 0x08 */ float Unknown0C;
    /* 0x0C */ float Unknown10;
    /* 0x10 */ float X;
    /* 0x14 */ float Y;
    /* 0x18 */ float Z;
};

class cLapBoostNode : public cControllerNode, private cLapBoostNodeState {
public:
    cLapBoostNode(const int bucket, tInstanceRecord* inst, tMakeLapBoostData* data);
    cLapBoostNode(const int bucket, cBxReplayFrame* data);
    ~cLapBoostNode();
    void expire(const bool runscript);
    virtual void loseFocus();
    virtual void update();
    virtual void func_00186DC8(); // SSX 3's render
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x70 */ cBroadPhaseBox Unknown70;
};

// A random boost node's saved state. Size 0x90.
class cRandomBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ t4Vector StateUnknown20[6]; // a float at the start of each, for each rider
    /* 0x80 */ char StateUnknown80[6];
    /* 0x86 */ char StateUnknown86[0xA];
};

// What a script asks for to make a random boost node (a boost node's data and a vector; descriptive name).
struct tMakeRandomBoostData : tMakeBoostData {
    /* 0x24 */ float X;
    /* 0x28 */ float Y;
    /* 0x2C */ float Z;
};

class cRandomBoostNode : public cBoostNode, private cRandomBoostNodeState {
public:
    virtual ~cRandomBoostNode();
    cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data);
    cRandomBoostNode(const int bucket, cBxReplayFrame* data);
    virtual void boostStart();
    virtual void boostEnd();
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyBoost(cBoarder* rider);
};

// Written to the replay after the node's own state: 0x18 bytes of an unnamed global.
extern int D_0031D338[6];

// A tube-end boost node's saved state. Size 0xC0.
class cTubeEndBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10[3];
    /* 0x40 */ t4Vector StateUnknown40[6]; // a float at the start of each, for each rider
    /* 0xA0 */ float StateUnknownA0[3];
    /* 0xAC */ char StateUnknownAC[6];
    /* 0xB2 */ char StateUnknownB2[0xE];
};

// What a script asks for to make a tube-end boost node (descriptive name).
struct tMakeTubeEndBoostData : tMakeBoostData {
    /* 0x24 */ float Unknown28[12];
};

class cTubeEndBoostNode : public cBoostNode, private cTubeEndBoostNodeState {
public:
    virtual ~cTubeEndBoostNode();
    cTubeEndBoostNode(const int bucket, tInstanceRecord* inst, tMakeTubeEndBoostData* data);
    cTubeEndBoostNode(const int bucket, cBxReplayFrame* data);
    virtual void boostStart();
    virtual void boostEnd();
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyBoost(cBoarder* rider);
};

class cZBoostNodeState : public cReplayRecordHeader { // size 0x40, marker 0xDEADBF26 when written
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ float StateMaxSpeed; // SSX 3's MaxSpeed and Drag (cBoostNode)
    /* 0x24 */ float StateDrag;
    /* 0x28 */ char StateUnknown28[4];
    /* 0x2C */ float StateUnknown2C; // the height it lifts the riders to
    /* 0x30 */ char StateUnknown34[6]; // whether each rider is being lifted
    /* 0x36 */ char StateUnknown36[0xA];
};

// What a script asks for to make a Z boost node (descriptive name; Tricky only).
struct tMakeZBoostData {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ float Drag;
    /* 0x0C */ float MaxSpeed;
    /* 0x10 */ float BoostX;
    /* 0x14 */ float BoostY;
    /* 0x18 */ float BoostZ;
    /* 0x1C */ float Unknown20;
};

class cZBoostNode : public cControllerNode, private cZBoostNodeState {
public:
    cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data);
    cZBoostNode(const int bucket, cBxReplayFrame* data);
    ~cZBoostNode();
    virtual void update();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x70 */ cBroadPhaseBox Unknown70;
};

// A UV scroll node's saved state. Size 0x20 (SSX Tricky's has one more member).
class cUVScrollNodeState : public cReplayRecordHeader { // size 0x20, marker 0xDEADBF23 when written
public:
    /* 0x08 */ int StateUnknown08; // the type, from the script data
    /* 0x0C */ int StateUnknown0C; // timer ticks until it expires
    /* 0x10 */ t2Vector UVOffset; // set by signals 5 and 6 (SSX 3's cUVScrollModifier::UV)
    /* 0x18 */ float StateUnknown18; // seconds since it last started or stopped
    /* 0x1C */ int StateUnknown1C; // whether it is scrolling
};

// What a script asks for to make a UV scroll node (descriptive name; its values are read through the pointer the
// node keeps at 0x4C).
struct tMakeUVScrollData {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ int Unknown0C;
    /* 0x0C */ float ScrollU;
    /* 0x10 */ float ScrollV;
    /* 0x14 */ float TimeOn;
    /* 0x18 */ float TimeOff;
    /* 0x1C */ float Unknown20;
};

// This game's world models are not SSX Tricky's tModelRecord. The four types below are what the nodes of this file
// read of them (descriptive names): an instance holds its model's index at 0xCC, the course's table of models is at
// 0x18 of D_00299CC8 (which the copied header calls SphereTrees) and its materials are at 0x20 (PolyModelMeshes
// there).
// A doubleword of a mesh's packet (descriptive name).
struct tUVScrollPacketWord {
    /* 0x0 */ long Value;
};

struct tUVScrollMesh {
    /* 0x00 */ t3Vector Min; // its box
    /* 0x0C */ t3Vector Max;
    /* 0x18 */ char Unknown18[0xC];
    /* 0x24 */ int Material; // its index in the course's materials
    /* 0x28 */ char Unknown28[0xC];
    /* 0x34 */ tUVScrollPacketWord* Unknown34; // the two doublewords of its packet that hold the UV offset
};

struct tUVScrollModel {
    /* 0x00 */ int NumMeshes;
    /* 0x04 */ int Flags; // cMeshAnimNode draws it with bit 0 off
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ float Unknown10; // the fence and the flag divide by it: the scale of the model's points
    /* 0x14 */ char Unknown14[0x10];
    /* 0x24 */ tUVScrollMesh* Meshes[1]; // NumMeshes of them
};

// Size 0x8.
struct tUVScrollModelEntry {
    /* 0x0 */ tUVScrollModel* Model;
    /* 0x4 */ int Unknown4;
};

// A material of the course. Size 0xC.
struct tWorldMaterial {
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ short Texture;
    /* 0x6 */ short TexFlip; // the id of its texture flip, -1 for none
    /* 0x8 */ char Unknown8[4];
};

// The textures a material flips through (what func_00223350 gives for a flip's id).
struct tTexFlipRecord {
    /* 0x0 */ int NumTextures;
    /* 0x4 */ unsigned short Textures[1];
};
tTexFlipRecord* func_00223350(cAIUnknownRefMan* man, int id);

// Descriptive names: the course's model of an instance, and the course's materials.
inline tUVScrollModel* getWorldModel(const tInstanceRecord* inst)
{
    return reinterpret_cast<tUVScrollModelEntry*>(D_00299CC8.SphereTrees)[inst->UnknownCC].Model;
}
inline tWorldMaterial* getWorldMaterials() { return reinterpret_cast<tWorldMaterial*>(D_00299CC8.PolyModelMeshes); }

// A node that scrolls UVs (RTTI: cUVScrollNodeState, cControllerNode). Size 0x64.
class cUVScrollNode : public cControllerNode, private cUVScrollNodeState {
public:
    cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data);
    cUVScrollNode(const int bucket, cBxReplayFrame* data);
    virtual ~cUVScrollNode();
    virtual void func_00122C68(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    virtual void update();
    void func_00128870();
    void func_00186DC8();
    void func_00128E08(int* meshes, int count); // draws it with only these meshes scrolled
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x4C */ tMakeUVScrollData* Unknown50;
    /* 0x50 */ t2Vector UVScroll; // SSX 3's name; from the script data, then set by signals 1 and 2
    /* 0x58 */ float TimeOn; // signal 3
    /* 0x5C */ float TimeOff; // signal 4
    /* 0x60 */ int Unknown64; // how many meshes the instance's model has
};

// A flip of texture frames on a world instance (RTTI name; SSX 3's cTexFlipModifier does the same job). The nodes
// that flip textures embed one. This game's keeps up to four of the model's materials that flip, and swaps their
// textures only while the instance is drawn. Size 0x30.
class cTexFlip {
public:
    cTexFlip();
    void func_00129170(tInstanceRecord* inst, int texIndex); // finds the instance's flipping materials
    void func_00129308(int* meshes, int* count); // lists the model's meshes whose material flips (up to 9)
    void func_001293C8(int index); // picks the texture to show
    void func_00129498(int* saved); // puts the flip's texture in the materials; saved gets what they had
    void func_00129510(int* saved); // puts those back
    void func_00129548(); // draws the instance
    void func_001295F8();
    int getNumTextures() const { return Flips[0]->NumTextures; } // SSX 3's name

    /* 0x00 */ tInstanceRecord* Instance;
    /* 0x04 */ int TexIndex;
    /* 0x08 */ int NumMaterials;
    /* 0x0C */ tTexFlipRecord* Flips[4];
    /* 0x1C */ tWorldMaterial* Materials[4];
    /* 0x2C */ virtual ~cTexFlip();
};

class cTexFlipNodeState : public cReplayRecordHeader { // size 0x20, marker 0xDEADBF1E when written
public:
    /* 0x08 */ int StateUnknown0C; // timer ticks until it expires
    /* 0x0C */ float StateUnknown10; // goes up by the rate; a new texture each time it passes 1
    /* 0x10 */ float StateUnknown14; // the rate
    /* 0x14 */ int StateUnknown1C; // the texture
    /* 0x18 */ int StateUnknown20; // set to go backwards; the constructor leaves it as it is
    /* 0x1C */ int StateUnknown28; // set to pick textures at random
};

// What a script asks for to make a texture flip node (descriptive name).
struct tMakeTexFlipData {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ int StartId; // below zero for a random start; -2 for random textures
    /* 0x0C */ int Unknown10;
    /* 0x10 */ float Unknown14; // textures a second
    /* 0x14 */ float Unknown18; // seconds until it expires
};

// Size 0x7C.
class cTexFlipNode : public cControllerNode, private cTexFlipNodeState {
public:
    virtual ~cTexFlipNode();
    virtual void func_00122C68(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data);
    cTexFlipNode(const int bucket, cBxReplayFrame* data);
    virtual void update();
    virtual void func_00186DC8(); // SSX 3's render
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x4C */ cTexFlip Unknown58;
};

// A UV scroll and texture flip node's saved state. Size 0x18. It comes first in the layout; the UV scroll node
// that follows at 0x18 carries the vtable pointer.
class cUVScrollTexFlipNodeState : public cReplayRecordHeader { // size 0x18, marker 0xDEADBF24 when written
public:
    /* 0x08 */ float StateFlipTime; // as cTexFlipNodeState's
    /* 0x0C */ float StateFlipRate; // the rate
    /* 0x10 */ int StateFlipTexture; // the texture
    /* 0x14 */ int StateFlipRandom; // set to pick textures at random
};

// What a script asks for to make one (descriptive name).
struct tMakeUVScrollTexFlipData : tMakeUVScrollData {
    /* 0x20 */ int StartId; // below zero for a random start
    /* 0x24 */ float Unknown28; // textures a second
};

// Size 0xD4.
class cUVScrollTexFlipNode : private cUVScrollTexFlipNodeState, public cUVScrollNode {
public:
    virtual ~cUVScrollTexFlipNode();
    virtual void update();
    void func_00186DC8();
    void signal(int signal, float arg);
    cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data);
    cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x7C */ cTexFlip Unknown90;
    /* 0xAC */ int Unknown308; // how many meshes flip
    /* 0xB0 */ int Unknown30C[9]; // which ones
};

// A fence node's saved state. Size 0x1C.
class cFenceNodeState : public cReplayRecordHeader { // size 0x1C, marker 0xDEADBF03 when written
public:
    /* 0x08 */ float Force;
    /* 0x0C */ float ForceMax;
    /* 0x10 */ float ForceStep;
    /* 0x14 */ int NextPropTime; // timer ticks until the wave reaches the next fence
    /* 0x18 */ int PrevPropTime;
};

// What a script asks for to make a fence node (SSX 3's tMakeFenceData).
struct tMakeFenceData : tMakeNodeData {
    /* 0x08 */ int Type;
    /* 0x0C */ float Flexibility;
};

// A column of a fence mesh's points, as its packet takes them (descriptive name). Size 0xC.
struct tFenceColumn {
    void setBase(short x, short y, short z)
    {
        Base[0] = x;
        Base[1] = y;
        Base[2] = z;
    }
    void setTop(short x, short y, short z)
    {
        Top[0] = x;
        Top[1] = y;
        Top[2] = z;
    }

    /* 0x0 */ short Base[3];
    /* 0x6 */ short Top[3];
};

// What a fence or a flag draws in this game (unnamed; made and freed by the object at 0x34 of the game).
struct tFenceMesh {
    // Takes the instance's mesh apart: sixteen points along each of its two edges.
    void func_001BFF98(tInstanceRecord* inst, t4Vector* top, t4Vector* base);
    tFenceColumn* func_001C06D0(); // the seventeen columns to fill in
    void func_001C06F0(const tInstanceRecord* inst, const t4Matrix* matrix); // draws it

    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ t4Vector Unknown40; // a hit's direction is dotted with it: the mesh's normal
};

// The object at 0x34 of the game that owns those meshes (unnamed; cGame::Unknown3C in src/main/game.h, a void pointer there).
class cUnknownGame34 {
public:
    tFenceMesh* func_001BFE80(); // makes one, or gives 0
    void func_001BFED8(tFenceMesh* mesh); // frees one
};

float func_00218240(float angle); // the sine

// A sine wave's first quarter in steps of ten degrees: the bend of a fence along its length.
extern float D_00277BC0[9];

// Size 0x370.
class cFenceNode : public cControllerNode, private cFenceNodeState {
public:
    virtual ~cFenceNode();
    cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, const tCollideInfo* collide);
    cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, bool next, float force);
    cFenceNode(const int bucket, cBxReplayFrame* data);
    void setupFence();
    void update();
    void makeNeighbour(tInstanceRecord* pInst, bool bNext);
    void neighbourCollide(bool bNext, float force);
    void updateGrid();
    void func_00186DC8();
    virtual void func_00122C68(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void setForce(float force);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x48 */ int Type; // from the script data; 1 moves the base too
    /* 0x4C */ float Flexibility;
    /* 0x50 */ tMakeFenceData* FenceData;
    /* 0x54 */ tFenceMesh* GridMesh;
    /* 0x60 */ t4Vector Top[16]; // descriptive names: the edge that always moves and the one that is fixed
    /* 0x160 */ t4Vector Base[16];
    /* 0x260 */ tInstanceRecord* NextInstance;
    /* 0x264 */ tInstanceRecord* PrevInstance;
    /* 0x270 */ t4Vector Offsets[16]; // how far each point is pushed (descriptive name)
};

// A flag node's saved state. Size 0x14.
class cFlagNodeState : public cReplayRecordHeader { // size 0x14, marker 0xDEADBF04 when written
public:
    /* 0x08 */ float StateHeight; // the wave's height
    /* 0x0C */ float StateUnknown44; // the phase: goes up by Unknown3C every update and wraps at 1
    /* 0x10 */ int StateUnknown08; // timer ticks until it expires
};

// What a script asks for to make a flag (SSX 3 naming style, as tMakeFenceData).
struct tMakeFlagData : tMakeNodeData {
    /* 0x08 */ int Type;
    /* 0x0C */ float Unknown10; // waves per second; -1 for a random value
    /* 0x10 */ float Unknown14; // the wave's height; -1 for a random value
    /* 0x14 */ float Time; // in seconds
};

// Size 0x350.
class cFlagNode : public cControllerNode, private cFlagNodeState {
public:
    virtual ~cFlagNode();
    cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data);
    cFlagNode(const int bucket, cBxReplayFrame* data);
    void update();
    void func_0012AE78(); // sets it up from the script data and makes the mesh
    void func_00186DC8();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x40 */ int Type; // 0: the wave runs from the first point; otherwise from the last
    /* 0x44 */ float Unknown3C; // added to the state's phase every update
    /* 0x48 */ tMakeFlagData* FlagData;
    /* 0x4C */ tFenceMesh* GridMesh;
    /* 0x50 */ t4Vector Top[16]; // as cFenceNode's
    /* 0x150 */ t4Vector Base[16];
    /* 0x250 */ t4Vector Offsets[16];
};

// A cracked node's saved state, written to the replay as one block. Size 0x14.
class cCrackedNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ float StateUnknown10;
};

// What a script asks for to make a cracked node (descriptive name).
struct tMakeCrackedData : tMakeNodeData {
    /* 0x08 */ float Time; // seconds
    /* 0x0C */ float Unknown10;
};

// A node that moves pieces of the world. RTTI lists cCrackedNodeState before cControllerNode, but as in
// cCounterNode the controller node comes first in the layout.
class cCrackedNode : public cControllerNode, private cCrackedNodeState {
public:
    cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tCollideInfo* collide);
    cCrackedNode(const int bucket, cBxReplayFrame* data);
    virtual ~cCrackedNode();
    virtual void update();
    virtual void func_00186DC8(); // SSX 3's render
    virtual void func_00122C68(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void func_0012B788(const tCollideInfo* collide);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    void expire(const bool runscript);
    void loseFocus();

    /* 0x40 */ cTexFlip Unknown40;
};

// What a script asks for to make a debounce node (SSX 3's tMakeDebounceData; only the time is used so far).
struct tMakeDebounceData {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ float Time;
};

// A node that ignores further collisions for a while (SSX 3 cDebounceNode; Tricky's has no type). Its
// RTTI lists no state class.
class cDebounceNode : public cControllerNode {
public:
    virtual ~cDebounceNode();
    cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data);
    cDebounceNode(const int bucket, cBxReplayFrame* data);
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ int Life; // timer ticks left; expires at 0
};

// A world instance as the scripts name it (descriptive name): func_002237F8 looks the index up in a section's
// instances. Copied whole, unaligned. Size 0x4.
struct tInstanceId {
    /* 0x0 */ unsigned short Section;
    /* 0x2 */ unsigned short Index;
};
tInstanceRecord* func_002237F8(cObjUnknown346488* table, tInstanceId ref);

// What a script asks for to make a crowd box node, and what it then adds to one (slot 26): a kind of spectator
// (descriptive name). The node is made from the depth alone; the kinds it is given carry the rest.
struct tMakeCrowdBoxData : tMakeNodeData {
    /* 0x08 */ float Depth; // the distance between the rows, in metres
    /* 0x0C */ int Type; // 2: one spectator wide, 1: two, anything else: four
    /* 0x10 */ float Chance; // of 1000, cumulative over the kinds of a type
    /* 0x14 */ tInstanceId Frames[9]; // the instance whose model is drawn for each frame of the animation
};

// One piece of a row of the crowd (descriptive name). Size 0x20.
struct tCrowdBlock {
    /* 0x00 */ short Kind; // which of the row's kinds
    /* 0x02 */ short Frame; // of its animation; a new kind is picked when it is back at 0
    /* 0x04 */ short Texture[2]; // the picture of each of its two meshes
    /* 0x10 */ t4Vector Position;
};

// A row of the crowd (descriptive name). Size 0xA0.
struct tCrowdRow {
    /* 0x00 */ short Width; // how many blocks a model covers: 1, 2 or 4
    /* 0x02 */ short NumModels; // 4 / Width
    /* 0x04 */ short NumKinds;
    /* 0x06 */ short Visible;
    /* 0x10 */ tCrowdBlock Blocks[4];
    /* 0x90 */ tMakeCrowdBoxData** Kinds;
};

// The three matrices a world instance starts with, as func_001BE6D8 reads them (descriptive name). They are copied
// eight bytes at a time, so they are not t4Matrix, which copies by quadwords. Size 0x40.
struct __attribute__((aligned(16))) tCrowdMatrix {
    /* 0x00 */ float M[4][4];
};

// Descriptive names: a t4Matrix read as one, and its position set from a vector, float by float.
inline const tCrowdMatrix& asCrowdMatrix(const t4Matrix& m) { return reinterpret_cast<const tCrowdMatrix&>(m); }
inline void setCrowdPosition(tCrowdMatrix& m, const t4Vector& position)
{
    m.M[3][0] = position.Vector.X;
    m.M[3][1] = position.Vector.Y;
    m.M[3][2] = position.Vector.Z;
    m.M[3][3] = position.Vector.W;
}

class cCrowdBoxNodeState : public cReplayRecordHeader { // size 0x24, marker 0xDEADBF00 when written
public:
    /* 0x08 */ int StateNumSingles; // how many kinds of each type it was given
    /* 0x0C */ int StateNumDoubles;
    /* 0x10 */ int StateNumQuads;
    /* 0x14 */ int StateActive; // set by signal 1
    /* 0x18 */ int StateUnknown18; // not used
    /* 0x1C */ int StateDetail; // 0 (near) to 5: which type each row is drawn with
    /* 0x20 */ float StateDepth;
};

// This game's crowd: three rows of four blocks of spectators in front of an instance, drawn with the models of
// other instances and animated by swapping them. Nothing of it is SSX Tricky's cCrowdBoxNode. Size 0x360.
class cCrowdBoxNode : public cControllerNode, private cCrowdBoxNodeState {
public:
    virtual ~cCrowdBoxNode();
    virtual void update();
    cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data);
    cCrowdBoxNode(const int bucket, cBxReplayFrame* data);
    void func_0012BA80(); // empties it
    void func_0012BB88(); // the next frame of every block
    // Slot 26 of cControllerNode (func_00122C20, declared there without the argument): adds a kind.
    virtual void func_0012BC60(tMakeCrowdBoxData* kind);
    void func_0012BCE8(); // sets it up from the instance once the kinds are in
    int func_0012C008(tCrowdRow* row); // picks a kind at random
    void func_0012C0B0(int detail); // gives each row its type
    void func_0012C290(int row); // a row of singles
    void func_0012C390(int row); // a row of doubles
    void func_0012C4A8(int row); // a row of quads
    void signal(int signal, float arg);
    void func_00186DC8();
    void func_0012C788(tCrowdRow* row); // draws a row of singles
    void func_0012C968(tCrowdRow* row); // of doubles
    void func_0012CBC8(tCrowdRow* row); // of quads
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x050 */ tCrowdMatrix Transforms[3]; // the instance's three, turned to face the other way
    /* 0x110 */ tCrowdRow Rows[3];
    /* 0x2F0 */ tMakeCrowdBoxData* Singles[4];
    /* 0x300 */ tMakeCrowdBoxData* Doubles[4];
    /* 0x310 */ tMakeCrowdBoxData* Quads[4];
    /* 0x320 */ t4Vector Origin;
    /* 0x330 */ t4Vector Across; // from one block to the next
    /* 0x340 */ t4Vector Back; // from one row to the next
    /* 0x350 */ int DrawCount; // the detail is worked out every sixteenth draw
};

class cMeshAnimNodeState : public cReplayRecordHeader { // size 0xC, marker 0xDEADBF10 when written
public:
    /* 0x08 */ int StateLife; // ticks left (SSX 3's Life, in seconds there)
};
// What a script asks for to throw an instance's meshes about (SSX 3 names).
struct tMakeMeshAnimData {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ int Type;
    /* 0x0C */ float Drag;
    /* 0x10 */ float Life; // seconds
    /* 0x14 */ float VelX;
    /* 0x18 */ float VelY;
    /* 0x1C */ float VelZ;
    /* 0x20 */ float DisperseX;
    /* 0x24 */ float DisperseY;
    /* 0x28 */ float DisperseZ;
    /* 0x2C */ float VelScale;
};
// This game's: the meshes fly apart from where the instance stands, sharing four rotations. Size 0x780.
class cMeshAnimNode : public cControllerNode, private cMeshAnimNodeState {
public:
    cMeshAnimNode(const int bucket, tInstanceRecord* inst, tMakeMeshAnimData* data, const tCollideInfo* collide,
                  cControllerNode* parent);
    cMeshAnimNode(const int bucket, cBxReplayFrame* data);
    virtual ~cMeshAnimNode();
    virtual void update();
    virtual void func_00186DC8(); // SSX 3's render
    void loseFocus();
    void expire(const bool runscript);
    void writeToReplayFrame(cBxReplayFrame* data);
    void init();

    // SSX 3's names where it has the member.
    /* 0x038 */ tquat Qrot[4]; // the rotations the meshes share
    /* 0x080 */ t4Vector Axis[4];
    /* 0x0C0 */ float Angle[4];
    /* 0x0D0 */ t4Vector Disperse;
    /* 0x0E0 */ t4Vector InitVel;
    /* 0x0F0 */ t4Vector Pos[32]; // how far each mesh has moved
    /* 0x2F0 */ t4Vector Center[32]; // the middle of each mesh's box, which it turns about (descriptive name)
    /* 0x4F0 */ t4Vector Vel[32];
    /* 0x6F0 */ int Rotation[32]; // which of the four rotations each mesh has (descriptive name)
    /* 0x770 */ int Type;
    /* 0x774 */ float Drag;
    /* 0x778 */ int Unknown6CC; // whether the meshes still move and draw
    /* 0x77C */ int Unknown6D0; // set once it has been in view; always drawn from then on
};

class cTrickTriggerNodeState : public cReplayRecordHeader { // size 0x20, marker 0xDEADBF20 when written
public:
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int StateUnknown0C;
    /* 0x10 */ int StateUnknown10;
    /* 0x14 */ int StateUnknown14; // the rider's index
    /* 0x18 */ int StateUnknown18;
    /* 0x1C */ int StateUnknown1C;
};

// What a script asks for to make a trick trigger node (descriptive name).
struct tMakeTrickTriggerData : tMakeNodeData {
    /* 0x08 */ short Unknown0C;
    /* 0x0C */ int Unknown10;
    /* 0x10 */ float Time; // seconds
};

class cTrickTriggerNode : public cControllerNode, public cTrickTriggerNodeState {
public:
    cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data, cBoarder* rider);
    cTrickTriggerNode(const int bucket, cBxReplayFrame* data);
    ~cTrickTriggerNode();
    virtual void update();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x4C */ cBoarder* Unknown4C; // the rider
    /* 0x50 */ cBroadPhaseBox Unknown50;
};

// The RTTI lists no base; the vtable and the type-info function name cBxTypeObjNode.
class cEmitterNode : public cBxTypeObjNode {
public:
    cEmitterNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data);
    cEmitterNode(const int bucket, cBxReplayFrame* data);
    virtual ~cEmitterNode();
    virtual void update();
    virtual void func_00186DC8(); // SSX 3's render
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x18 */ tInstanceRecord* Unknown18;
    /* 0x1C */ tMakeParticleData* Unknown1C;
    /* 0x20 */ tNodeEffect Effect;
};

// A node that makes particles (RTTI: cControllerNode).
class cParticleNode : public cControllerNode {
public:
    virtual ~cParticleNode();
    cParticleNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data);
    cParticleNode(const int bucket, cBxReplayFrame* data);
    void update();
    void func_00186DC8();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ tMakeParticleData* Unknown2C;
    /* 0x30 */ tNodeEffect Effect;
};

// How a camera node plays an animation (descriptive name). Times are in frames; below zero for the animation's end.
struct tCameraNodeData {
    /* 0x00 */ float Start;
    /* 0x04 */ float End;
    /* 0x08 */ float Speed;
    /* 0x0C */ int Reverse; // 1 to play from the end
    union {
        /* 0x10 */ int Animation; // its index
        /* 0x10 */ char* Name; // its name, for the constructor without script data
    };
};

// What a script asks for to make a camera node (descriptive name).
struct tMakeCameraHeader {
    /* 0x00 */ char Unknown00[8];
};
struct tMakeCameraData : tMakeCameraHeader, tCameraNodeData {
};

// Descriptive name: the animation a camera node plays, as the course data keeps it.
struct tCameraAnimation {
    /* 0x00 */ char Unknown00[0x50];
    /* 0x50 */ float Length; // frames
    /* 0x54 */ tAnimRecord* Record;
};

// A camera node's state (RTTI name). Size 0xAC.
class cCameraNodeState : public cReplayRecordHeader {
public:
    ~cCameraNodeState();
    void func_00149338(float& focalLength) const;
    void func_00149348(t3Vector& angles) const;
    void func_00149380(t4Vector& position) const;

    /* 0x08 */ float Start; // seconds
    /* 0x0C */ float End;
    /* 0x10 */ float Speed; // seconds a tick
    /* 0x14 */ float Time;
    /* 0x18 */ int Finished;
    /* 0x1C */ cCamAnimFrame Frame;
};

// A node that plays a camera animation (RTTI: cCameraNodeState, cBxTypeObjNode).
class cCameraNode : public cCameraNodeState, public cBxTypeObjNode {
public:
    cCameraNode(const int bucket, tMakeCameraData* data);
    cCameraNode(const int bucket, const tCameraNodeData* params);
    virtual ~cCameraNode();
    virtual void update();
    virtual void func_00186DC8();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    virtual void func_00148550(); // updates the frame to Time
    void func_00148350(const tCameraNodeData* params); // starts the animation

    /* 0xC4 */ tCameraAnimation* Animation;
};

// A collide emitter node's saved state. Size 0x40.
class cCollideEmitterNodeState : public cReplayRecordHeader { // size 0x40, marker 0xDEADBF28 when written
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector StateUnknown10;
    /* 0x20 */ t4Vector StateUnknown20;
    /* 0x30 */ int StateUnknown30;
    /* 0x34 */ char StateUnknown34[0xC];
};

// A node that makes emitters collide (RTTI: cCollideEmitterNodeState, cBxTypeObjNode; the state comes first in
// RTTI but after the node in the layout).
class cCollideEmitterNode : public cBxTypeObjNode, public cCollideEmitterNodeState {
public:
    cCollideEmitterNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tScriptPose* pose,
                        tMakeParticleData* data);
    cCollideEmitterNode(const int bucket, cBxReplayFrame* data);
    virtual ~cCollideEmitterNode();
    void update();
    void func_00148748(); // sets the effect up from the saved position and velocity
    void func_00186DC8();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x60 */ tInstanceRecord* Unknown60;
    /* 0x64 */ tMakeParticleData* Unknown64;
    /* 0x68 */ char Unknown68[8];
    /* 0x70 */ tNodeEffect Effect;
};

// A node that plays a movie (RTTI: cControllerNode).
class cMovieNode : public cControllerNode {
public:
    cMovieNode(const int bucket, tInstanceRecord* inst, tMakeNodeData* data); // data is unused, but it is passed
    cMovieNode(const int bucket, cBxReplayFrame* data);
    ~cMovieNode();
    virtual void update();
    void func_00186DC8();
    void func_00148B28();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ int Unknown2C; // the movie, released when the node goes
};

class cRailManNode : public cBxSortObjNode {
public:
    cRailManNode(const int bucket);
    cRailManNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailManNode();
    void writeToReplayFrame(cBxReplayFrame* data);
    void func_00148ED8(int index);
    static void addRail(int id, int enable);

    /* 0x28 */ tRailInfo RailInfo[128];

    static cRailManNode* ActiveNode;
};

bool func_00148900(cBoarder* rider);

#endif /* OBJECT_RAILMANNODE_H */
