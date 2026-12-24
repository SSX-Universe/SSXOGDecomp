// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// util/menu compiles. Layouts, offsets and placeholder names (func_<addr>, D_<addr>, tu_<addr>,
// Unknown<addr>) are Tricky's: only what a matching function of this game uses has been checked here.
// Descriptive file name (the real one isn't known).
// Included by ai/ai.h, after the types that the rider's members need. The rider's type info and inline functions are in ai/boarder
// in the original, so that unit implements this header.
#ifndef AI_BOARDER_H
#define AI_BOARDER_H
#pragma interface

// A rider (what the game's rider list holds). RTTI name "8cBoarder" (type-info function 0x122EB0, vtable
// 0x367640); Tricky's boarder is SSX 3's cRider. Its RTTI bases are cBoarderCache (the vtable pointer at offset
// 0, vtable 0x3676F0, destructor 0x122FF8) and cBoarderState at 0x10 (a cReplayRecordHeader); the members of
// both are listed here as the rider's own for now.
class cBoarderCache {
public:
    virtual ~cBoarderCache();
    virtual void func_0010DDA0();
    virtual void func_0010DD98();
    virtual void func_0010DD90();
    virtual void func_0010DD88();
    virtual int func_0010DD80();
    virtual int func_0010DD78();
};

// Descriptive name: a row of a matrix by value. Retail has the copy in line in functions 0x11A098, 0x11D4E8 and 0x136C48.
inline t4Vector getRow(const t4Matrix& matrix, int row)
{
    t4Vector v = matrix.Rows[row];
    return v;
}

// A matrix of the rider at 0x5760, unnamed: his constructor runs one for each of its rows. Size 0x40.
struct tAIUnknown5760 {
    /* 0x00 */ t4Vector Rows[4];
};

class cBoarder : public cBoarderCache, public cBoarderState {
public:
    void func_00104FA8();
    void func_00105050(int index, class tAIUnknownEntry* entry);
    void func_00107BC8(int arg);
    void func_00107DB8();
    void func_001071F0(float height); // back to the AI path
    // The functions of the units at 0x1100D8-0x115308.
    void func_001100D8(const t4Vector& direction);
    void func_0010E6D8();
    // One rider pushing against another; true when it knocks this one over.
    int func_0010EE48(cBoarder* other, tAIUnknownSlot* slot, const t4Vector& direction, float impulse);
    void func_0010F278(const t4Vector& normal, int flag);
    void func_0010F4D8();
    void func_0010FC30(const struct tIntersectInfo& info);
    void func_0010FE48(struct tInstanceRecord* inst, const struct tRiderFrame& hit, const struct tIntersectInfo& info,
                       float depth);
    void func_00110148();
    int func_00110940();
    void func_00110CB0(const struct tRiderFrame& hit, const t4Vector& normal, float speed);
    void func_00110E58();
    void func_00110EA8(const t4Vector& offset);
    void func_001110F0(float turn);
    void func_001111F0(float turn);
    void func_00111248(float first, float second);
    void func_001112F8(float value);
    void func_00111360(float value);
    void func_00111500();
    int func_00111670(int hold, int trick); // the grab trick held on the pad
    void func_00111AF8(int first, int second);
    void func_00111C18();
    void func_00111D30();
    void func_00111E20();
    void func_00111E98();
    void func_00111F98();
    void func_00112008(float value);
    bool func_001125E8();
    void func_00112980();
    void func_00113180();
    void func_00114270(t4Matrix& matrix);
    bool func_00114F78(const t4Vector& normal, float& angle, float& turn);
    void func_001129E8(const t4Vector& axis, float angle);
    void func_00112BD8(); // not written
    void func_00113040();
    void func_00115308();
    void func_001148C8(float time, t4Vector& position, t4Vector& velocity); // moves them on by a time
    void placeOnPath(float height);
    void func_0010A088(const struct tRiderFrame* frame);
    // Descriptive name: the point a distance ahead of the rider, the way he moves. In line in functions 0x118610 and 0x118830:
    // written in place, they drop to 83.9% and 97.6%.
    t4Vector getAhead(float distance) const { return Unknown140 + distance * !Unknown150; }

    // Descriptive name: retail forms the address of the counts before it reads one (cTrickTriggerNode), as a
    // function in line that returns them does.
    tAIUnknown5894& getUnknown83D0() { return Unknown83D0; }

    // Descriptive name: the scoring state at 0x8370 (SSX Tricky's member Unknown5820).
    cAIUnknown5820* getScoring() { return reinterpret_cast<cAIUnknown5820*>(UnknownPad8370); }

