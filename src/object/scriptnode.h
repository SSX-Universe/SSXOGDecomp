// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
#ifndef OBJECT_SCRIPTNODE_H
#define OBJECT_SCRIPTNODE_H

#include "object/splinepathnode.h"
#include "common.h"
#include "object/counternode.h"
#include "object/objunknown346488.h"
#include "object/nodereplay.h"
#include "replay/recordheader.h"
#include "bxassert.h"

// Descriptive names (SSX Tricky's); only the values this game's code was seen to share.
enum tInstanceScriptEvent {
    kInstanceScript_OnGainFocus = 0, // when its group comes near a rider (startGroupInstances)
    kInstanceScript_OnCollide = 1,
    kInstanceScript_OnLoseFocus = 2,
    kInstanceScript_OnExpire = 3,
    kInstanceScript_OnTrigger = 4,
};

// A pose's pointer is saved relative to its table (descriptive names). In this game the table's address is the
// word at 0x2C of gCourseData (checked in object/scriptnode); the class in object/objunknown346488.h has Tricky's
// layout, with SphereTrees at 0x18, so the word is read by its offset here.
inline int poseTableBase(cCourseData* table) { return *reinterpret_cast<int*>(reinterpret_cast<char*>(table) + 0x2C); }
inline void makeRelative(tScriptPose& pose)
{
    pose.SphereTree = reinterpret_cast<void*>(reinterpret_cast<int>(pose.SphereTree) - poseTableBase(&gCourseData));
}
inline void makeAbsolute(tScriptPose& pose)
{
    pose.SphereTree = reinterpret_cast<void*>(poseTableBase(&gCourseData) + reinterpret_cast<int>(pose.SphereTree));
}

// Descriptive names (SSX Tricky's; its numbers are one higher from 1 on): what a script's command does (runCommand).
enum tScriptCommandType {
    kScript_MakeNode = 0,
    kScript_MakeEffect = 1,
    kScript_Signal = 2,
    kScript_Wait = 3,
    kScript_Check = 4,
    kScript_AddPoints = 5,
    kScript_RunScriptOnOther = 6,
    kScript_PlaySound = 7,
    kScript_SignalUnchecked = 8, // the same as kScript_Signal, but the script must have an instance
    kScript_Expire = 9,
    kScript_LoseFocus = 10,
    // 11: a sound of the instance's node; cBXAudio's function only asks the node for its bounds
    kScript_ResetRider = 12,
    kScript_TrickMultiplier = 13,
    kScript_BoostPowerUp = 14,
    kScript_TimeBonus = 15,
    kScript_SpeedBoost = 16,
    kScript_TrickBoost = 17
};

// Descriptive names (Tricky's): what kScript_Check asks; the script ends if it isn't so.
enum tScriptCheck { kScriptCheck_Speed = 0, kScriptCheck_Random = 1 };

// Descriptive names (Tricky's): how kScript_Check compares a speed or a random number with the command's limit.
enum tScriptLimit { kScriptLimit_AtMost = 0, kScriptLimit_AtLeast = 1 };

// Descriptive names: the effects of kScript_MakeEffect.
enum tScriptEffect {
    kScriptEffect_Emitter = 0,
    kScriptEffect_SplinePath = 1,
    kScriptEffect_CrowdBox = 2 // one more kind of spectator for the instance's crowd
};

// Descriptive names: what runCommand returns.
enum tScriptResult { kScriptResult_End = -1, kScriptResult_Wait = 0, kScriptResult_GoOn = 1 };

// Descriptive names (Tricky's): how an object of the course is tested for hits (tInstanceScripts::Method).
enum tIntersectMethod {
    kIntersect_Meshes = 1,
    kIntersect_Boxes = 2, // the boxes around its meshes
    kIntersect_SphereTrees = 3
};

// A script of the script table (unnamed): a run of commands, each starting with its type and its size.
struct tScriptCommand {
    // This game's header: the size is the halfword at 2 (cScriptNode::runCommands steps by it). Tricky has two
    // ints. The header is 8 bytes in both.
    /* 0x00 */ short Type; // a tScriptCommandType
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
    /* 0x00 */ float Mass; // a mass; 0 for an instance that can't be pushed
    /* 0x04 */ float Elasticity; // how much of a hit's speed it gives back
    /* 0x08 */ int Flags; // the instance's flags; the high half is what it starts with (descriptive name)
    /* 0x0C */ int SurfaceType; // -1 for none
    /* 0x10 */ short Method; // a tIntersectMethod
    /* 0x12 */ short ModelIndex; // an index into cCourseData's SphereTrees or PolyModelMeshes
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
    /* 0x4 */ int SurfaceType;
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

int getWScriptHeaderId(cCourseData* table, tInstanceRecord* inst, int index);
tScriptData* getWScriptScript(cCourseData* table, int script);



void startScript(int script, void* unknown);

// A script node's saved state (RTTI name), written to the replay as one piece. Size 0xB0.
class cScriptNodeState : public cReplayRecordHeader {
public:
    void write(cBxReplayFrame* data)
    {
        makeRelative(End);
        StateSize = sizeof(cScriptNodeState);
        StateMarker = kStateMarker_ScriptNode;
        data->write(reinterpret_cast<const char*>(this), sizeof(cScriptNodeState));
        makeAbsolute(End);
    }
    void read(cBxReplayFrame* data)
    {
        data->read(reinterpret_cast<char*>(this), sizeof(cScriptNodeState));
        ASSERT(StateSize == sizeof(cScriptNodeState));
        makeAbsolute(End);
    }

    /* 0x08 */ int CommandIndex;
    /* 0x0C */ int CommandOffset;
    /* 0x10 */ float Delay;
    /* 0x14 */ int ScriptId; // descriptive name; the script's number (this game only; Tricky has padding here)
    /* 0x20 */ tScriptPose Start; // if HasStart is set
    /* 0x60 */ tScriptPose End;
    /* 0xA0 */ int HasStart;
    /* 0xA4 */ int HasEnd;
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
    void writeToReplayFrame(cBxReplayFrame* data);
    void runCommands();
    int runCommand();
    void makeNode(tScriptArgCommand* command);
    void makeEffect(tScriptArgCommand* command);
    tScriptRider* getRider();

    /* 0xE0 */ tScriptData* Script; // from the script table
    /* 0xE4 */ tInstanceRecord* Instance; // the instance the script runs on, 0 for none
    /* 0xE8 */ tScriptRider* Rider;
    /* 0xEC */ int Unknown0EC;
};

#endif /* OBJECT_SCRIPTNODE_H */
