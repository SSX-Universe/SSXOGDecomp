// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "boarder.h"
#endif
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "ai/aiworld.h"
#include "camera/camera.h"
#include "path/pathsys.h"
#include "main/lessonman.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "object/objunknown346488.h"

#ifdef SKIP_ASM
#include "bx/appman.h"
#include "main/game.h"
#include "ui/overlayman.h"
#include "bxassert.h"
#include "path/pathsys.h"
extern cPathSys gPaths;
#include "path/pathsys.h"
extern cPathSys gPaths;

// The part of the game's settings object (gGameData + 0x1278, D_0027B810 by its own symbol) that the mode is in.
struct tBoarderSettings {
    /* 0x000 */ char Unknown000[0x274];
    /* 0x274 */ int Track;
    /* 0x278 */ int Mode;
};
extern tBoarderSettings D_0027B810;
static inline int getMode() { return D_0027B810.Mode; }

// The part of the table of settings and records (gGameData) read here.
struct tBoarderTable {
    /* 0x0000 */ char Unknown0000[0x14EC];
    /* 0x14EC */ int Track;
};
extern tBoarderTable gGameData;
struct tBoarderCoursePart {
    /* 0x00 */ char Unknown00[0x74];
    /* 0x74 */ int Unknown74;
};
// cGameData::func_00153F58 (main/gametable.h, which cannot be included beside main/gamedata.h): under its
// mangled name until the two declarations of the class are one.
extern "C" tBoarderCoursePart* func_00153F58__9cGameDataii(void* table, int type, int course);
cBxCamera* getCamera(int index);

// What this unit reads of a rider's entry, of the course data (gCourseData) and of the AI manager (descriptive names).
struct tBoarderEntry {
    /* 0x00 */ char Unknown00[0x12];
    /* 0x12 */ unsigned char Unknown12;
    /* 0x13 */ char Unknown13[0xA];
    /* 0x1D */ unsigned char Unknown1D;
    /* 0x1E */ char Unknown1E[2];
    /* 0x20 */ unsigned char Unknown20;
    /* 0x21 */ char Unknown21[7];
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ char Unknown30[0x14];
    /* 0x44 */ int Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ char Unknown4C[9];
    /* 0x55 */ signed char Unknown55;
    /* 0x56 */ char Unknown56[6];
    /* 0x5C */ float Unknown5C;
};
struct tBoarderCourseHeader {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ char Unknown14[0x10];
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
};
struct tBoarderCourseData {
    /* 0x000 */ tBoarderCourseHeader* Header;
    /* 0x004 */ char Unknown004[0xAE0];
    /* 0xAE4 */ int Unknown0AE4;
};

struct tBoarderAI {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ float Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ char Unknown1C[0x70];
    /* 0x8C */ int Unknown8C;
};
struct tBoarderPlayer {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[8];
    /* 0x18 */ float Unknown18;
};
void debug_printf(const char* format, ...);
int playBoarderClip(int player, int anim, int arg, int layer);

#include "render/unknown295e90.h"

// The animation player the rider holds (0x6CF4, 0x6CF8), only as far as the rider uses it: its second virtual.
class cRiderAnimPlayer {
public:
    char Unknown000[0x3D4];
    virtual void func_1();
    virtual void func_2();
};

// The rider's model object at 0x6CC (tUnknown1EE3E8 of _Unknown/tu_001EC068), only what is used here: its first
// word and its parts, which take the rider's index.
struct tRiderModelPartBase {
    int Unknown0;
    virtual void func_1();
    virtual void func_2(int index);
};
struct tRiderModelPart : public tRiderModelPartBase {
    char Unknown8[0xC];
};
struct tRiderModel {
    int Index;
    char Unknown0004[0x6584 - 4];
    tRiderModelPart* Parts;
    char Unknown6588[0x6610 - 0x6588];
    int Count;
};

// The members of a roster entry that are read here.
struct tRiderEntryView {
    char Unknown00[0x1B];
    unsigned char Unknown1B;
    char Unknown1C[0x28 - 0x1C];
    int Unknown28;
    int Unknown2C;
};

// The race that is set up: the part of the game's settings object (gGameData) from 0x1278.
struct tRiderRace {
    int Count;
    char Unknown004[0x274];
    int Mode;
};
struct tRiderSettingsView {
    char Unknown0000[0x1278];
    tRiderRace Race;
};
static inline tRiderRace& riderRace(tBoarderTable& table) { return reinterpret_cast<tRiderSettingsView&>(table).Race; }

// A row of a matrix copied component by component (descriptive name).
static inline t4Vector axisOf(const t4Matrix& matrix, int row)
{
    return t4Vector(matrix.Rows[row].Vector.X, matrix.Rows[row].Vector.Y, matrix.Rows[row].Vector.Z,
                    matrix.Rows[row].Vector.W);
}

// Unnamed functions this file calls; the anim player ones take the player alone.
extern "C" {
void func_00151390(void* player);
void func_00151438(void* player);
void func_00151588(void* player);
void func_00151630(void* player);
void func_001516D8(void* player);
void func_00151780(void* player);
void func_00151828(void* player);
}
void func_001512F0(void* player);
void func_001514E0(void* player);

// The replay, through an inline that asserts the game after the load.
static inline cReplay* getRiderReplay()
{
    cGame* game = D_002852F8.getGame();
    cReplay* replay = game->Replay;
    ASSERT(game != 0);
    return replay;
}

// The members of the handler's reset-wait control (at 0x850) that the rider sets.
struct tRiderResetWait {
    char Unknown00[0xC];
    float Unknown0C;
    float Unknown10;
};

// What the rider passes to its handler for the rail (func_0010A088), kept at the handler's 0x510.
struct tRiderFrame {
    t4vect Rows[3];
    float Unknown30;
};

static inline const tBoarderEntry* entryOf(const tRosterEntry* entry)
{
    return reinterpret_cast<const tBoarderEntry*>(entry);
}
// The object at 0x354 as this game's reset clears it.
struct tRiderCell {
    void clear()
    {
        Unknown00 = 0;
        Unknown0C = 0xFFFF;
        Unknown14 = 0;
        Unknown04 = 0;
        Unknown06 = 0;
        Unknown08 = 0xFFFF;
        Unknown0A = 0xFFFF;
        Unknown10 = 0;
    }
    void* Unknown00;
    short Unknown04;
    short Unknown06;
    unsigned short Unknown08;
    unsigned short Unknown0A;
    unsigned short Unknown0C;
    int Unknown10;
    int Unknown14;
};
// The member of the scoring state the rider sets itself.
struct tRiderScoring {
    char Unknown000[0x1A0];
    cBoarder* Rider;
};

// Descriptive name: the sixteen elements written column by column.
static inline void setIdentity(t4Matrix& m)
{
    m.Rows[0].Vector.X = 1.0f;
    m.Rows[1].Vector.X = 0.0f;
    m.Rows[2].Vector.X = 0.0f;
    m.Rows[3].Vector.X = 0.0f;
    m.Rows[0].Vector.Y = 0.0f;
    m.Rows[1].Vector.Y = 1.0f;
    m.Rows[2].Vector.Y = 0.0f;
    m.Rows[3].Vector.Y = 0.0f;
    m.Rows[0].Vector.Z = 0.0f;
    m.Rows[1].Vector.Z = 0.0f;
    m.Rows[2].Vector.Z = 1.0f;
    m.Rows[3].Vector.Z = 0.0f;
    m.Rows[0].Vector.W = 0.0f;
    m.Rows[1].Vector.W = 0.0f;
    m.Rows[2].Vector.W = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
}
// The mirroring of the animation player and the turn that goes with it.
struct tRiderHeading {
    char Unknown00[0xC];
    int Mirrored;
    char Unknown10[8];
    float Offset;
};
// The parts of the handler the placing clears.
struct tRiderRing {
    void clear()
    {
        Unknown1C0 = 0;
        Unknown1C4 = 0;
    }
    char Unknown000[0x1C0];
    int Unknown1C0;
    int Unknown1C4;
    char Unknown1C8[0x18];
};
struct tRiderHandlerClear {
    char Unknown000[0x20];
    tRiderRing Unknown020;
    tRiderRing Unknown200;
    char Unknown3E0[0x71C - 0x3E0];
    int Unknown71C;
};

struct tRiderMatrix {
    t4Vector zAxis() const
    {
        return t4Vector(Rows[2].Vector.X, Rows[2].Vector.Y, Rows[2].Vector.Z, Rows[2].Vector.W);
    }
    t4vect Rows[4];
};
static inline const tSurfData* surfaceOf(const cSurfPropCache* table, int surface)
{
    ASSERT((unsigned)surface < 0x12);
    return &table->Unknown000[surface];
}

// Four small getters of an unnamed class (slots of the vtables at 0x2A86C8 and 0x2A86F0).
class cUnknown10DE38 {
public:
    int func_0010DE38();
    int* func_0010DE40();
    int* func_0010DE48();
    int* func_0010DE50();

    char Unknown000[0x45C];
    int Unknown45C;
    int Unknown460;
};

// A record the animation code resets (func_0010E0F8).
struct tUnknown10E0F8 {
    void func_0010E0F8();

    char Unknown00[8];
    int Unknown08;
    int Unknown0C;
    float Unknown10;
    unsigned int Unknown14;
    int Unknown18;
    char Unknown1C[4];
    char Unknown20[1];
};
struct tUnknown1EAC20 {
    void func_001EACF8();
    void func_001EAC20();
};
// One of the animation player's two clip lists, and the player as its constructor sees it.
struct tUnknownList1D4 {
    char Unknown000[0x1D0];
    void* Vtable1D0;
};
struct tUnknown10DE58 {
    char Unknown000[0x20];
    tUnknownList1D4 Lists[2];
    char Unknown3C8[0x3D4 - 0x3C8];
    void* Vtable3D4;
    void* Callbacks[33];
};
extern int D_002A8700[], D_002BBD98[], D_002AE9D8[], D_002AEC58[], D_002AEC48[], D_002AEC38[], D_002AEC28[], D_002AEC18[], D_002AEC08[], D_002AEBF8[], D_002AEBE8[], D_002AEBD8[], D_002AEBB8[], D_002AEBA8[], D_002AEB98[], D_002AEB58[], D_002AEB48[], D_002AEB38[], D_002AEB28[], D_002AEB18[], D_002AEB08[], D_002AEAF8[], D_002AEAE8[], D_002AEAD8[], D_002AEAC8[], D_002AEAB8[], D_002AEAA8[], D_002AEA98[], D_002AEA88[], D_002AEA78[], D_002AEA68[], D_002AEA58[], D_002AEA48[], D_002AEA38[], D_002AEA28[], D_002AEA18[];
extern char D_002AC220[];
extern "C" void restartView(cBxCamera* camera);
struct tPatchRecord;
tPatchRecord* func_00223790(cCourseData* table, int section, int node, int patch);
extern int kTrickInputs[][3][15];
unsigned int _AIrand();
extern "C" void func_00104978(cBoarder* rider);
extern "C" {
void updateBoarderAnim(void* player, float value);
void func_0014C0F0(void* player);
void writeBoarderAnimStates(void* player, cBxReplayFrame* data);
void readBoarderAnimStates(void* player, cBxReplayFrame* data);
}
#endif

union tComputerInput {
    unsigned int Word;
};

// An unnamed table: three groups of 15 records of four words for each of the entries' Unknown5C.
extern int D_00333098[][3][60];
bool func_00196858(cAIPath* arg, float value);

void* func_00260CB8(cCourseRefMan* man, int group, int node, int patch);
// Unnamed functions of the rider's controls and handlers: they write and read what they keep at the address
// they are given to a replay frame.
// The controls' own functions the handler dispatches to by state, with the control object they work on.

#ifdef SKIP_ASM
// The unit's constant colours (nothing decompiled draws with them); the static initialiser at 0x10B248 fills them.
// 64.1%: the order and registers of the stores; the same values go to the same places.
tARGB D_002C5F00[4] = {
    tARGB(0.8f, 0.61960787f, 0.0f, 0.0f),
    tARGB(0.8f, 0.61960787f, 0.61960787f, 0.0f),
    tARGB(0.8f, 0.0f, 0.61960787f, 0.0f),
    tARGB(0.8f, 0.61960787f, 0.0f, 0.61960787f),
};
tARGB D_002C5F40(1.0f, 1.0f, 1.0f, 1.0f);
tARGB D_002C5F50(1.0f, 1.0f, 1.0f, 1.0f);
tRGB D_002C5F60(1.0f, 0.9645f, 0.0f);
tRGB D_002C5F70(1.0f, 0.4746f, 0.0f);
tRGB D_002C5F80(1.0f, 0.0758f, 0.002f);
#endif

INCLUDE_ASM("ai/boarder", __8cBoarder);
#ifdef SKIP_ASM
// 98.6%: differing rows checked against the assembly; retail steps the two pointers of the model's loop (the pose's
// member at 0x24C from 0x3E30, the skeleton from 8) in other registers and spills `this`'s member addresses to
// other stack slots.
// The constructors retail has in line here (the classes are _Unknown/tu_001EC068's).
inline tUnknown1EAAF0::tUnknown1EAAF0()
{
    tUnknown1EAAF0::func_001EADD0();
}
inline tRiderModelSkeleton::tRiderModelSkeleton()
{
    reinterpret_cast<tUnknown1EAC20*>(this)->func_001EAC20();
}
inline tRiderModelPose::tRiderModelPose()
{
    Unknown240.set(1.0f, 1.0f, 1.0f);
    Unknown23C = 0;
    Unknown24C = 0;
}
inline tUnknown1EE3E8::tUnknown1EE3E8()
{
    Unknown6580 = 0;
    Unknown6584 = 0;
    Unknown6610 = 0;
    for (int i = 0; i < 17; i++) {
        tRiderModelPose& pose = Unknown3E30[i];
        pose.Unknown24C = &Unknown0008[i];
        ASSERT(i < 17);
    }
    MEM_fill(Unknown6588, -1, sizeof(Unknown6588));
    MEM_fill(Unknown65CC, -1, sizeof(Unknown65CC));
}

