// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef OBJECT_SCRIPTNODE_H
#define OBJECT_SCRIPTNODE_H

#include "common.h"
#include "object/counternode.h"
#include "object/objunknown346488.h"
#include "object/nodereplay.h"
#include "replay/recordheader.h"
#include "bxassert.h"

// A pose's pointer is saved relative to its table (descriptive names). In this game the table's address is the
// word at 0x2C of D_00299CC8 (checked in object/scriptnode); the class in object/objunknown346488.h has Tricky's
// layout, with SphereTrees at 0x18, so the word is read by its offset here.
inline int poseTableBase(cObjUnknown346488* table) { return *reinterpret_cast<int*>(reinterpret_cast<char*>(table) + 0x2C); }
inline void makeRelative(tScriptPose& pose)
{
    pose.Unknown30 = reinterpret_cast<void*>(reinterpret_cast<int>(pose.Unknown30) - poseTableBase(&D_00299CC8));
}
inline void makeAbsolute(tScriptPose& pose)
{
    pose.Unknown30 = reinterpret_cast<void*>(poseTableBase(&D_00299CC8) + reinterpret_cast<int>(pose.Unknown30));
}

// A script of the script table (unnamed): a run of commands, each starting with its type and its size.
struct tScriptCommand {
    // This game's header: the size is the halfword at 2 (cScriptNode::func_00122F48 steps by it). Tricky has two
    // ints. The header is 8 bytes in both.
    /* 0x00 */ short Type;
    /* 0x02 */ unsigned short Size;
};
// Descriptive name: a command with numbers after its type and size. Which of them it reads, and as what, depends on
// its type. In this game they start at 4 (Tricky: 8); a command that makes a node is that node's tMake...Data, whose
// 8-byte header is the type, the size and the first number, the kind of node.
struct tScriptArgCommand : tScriptCommand {
    union tArg {
        int Integer;
        float Real;
    };
    /* 0x04 */ tArg Args[3];
};
struct tScriptData {
    /* 0x00 */ int NumCommands;
    /* 0x04 */ union {
        int CommandsOffset; // resolved to a pointer
        char* Commands;
    };
};
// A script that is found by its name (descriptive name). Size 0x18.
struct tNamedScript {
    /* 0x00 */ tScriptData Script;
    /* 0x08 */ char Name[0x10];
};
// descriptive name
struct tInstanceScripts {
    /* 0x00 */ float Unknown00; // a mass; 0 for an instance that can't be pushed
    /* 0x04 */ float Unknown04; // how much of a hit's speed it gives back
    /* 0x08 */ int Flags; // the instance's flags; the high half is what it starts with (descriptive name)
    /* 0x0C */ int SurfaceType; // -1 for none
    /* 0x10 */ short Method; // how it is intersected, as in SSX 3: 1 meshes, 2 boxes, 3 sphere trees
    /* 0x12 */ short Unknown12; // an index into cObjUnknown346488's SphereTrees or PolyModelMeshes
    /* 0x14 */ short Index;
};

// The packed sphere trees or collision meshes of one list (descriptive name). Size 0xC.
struct tPackedModels {
    /* 0x0 */ union {
        int DataOffset; // resolved to a pointer
        char* Data;
    };
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Count;
};
// What the file gives a rail (descriptive name). Size 8.
struct tRailScript {
    /* 0x0 */ unsigned int Flags; // the high half is what it starts with
    /* 0x4 */ int Unknown4;
};
// The course's .ssf file (descriptive name).
struct tCourseScripts {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ union {
        unsigned short Version; // 0x1500
        char Cookie[4];         // SSX 3's name for the same field of its files
    };
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ union {
        int IndicesOffset; // resolved to a pointer
        int (*Indices)[7];
    };
    /* 0x14 */ int NumSphereTreeLists;
    /* 0x18 */ union {
        int SphereTreeListsOffset; // resolved to a pointer
        tPackedModels* SphereTreeLists;
    };
    /* 0x1C */ int NumPolyModelLists;
    /* 0x20 */ union {
        int PolyModelListsOffset; // resolved to a pointer
        tPackedModels* PolyModelLists;
    };
    /* 0x24 */ int NumScripts;
    /* 0x28 */ union {
        int ScriptsOffset; // resolved to a pointer
        tScriptData* Scripts; // the commands follow the table
    };
    /* 0x2C */ int NumNamedScripts;
    /* 0x30 */ union {
        int NamedScriptsOffset; // resolved to a pointer
        tNamedScript* NamedScripts;
    };
    /* 0x34 */ int Unknown34;
    /* 0x38 */ union {
        int InstanceScriptsOffset; // resolved to a pointer
        tInstanceScripts* InstanceScripts;
    };
    /* 0x3C */ int NumInstances;
    /* 0x40 */ union {
        int InstanceIndicesOffset; // resolved to a pointer
        int* InstanceIndices; // for each instance its entry in InstanceScripts
    };
    /* 0x44 */ int NumRails;
    /* 0x48 */ union {
        int RailsOffset; // resolved to a pointer
        tRailScript* Rails;
    };
};

