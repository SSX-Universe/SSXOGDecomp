#ifndef AI_PLAYER_H
#define AI_PLAYER_H

#include "ai/boarderhandler.h"
#include "replay/recordheader.h"

class cBxReplayFrame;
class cInput;
class cPadRumble; // ai/player.cpp
class cHighlightRecorder;
class cHighlight;
union tControlCmd;

// The player's saved state, at 0x890. Size 0xC.
struct tPlayerState {
    /* 0x0 */ int StateSize;
    /* 0x4 */ int StateMarker;
    /* 0x8 */ int RandomGrab; // descriptive name: the grab chosen while kIS_RandomGrab is held
};

// A human player's rider: takes the commands from the pad, shakes it, and records the highlights for the replay. The
// offsets are this game's; the names are SSX Tricky's.
class cPlayer : public cBoarderHandler {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // The rider himself, the handler's virtual base (descriptive name).
    cBoarder* Rider() { return this; }
    void setInput(cInput* input);
    void updateSpeedScale();
    bool isEventAhead(int type, float ahead);
    virtual void update();
    virtual void getControlCmd(tControlCmd* cmd);
    virtual void rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void rumble(float value);
    virtual void beginHighlight();
    virtual void setTrickScore(float value);
    virtual void endHighlight();
    virtual void clearHighlights();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    cHighlight* getHighlight(int index);
    bool hasHighlight(int index);
    cInput* getInput();

    /* 0x890 */ tPlayerState State;
    /* 0x89C */ int Unknown89C; // nothing uses it
    /* 0x8A0 */ cInput* Input;
    /* 0x8A4 */ cPadRumble* Rumble;
    /* 0x8A8 */ void* ReplayCache;
    /* 0x8AC */ cHighlightRecorder* Snapshots;
};

#endif /* AI_PLAYER_H */