cBoarder::cBoarder() : Unknown6CF4(0), Unknown6CF8(0)
{
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    Position = position;
    t4Vector velocity(0.0f, 0.0f, 0.0f, 0.0f);
    Velocity = velocity;
    AirPredictor.setRider(this);
    Unknown160 = 0.0f;
    LaunchAmount = 0.0f;
    SphereTree.setBones(DefaultBones);
    Opacity = 1.0f;
    ViewIndex = -1;
    Unknown3C = 0;
    FadeAlpha = 0.0f;
}
#endif

INCLUDE_ASM("ai/boarder", _$_8cBoarder);
#ifdef SKIP_ASM
cBoarder::~cBoarder()
{
    func_00104FA8();
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00116A18__8cBoarderi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00116A18(int flag)
{
    Unknown79C.func_002070A8();
    if (flag) {
        getUnknown46C0().func_0015EE30();
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00116A68__8cBoarderiP12tRosterEntry (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00116A68(int count, tRosterEntry* entry)
{
    Unknown460 = count;
    Unknown420 = entry->Unknown44;
    Unknown464 = entry;
    Unknown1B8 = entry->Unknown40;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00116A88__8cBoarderi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00116A88(int flag)
{
    if (flag) {
        Unknown79C.func_00123060(0x50910, 0x1388);
    } else {
        Unknown79C.func_00123060(0x927C0, 0x4E20);
    }
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_00104FA8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00104FA8()
{
    while (!D_002852F8.Unknown6F4 && !D_002913B0.func_001C3A58()) {
    }
    Model.func_001EE430();
    if (Unknown6CF4) {
        static_cast<cRiderAnimPlayer*>(Unknown6CF4)->func_2();
        Unknown6CF4 = 0;
    }
    if (Unknown6CF8) {
        static_cast<cRiderAnimPlayer*>(Unknown6CF8)->func_2();
        Unknown6CF8 = 0;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00105050__8cBoarderiP12tRosterEntry);
#ifdef SKIP_ASM
// 84.5%: differing rows checked against the assembly; the stores of the entry's two words and of the entry pointer
// are in another order, and the loop count is loaded earlier.
void cBoarder::func_00105050(int index, tRosterEntry* entry)
{
    tRiderModel* model = reinterpret_cast<tRiderModel*>(&Model);
    model->Index = index;
    AIIndex = index;
    Entry = entry;
    int first = reinterpret_cast<tRiderEntryView*>(entry)->Unknown28;
    int second = reinterpret_cast<tRiderEntryView*>(entry)->Unknown2C;
    BoardKind = second;
    IsGoofyStance = first;
    for (int i = 0; i < model->Count; i++) {
        model->Parts[i].func_2(index);
    }
}
#endif

INCLUDE_ASM("ai/boarder", initAlways__8cBoarder);
#ifdef SKIP_ASM
// 90.2%: differing rows checked against the assembly; the order of the copies of the position and of the zeroed
// members after the surface look-up differs.
// Puts the rider at the start of his AI path and resets him.
void cBoarder::initAlways()
{
    LoCheckOffset = 0.0f;
    Opacity = 1.0f;
    HiCheckOffset = 0.0f;
    NormalDivergence = 0.0f;
    LastImpactNormal = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    AirBounceyFactor = 0.0f;
    IsResetFree = 0;
    SurfaceChanged = 0;
    PrevEventMask = 0;
    EventMask = 0;
    LeanAngle = 0.0f;
    for (int i = 0; i < 50; i++) {
        setIdentity(DefaultBones[i]);
    }
    SphereTree.init(entryOf(Entry)->Unknown48);
    reinterpret_cast<tRiderCell*>(&GroundHint)->clear();

    t4Vector direction = AIPath->getPathHeading(0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    t4Vector position = t4Vector(AIPath->Start, 1.0f) +
                        getStartGateHorizOffset() * direction;
    func_00109448(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    this->func_00113180();

    SnowDensity = D_002852F8.getGame()->SnowDensity;
    CurGrab = kIS_NoGrab;
    TweakState = 0;
    GrabHoldTicks = 0;
    for (int i = 0; i < 6; i++) {
        Slots[i].CollideTick = 0;
        Slots[i].XYDist = 1e10f;
        Slots[i].Theta = 0.0f;
        Slots[i].Unknown0C = 0;
    }
    MotionState = MS_None;
    setMotionState(4);
    ControlState = 0;
    setControlState(1);

    SurfaceType = 1;
    ChatterMag = 0.0f;
    GridCell = -1;
    PrevGridCell = -1;
    const tSurfData* part = &D_002852F8.getGame()->SnowCache->Unknown000[1];
    PowderDepth1G = part->PowderDepth1G;
    PowderDepth3G = part->PowderDepth3G;
    tBoarderSettings& settings = *reinterpret_cast<tBoarderSettings*>(reinterpret_cast<char*>(&gGameData) + 0x1278);
    SurfacePos = Position;
    StartPos = t3Vector(Position.Vector.X, Position.Vector.Y, Position.Vector.Z);
    TimeWarp = 1.0f;
    BoostWarp = 0.0f;
    SpeedBoostSec = 0.0f;
    TrickBoostSec = 0.0f;
    RideHeight = 0.0f;
    GroundAmount = 0.0f;
    ForwardDistance = 0.0f;
    WalkTurn = 0.0f;
    IsRidingFakie = entryOf(Entry)->Unknown28;
    FinishTime = -1;
    PrevRanking = -1;
    RaceRanking = 0;
    CheckID = -1;
    HasTrickBoost = 0;
    DistanceLeft = MinDistanceLeft = TrackPath->BaseDistanceLeft;
    PathPos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    IntersectPos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    LapDistanceLeft = 0.0f;
    if (settings.Track == 4) {
        for (int i = 0; i < gPaths.NumTrackPaths; i++) {
            cEventPath* path = &gPaths.TrackPaths[i];
            tPathEventNode* event = path->findEvent(13);
            if (event) {
                LapDistanceLeft = path->BaseDistanceLeft - event->ParamStart;
                break;
            }
        }
        LapsLeft = 4;
    } else {
        LapsLeft = 0;
    }
    func_001067A8();
    TotalPathDistance = DistanceLeft;
    if (settings.Track == 4) {
        TotalPathDistance += gPaths.getMainPath()->BaseDistanceLeft * 3.0f;
    }
    NumCheckpoints = 0;
    BoostPowerBar = entryOf(Entry)->Unknown5C;
    AirPredictor.reset();
    cRiderMetrix* scoring = getScoring();
    scoring->evReset();
    scoring->reset();
    reinterpret_cast<tRiderScoring*>(scoring)->Rider = this;
    RailslideMode = kRSM_None;
    Unknown1E0 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", getDistanceLeft__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getDistanceLeft()
{
    if (LapsLeft == 0) {
        return DistanceLeft;
    }
    float step = gPaths.getMainPath()->BaseDistanceLeft;
    if (step <= 0.0f) {
        step = 1.0f;
    }
    if (DistanceLeft < LapDistanceLeft) {
        return LapsLeft * step + DistanceLeft;
    }
    return (LapsLeft - 1) * step + DistanceLeft;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00117170__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00117170()
{
    cBoarderAnim* object = &getUnknown46C0();
    object->Unknown24 = this;
    object->func_0015EE30();
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00117180__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00117180()
{
    getUnknown46C0().func_0015F390(1.0f);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00117190__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00117190()
{
    getUnknown46C0().func_0015F700();
}
#endif

// The matrix's third row (a member of t4Matrix in SSX 3).
static inline t4Vector getZAxis(const t4Matrix& matrix)
{
    t4Vector axis;
    axis.Quad = matrix.Rows[2].Quad;
    return axis;
}
#endif

#ifdef SKIP_ASM
extern "C" void* func_0010DE58(struct tUnknown10DE58* self);
extern "C" void* func_00151170(char* self, int character);
extern int D_002A86D8[], D_002A86B0[], D_002AEB78[], D_002AEB68[], D_002AEB88[];
// Stand-in for the player's vtable, at 0x3D4 (ai/riderplayer.h clashes with this file's own declarations).
struct tPlayerSlots {
    char Unknown000[0x3D4];
    virtual void func_slot0();
    virtual void func_slot1();
};
#endif

INCLUDE_ASM("ai/boarder", func_00105698);
#ifdef SKIP_ASM
// Makes the rider's animation player (the computer's and the player's differ in their vtables), and a second one for
// some boards.
extern "C" void func_00105698(cBoarder* rider)
{
    if (rider->Unknown6CF4) {
        return;
    }
    ASSERT(!rider->Unknown6CF8);
    if (rider->BoardKind == 2) {
        char* object = reinterpret_cast<char*>(rider) + 0x6D5C;
        func_0010DE58(reinterpret_cast<tUnknown10DE58*>(object));
        *reinterpret_cast<const void**>(object + 0x3D4) = D_002A86D8;
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(rider) + 0x71B8) = D_002AEB78;
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(rider) + 0x71BC) = D_002AEB68;
        rider->Unknown6CF4 = object;
    } else {
        char* object = reinterpret_cast<char*>(rider) + 0x6D5C;
        func_0010DE58(reinterpret_cast<tUnknown10DE58*>(object));
        *reinterpret_cast<const void**>(object + 0x3D4) = D_002A86B0;
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(rider) + 0x71B8) = D_002AEB88;
        rider->Unknown6CF4 = object;
    }
    char* player = static_cast<char*>(rider->Unknown6CF4);
    char* state = player + 0x20;
    tPlayerSlots* first = reinterpret_cast<tPlayerSlots*>(player);
    *reinterpret_cast<cBoarder**>(state + 0x3A8) = rider;
    *reinterpret_cast<tPlayerSlots**>(state + 0x3AC) = first;
    *reinterpret_cast<cBoarder**>(player + 0x1C) = rider;
    first->func_slot1();

    int kind = rider->Entry->IsGoofy;
    if (kind == 7 || kind == 1 || kind == 5 || kind == 0xF || kind == 9 || kind == 0xD) {
        char* second = static_cast<char*>(func_00151170(reinterpret_cast<char*>(rider) + 0x71C0,
                                                        rider->Entry->IsGoofy));
        char* secondState = second + 0x20;
        tPlayerSlots* other = reinterpret_cast<tPlayerSlots*>(second);
        *reinterpret_cast<cBoarder**>(secondState + 0x3A8) = rider;
        *reinterpret_cast<tPlayerSlots**>(secondState + 0x3AC) = other;
        rider->Unknown6CF8 = other;
        *reinterpret_cast<cBoarder**>(second + 0x1C) = rider;
        other->func_slot1();
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_001057D0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_001057D0()
{
    if (Unknown6CF4) {
        updateBoarderAnim(Unknown6CF4, 1.0f);
    }
    if (Unknown6CF8) {
        updateBoarderAnim(Unknown6CF8, 1.0f);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00105828__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00105828()
{
    if (Unknown6CF4) {
        func_0014C0F0(Unknown6CF4);
    }
    if (Unknown6CF8) {
        func_0014C0F0(Unknown6CF8);
    }
}
#endif

INCLUDE_ASM("ai/boarder", update__8cBoarder);
#ifdef SKIP_ASM
// 99.0%: differing rows checked against the assembly; the second copy of the matrix row is loaded in another order
// and a few registers differ.
void cBoarder::update()
{
    func_00104978(this);
    if (*reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x6C4C) == 0) {
        return;
    }
    if (!D_002852F8.getGame()->isPaused()) {
        ForwardDistance += Velocity * Forward * (TimeWarp / 60.0f);
        AirCycle.update();
        Brake.update();
        Crouch.update();
        Lean.update();
        PrewindSpin.update();
        PrewindFlip.update();
        LeanOffset.update();
        AnimLean.update();
        RailBoardTolScale.update();

        const tSurfData* surface = surfaceOf(D_002852F8.getGame()->SnowCache, SurfaceType);
        float target = 0.0f;
        if (MotionState == MS_Ground) {
            target = surface->RideHeight;
        }
        RideHeight = rateslide(RideHeight, target, 100.0f / 60.0f);
        float angle = 0.0f;
        if (BoardKind != 2 && MotionState != MS_Static) {
            const tRiderMatrix* place = reinterpret_cast<const tRiderMatrix*>(&BoardMatrix);
            angle = EA::Math::fATan2(place->zAxis() * Side, place->zAxis() * Forward);
        }
        WalkTurn = rateslide(WalkTurn, angle, 0.05235988f);
        PowderDepth1G = rateslide(PowderDepth1G, surface->PowderDepth1G, 100.0f / 60.0f);
        PowderDepth3G = rateslide(PowderDepth3G, surface->PowderDepth3G, 100.0f / 60.0f);
        float time = 0.0f;
        if (MotionState == MS_Ground) {
            time = 1.0f;
        }
        GroundAmount = rateslide(GroundAmount, time, 0.1f / 60.0f);

        SpeedBoostSec -= 1.0f / 60.0f;
        if (SpeedBoostSec <= 0.0f) {
            SpeedBoostSec = 0.0f;
        }
        TrickBoostSec -= 1.0f / 60.0f;
        if (TrickBoostSec <= 0.0f) {
            TrickBoostSec = 0.0f;
        }
        Handler->resolveMotion();

        float limit = 2930.6113f;
        if (SpeedBoostSec > 0.0f) {
            limit = 3347.2222f;
        } else if (BoostWarp > 0.0f) {
            if (BoostPowerBar > 0.66599226f) {
                limit = 3347.2222f;
            } else if (BoostPowerBar > 0.33362994f) {
                limit = 3212.4773f;
            } else if (BoostPowerBar > 0.0f) {
                limit = 3102.5244f;
            }
        }
        if (TerminalVelocity < limit) {
            TerminalVelocity = limit;
        } else {
            float slower = TerminalVelocity - 3.472222f;
            TerminalVelocity = limit < slower ? slower : limit;
        }
        if (Unknown160 > TerminalVelocity) {
            Velocity *= TerminalVelocity / Unknown160;
            Unknown160 = TerminalVelocity;
        }
        getScoring()->func_00136FC0(Unknown160);

        PrevEventMask = EventMask;
        EventMask = 0;
        func_001067A8();
        func_001065A8();
        float now = D_002852F8.getGame()->SnowDensity;
        if (EventMask & 0x100000) {
            now = 0.0f;
        }
        SnowDensity = rateslide(SnowDensity, now, 1.0f / 120.0f);
        func_00111E98();

        tComputerInput input;
        getControlCmd(&input);
        Handler->updateControl(reinterpret_cast<const tControlCmd&>(input));
        LastImpactNormal *= 0.98f;
        NormalDivergence *= 0.95603746f;
        if (NormalDivergence > 4.492007f) {
            IsResetFree = 1;
            resetToPath(101.46069f);
            NormalDivergence = 0.0f;
        }
        AirBounceyFactor *= 0.9782825f;
        if (AirBounceyFactor > 12.002146f) {
            IsResetFree = 1;
            resetToPath(101.46069f);
            AirBounceyFactor = 0.0f;
        }
        getScoring()->func_00137AD8();
        if (ControlState != 0x17) {
            func_00109DA8();
        }
        cGame* current = D_002852F8.getGame();
        int state = current->AI->CurrentAIState;
        if (state != 1 && state != 5) {
            func_0010E6D8();
        }
        updateLeanOffset();
    }
    Handler->cBoarderRender::update();
}
#endif

INCLUDE_ASM("ai/boarder", writeToReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
// 85.4%: differing rows checked against the assembly; retail writes the two animation-player flags straight into
// the buffer (ours builds them apart and copies) and stores the size and marker in another order.
void cBoarderHandler::writeToReplayFrame(cBxReplayFrame* data)
{
    static_cast<cBoarderState&>(*this).StateSize = 0x380;
    cBoarderState& state = *this;
    state.StateMarker = 0xDEADBEF8;
    data->write(reinterpret_cast<const char*>(&state), 0x380);
    int players[2] = { Unknown6CF4 != 0, Unknown6CF8 != 0 };
    data->write(reinterpret_cast<const char*>(players), 8);
    if (Unknown6CF4) {
        writeBoarderAnimStates(Unknown6CF4, data);
    }
    if (Unknown6CF8) {
        writeBoarderAnimStates(Unknown6CF8, data);
    }
    AirPredictor.writeToReplayFrame(data);
    getScoring()->func_00138460(data);
    cAirMotion::writeToReplayFrame(data);
    cGroundMotion::writeToReplayFrame(data);
    cRailSlideMotion::writeToReplayFrame(data);
    cWipeOutMotion::writeToReplayFrame(data);
    cWipeOutRecoverMotion::writeToReplayFrame(data);
    cBumpControl::writeToReplayFrame(data);
    cCruiseControl::writeToReplayFrame(data);
    cFinishLineControl::writeToReplayFrame(data);
    cGateAnticipateControl::writeToReplayFrame(data);
    cLandNormalControl::writeToReplayFrame(data);
    cNaturalAirControl::writeToReplayFrame(data);
    cPrewindControl::writeToReplayFrame(data);
    cRailSlideControl::writeToReplayFrame(data);
    cSpinControl::writeToReplayFrame(data);
    cUnknown7E0Control::writeToReplayFrame(data);
    cResetWaitControl::writeToReplayFrame(data);
    short index[2];
    index[0] = gPaths.func_0019C9A8(TrackPath);
    index[1] = gPaths.getTrackPathIndex(AIPath);
    data->write(reinterpret_cast<const char*>(index), 4);
}
#endif

INCLUDE_ASM("ai/boarder", readFromReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
// 84.7%: differing rows checked against the assembly; retail loads the animation player before the frame in the two
// reads and keeps gPaths' address in another register.
void cBoarderHandler::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderState& state = *this;
    data->read(reinterpret_cast<char*>(&state), 0x380);
    ASSERT(state.StateSize == 0x380);
    int players[2];
    data->read(reinterpret_cast<char*>(players), 8);
    if (players[0]) {
        ASSERT(Unknown6CF4 != 0);
        readBoarderAnimStates(Unknown6CF4, data);
    }
    if (players[1]) {
        ASSERT(Unknown6CF8 != 0);
        readBoarderAnimStates(Unknown6CF8, data);
    }
    AirPredictor.func_0010E648(data);
    getScoring()->func_00138488(data);
    GroundHint.func_0010DDD0();
    cAirMotion::readFromReplayFrame(data);
    cGroundMotion::readFromReplayFrame(data);
    cRailSlideMotion::readFromReplayFrame(data);
    cWipeOutMotion::readFromReplayFrame(data);
    cWipeOutRecoverMotion::readFromReplayFrame(data);
    cBumpControl::readFromReplayFrame(data);
    cCruiseControl::readFromReplayFrame(data);
    cFinishLineControl::readFromReplayFrame(data);
    cGateAnticipateControl::readFromReplayFrame(data);
    cLandNormalControl::readFromReplayFrame(data);
    cNaturalAirControl::readFromReplayFrame(data);
    cPrewindControl::readFromReplayFrame(data);
    cRailSlideControl::readFromReplayFrame(data);
    cSpinControl::readFromReplayFrame(data);
    cUnknown7E0Control::readFromReplayFrame(data);
    cResetWaitControl::readFromReplayFrame(data);
    short index[2];
    data->read(reinterpret_cast<char*>(index), 4);
    ASSERT(index[0] >= 0 && index[0] < gPaths.NumTrackPaths);
    TrackPath = &gPaths.TrackPaths[index[0]];
    ASSERT(index[1] >= 0 && index[1] < gPaths.NumAIPaths);
    AIPath = &gPaths.AIPaths[index[1]];
}
#endif

INCLUDE_ASM("ai/boarder", func_00106578__8cBoarderP10cEventPathP7cAIPath);
#ifdef SKIP_ASM
void cBoarder::func_00106578(cEventPath* first, cAIPath* second)
{
    TrackPath = first;
    AIPath = second;
    PathParam = 0;
    PrevPathParam = 0;
    PathDistXY = 0;
    AIPathIntersect.NodeID = -1;
    TrackPathIntersect.NodeID = -1;
}
#endif

INCLUDE_ASM("ai/boarder", func_001065A8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_001065A8()
{
    PrevPathParam = PathParam;
    PathParam = AIPath->intersectPath(Position, &PathPos, &PathDistXY, &AIPathIntersect);
    IntersectPos = AIPath->getPathPos(PathParam + 800.0f, 0);
    if (FinishTime < 0) {
        if (PathDistXY > 500.0f && reinterpret_cast<tBoarderAI*>(D_002852F8.getGame()->AI)->Unknown18 % 60 == 0) {
            checkAIPathSwitch(0);
        } else if (AIPath->getLength() - 200.0f < PathParam) {
            checkAIPathSwitch(1);
        } else if (AIPath->isForkInPath(PrevPathParam, PathParam)) {
            checkAIPathSwitch(0);
        }
    }
    PathHeading = EA::Math::fATan2(IntersectPos.Vector.Y - PathPos.Vector.Y, IntersectPos.Vector.X - PathPos.Vector.X);
}
#endif

INCLUDE_ASM("ai/boarder", func_001067A8__8cBoarder);
#ifdef SKIP_ASM
// Follows the event path: how far the rider is from its end, the events passed, and whether another path fits.
void cBoarder::func_001067A8()
{
    t4Vector nearest;
    float distance;
    int count = 0;
    float along = TrackPath->intersectPath(Position, &nearest, &distance, &TrackPathIntersect);
    DistanceLeft = TrackPath->BaseDistanceLeft - along;
    if (LapsLeft > 0) {
        cEventPath* path = gPaths.getMainPath();
        if (DistanceLeft - MinDistanceLeft > path->BaseDistanceLeft * 0.5f) {
            MinDistanceLeft = DistanceLeft;
        }
    }
    tPathEventNode** events;
    if (DistanceLeft < MinDistanceLeft) {
        count = TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, &events, &EventMask, 0);
        ASSERT(count < 50);
        MinDistanceLeft = DistanceLeft;
    }
    if (FinishTime < 0) {
        cEventPath* previous = TrackPath;
        if (distance > 500.0f && D_002852F8.getGame()->AI->Tick % 60 == 0) {
            checkTrackPathSwitch(0);
        } else if (TrackPath->getLength() - 200.0f < along) {
            checkTrackPathSwitch(1);
        } else if (TrackPath->isForkInPath(MinDistanceLeft, DistanceLeft)) {
            checkTrackPathSwitch(0);
        }
        if (TrackPath != previous) {
            EventMask = 0;
            TrackPathIntersect.NodeID = -1;
            along = TrackPath->intersectPath(Position, &nearest, &distance, &TrackPathIntersect);
            DistanceLeft = TrackPath->BaseDistanceLeft - along;
            if (DistanceLeft < MinDistanceLeft) {
                count += TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, &events, &EventMask, count);
                ASSERT(count < 50);
                MinDistanceLeft = DistanceLeft;
            }
        }
    }
    for (int i = 0; i < count; i++) {
        flagEventPathEvent(events[i]);
    }
}
#endif

INCLUDE_ASM("ai/boarder", checkTrackPathSwitch__8cBoarderi);
#ifdef SKIP_ASM
// Picks the event path that fits where the rider is and where he is heading. With leave set, he must change paths.
void cBoarder::checkTrackPathSwitch(int leave)
{
    t4Vector position = Position + 800.0f * !Velocity;
    cEventPath* paths[3];
    t4Vector nearest;
    float distance;
    float best = 1e37f;
    cEventPath* found = TrackPath;
    int count = gPaths.func_0019C680(position, paths, 3);
    for (int i = 0; i < count; i++) {
        if (leave && paths[i] == TrackPath) {
            continue;
        }
        float along = paths[i]->intersectPath(position, &nearest, &distance);
        if (paths[i] == TrackPath && fabsf(paths[i]->BaseDistanceLeft - DistanceLeft - along) > 1600.0f) {
            TrackPathIntersect.NodeID = -1;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = Position - nearest;
        float total = away * away + ahead * ahead;
        if (total < best) {
            found = paths[i];
            best = total;
        }
    }
    TrackPath = found;
}
#endif

INCLUDE_ASM("ai/boarder", checkAIPathSwitch__8cBoarderi);
#ifdef SKIP_ASM
// Picks the AI path that fits where the rider is and where he is heading. With leave set, he must change paths. A computer
// rider also looks at the paths' first data word: he wants 0, 50 or 100, by the race and how he is doing.
void cBoarder::checkAIPathSwitch(int leave)
{
    t4Vector position = Position + 800.0f * !Velocity;
    cAIPath* paths[6];
    t4Vector nearest;
    float distance;
    float best = 1e37f;
    cAIPath* found = 0;
    int wanted = 50;
    if (Driver == kDriver_Computer) {
        if (BoardKind == 2) {
            if (RaceRanking == 0) {
                wanted = 0;
            } else if (BoostPowerBar < 0.0f) {
                wanted = 100;
            }
        } else if (BoardKind == 0) {
            if (BoostPowerBar < 0.10337617f) {
                wanted = 100;
            } else if (RaceRanking == 2 || RaceRanking == 3) {
                wanted = 0;
            }
        } else {
            if (BoostPowerBar < 0.31186903f) {
                wanted = 100;
            } else if (RaceRanking == 3 || RaceRanking == 4) {
                wanted = 0;
            }
        }
        float skill = getSkill();
        unsigned int chance = _AIrand() % 100;
        if (chance > static_cast<unsigned int>(skill * 100.0f)) {
            wanted = 50;
        }
    }
    int count = gPaths.func_0019C4F0(position, paths, 6);
    for (int i = 0; i < count; i++) {
        if (paths[i] == AIPath && leave) {
            continue;
        }
        float along = paths[i]->intersectPath(position, &nearest, &distance);
        if (along > paths[i]->getLength() - 200.0f) {
            continue;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = Position - nearest;
        float total = away * away + ahead * ahead;
        if (Driver == kDriver_Computer) {
            int difference = paths[i]->PathAttributes - wanted;
            if (difference < 0) {
                difference = -difference;
            }
            difference = 100 - difference;
            total -= difference * 23187.357f;
        }
        if (total < best) {
            found = paths[i];
            best = total;
            if (found == AIPath) {
                found = 0;
            }
        }
    }
    if (found) {
        AIPathIntersect.NodeID = -1;
        AIPath = found;
        PathParam = found->intersectPath(Position, &PathPos, &PathDistXY, &AIPathIntersect);
        IntersectPos = AIPath->getPathPos(PathParam + 800.0f, 0);
        PrevPathParam = PathParam;
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00118C08__8cBoarderf (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// Follows the AI path to a distance ahead of the rider, changing to another one when that fits better.
void cBoarder::func_00118C08(float ahead)
{
    cAIPath* paths[6];
    t4Vector nearest;
    t4Vector position;
    float distance;
    cAIPath* found = 0;
    float best = 1e37f;
    float length = Unknown57A4->getLength();
    if (Unknown344 + ahead <= length) {
        position = Unknown57A4->getPathPos(Unknown344 + ahead, 0);
    } else {
        t4Vector direction = Unknown57A4->getPathHeading(length);
        t4Vector end = Unknown57A4->getPathPos(length, 0);
        position = end + direction * (ahead - (length - Unknown344));
    }
    int count = D_00337FB8.func_00197F08(position, paths, 6);
    for (int i = 0; i < count; i++) {
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (paths[i]->getLength() - 200.0f < along) {
            continue;
        }
        t4Vector onward = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = position - nearest;
        float total = away * away + onward * onward;
        if (total < best) {
            found = paths[i];
            best = total;
            if (found == Unknown57A4) {
                found = 0;
            }
        }
    }
    if (found) {
        Unknown57A4 = found;
        Unknown390.Unknown14 = -1;
    }
    Unknown344 = Unknown57A4->func_00197478(position, &Unknown350, &Unknown348, &Unknown390);
    Unknown360 = Unknown57A4->getPathPos(Unknown344 + 800.0f, 0);
    Unknown340 = Unknown344;
}
#endif
#endif

INCLUDE_ASM("ai/boarder", resetToPath__8cBoarderf);
#ifdef SKIP_ASM
// Puts the rider back on his path: with no other mode and others in the race, near them.
void cBoarder::resetToPath(float time)
{
    if (FinishTime >= 0 || !AIPath->func_0019C170(PathParam)) {
        return;
    }
    tRiderRace& race = riderRace(gGameData);
    if (race.Mode == 0 && race.Count >= 2) {
        float sum = -DistanceLeft;
        for (int i = 0; i < race.Count; i++) {
            sum += D_002852F8.getGame()->func_00189B78(i)->DistanceLeft;
        }
        func_00107348(sum / (race.Count - 1), time);
        return;
    }
    if (Driver == 1) {
        gpBXAudio->func_00200CA0();
    }
    reinterpret_cast<tRiderResetWait*>(reinterpret_cast<char*>(Handler) + 0x850)->Unknown10 = -1.0f;
    reinterpret_cast<tRiderResetWait*>(reinterpret_cast<char*>(Handler) + 0x850)->Unknown0C = time;
    setMotionState(MS_Static);
    setControlState(0x17);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00119218__FPv (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// Nothing calls it.
void* func_00119218(void* object)
{
    return object;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00119220__8cBoarderfi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// Descriptive name: another rider near the place this one is put at, and the plane along his way. Size 0x30.
struct tNearRider {
    /* 0x00 */ cBoarder* Rider;
    /* 0x10 */ t4Vector Side; // to the side of his way, in the ground plane
    /* 0x20 */ float Distance;
    /* 0x24 */ int IsPassed; // whether the place was moved away from him already
    /* 0x28 */ float Gap; // how far the place is from his way, to one side or the other
    /* 0x2C */ int Direction; // to which side the place was moved
};

// 98.4%, see doc/problematic_functions.md
// Puts the rider at his place on the AI path, height above the ground and in the path's direction. With avoid, beside the
// riders within 1,000 units: 200 to the side of each one's way.
void cBoarder::func_00119220(float height, int avoid)
{
    Unknown350 = Unknown57A4->getResetPos(Unknown344);
    t4Vector direction = Unknown57A4->getPathHeading(Unknown344);
    float heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    if (avoid) {
        tNearRider riders[6];
        int count = 0;
        for (int i = 0; i < gGameData.Roster.Count; i++) {
            cBoarder* other = D_00337C58->Unknown730->func_001814A8(i);
            if (other != this && ~(other->Unknown140 - Unknown350) < 1000.0f) {
                riders[count].Rider = other;
                riders[count].IsPassed = 0;
                count++;
            }
        }
        if (count) {
            for (int i = 0; i < count; i++) {
                cBoarder* other = riders[i].Rider;
                t4Vector way = !other->Unknown150;
                t4Vector across = way % t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
                t4Vector side = !across;
                riders[i].Side = side;
                riders[i].Distance = -(other->Unknown140 * side);
            }
            t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
            int isMoved = 0;
            int last = -1;
            while (true) {
                float nearest = 200.0f;
                int index = -1;
                for (int i = 0; i < count; i++) {
                    if (!riders[i].IsPassed) {
                        float gap = (Unknown350 + offset) * riders[i].Side + riders[i].Distance;
                        if (EA::Math::fAbs(gap) < 199.0f && EA::Math::fAbs(gap) < nearest) {
                            riders[i].Gap = gap;
                            nearest = EA::Math::fAbs(gap);
                            index = i;
                        }
                    }
                }
                if (index < 0) {
                    break;
                }
                int away = 1;
                for (int i = 0; i < count; i++) {
                    if (riders[i].IsPassed) {
                        float agreement;
                        if ((riders[index].Gap >= 0.0f && away > 0) || (riders[index].Gap < 0.0f && away < 0)) {
                            if (riders[i].Direction > 0) {
                                agreement = riders[i].Side * riders[index].Side;
                            } else {
                                agreement = (-1.0f * riders[i].Side) * riders[index].Side;
                            }
                        } else {
                            if (riders[i].Direction > 0) {
                                agreement = riders[i].Side * (-1.0f * riders[index].Side);
                            } else {
                                agreement = (-1.0f * riders[i].Side) * (-1.0f * riders[index].Side);
                            }
                        }
                        if (agreement <= 0.0f) {
                            away = -1;
                        }
                    }
                }
                float amount;
                if (riders[index].Gap >= 0.0f) {
                    if (away > 0) {
                        riders[index].Direction = 1;
                        amount = 200.0f - riders[index].Gap;
                    } else {
                        riders[index].Direction = -1;
                        amount = -(riders[index].Gap + 200.0f);
                    }
                } else {
                    if (away > 0) {
                        riders[index].Direction = -1;
                        amount = -(riders[index].Gap + 200.0f);
                    } else {
                        riders[index].Direction = 1;
                        amount = 200.0f - riders[index].Gap;
                    }
                }
                last = index;
                isMoved = 1;
                offset += amount * riders[last].Side;
                riders[last].IsPassed = 1;
            }
            if (isMoved) {
                bool isBlocked = false;
                if (~offset > 800.0f) {
                    isBlocked = true;
                }
                t4Vector up(0.0f, 0.0f, height, 0.0f);
                tIntersectInfo info;
                cWorldLine line(Unknown350 + up, Unknown350 + up + offset, 0.5f, kIntPrecision_Med);
                if (func_0025AFF8(&D_00346488, &line, &info, 0) >= 0.0f) {
                    isBlocked = true;
                }
                if (!isBlocked) {
                    t4Vector way = !riders[last].Rider->Unknown150;
                    if (way * direction > 0.866f) {
                        direction = way;
                        heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
                    }
                    Unknown350 += offset;
                } else {
                    func_00107408(Unknown374 + 500.0f, height, 0);
                }
            }
        }
    }
    direction.Vector.X *= 833.33331f;
    direction.Vector.Y *= 833.33331f;
    direction.Vector.Z = 0.0f;
    if (!func_0011F430()) {
        Unknown24 = 0.0f;
    }
    func_00109448(Unknown350, direction, 0, heading, height);
    if (Unknown38 >= 0) {
        D_00337C58->Unknown730->func_00181D40(Unknown38)->Unknown10->func_00173A60();
    }
}
#endif
#endif

#ifdef SKIP_ASM
// Descriptive name: stands the rider where Unknown350 is, facing along the AI path.
inline void cBoarder::placeOnPath(float height)
{
    t4Vector direction = AIPath->getPathHeading(PathParam);
    float heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    direction.Vector.X *= 833.33331f;
    direction.Vector.Y *= 833.33331f;
    direction.Vector.Z = 0.0f;
    func_00109448(PathPos, direction, 0, heading, height);
    if (ViewIndex >= 0) {
        restartView(D_002852F8.getGame()->func_00181D40(ViewIndex)->Camera);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_001071F0__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_001071F0(float height)
{
    PathPos = AIPath->getResetPos(PathParam);
    placeOnPath(height);
}
#endif

INCLUDE_ASM("ai/boarder", func_00107348__8cBoarderff);
#ifdef SKIP_ASM
void cBoarder::func_00107348(float first, float second)
{
    if (FinishTime < 0 && AIPath->func_0019C170(PathParam)) {
        if (first < 0.0f) {
            first = 0.0f;
        }
        Handler->cResetWaitControlState::ResetAhead = first;
        Handler->cResetWaitControlState::ResetHeight = second;
        setMotionState(4);
        setControlState(0x17);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00119C90__8cBoarderffi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00119C90(float first, float second, int third)
{
    if (Unknown418 < 0 && func_00196858(Unknown57A4, Unknown344)) {
        Unknown5AE0->cResetWaitControlState::Unknown14 = third;
        Unknown5AE0->cResetWaitControlState::Unknown10 = first;
        Unknown5AE0->cResetWaitControlState::Unknown0C = second;
        setMotionState(4);
        setControlState(0x16);
    }
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_00107408__8cBoarderffi);
#ifdef SKIP_ASM
// 97.6%: differing rows checked against the assembly; the arguments of the call that places the rider are set up in
// another order.
void cBoarder::func_00107408(float first, float second, int third)
{
    t4Vector position;
    TrackPath = gPaths.findTrackPathAt(&position, first);
    float best = 1e37f;
    cAIPath* paths[6];
    int count = gPaths.func_0019C4F0(position, paths, 6);
    t4Vector nearest;
    float distance;
    for (int i = 0; i < count; i++) {
        float along = paths[i]->intersectPath(position, &nearest, &distance);
        if (distance < best) {
            best = distance;
            AIPath = paths[i];
            PathDistXY = distance;
            PathParam = along;
            PrevPathParam = along;
            PathPos = nearest;
            AIPathIntersect.NodeID = -1;
        }
    }
    IntersectPos = AIPath->getPathPos(PathParam + 800.0f, 0);
    PathHeading = EA::Math::fATan2(IntersectPos.Vector.Y - PathPos.Vector.Y, IntersectPos.Vector.X - PathPos.Vector.X);
    TrackPathIntersect.NodeID = -1;
    AIPathIntersect.NodeID = -1;
    DistanceLeft = TrackPath->BaseDistanceLeft - TrackPath->intersectPath(PathPos, &nearest, &distance, &TrackPathIntersect);
    if (LapsLeft > 0) {
        float length = gPaths.getMainPath()->BaseDistanceLeft;
        float ahead = DistanceLeft - MinDistanceLeft;
        if (ahead < 0.0f || ahead > length * 0.5f) {
            MinDistanceLeft = DistanceLeft;
        }
    }
    placeOnPath(second);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011A020__8cBoarderffi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011A020(float first, float second, int index)
{
    float value = D_00337C58->Unknown730->func_001814A8(index)->Unknown374 + first;
    if (value < 0.0f) {
        value = 0.0f;
    }
    func_00107408(value, second, 1);
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011A098__8cBoarderRC8t4Matrix (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// Puts the rider at his place by a start position: 300 units to the side of it, ahead of it or both.
void cBoarder::func_0011A098(const t4Matrix& start)
{
    t4Vector position;
    position = t4Vector(start.Rows[3]);
    t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
    if (Unknown460 == 0) {
        offset = t4Vector(-1.0f, 0.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 1) {
        offset = t4Vector(-1.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 2) {
        offset = t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 3) {
        offset = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 4) {
        offset = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
    }
    offset = start * offset * 300.0f;
    position += offset;
    t4Vector direction = start * t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    func_00109448(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    if (Unknown38 >= 0) {
        (D_00337C58->Unknown730->Views + Unknown38)->Unknown10->func_00177DB0();
    }
}
#endif

// Descriptive name: whether an event of a type has begun since the previous mask.
static inline int isEventNew(int previous, int current, int type)
{
    return ((current & ~previous) >> type) & 1;
}

// Descriptive name: whether an event of a type has ended since the previous mask.
static inline int isEventOver(int previous, int current, int type)
{
    return ((~current & previous) >> type) & 1;
}
#endif

INCLUDE_ASM("ai/boarder", flagEventPathEvent__8cBoarderP14tPathEventNode);
#ifdef SKIP_ASM
// What a path event does to the rider.
void cBoarder::flagEventPathEvent(tPathEventNode* event)
{
    if (D_002852F8.getGame()->LessonMan) {
        if (event->Type == 0x16) {
            D_002852F8.getGame()->LessonMan->func_00130E40(event->Arg);
        }
        if (event->Type == 0xA) {
            D_002852F8.getGame()->LessonMan->func_00130E50();
        }
        return;
    }
    if (event->Type == 0xA && LapsLeft == 0) {
        func_0010A1B8();
    }
    if (event->Type == 0xD && LapsLeft > 0) {
        getScoring()->showLapsLeft(LapsLeft);
        LapsLeft--;
    }
    if (event->Type == 0xC && FinishTime < 0) {
        flagEventPathCheckpoint(event->Arg);
    }
    if (((EventMask & ~PrevEventMask) >> event->Type) & 1) {
        if (event->Type == 0xC) {
            gpBXAudio->func_001F19D0(this, PrevRanking, RaceRanking);
            PrevRanking = RaceRanking;
        }
        if (D_002852F8.getGame()->func_001880F0(AIIndex)) {
            switch (event->Type) {
            case 1:
                gpBXAudio->func_00207088(0);
                break;
            case 2:
                gpBXAudio->func_00207088(1);
                break;
            case 3:
                gpBXAudio->func_00207088(2);
                break;
            case 4:
                gpBXAudio->func_00207088(3);
                break;
            case 5:
                gpBXAudio->func_00207088(4);
                break;
            case 6:
                gpBXAudio->func_00207088(5);
                break;
            case 7:
                gpBXAudio->func_00207088(6);
                break;
            case 8:
                gpBXAudio->func_00207088(7);
                break;
            case 9:
                gpBXAudio->func_00207088(8);
                break;
            }
            switch (event->Type) {
            case 0xB:
                if (D_0027B810.Track != 4 || LapsLeft == 3) {
                    gpBXAudio->func_001F30F0(0xB);
                }
                break;
            case 0xA:
                gpBXAudio->func_001F30F0(0xA);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", rumbleOnHit__8cBoarderRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cBoarder::rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Handler->addTrail(position, a, b);
}
#endif

INCLUDE_ASM("ai/boarder", rumble__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::rumble(float)
{
}
#endif

INCLUDE_ASM("ai/boarder", func_00107A58__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00107A58()
{
    resetHandlerEffects(Handler);
}
#endif

INCLUDE_ASM("ai/boarder", launchFromGate__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::launchFromGate()
{
    if (ControlState == 8) {
        setControlState(9);
    }
}
#endif

INCLUDE_ASM("ai/boarder", waitAtGate__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::waitAtGate(int flag)
{
    D_002852F8.getGame()->OverlayMan->showOverlay(0, -1);
    if (flag) {
        setControlState(8);
    } else {
        setControlState(0x11);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011A840__8cBoarderi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// Descriptive name: turns the rider's sequences to an angle. Inlined in retail: written in place, func_0011A840 drops to
// 99.8%, because the two stores no longer go through the saved address of the sequences.
static inline void setDirection(cBoarderAnim* sequences, int fakie, float angle)
{
    sequences->Unknown020 = minradian(angle);
    sequences->Unknown014 = fakie;
}

// Descriptive name.
static inline t4Matrix* getMatrices(cBoarderModelPart* bones)
{
    return bones ? bones->Unknown04 : 0;
}

void cBoarder::func_0011A840(int countdown)
{
    initAlways();
    getUnknown46C0().func_001514E0(0x1FF, 0, 5);
    getUnknown46C0().func_0015F390(1.0f);
    t4Matrix matrix;
    matrix = t4Matrix::Identity;
    Unknown79C.func_002083D8(&matrix);
    Unknown79C.func_002083E8(&matrix);
    t4Matrix* bones = getMatrices(Unknown79C.Unknown3CF8[0]);
    t4Matrix* base = getMatrices(Unknown79C.Unknown3CF8[1]);
    t3Matrix rotation = as3Matrix(base[0]);
    rotation.transpose();
    Unknown3D0 = rotation * as3Matrix(bones[15]);
    Unknown3F4 = rotation * as3Matrix(bones[18]);
    getUnknown46C0().func_0015EE30();
    Unknown1B4 = Unknown464->Unknown40;
    setDirection(&getUnknown46C0(), Unknown1B4, Unknown1B4 ? 3.1415927f : 0.0f);
    if (countdown) {
        getUnknown46C0().func_001514E0(0x1FC, 0, 5);
        Unknown238.clear();
        Unknown1C0 = func_0010AF30();
    } else {
        getUnknown46C0().func_001514E0(0, 0, 5);
        Unknown1C0 = 0.0f;
    }
    if (Unknown464->Unknown3C == 2 || Unknown464->Unknown3C == 0xB) {
        getUnknown46C0().func_001514E0(0x2F4, 0, 5);
    } else {
        getUnknown46C0().func_001514E0(0x2F0, 0, 5);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011AFA8__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011AFA8()
{
    getUnknown46C0().func_0015EE30();
    setControlState(1);
    setMotionState(4);
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_00107AF0__8cBoarderi);
#ifdef SKIP_ASM
// 78.9%: checked against the assembly; the behaviour is the same; the rounding of the 1.0f (an inline floor?) and
// its branch are laid out differently; retail's last call passes only the player.
void cBoarder::func_00107AF0(int flag)
{
    if (reinterpret_cast<tBoarderEntry*>(Entry)->Unknown28) {
        tBoarderPlayer* player = reinterpret_cast<tBoarderPlayer*>(Unknown6CF4);
        float time = 1.0f;
        float whole = EA::Math::floatToInt(time);
        if (time < whole) {
            whole -= time;
        }
        IsRidingFakie = 1;
        player->Unknown0C = 1;
        player->Unknown18 = 3.1415927f - whole * 6.2831855f;
    }
    if (flag) {
        playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0, 0, 5);
        GateRock.set(1.0f);
        KneeOffset = func_0010AF30();
    } else {
        playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0xE, 0, 5);
    }
    if (Unknown6CF8) {
        func_001512F0(Unknown6CF8);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00107BC8__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00107BC8(int arg)
{
    if (Unknown6CF4) {
        static_cast<cRiderAnimPlayer*>(Unknown6CF4)->func_2();
    }
    if (Unknown6CF8) {
        static_cast<cRiderAnimPlayer*>(Unknown6CF8)->func_2();
    }
    reinterpret_cast<tRiderEntryView*>(Entry)->Unknown28 = 0;
    setControlState(1);
    setMotionState(4);
    if (!arg) {
        Opacity = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00107C60__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00107C60()
{
    reinterpret_cast<tBoarderEntry*>(Entry)->Unknown28 = IsGoofyStance;
    Opacity = 1.0f;
}
#endif

INCLUDE_ASM("ai/boarder", putAtLessonGate__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::putAtLessonGate()
{
    setControlState(0x16);
    func_00107AF0(1);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011B018__8cBoarderf (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011B018(float value)
{
    float amount = value * (Unknown464->Unknown0E[15] * 0.35966223f * (1.0f / 255.0f) + 0.9787758f);
    setTrickScore(amount);
    if (Unknown1C < 0.85f && Unknown1C + amount >= 1.0f) {
        D_00343050->func_002191C0(this);
    }
    Unknown1C += amount;
    Unknown1C = bracket(0.0f, Unknown1C, 1.0f);
    if (Unknown1C == 1.0f && 0.0f < value) {
        float previous = Unknown24;
        Unknown24 = 20.0f;
        if (previous <= 0.0f) {
            Unknown28 = (Unknown28 + 1) % 4;
        }
        D_00343050->func_0021DCE0(this);
        if (previous <= 0.0f) {
            D_00343050->func_0021C610(this);
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011B1F8__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011B1F8()
{
    if (Unknown424 == 1 && Unknown24 > 0.0f && Unknown24 <= 1.0f / 60.0f) {
        Unknown24 = 1.0f / 60.0f;
    } else {
        Unknown24 -= 1.0f / 60.0f;
        if (Unknown24 < 0.0f) {
            Unknown24 = 0.0f;
        }
    }
    if (func_0011F430()) {
        Unknown1C = 1.0f;
        Unknown24 = 1.0f;
    } else if (Unknown418 < 0 && Unknown1C != 0.0f) {
        Unknown1C -= (Unknown464->Unknown0E[13] * -15.210359f * (1.0f / 255.0f) + 15.483508f) * 9.166667e-06f;
        if (Unknown1C < 0.0f) {
            Unknown1C = 0.0f;
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's __15cBoarderHandleris (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
cBoarderHandler::cBoarderHandler(short bucket) : cBxSortObjNode(bucket, 0x3EF)
{
    Unknown5AE0 = this;
    Unknown700.setOwner(this);
    Unknown700.setBox(Unknown6E0);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown700);
}
#endif
#endif

static inline float ClampUnit(float value, float low, float high) { return value < low ? low : (high < value ? high : value); }
INCLUDE_ASM("ai/boarder", flagEventBoostPowerUp__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventBoostPowerUp(float amount)
{
    float gain = amount * (reinterpret_cast<tBoarderEntry*>(Entry)->Unknown1D * 0.35966223f * (1.0f / 255.0f) + 0.9787758f);
    if (gain > 0.0f) {
        setTrickScore(gain);
    }
    if (BoostPowerBar < 0.85f && BoostPowerBar + gain >= 1.0f) {
        gpBXAudio->StartTurboUseCheck(this);
    }
    BoostPowerBar += gain;
    BoostPowerBar = ClampUnit(BoostPowerBar, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("ai/boarder", func_00107DB8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00107DB8()
{
    if (FinishTime < 0 && BoostPowerBar != 0.0f) {
        BoostPowerBar -= (reinterpret_cast<tRiderEntryView*>(Entry)->Unknown1B * -15.210359f * (1.0f / 255.0f) +
                      15.483508f) * 5.0000003e-06f;
        if (BoostPowerBar < 0.0f) {
            BoostPowerBar = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", __15cBoarderHandleris);
#ifdef SKIP_ASM
cBoarderHandler::cBoarderHandler(short bucket) : cBxSortObjNode(bucket, 0x1A)
{
    Handler = this;
    BroadPhaseBox.setOwner(this);
    BroadPhaseBox.setBox(BoxCorners);
    D_002852F8.getGame()->OverlapMan->addBox(&BroadPhaseBox);
}
#endif

INCLUDE_ASM("ai/boarder", _setMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::_setMotionState(int state)
{
    if (state != MotionState) {
        loseMotionState(state);
        int previous = MotionState;
        MotionState = static_cast<eMotionState>(state);
        gainMotionState(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", loseMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::loseMotionState(int next)
{
    switch (MotionState) {
    case MS_None:
        break;
    case MS_Air:
        cAirMotion::loseFocus(next);
        break;
    case MS_Ground:
        cGroundMotion::loseFocus(next);
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        cWipeOutMotion::loseFocus(next);
        break;
    case MS_WipeoutRecover:
        cWipeOutRecoverMotion::loseFocus(next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", gainMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::gainMotionState(int previous)
{
    switch (MotionState) {
    case MS_None:
        break;
    case MS_Air:
        cAirMotion::gainFocus(previous);
        break;
    case MS_Ground:
        cGroundMotion::gainFocus(previous);
        break;
    case MS_Railslide:
        cRailSlideMotion::gainFocus(previous);
        break;
    case MS_Static:
        break;
    case MS_Wipeout:
        cWipeOutMotion::gainFocus(previous);
        break;
    case MS_WipeoutRecover:
        cWipeOutRecoverMotion::gainFocus(previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", resolveMotion__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::resolveMotion()
{
    switch (MotionState) {
    case MS_None:
        break;
    case MS_Air:
        cAirMotion::resolve();
        break;
    case MS_Ground:
        cGroundMotion::resolve();
        break;
    case MS_Railslide:
        cRailSlideMotion::resolve();
        break;
    case MS_Static:
        cStaticMotion::resolve();
        break;
    case MS_Wipeout:
        cWipeOutMotion::resolve();
        break;
    case MS_WipeoutRecover:
        cWipeOutRecoverMotion::resolve();
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", _setControlState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::_setControlState(int state)
{
    if (state != ControlState) {
        loseControlState(state);
        int previous = ControlState;
        ControlState = state;
        gainControlState(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", loseControlState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::loseControlState(int next)
{
    switch (ControlState) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        cBumpControl::loseFocus(next);
        break;
    case 3:
        cCruiseControl::loseFocus(next);
        break;
    case 4:
        cChangeFakieControl::loseFocus(next);
        break;
    case 5:
        cFakieCruiseControl::loseFocus(next);
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        cGateAnticipateControl::loseFocus(next);
        break;
    case 9:
        break;
    case 10:
        cJumpControl::loseFocus(next);
        break;
    case 11:
        cLandHardControl::loseFocus(next);
        break;
    case 12:
        cLandNormalControl::loseFocus(next);
        break;
    case 13:
        break;
    case 14:
        cPrewindControl::loseFocus(next);
        break;
    case 15:
        cRailSlideControl::loseFocus(next);
        break;
    case 16:
        cSpinControl::loseFocus(next);
        break;
    case 17:
        break;
    case 18:
        break;
    case 19:
        break;
    case 20:
        cWipeOutControl::loseFocus(next);
        break;
    case 21:
        cWipeOutRecoverControl::loseFocus(next);
        break;
    case 22:
        break;
    case 23:
        cResetWaitControl::loseFocus(next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", gainControlState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::gainControlState(int previous)
{
    switch (ControlState) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        cBumpControl::gainFocus(previous);
        break;
    case 3:
        cCruiseControl::gainFocus(previous);
        break;
    case 4:
        cChangeFakieControl::gainFocus(previous);
        break;
    case 5:
        break;
    case 6:
        cFinishLineControl::gainFocus(previous);
        break;
    case 7:
        cGate2BaseControl::gainFocus(previous);
        break;
    case 8:
        cGateAnticipateControl::gainFocus(previous);
        break;
    case 9:
        break;
    case 10:
        break;
    case 11:
        cLandHardControl::gainFocus(previous);
        break;
    case 12:
        cLandNormalControl::gainFocus(previous);
        break;
    case 13:
        cNaturalAirControl::gainFocus(previous);
        break;
    case 14:
        cPrewindControl::gainFocus(previous);
        break;
    case 15:
        cRailSlideControl::gainFocus(previous);
        break;
    case 16:
        cSpinControl::gainFocus(previous);
        break;
    case 17:
        break;
    case 18:
        break;
    case 19:
        cUnknown7E0Control::gainFocus(previous);
        break;
    case 20:
        cWipeOutControl::gainFocus(previous);
        break;
    case 21:
        break;
    case 22:
        cLessonWaitControl::gainFocus(previous);
        break;
    case 23:
        cResetWaitControl::gainFocus(previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateControl__15cBoarderHandlerRC11tControlCmd);
#ifdef SKIP_ASM
void cBoarderHandler::updateControl(const tControlCmd& cmd)
{
    switch (ControlState) {
    case 0:
        break;
    case 1:
        cVoidControl::update(cmd);
        break;
    case 2:
        cBumpControl::update(cmd);
        break;
    case 3:
        cCruiseControl::update(cmd);
        break;
    case 4:
        cChangeFakieControl::update(cmd);
        break;
    case 5:
        cFakieCruiseControl::update(cmd);
        break;
    case 6:
        cFinishLineControl::update(cmd);
        break;
    case 7:
        cGate2BaseControl::update(cmd);
        break;
    case 8:
        cGateAnticipateControl::update(cmd);
        break;
    case 9:
        cGateLaunchControl::update(cmd);
        break;
    case 10:
        cJumpControl::update(cmd);
        break;
    case 11:
        cLandHardControl::update(cmd);
        break;
    case 12:
        cLandNormalControl::update(cmd);
        break;
    case 13:
        cNaturalAirControl::update(cmd);
        break;
    case 14:
        cPrewindControl::update(cmd);
        break;
    case 15:
        cRailSlideControl::update(cmd);
        break;
    case 16:
        cSpinControl::update(cmd);
        break;
    case 17:
        cSitAndWaitControl::update(cmd);
        break;
    case 18:
        cGetupFromSitControl::update(cmd);
        break;
    case 19:
        cUnknown7E0Control::update(cmd);
        break;
    case 20:
        cWipeOutControl::update(cmd);
        break;
    case 21:
        cWipeOutRecoverControl::update(cmd);
        break;
    case 22:
        cLessonWaitControl::update(cmd);
        break;
    case 23:
        cResetWaitControl::update(cmd);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", getViewCamera__8cBoarder);
#ifdef SKIP_ASM
cBxCamera* cBoarder::getViewCamera()
{
    if (ViewIndex != -1) {
        return getCamera(ViewIndex);
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_00109420__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_00109420()
{
    if (Entry != 0) {
        return reinterpret_cast<tBoarderEntry*>(Entry)->Unknown55 == -1;
    }
    return true;
}
#endif

INCLUDE_ASM("ai/boarder", func_00109448__8cBoarderRC8t4VectorT1iff);
#ifdef SKIP_ASM
// 98.3%: differing rows checked against the assembly; the registers and the order of the last stores through the
// handler differ.
// Puts the rider at a place, with a velocity, a heading and a height above the ground.
void cBoarder::func_00109448(const t4Vector& position, const t4Vector& velocity, int flag, float heading, float height)
{
    Position = position;
    Velocity = velocity;
    Unknown160 = ~Velocity;
    TerminalVelocity = 0.0f;
    resetOrientation();
    rotateOrientation(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), heading);
    SpinAngle = 0.0f;
    FlipAngle = 0.0f;
    Brake.clear();
    Crouch.clear();
    Lean.clear();
    PrewindSpin.clear();
    PrewindFlip.clear();
    LeanOffset.clear();
    AirCycle.clear();
    GateRock.clear();
    BoostPulse.clear();
    RailslideMode = 0;
    Unknown1E0 = 0;
    BoostPulseHold.clear();
    LeanOffset.clear();
    AnimLean.clear();
    RailBoardTolScale.clear();
    GroundNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    if (flag) {
        TrackPathIntersect.NodeID = -1;
        DistanceLeft = MinDistanceLeft = -1.0f;
        LapsLeft = 0;
    } else {
        t4Vector below = position;
        t4Vector above = position;
        below.Vector.Z -= height + 200.0f;
        above.Vector.Z += 200.0f;
        tIntersectInfo info;
        cWorldLine line(below, above, 0.0f, kIntPrecision_High);
        if (terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&GroundHint)) > 0.0f) {
            Position = info.Ipos;
            GroundNormal = info.Inorm;
            t4Vector axis = GroundNormal % Up;
            float sine = ~axis;
            if (sine > 0.00001f) {
                axis /= sine;
                if (sine > 0.99999f) {
                    sine = 0.99999f;
                }
                float angle = -EA::Math::fASin(sine);
                rotateOrientation(axis, angle);
            }
        }
    }
    DampGroundNormal = GroundNormal;
    DigDir = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Position.Vector.Z += height;
    AirPredictor.reset();
    if (!flag) {
        if (Unknown6CF4) {
            static_cast<cRiderAnimPlayer*>(Unknown6CF4)->func_2();
        }
        if (Unknown6CF8) {
            static_cast<cRiderAnimPlayer*>(Unknown6CF8)->func_2();
        }
    }
    if (entryOf(Entry)->Unknown28) {
        IsRidingFakie = 1;
        if (Unknown6CF4) {
            reinterpret_cast<tRiderHeading*>(Unknown6CF4)->Offset = minradian(3.1415927f);
            reinterpret_cast<tRiderHeading*>(Unknown6CF4)->Mirrored = 1;
        }
    } else {
        IsRidingFakie = 0;
        if (Unknown6CF4) {
            reinterpret_cast<tRiderHeading*>(Unknown6CF4)->Offset = minradian(0.0f);
            reinterpret_cast<tRiderHeading*>(Unknown6CF4)->Mirrored = 0;
        }
    }
    if (flag) {
        setMotionState(4);
        setControlState(1);
    } else if (height > 0.0f) {
        setMotionState(1);
        setControlState(13);
        if (Unknown6CF4) {
            playBoarderClip(reinterpret_cast<int>(Unknown6CF4), 0x52, 0, 5);
        }
        AirPredictor.startLaunchIntoAir();
        TweakState = 3;
    } else {
        updateGround();
        setMotionState(2);
        setControlState(3);
    }
    func_00110E58();
    if (IsResetFree) {
        getScoring()->evReset();
        IsResetFree = 0;
    } else {
        flagEventBoostPowerUp(getScoring()->evReset());
    }
    reinterpret_cast<tRiderHandlerClear*>(Handler)->Unknown71C = 0;
    tRiderHandlerClear* handler = reinterpret_cast<tRiderHandlerClear*>(Handler);
    handler->Unknown020.clear();
    handler->Unknown200.clear();
    endHighlight();
}
#endif

INCLUDE_ASM("ai/boarder", updateTimeWarp__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::updateTimeWarp(float value)
{
    const float kStep = 0.008446341f;
    if (value + kStep < TimeWarp) {
        value = TimeWarp - kStep;
    } else if (TimeWarp < value - kStep) {
        value = TimeWarp + kStep;
    }
    TimeWarp = value;
}
#endif

INCLUDE_ASM("ai/boarder", setupBoostWarp__8cBoarderbb);
#ifdef SKIP_ASM
void cBoarder::setupBoostWarp(bool first, bool second)
{
    float limit;
    if (first && BoostPowerBar > 0.0f) {
        if (BoostWarp == 0.0f) {
            cReplay* replay = getRiderReplay();
            if (!replay || !replay->isPlayback()) {
                gpBXAudio->func_00201448(this, second);
            }
            if (second) {
                limit = BoostPowerBar > 0.66599226f ? 0.7499248f : (BoostPowerBar > 0.33362994f ? 0.55031186f : 0.6500709f);
                AnimLean.RateSlide(limit, 2.1442268f);
                RailBoardTolScale.set(1.0f);
            }
        }
        if (BoostPowerBar > 0.66599226f) {
            BoostWarp = 1.0f;
            limit = 0.7499248f;
        } else if (BoostPowerBar > 0.33362994f) {
            BoostWarp = 0.6013535f;
            limit = 0.55031186f;
        } else {
            BoostWarp = 0.2215446f;
            limit = 0.6500709f;
        }
        BoostPowerBar -= 0.00061265856f;
        if (limit <= AnimLean.X) {
            if (RailBoardTolScale.X == 1.0f) {
                RailBoardTolScale.TimeSlide(0.0f, 0.06430332f);
            } else if (RailBoardTolScale.X <= 0.0f) {
                AnimLean.RateSlide(0.0f, 1.5258708f);
            }
        }
    } else {
        cReplay* replay = getRiderReplay();
        if (!replay || !replay->isPlayback()) {
            if (first && second) {
                gpBXAudio->func_00201948(this);
            }
            if (BoostWarp > 0.0f) {
                gpBXAudio->func_00201890(this);
            }
        }
        BoostWarp = 0.0f;
        AnimLean.RateSlide(0.0f, 1.5258708f);
    }
}
#endif

INCLUDE_ASM("ai/boarder", chooseRandomGrab__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::chooseRandomGrab()
{
    tBoarderEntry* entry = reinterpret_cast<tBoarderEntry*>(Entry);
    int* row = kTrickInputs[entry->Unknown44][entry->Unknown2C];
    return row[_AIrand() % 15];
}
#endif

INCLUDE_ASM("ai/boarder", chooseBasicGrab__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::chooseBasicGrab()
{
    tBoarderEntry* entry = reinterpret_cast<tBoarderEntry*>(Entry);
    int* row = kTrickInputs[entry->Unknown44][entry->Unknown2C];
    return row[_AIrand() & 3];
}
#endif

// Descriptive name.
static inline int clamp(int x, int low, int high)
{
    return x < low ? low : (high < x ? high : x);
}

// Descriptive names: the number of the grid cell at a column and row, both kept inside the grid, and the cell at a place.
// cAIWorld::func_001160F8 has the first in line too.
static inline int getCell(const cCourseRefMan& man, int x, int y)
{
    x = clamp(x, 0, man.Table->Unknown2C - 1);
    y = clamp(y, 0, man.Table->Unknown30 - 1);
    return y * man.Table->Unknown2C + x;
}

static inline int getCellAt(const cCourseRefMan& man, float x, float y)
{
    cAIUnknownRefTable* table = man.Table;
    return getCell(man, EA::Math::floatToInt((x - table->Unknown04 + table->Unknown28) / table->Unknown28) - 1,
        EA::Math::floatToInt((y - table->Unknown08 + table->Unknown28) / table->Unknown28) - 1);
}

INCLUDE_ASM("ai/boarder", func_00109D20__8cBoarderPc);
#ifdef SKIP_ASM
void cBoarder::func_00109D20(char* name)
{
    Model.func_001EE6C0(name);
}
#endif

INCLUDE_ASM("ai/boarder", func_00109D28__8cBoarder);
#ifdef SKIP_ASM
// 81.4%: differing rows checked against the assembly; the same work with the loads of the position and the course's
// header in another order.
void cBoarder::func_00109D28()
{
    tBoarderCourseData* data = reinterpret_cast<tBoarderCourseData*>(&gCourseData);
    float x = Position.Vector.X;
    float y = Position.Vector.Y;
    tBoarderCourseHeader* header = data->Header;
    int column = EA::Math::floatToInt((x - header->Unknown0C + header->Unknown24) / header->Unknown24) - 1;
    int row = EA::Math::floatToInt((y - header->Unknown10 + header->Unknown24) / header->Unknown24) - 1;
    int cell = row * header->Unknown28 + column;
    ASSERT(cell >= 0 && cell < data->Unknown0AE4);
    GridCell = cell;
}
#endif

INCLUDE_ASM("ai/boarder", func_00109DA8__8cBoarder);
#ifdef SKIP_ASM
// 95.7%: differing rows checked against the assembly; retail keeps the matrix's address in v1 and copies the rows
// from it; here each row's address is formed separately.
void cBoarder::func_00109DA8()
{
    if (!Unknown6CF8 || ControlState == 1) {
        return;
    }
    if (D_002852F8.getGame()->AI->Tick % 18 != 0) {
        return;
    }
    float speed = Unknown160;
    if (speed < 138.88889f) {
        func_001512F0(Unknown6CF8);
        return;
    }
    float forward = Velocity * axisOf(RiderMatrix, 1);
    if (speed < 833.3333f) {
        if (forward < 0.0f) {
            func_00151390(Unknown6CF8);
        } else {
            func_00151438(Unknown6CF8);
        }
        return;
    }
    float side = Velocity * axisOf(RiderMatrix, 0);
    float up = Velocity * axisOf(RiderMatrix, 2);
    float sideSize = fabsf(side);
    float upSize = fabsf(up);
    if (sideSize < upSize && upSize > 416.66666f) {
        if (up < 0.0f) {
            func_00151828(Unknown6CF8);
        } else {
            func_00151780(Unknown6CF8);
        }
    } else if (upSize < sideSize && sideSize > 416.66666f) {
        if (side < 0.0f) {
            func_00151630(Unknown6CF8);
        } else {
            func_001516D8(Unknown6CF8);
        }
    } else if (forward < 0.0f) {
        func_001514E0(Unknown6CF8);
    } else {
        func_00151588(Unknown6CF8);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0010A030__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::func_0010A030()
{
    tBoarderEntry* entry = reinterpret_cast<tBoarderEntry*>(Entry);
    float scale = entry->Unknown20 * (entry->Unknown12 * 2.1457789f * (1.0f / 255.0f) + 0.79599f);
    return BoostWarp * 7.4999957f * scale + scale;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011D830__8cBoarderRC17tAIUnknownWipeOut (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// Starts a wipe-out: the unbanked trick points are lost.
void cBoarder::func_0011D830(const tAIUnknownWipeOut& wipeOut)
{
    cRiderMetrix* tricks = &Unknown5820;
    float value = tricks->func_00155410();
    if (value > 0.0f && Unknown24 > 0.0f && !func_0011F430()) {
        Unknown1C = Unknown1C < 0.66599226f ? Unknown1C : 0.66599226f;
        Unknown24 = 0.0f;
    }
    D_00343050->Wipeout(this, value);
    Unknown5AE0->cWipeoutMotionState::WipeOut = wipeOut;
    setControlState(0x13);
    setMotionState(5);
    beginHighlight();
    setTrickScore(~wipeOut.Velocity);
    tricks->Unknown44 = -1;
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_0010A088__8cBoarderPC11tRiderFrame);
#ifdef SKIP_ASM
void cBoarder::func_0010A088(const tRiderFrame* frame)
{
    tRiderFrame* kept = reinterpret_cast<tRiderFrame*>(reinterpret_cast<char*>(Handler) + 0x510);
    kept->Rows[0].copyQuad(frame->Rows[0]);
    kept->Rows[1].copyQuad(frame->Rows[1]);
    kept->Rows[2].copyQuad(frame->Rows[2]);
    kept->Unknown30 = frame->Unknown30;
    setControlState(0x14);
    setMotionState(5);
    gpBXAudio->func_001FE808(this);
    gpBXAudio->func_001F27C0(this);
}
#endif

INCLUDE_ASM("ai/boarder", hasFinishedWaiting__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::hasFinishedWaiting()
{
    int result = 0;
    if (FinishTime >= 0 && ControlState == 6) {
        result = Handler->isFinishWaitOver() != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", hasReacted__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::hasReacted()
{
    int result = 0;
    if (FinishTime >= 0) {
        if (ControlState == 1 || (ControlState == 6 && Handler->isReactionDone())) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010A1B8__8cBoarder);
#ifdef SKIP_ASM
// 82.4%: checked against the assembly; the behaviour is the same; retail loads the game mode before it stores the
// time and reads the time once more into a register it then overwrites.
void cBoarder::func_0010A1B8()
{
    if (FinishTime < 0) {
        gpBXAudio->func_002023F0(this);
        int time = EA::Math::floatToInt(reinterpret_cast<tBoarderAI*>(D_002852F8.getGame()->AI)->Unknown14 * 100.0f);
        FinishTime = time;
        if ((getMode() == 3 || getMode() == 5) && time == 0) {
            getScoring()->ScoreIsZero = 1;
        }
        if (ViewIndex >= 0) {
            cGame* game = D_002852F8.getGame();
            if (game->LessonMan == 0) {
                cReplay* replay = game->Replay;
                if (!replay || !replay->isPlayback()) {
                    D_002852F8.getGame()->OverlayMan->showOverlay(7, ViewIndex);
                }
            }
        }
    }
}
#endif

// Descriptive name: the part of v along n. Written in place the function drops to 99.3% (an address kept in a register);
// func_00132648 has the same helper.
static inline t4Vector along(const t4Vector& v, const t4Vector& n) { return v * n * n; }

// Descriptive name: the product in line, where func_00102E80 is the real function.

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011DB00__8cBoarderR8t4VectorRf (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// The turn that takes the rider's rotation to the one that stands on Unknown57B0's normal and looks along the
// velocity, forwards or backwards, whichever is the smaller turn.
void cBoarder::func_0011DB00(t4Vector& axis, float& angle)
{
    bool isTurning = Unknown57B0.Unknown40 != 6 && Unknown57B0.Unknown40 != 10;
    if (!isTurning) {
        angle = 0.0f;
        return;
    }
    t4Vector up = !(Unknown57B0.Unknown30 + t4Vector(0.0f, 0.0f, Unknown57B0.Unknown30.Vector.Z * 0.5f, 0.0f));
    tquat rotation;
    tquat other;
    identity(rotation);
    rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), up);
    t4Vector forward = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
    other = rotation;
    t4Vector direction = !(Unknown180 - along(Unknown180, up));
    t4Vector turn = forward % direction;
    float sine = ~turn;
    float between;
    if (sine > 0.0001f) {
        turn /= sine;
        if (sine > 0.99999f) {
            sine = 0.99999f;
        }
        if (forward * direction < 0.0f) {
            between = 3.1415927f - EA::Math::fASin(sine);
        } else {
            between = EA::Math::fASin(sine);
        }
        rotation.prerotate(turn, between);
    } else if (forward * direction < 0.0f) {
        rotation.prerotate(up, 3.1415927f);
    }
    rotation = multiply(Unknown170.invert(), rotation);
    rotation.getAngleAxis(angle, axis);
    if (Unknown420 != 2) {
        float otherAngle;
        t4Vector otherAxis;
        if (sine > 0.0001f) {
            between -= 3.1415927f;
            other.prerotate(turn, between);
        } else if (forward * direction > 0.0f) {
            other.prerotate(up, 3.1415927f);
        }
        other = multiply(Unknown170.invert(), other);
        other.getAngleAxis(otherAngle, otherAxis);
        if (EA::Math::fAbs(minradian(otherAngle)) < EA::Math::fAbs(minradian(angle))) {
            angle = otherAngle;
            axis = otherAxis;
        }
    }
}
#endif
#endif

INCLUDE_ASM("ai/boarder", getAirTurn__8cBoarderPfT1);
#ifdef SKIP_ASM
// 90.3%: differing rows checked against the assembly; retail keeps this in s4 and the angle's address in s3 (the
// other way round here) and builds the first temporary vectors with its zeros in other registers and stack slots;
// the quaternion-to-axes block was not traced term by term.
// The turn still needed to come down the way the air predictor expects: its axis (a t4Vector, four floats) and its
// angle, 0 when there is no landing or the turn is more than the ground's steepness allows.
void cBoarder::getAirTurn(float* first, float* second)
{
    ASSERT(MotionState == MS_Air);
    bool usable = AirPredictor.getUnknown40() != 6 && AirPredictor.getUnknown40() != 9 && AirPredictor.getUnknown40() != 10;
    if (usable) {
        cAirPredictor* predictor = &AirPredictor;
        t4Vector up = !(predictor->GuessLandNormal + t4Vector(0.0f, 0.0f, predictor->GuessLandNormal.Vector.Z * 0.5f, 0.0f));
        tquat rotation;
        rotation.func_0010E158(1.0f, 0.0f, 0.0f, 0.0f);
        rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), up);
        t4Vector forward = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
        tquat other = rotation;
        rotation.prerotateto(forward, !(predictor->GuessLandVelocity - up * (predictor->GuessLandVelocity * up)));
        rotation = multiply(Rotation.invert(), rotation);
        rotation.getAngleAxis(*second, *reinterpret_cast<t4Vector*>(first));
        if (BoardKind != 2) {
            other.prerotateto(forward, !(up * (predictor->GuessLandVelocity * up) - predictor->GuessLandVelocity));
            other = multiply(Rotation.invert(), other);
            float angle;
            t4Vector axis;
            other.getAngleAxis(angle, axis);
            if (EA::Math::fAbs(minradian(angle)) < EA::Math::fAbs(minradian(*second))) {
                *second = angle;
                *reinterpret_cast<t4Vector*>(first) = axis;
            }
        }
        if (!(up.Vector.Z * 2.0943951f < EA::Math::fAbs(*second))) {
            return;
        }
    }
    *second = 0.0f;
}
#endif

INCLUDE_ASM("ai/boarder", flagEventAddPoints__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::flagEventAddPoints(int points)
{
    switch (getMode()) {
    case 3:
    case 5:
        flagEventBoostPowerUp(getScoring()->evAddPoints(points));
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventTrickMultiplier__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventTrickMultiplier(float value)
{
    if (getMode() == 3 || getMode() == 5) {
        if (MotionState == MS_Air || MotionState == MS_Railslide) {
            getScoring()->func_00136EC8(value);
        }
    }
    if (Driver == kDriver_Player) {
        gpBXAudio->func_00201DC0(value);
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventPathCheckpoint__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::flagEventPathCheckpoint(int amount)
{
    if (getMode() == 3 || getMode() == 5) {
        if (FinishTime >= 0) {
            debug_printf("Check Point past finish\n");
            return;
        }
        NumCheckpoints++;
        for (int i = 0; i < reinterpret_cast<tBoarderAI*>(D_002852F8.getGame()->AI)->Unknown8C; i++) {
            cBoarder* other = D_002852F8.getGame()->func_00189B78(i);
            if (other != this && other->NumCheckpoints >= NumCheckpoints) {
                return;
            }
        }
        float value = amount;
        getScoring()->func_00136DC8(1, value);
        reinterpret_cast<tBoarderAI*>(D_002852F8.getGame()->AI)->Unknown14 += value;
    } else if (getMode() == 2 || getMode() == 4) {
        int points = getLead();
        getScoring()->func_00136DC8(0, points);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0010AE08__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0010AE08(float value)
{
    if (getMode() == 3 || getMode() == 5) {
        getScoring()->addTimeBonus(value);
        reinterpret_cast<tBoarderAI*>(D_002852F8.getGame()->AI)->Unknown14 += value;
    }
    gpBXAudio->func_00201FE0(value);
}
#endif

INCLUDE_ASM("ai/boarder", extendSpeedBoost__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::extendSpeedBoost(float value)
{
    SpeedBoostSec = value < SpeedBoostSec ? SpeedBoostSec : value;
}
#endif

INCLUDE_ASM("ai/boarder", extendTrickBoost__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::extendTrickBoost(float value)
{
    TrickBoostSec = value < TrickBoostSec ? TrickBoostSec : value;
    HasTrickBoost = 1;
}
#endif

INCLUDE_ASM("ai/boarder", addShowoffBoost__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::addShowoffBoost(float value)
{
    if (getMode() == 3 || getMode() == 5) {
        flagEventBoostPowerUp(value);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0010AEF0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0010AEF0()
{
    getScoring()->evWipeout(getMode() == 0);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011E9A0__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011E9A0()
{
    Unknown5820.func_00155D98();
    func_0011B018(1.0f);
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_0010AF08__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0010AF08()
{
    if (getMode() == 0) {
        getScoring()->func_00136F98();
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0010AF30__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::func_0010AF30()
{
    return 71.0f / reinterpret_cast<tBoarderEntry*>(Entry)->Unknown48 - 80.0f;
}
#endif

INCLUDE_ASM("ai/boarder", getStartGateHorizOffset__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getStartGateHorizOffset()
{
    return reinterpret_cast<tBoarderEntry*>(Entry)->Unknown48 * 90.0f - 90.0f;
}
#endif

INCLUDE_ASM("ai/boarder", getTotalPathDistance__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getTotalPathDistance()
{
    return TotalPathDistance;
}
#endif

INCLUDE_ASM("ai/boarder", getRaceTime__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getRaceTime()
{
    int value = FinishTime;
    if (value < 0) {
        value = EA::Math::floatToInt(reinterpret_cast<tBoarderAI*>(D_002852F8.getGame()->AI)->Unknown14 * 100.0f);
    }
    return value > -1 ? value : 0;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011EA70__8cBoarderP8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011EA70(cBoarder* other)
{
    int index = other->Unknown460;
    tRosterEntry* entry = other->Unknown464;
    Slots[index].Unknown16++;
    if (entry->Unknown65 >= 0 && Unknown464->Unknown65 < 0) {
        Slots[index].Unknown13 += 9;
        if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
            Slots[index].Unknown13 = Slots[index].Unknown12;
        }
        if (Slots[index].Unknown13 == Slots[index].Unknown12) {
            func_0011ECF8(other);
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011EAF8__8cBoarderP8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011EAF8(cBoarder* other)
{
    int index = other->Unknown460;
    tRosterEntry* entry = other->Unknown464;
    Slots[index].Unknown18++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown13 += 0xF;
            if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
                Slots[index].Unknown13 = Slots[index].Unknown12;
            }
            if (Slots[index].Unknown13 == Slots[index].Unknown12) {
                func_0011ECF8(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 != 0 && other->Unknown120 == Unknown460) {
            other->func_0011EF00(1);
        }
        other->Slots[Unknown460].Unknown1C += 1;
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011EBF8__8cBoarderP8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011EBF8(cBoarder* other)
{
    int index = other->Unknown460;
    tRosterEntry* entry = other->Unknown464;
    Slots[index].Unknown1A++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown13 += 0x1E;
            if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
                Slots[index].Unknown13 = Slots[index].Unknown12;
            }
            if (Slots[index].Unknown13 == Slots[index].Unknown12) {
                func_0011ECF8(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 != 0 && other->Unknown120 == Unknown460) {
            other->func_0011EF00(2);
        }
        other->Slots[Unknown460].Unknown1C += 2;
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011ECF8__8cBoarderP8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011ECF8(cBoarder* other)
{
    if (Unknown118 == 0) {
        Unknown118 = 1;
        Unknown128 = false;
        Unknown11C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown120 = other->Unknown460;
    } else if (Unknown120 == other->Unknown460) {
        Unknown11C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown128 = false;
    } else {
        func_0011EF00(0);
        Unknown118 = 1;
        Unknown128 = false;
        Unknown11C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown120 = other->Unknown460;
    }
    if (Slots[Unknown120].Unknown10 >= 80.98926f) {
        Unknown124 = kContactHard;
        D_00343050->func_002336B8(this, other);
        Slots[Unknown120].Unknown1C += 3;
    } else if (Slots[Unknown120].Unknown10 >= 60.0f) {
        Unknown124 = kContactMedium;
        Slots[Unknown120].Unknown1C += 2;
    } else {
        Unknown124 = kContactLight;
        Slots[Unknown120].Unknown1C += 1;
    }
    if (Slots[Unknown120].Unknown15 == 1) {
        Unknown124 = kContactLight;
    }
    Slots[Unknown120].Unknown10 += 0xF;
    if (Slots[Unknown120].Unknown10 > Slots[Unknown120].Unknown11) {
        Slots[Unknown120].Unknown10 = Slots[Unknown120].Unknown11;
    }
    Slots[Unknown120].Unknown13 = 0;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011EF00__8cBoarderi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011EF00(int which)
{
    if (Unknown118 != 0) {
        switch (which) {
        case 0:
            Unknown128 = true;
            Slots[Unknown120].Unknown13 -= 0xF;
            break;
        case 1:
            Slots[Unknown120].Unknown13 -= 0x2D;
            break;
        case 2: {
            int value = Slots[Unknown120].Unknown13;
            int half = value / 2;
            int lower = value - 0x2D;
            if (half > 0x2D) {
                lower = value - half;
            }
            Slots[Unknown120].Unknown13 = lower;
            break;
        }
        }
        if (Slots[Unknown120].Unknown13 < 0) {
            Slots[Unknown120].Unknown13 = 0;
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011EFD8__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011EFD8()
{
    if (Unknown118 != 0 && Unknown124 == kContactMedium && !Unknown128
        && Unknown11C + 360.44952f < D_00337C58->Unknown730->Unknown1C->Tick) {
        func_0011EF00(0);
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011F050__8cBoarderP8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011F050(cBoarder* other)
{
    int index = other->Unknown460;
    float first = Slots[index].Unknown16;
    float second = Slots[index].Unknown18;
    float third = Slots[index].Unknown1A;
    float low = Slots[index].Unknown14;
    float high = Slots[index].Unknown10;
    float total = first + second + third;
    if (total != 0.0f) {
        Slots[index].Unknown10 = low + (first + (second + second) + third * 3.0f) / (total * 3.0f) * (high - low);
    } else {
        Slots[index].Unknown10 = low;
    }
}
#endif
#endif

INCLUDE_ASM("ai/boarder", getLead__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getLead()
{
    int count = reinterpret_cast<tBoarderAI*>(D_002852F8.getGame()->AI)->Unknown8C;
    for (int i = 0; i < count; i++) {
        cBoarder* other = D_002852F8.getGame()->func_00189B78(i);
        if ((RaceRanking == 0 && other->RaceRanking == 1) || (RaceRanking > 0 && other->RaceRanking == 0)) {
            float target = getTotalPathDistance();
            float otherRemaining = target - other->getDistanceLeft();
            float remaining = target - getDistanceLeft();
            float rate;
            if (remaining <= 0.0f) {
                if (otherRemaining <= 0.0f) {
                    return 0;
                }
                rate = other->getRaceTime() / otherRemaining;
            } else {
                rate = getRaceTime() / remaining;
            }
            int own = getRaceTime();
            return static_cast<int>(rate * (otherRemaining - remaining)) + own - other->getRaceTime();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", estimateFinishTime__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::estimateFinishTime()
{
    if (FinishTime >= 0) {
        return getRaceTime();
    }
    float target = getTotalPathDistance();
    float remaining = target - getDistanceLeft();
    if (remaining <= 0.0f) {
        return getRaceTime();
    }
    return getRaceTime() * target / remaining;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010B1F0__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0010B1F0()
{
    tBoarderCoursePart* part = func_00153F58__9cGameDataii(&gGameData, 0, gGameData.Track);
    return estimateFinishTime() < part->Unknown74;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011F3B8__8cBoarderif (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011F3B8(int flag, float value)
{
    if (flag) {
        Unknown2C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown34 = value;
        Unknown30 = -1;
    } else {
        Unknown2C = -1;
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011F3F8__8cBoarderi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011F3F8(int flag)
{
    if (flag) {
        Unknown2C = -1;
        Unknown30 = D_00337C58->Unknown730->Unknown1C->Tick;
    } else {
        Unknown30 = -1;
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011F430__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
bool cBoarder::func_0011F430()
{
    return Unknown5820.Unknown74.Unknown14 >= 6;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011F440__8cBoarderi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_0011F440(int value)
{
    if (Unknown5AE4 != value) {
        Unknown5AE4 = value;
        if (!value) {
            Unknown5AF0 = 5;
        }
    }
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011F468__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
int cBoarder::func_0011F468()
{
    if (Unknown5AF0 > 0) {
        return Unknown5AF0--;
    }
    return 0;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_0011F488__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
bool cBoarder::func_0011F488()
{
    if (Unknown1EC > 0) {
        return true;
    }
    if (Unknown1E8 != 4) {
        return false;
    }
    return getUnknown46C0().func_0015FE70(0) >= 0.5f;
}
#endif
#endif

INCLUDE_ASM("ai/boarder", _GLOBAL_$I$D_002C5F00);

INCLUDE_ASM("ai/boarder", setControlState__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::setControlState(int arg)
{
    Handler->_setControlState(arg);
}
#endif

INCLUDE_ASM("ai/boarder", setMotionState__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::setMotionState(int arg)
{
    Handler->_setMotionState(arg);
}
#endif

INCLUDE_ASM("ai/boarder", update__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::update()
{
    // Retail calls the rider's own update directly, not through the vtable.
    cBoarder::update();
}
#endif

INCLUDE_ASM("ai/boarder", render__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::render()
{
    func_0011DF68();
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's _$_15cBoarderHandler (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
cBoarderHandler::~cBoarderHandler()
{
}
#endif
#endif

INCLUDE_ASM("ai/boarder", _$_15cBoarderHandler);
#ifdef SKIP_ASM
cBoarderHandler::~cBoarderHandler()
{
}
#endif

INCLUDE_ASM("ai/boarder", _$_22cWipeOutRecoverControl);

INCLUDE_ASM("ai/boarder", _$_15cWipeOutControl);


INCLUDE_ASM("ai/boarder", _$_18cUnknown7E0Control);


INCLUDE_ASM("ai/boarder", _$_20cGetupFromSitControl);


INCLUDE_ASM("ai/boarder", _$_18cSitAndWaitControl);


INCLUDE_ASM("ai/boarder", _$_12cSpinControl);


INCLUDE_ASM("ai/boarder", _$_17cRailSlideControl);


INCLUDE_ASM("ai/boarder", _$_15cPrewindControl);


INCLUDE_ASM("ai/boarder", _$_18cNaturalAirControl);


INCLUDE_ASM("ai/boarder", _$_18cLandNormalControl);


INCLUDE_ASM("ai/boarder", _$_16cLandHardControl);


INCLUDE_ASM("ai/boarder", _$_12cJumpControl);


INCLUDE_ASM("ai/boarder", _$_18cGateLaunchControl);


INCLUDE_ASM("ai/boarder", _$_22cGateAnticipateControl);


INCLUDE_ASM("ai/boarder", _$_18cLessonWaitControl);


INCLUDE_ASM("ai/boarder", _$_17cGate2BaseControl);


INCLUDE_ASM("ai/boarder", _$_17cResetWaitControl);


INCLUDE_ASM("ai/boarder", _$_18cFinishLineControl);


INCLUDE_ASM("ai/boarder", _$_19cFakieCruiseControl);


INCLUDE_ASM("ai/boarder", _$_19cChangeFakieControl);


INCLUDE_ASM("ai/boarder", _$_14cCruiseControl);


INCLUDE_ASM("ai/boarder", _$_12cBumpControl);


INCLUDE_ASM("ai/boarder", _$_12cVoidControl);


INCLUDE_ASM("ai/boarder", _$_21cWipeOutRecoverMotion);


INCLUDE_ASM("ai/boarder", _$_14cWipeOutMotion);


INCLUDE_ASM("ai/boarder", _$_13cStaticMotion);


INCLUDE_ASM("ai/boarder", _$_16cRailSlideMotion);


INCLUDE_ASM("ai/boarder", _$_13cGroundMotion);


INCLUDE_ASM("ai/boarder", _$_10cAirMotion);


INCLUDE_ASM("ai/boarder", func_0010DAA8__FPvPC16tAIUnknownMotionP16tAIUnknownMotion);
#ifdef SKIP_ASM
// 93.4%: differing rows checked against the assembly; retail reads the velocity's members straight from the state,
// ours through its address.
struct tAIUnknownMotion {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Vector Velocity;
};

// How a falling rider's position and velocity change: gravity (weaker on the way up) and drag in the ground plane.
// Nothing calls it.
void func_0010DAA8(void*, const tAIUnknownMotion* state, tAIUnknownMotion* change)
{
    const t4Vector& velocity = state->Velocity;
    t4Vector fall;
    fall.Vector.Z = velocity.Vector.Z > 0.0f ? -850.2414f : -1900.8359f;
    fall.Vector.X = 0.0f;
    fall.Vector.Y = 0.0f;
    fall.Vector.W = 0.0f;
    t4Vector drag;
    drag.Vector.X = velocity.Vector.X * -0.20002478f;
    drag.Vector.Y = velocity.Vector.Y * -0.20002478f;
    drag.Vector.Z = 0.0f;
    drag.Vector.W = 0.0f;
    change->Position = velocity;
    t4Vector acceleration = fall + drag;
    change->Velocity = acceleration;
}
#endif

INCLUDE_ASM("ai/boarder", isLandableSurface__8cBoarderi);
#ifdef SKIP_ASM
bool cBoarder::isLandableSurface(int type)
{
    return type != 6 && type != 9 && type != 10;
}
#endif

INCLUDE_ASM("ai/boarder", mixByte__8cBoarderffUc);
#ifdef SKIP_ASM
float cBoarder::mixByte(float from, float to, unsigned char amount)
{
    return from + amount * (to - from) * (1.0f / 255.0f);
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00122D38__8cBoarder (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
int cBoarder::func_00122D38()
{
    return Unknown5AEC;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00122D40__8cBoarderi (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarder::func_00122D40(int value)
{
    Unknown5AEC = value;
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_0010DB80__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0010DB80()
{
}
#endif

INCLUDE_ASM("ai/boarder", clearHighlights__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::clearHighlights()
{
}
#endif

INCLUDE_ASM("ai/boarder", endHighlight__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::endHighlight()
{
}
#endif

INCLUDE_ASM("ai/boarder", setTrickScore__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::setTrickScore(float)
{
}
#endif

INCLUDE_ASM("ai/boarder", beginHighlight__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::beginHighlight()
{
}
#endif

INCLUDE_ASM("ai/boarder", getRaisedDirection__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// The direction of a vector with half as much again of its height. Nothing calls it.
t4Vector cBoarder::getRaisedDirection(const t4Vector& vector)
{
    return !(vector + t4Vector(0.0f, 0.0f, vector.Vector.Z * 0.5f, 0.0f));
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC20__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0010DC20()
{
    return ViewIndex;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC28__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0010DC28(int value)
{
    ViewIndex = value;
}
#endif

INCLUDE_ASM("ai/boarder", getSkill__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getSkill()
{
    return 1.0f;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC40__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0010DC40()
{
    return ControlState;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC48__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0010DC48()
{
    return MotionState;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC50__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0010DC50()
{
    return BoardKind;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC58__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0010DC58()
{
    return Driver;
}
#endif

INCLUDE_ASM("ai/boarder", getControlCmd__8cBoarderP14tComputerInput);
#ifdef SKIP_ASM
void cBoarder::getControlCmd(tComputerInput*)
{
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC68__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0010DC68()
{
    PrevGridCell = -1;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC78__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0010DC78()
{
    PrevGridCell = GridCell;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DC88__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0010DC88()
{
    return PrevGridCell != GridCell;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DCA0__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0010DCA0()
{
    return FinishTime;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DCA8__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0010DCA8()
{
    return FinishTime >= 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DCB8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0010DCB8()
{
    FinishTime = 0;
}
#endif

INCLUDE_ASM("ai/boarder", __13cBoarderState);
#ifdef SKIP_ASM
cBoarderState::cBoarderState()
{
}
#endif

INCLUDE_ASM("ai/boarder", getInputRecord__13cBoarderCache);
#ifdef SKIP_ASM
int cBoarderCache::getInputRecord()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DD80__13cBoarderCache);
#ifdef SKIP_ASM
int cBoarderCache::func_0010DD80()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DD88__13cBoarderCache);
#ifdef SKIP_ASM
void cBoarderCache::func_0010DD88()
{
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DD90__13cBoarderCache);
#ifdef SKIP_ASM
void cBoarderCache::func_0010DD90()
{
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DD98__13cBoarderCache);
#ifdef SKIP_ASM
void cBoarderCache::func_0010DD98()
{
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DDA0__13cBoarderCache);
#ifdef SKIP_ASM
void cBoarderCache::func_0010DDA0()
{
}
#endif

INCLUDE_ASM("ai/boarder", _$_13cBoarderCache);
#ifdef SKIP_ASM
cBoarderCache::~cBoarderCache()
{
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00123060__13cBoarderModelii (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
void cBoarderModel::func_00123060(int first, int second)
{
    First.func_00203E98(first);
    Second.func_00203E98(second);
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_0010DDD0__14tAIUnknownCell);
#ifdef SKIP_ASM
void tAIUnknownCell::func_0010DDD0()
{
    func_00223790(&gCourseData, static_cast<unsigned short>(Unknown08), static_cast<unsigned short>(Unknown08 >> 16),
                  static_cast<unsigned short>(Unknown0C));
}
#endif

INCLUDE_ASM("ai/boarder", setBox__14cBroadPhaseBoxP6t4vect);
#ifdef SKIP_ASM
void cBroadPhaseBox::setBox(t4vect* box)
{
    setBounds(box, box + 1);
}
#endif

INCLUDE_ASM("ai/boarder", _$_12cRiderMetrix);


INCLUDE_ASM("ai/boarder", _$_13cAirPredictor);


INCLUDE_ASM("ai/boarder", func_0010DE38__14cUnknown10DE38);
#ifdef SKIP_ASM
int cUnknown10DE38::func_0010DE38()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DE40__14cUnknown10DE38);
#ifdef SKIP_ASM
int* cUnknown10DE38::func_0010DE40()
{
    return &Unknown45C;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DE48__14cUnknown10DE38);
#ifdef SKIP_ASM
int* cUnknown10DE38::func_0010DE48()
{
    return &Unknown460;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DE50__14cUnknown10DE38);
#ifdef SKIP_ASM
int* cUnknown10DE38::func_0010DE50()
{
    return &Unknown45C;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010DE58);
#ifdef SKIP_ASM
// The animation player's constructor (cUnknown151980's derived class, made twice by func_00105698): the base's vtable,
// the two clip lists with their (empty) element constructors, the reset, then the derived vtable and the 33 one-method
// callback members, each of which is only a vtable pointer.
extern "C" void* func_0010DE58(tUnknown10DE58* self)
{
    self->Vtable3D4 = D_002A8700;
    tUnknownList1D4* first = &self->Lists[0];
    first->Vtable1D0 = D_002BBD98;
    for (int i = 0x15; i != -1; i--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(first)->func_001EADD0();
    tUnknownList1D4* second = first + 1;
    second->Vtable1D0 = D_002BBD98;
    for (int j = 0x15; j != -1; j--) {
    }
    reinterpret_cast<tUnknown1EAAF0*>(second)->func_001EADD0();
    reinterpret_cast<tUnknown1EAC20*>(first)->func_001EAC20();
    int* state = reinterpret_cast<int*>(first);
    state[0x3AC / 4] = 0;
    state[0x3A8 / 4] = 0;
    state[0x3B0 / 4] = reinterpret_cast<int>(D_002AC220);
    reinterpret_cast<tUnknown10E0F8*>(self)->func_0010E0F8();
    self->Vtable3D4 = D_002AE9D8;
    self->Callbacks[0] = D_002AEC58;
    self->Callbacks[1] = D_002AEC48;
    self->Callbacks[2] = D_002AEC38;
    self->Callbacks[3] = D_002AEC28;
    self->Callbacks[4] = D_002AEC18;
    self->Callbacks[5] = D_002AEC08;
    self->Callbacks[6] = D_002AEBF8;
    self->Callbacks[7] = D_002AEBE8;
    self->Callbacks[8] = D_002AEBD8;
    self->Callbacks[9] = D_002AEBB8;
    self->Callbacks[10] = D_002AEBA8;
    self->Callbacks[11] = D_002AEB98;
    self->Callbacks[12] = D_002AEB58;
    self->Callbacks[13] = D_002AEB48;
    self->Callbacks[14] = D_002AEB38;
    self->Callbacks[15] = D_002AEB28;
    self->Callbacks[16] = D_002AEB18;
    self->Callbacks[17] = D_002AEB08;
    self->Callbacks[18] = D_002AEAF8;
    self->Callbacks[19] = D_002AEAE8;
    self->Callbacks[20] = D_002AEAD8;
    self->Callbacks[21] = D_002AEAC8;
    self->Callbacks[22] = D_002AEAB8;
    self->Callbacks[23] = D_002AEAA8;
    self->Callbacks[24] = D_002AEA98;
    self->Callbacks[25] = D_002AEA88;
    self->Callbacks[26] = D_002AEA78;
    self->Callbacks[27] = D_002AEA68;
    self->Callbacks[28] = D_002AEA58;
    self->Callbacks[29] = D_002AEA48;
    self->Callbacks[30] = D_002AEA38;
    self->Callbacks[31] = D_002AEA28;
    self->Callbacks[32] = D_002AEA18;
    return self;
}
#endif

INCLUDE_ASM("ai/boarder", func_0010E0F8__14tUnknown10E0F8);
#ifdef SKIP_ASM
void tUnknown10E0F8::func_0010E0F8()
{
    reinterpret_cast<tUnknown1EAC20*>(Unknown20)->func_001EACF8();
    Unknown08 = 0x1A6;
    Unknown10 = 1.0f;
    Unknown14 = 0xFFFFFFFF;
    Unknown0C = 0;
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", setValue__13tBoarderValuef);
#ifdef SKIP_ASM
void tBoarderValue::setValue(float value)
{
    Y = 0.0f;
    Z = value;
    X = value;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_001230F0__FRC5tquatT0 (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
tquat func_001230F0(const tquat& a, const tquat& b)
{
    tquat result;
    result.W = a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z;
    result.X = a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y;
    result.Y = a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z;
    result.Z = a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X;
    return result;
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_0010E158__5tquatffff);
#ifdef SKIP_ASM
tquat& tquat::func_0010E158(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_001231D8__FRC8t4Vectorf (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
// Nothing calls it.
t4Vector func_001231D8(const t4Vector& vector, float scale)
{
    return vector * scale;
}
#endif
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's func_00123208__FRC6t3vectf (ai/boarder): no function of this game is paired with it
#ifdef SKIP_ASM
t3Vector func_00123208(const t3vect& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
#endif
#endif

INCLUDE_ASM("ai/boarder", func_0010E170__FPv);
#ifdef SKIP_ASM
// The unit's copy of operator delete.
void func_0010E170(void* block)
{
    if (isInPool(&D_00298590, block)) {
        MemPool_Free(&D_00298590, block);
    } else if (isInPool(&gBlockMan, block)) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

#if 0 // SSX Tricky's source: does not compile against this game's headers yet
// SSX Tricky's __tf13cBoarderState (ai/boarder): no function of this game is paired with it

#endif