int func_00222970(cObjUnknown346488* table, tInstanceRecord* inst, int index);
tScriptData* func_002229B8(cObjUnknown346488* table, int script);

// What the script table (D_00299CC8) hands out for a script (unnamed; 0x0025FEB8 and 0x00260E68).
tScriptData* func_00260E68(cObjUnknown346488* table, int script);

// The index of the script with this name in the script table, or -1 (unnamed).
int func_00260DD8(cObjUnknown346488* table, const char* name);
// Deletes the script nodes that play this script (unnamed).
void func_0013BBC0(int script);

void func_0013BD40(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
void func_0013BAD8(const char* name);
void func_0013BB88(const char* name);
void func_00124338(int script, void* unknown);

// This game's spline path node, as far as the script interpreter needs it (Tricky's object/splinepathnode; its
// code is at 0x1E6B68 here and not split yet). Size 0xB0.
struct tSplinePathData;
class cSplinePathNode : public cBxSortObjNode {
public:
    cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data);

    /* 0x28 */ char Unknown28[0x88];
};

// A script node's saved state (RTTI name), written to the replay as one piece. Size 0xB0.
class cScriptNodeState : public cReplayRecordHeader {
public:
    void write(cBxReplayFrame* data)
    {
        makeRelative(End);
        StateSize = sizeof(cScriptNodeState);
        StateMarker = 0xDEADBF01;
        data->write(reinterpret_cast<const char*>(this), sizeof(cScriptNodeState));
        makeAbsolute(End);
    }
    void read(cBxReplayFrame* data)
    {
        data->read(reinterpret_cast<char*>(this), sizeof(cScriptNodeState));
        ASSERT(StateSize == sizeof(cScriptNodeState));
        makeAbsolute(End);
    }

    // StateSize is 0xB0 and StateMarker 0xDEADBF01 when written.
    /* 0x08 */ int Unknown38;
    /* 0x0C */ int Unknown3C;
    /* 0x10 */ float Unknown40;
    /* 0x14 */ int Unknown44; // the script's number (this game only; Tricky has padding here)
    /* 0x20 */ tScriptPose Start; // set if Flag0D0 is
    /* 0x60 */ tScriptPose End;
    /* 0xA0 */ int Flag0D0;
    /* 0xA4 */ int Flag0D4;
};

// A node that plays a camera/object script (RTTI name; the RTTI also lists cScriptNodeState before the sort node, but
// the state starts at 0x30 in retail, after the sort node's own members). Only what decompiled code uses is declared.
class cScriptNode : public cBxSortObjNode, public cScriptNodeState {
public:
    cScriptNode(const int bucket, const char* name, tScriptRider* rider, const tScriptPose* start,
                const tScriptPose* end);
    cScriptNode(const int bucket, const int script, void* unknown, tScriptRider* rider, const tScriptPose* start,
                const tScriptPose* end);
    cScriptNode(const int bucket, const int script, tScriptRider* rider, const tScriptPose* start,
                const tScriptPose* end);
    cScriptNode(const int bucket, cBxReplayFrame* data);
    virtual ~cScriptNode();
    virtual void update();
    void func_0013BA30(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void writeToReplayFrame(cBxReplayFrame* data);
    void func_00122F48();
    int func_00123098();
    void func_001234C8(tScriptArgCommand* command);
    void func_00123FB8(tScriptArgCommand* command);
    void func_0013D0B8(struct tMakeCameraData* data);
    tScriptRider* func_001243C8();

    /* 0xE0 */ tScriptData* Script; // from the script table
    /* 0xE4 */ tInstanceRecord* Unknown0E4; // the instance the script runs on, 0 for none
    /* 0xE8 */ tScriptRider* Rider;
    /* 0xEC */ int Unknown0EC;
};

#endif /* OBJECT_SCRIPTNODE_H */