    // This game's functions.
    void func_00105828();
    void func_001057D0();
    void func_00107C60();
    void func_00109D20(char* name);
    void func_00107CB0(float value);
    void func_00107AF0(int arg);
    void func_0010AF08();
    cBoarder();
    virtual ~cBoarder();
    virtual void update();
    virtual void func_001050F0(); // the reset
    virtual void func_0010DC60(tComputerInput* input);
    virtual void func_00107798(tPathEventNode* event);
    virtual void func_00107A40(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void func_00107A50(float value);
    virtual float func_0010DC30();
    virtual void func_0010DBA0(); // slot 0x78: no argument
    virtual void func_0010DB98(float value);
    virtual void func_0010DB90(); // slot 0x88: no argument
    virtual void func_0010DB88();
    virtual void func_0010DB80();
    void func_0010A2C0(float* first, float* second); // not written
    void func_00117180();
    void func_00117190();
    bool func_0010DB30(int type);
    float func_0010DB58(float from, float to, unsigned char amount);
    void func_00129628();
    void func_00126748();
    void func_001166F0();
    void func_00123FC8();
    void func_00129500();
    void func_00107070(float time);
    void func_0011DB00(t4Vector& axis, float& angle);
    bool func_00124920(cBoarder* other, tAIUnknownSlot* slot, const t4Vector& direction, float impulse);
    void func_00124DD0(const t4Vector& normal, int arg);
    void func_001257A0(const t4Vector& normal);
    void func_00125088();
    void func_00125A00(struct tInstanceRecord* inst, const tAIUnknownWipeOut& hit, const struct tIntersectInfo& info,
                       float depth);
    void func_00125CB8();
    bool func_00126250();
    void func_00126540(const tAIUnknownWipeOut& hit, const t4Vector& normal, float speed);
    void func_00125C48(const t4Vector& vector);
    void func_0012B340(t4Vector& position, t4Vector& velocity, float time, int fine);
    void func_001267A0(const t4Vector& offset);
    bool func_00128AE8(); // whether there is ground under the board
    void func_00126948(float value);
    bool func_001272E8(bool start, int tweak);
    void func_00126AC8(float value);
    void func_00126B38(float first, float second);
    void func_00126C00(float value);
    void func_00126C78(float value);
    void func_00126E30();
    void func_00126FC0();
    void func_00127298();
    void func_00127918(float x, float y);
    void func_00127D08();
    void func_00127E80();
    void func_00128150();
    void func_00128470();
    void func_001284E0(float value);
    void func_00128E20();
    void func_00128E90(const t4Vector& axis, float angle);
    void func_00129008();
    void func_0012AE18(float value);
    bool func_0012BA78(const t4Vector& normal, float& angle, float& turn);
    void func_0012BEE0();
    void func_00107A68();
    void func_00107A88(int flag);
    void func_0010B330(int arg);
    void func_00116A68(int count, tAIUnknownEntry* entry);
    int func_00122D38();
    void func_00122D40(int value);
    void func_0010DB88(int value);
    int func_0010DC20();
    void func_0010DC28(int value);
    int func_0010DC40();
    int func_0010DC48();
    int func_0010DC50();
    int func_0010DC58();
    int func_0010DCA0();
    void func_0010DCB8();
    void func_0010DC68();
    void func_0010DC78();
    bool func_0010DC88();
    bool func_0010DCA8();
    float func_0010AF78();
    bool func_0011F430();
    void func_0011F440(int value);
    int func_0011F468();
    void func_0010AE78(float value);
    void func_0010AE98(float value);
    void func_00106578(cEventPath* first, cAIPath* second);
    void func_0011F3B8(int flag, float value);
    void func_0010A1B8();
    void func_0010ACA8(int amount);
    void func_00109D28();
    void func_001099F0(bool first, bool second);
    int func_0010AFC0();
    bool func_0010B1F0();
    void func_0011F3F8(int flag);
    void func_00107A58();
    void func_0010B340(int arg);
    void func_00116A88(int flag);
    void func_0010AEF0();
    void func_0011E9A0();
    void func_0011AFA8();
    void func_00107C80();
    void func_0010AEC0(float value);
    void func_0010ABB0(int points);
    cBxCamera* func_001093E8();
    void func_00109448(const t4Vector& position, const t4Vector& vector, int flag, float value, float arg);
    int func_0010A100();
    int func_0010A150();
    bool func_0011F488();
    void func_001099B0(float value);
    void func_0011B018(float value);
    void func_0011A840(int arg);
    void func_0010AC10(float value);
    void func_0010AE08(float value);
    bool func_00109420();
    int func_00109CC0();
    int func_00109C50();
    float func_0010A030();
    float func_0010AF58();
    float func_0010AF30();
    int func_0010AF80();
    void func_0011EA70(cBoarder* other);
    void func_0011EAF8(cBoarder* other);
    void func_0011EBF8(cBoarder* other);
    void func_0011ECF8(cBoarder* other);
    void func_0011EF00(int which);
    void func_0011EFD8();
    float func_001055F8();
    void func_0011F050(cBoarder* other);
    t4Vector func_0010DBA8(const t4Vector& vector);
    void func_00109DA8();
    void func_0011D830(const tAIUnknownWipeOut& wipeOut);
    int func_0010B140();
    void func_00116A18(int flag);
    void func_00107348(float first, float second);
    void func_00119C90(float first, float second, int third);
    void func_001065A8();
    void func_001067A8();
    void func_00106A60(int leave);
    void func_00118C08(float ahead);
    void func_0011A098(const t4Matrix& start);
    void func_00106CA0(int arg);
    void func_00119220(float value, int arg);
    void func_00107408(float first, float second, int third);
    void func_0011A020(float first, float second, int index);
    void func_0011B1F8();
    void func_00117170();
    // THIS GAME's layout. The comments are offsets in the rider; the member names are SSX Tricky's. "checked": retail
    // shows the member there (the constructor __8cBoarder, the reset func_001050F0, pairs of identical code).
    // "unchecked": the place follows from the neighbours only.
    /* 0x000 */ // vtable pointer (cBoarderCache's), checked
    /* 0x010 */ // cBoarderState (0x390 bytes, 16-byte aligned), checked
    /* 0x3A0 */ cBoarderSphereTree Unknown470; // checked
    /* 0x610 */ t4vect Unknown6E0[2]; // unchecked. the corners the box at 0x630 is set to
    /* 0x630 */ cBroadPhaseBox Unknown700; // checked. its edges follow Unknown6E0
    /* 0x6B8 */ int Unknown788; // unchecked. the motion type the sound last started with
    /* 0x6BC */ int Unknown78C; // unchecked. the same
    /* 0x6C0 */ int Unknown790; // unchecked. the surface type the sound last started with
    /* 0x6C4 */ int Unknown794; // unchecked. the same
    /* 0x6C8 */ float Unknown798; // unchecked. the landing and wipeout sounds take their volume from it
    /* 0x6CC */ cAIUnknown79C Unknown79C; // checked (place); 0x6588 bytes here, SSX Tricky's 0x3F24 declared
    char UnknownPad45F0[0x6C54 - 0x6CC - sizeof(cAIUnknown79C)];
    /* 0x6C54 */ int Unknown6C54[0x11]; // checked (the constructor fills it with -1)
    /* 0x6C98 */ int Unknown6C98[0x11]; // checked, the same
    /* 0x6CDC */ char UnknownPad6CDC[0x18]; // unchecked
    /* 0x6CF4 */ void* Unknown6CF4; // checked. an animation player (func_0014BF30 writes it to the replay)
    /* 0x6CF8 */ void* Unknown6CF8; // checked. a second one
    /* 0x6CFC */ cAIUnknown4838 Unknown4838; // checked (place)
    /* ...... */ cAIUnknown46C0 Unknown46C0; // unchecked: its place here is not known
    char UnknownPad72A0[0x75B0 - 0x6CFC - sizeof(cAIUnknown4838) - sizeof(cAIUnknown46C0)];
    /* 0x75B0 */ t4Matrix Unknown4A60; // checked (place)
    /* 0x75F0 */ t4Matrix Unknown4AA0; // unchecked
    /* 0x7630 */ t4Matrix Unknown4AE0[50]; // checked
    /* 0x82B0 */ tAIUnknown5760 Unknown5760; // unchecked
    /* 0x82F0 */ cEventPath* Unknown57A0; // checked
    /* 0x82F4 */ cAIPath* Unknown57A4; // checked
    /* 0x82F8 */ char Unknown57A8[8];
    /* 0x8300 */ cAirPredictor Unknown57B0; // checked
    // Tricky's scoring state (cAIUnknown5820 Unknown5820) starts at 0x8370 here and is smaller; it is left as
    // placeholders but for the counts of the run.
    char UnknownPad8370[0x83D0 - 0x8300 - sizeof(cAirPredictor)];
    /* 0x83D0 */ tAIUnknown5894 Unknown83D0; // checked
    char UnknownPad848C[0x8584 - 0x83D0 - sizeof(tAIUnknown5894)];
    /* 0x8584 */ cBoarderHandler* Unknown5AE0; // checked
    /* 0x8588 */ int Unknown5AE4; // unchecked
    /* 0x858C */ int Unknown5AE8; // unchecked
    /* 0x8590 */ int Unknown5AEC; // unchecked
    /* 0x8594 */ int Unknown5AF0; // unchecked
    /* 0x8598 */ char Unknown5AF4[8];
};

#endif /* AI_BOARDER_H */
