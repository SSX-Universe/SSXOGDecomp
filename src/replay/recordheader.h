// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), copied so that
// bx/bxobjnode and object/counternode compile. Checked against this game: the two words are written by
// every writeToReplayFrame of those units (the type-info function Tricky names the class from doesn't exist here).
#ifndef REPLAY_RECORDHEADER_H
#define REPLAY_RECORDHEADER_H

// Descriptive names (SSX Tricky's; its numbers differ from 0xDEADBF18 on): what cReplayRecordHeader::StateMarker
// holds, a
// number for each class of states. The numbers missing here (02, 0E, 18 and 1C at the end) are used nowhere.
enum tStateMarker {
    kStateMarker_AirMotion = 0xDEADBEF0,
    kStateMarker_AI = 0xDEADBEF1,
    kStateMarker_AnimFrame = 0xDEADBEF2,
    kStateMarker_AnimObjectNode = 0xDEADBEF3,
    kStateMarker_AnimComboNode = 0xDEADBEF4,
    kStateMarker_AnimTexFlipNode = 0xDEADBEF5,
    kStateMarker_AnimPlayer = 0xDEADBEF6,
    kStateMarker_BoarderSequence = 0xDEADBEF7,
    kStateMarker_Boarder = 0xDEADBEF8,
    kStateMarker_AirPredictor = 0xDEADBEF9,
    kStateMarker_BoostNode = 0xDEADBEFA,
    kStateMarker_BxSortObjNode = 0xDEADBEFB,
    kStateMarker_BxTypeObjNode = 0xDEADBEFC,
    kStateMarker_Computer = 0xDEADBEFD,
    kStateMarker_CounterNode = 0xDEADBEFE,
    kStateMarker_CrackedNode = 0xDEADBEFF,
    kStateMarker_CrowdBoxNode = 0xDEADBF00,
    kStateMarker_ScriptNode = 0xDEADBF01,
    kStateMarker_FenceNode = 0xDEADBF03,
    kStateMarker_FlagNode = 0xDEADBF04,
    kStateMarker_RollerNode = 0xDEADBF05,
    kStateMarker_BumpControl = 0xDEADBF06,
    kStateMarker_CruiseControl = 0xDEADBF07,
    kStateMarker_GateAnticipateControl = 0xDEADBF08,
    kStateMarker_GroundMotion = 0xDEADBF09,
    kStateMarker_FinishLineControl = 0xDEADBF0A,
    kStateMarker_ResetWaitControl = 0xDEADBF0B,
    kStateMarker_LandNormalControl = 0xDEADBF0C,
    kStateMarker_LapBoostNode = 0xDEADBF0D,
    kStateMarker_NaturalAirControl = 0xDEADBF0F,
    kStateMarker_MeshAnimNode = 0xDEADBF10,
    kStateMarker_Player = 0xDEADBF11,
    kStateMarker_PrewindControl = 0xDEADBF12,
    kStateMarker_RailNode = 0xDEADBF13,
    kStateMarker_RailSlideControl = 0xDEADBF14,
    kStateMarker_RailSlideMotion = 0xDEADBF15,
    kStateMarker_RandomBoostNode = 0xDEADBF16,
    kStateMarker_RigidBody = 0xDEADBF17,
    kStateMarker_SkelSequence = 0xDEADBF19,
    kStateMarker_SpinControl = 0xDEADBF1A,
    kStateMarker_SplineCursor = 0xDEADBF1B,
    kStateMarker_SplinePathNode = 0xDEADBF1D,
    kStateMarker_TexFlipNode = 0xDEADBF1E,
    kStateMarker_AirControl = 0xDEADBF1F,
    kStateMarker_RiderMetrix = 0xDEADBF20,
    kStateMarker_TrickTriggerNode = 0xDEADBF21,
    kStateMarker_TimerNode = 0xDEADBF22,
    kStateMarker_UVScrollNode = 0xDEADBF23,
    kStateMarker_UVScrollTexFlipNode = 0xDEADBF24,
    kStateMarker_WipeOutMotion = 0xDEADBF25,
    kStateMarker_WipeOutRecoverMotion = 0xDEADBF26,
    kStateMarker_ZBoostNode = 0xDEADBF27,
};

// What every state that a replay frame saves starts with: the base of the *State classes (Tricky's RTTI name).
// It has no virtual functions. Size 0x8.
class cReplayRecordHeader {
public:
    /* 0x0 */ int StateSize;   // the size of the whole state when written
    /* 0x4 */ int StateMarker; // a tStateMarker, when written
};

#endif /* REPLAY_RECORDHEADER_H */
