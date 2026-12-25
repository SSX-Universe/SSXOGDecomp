#ifndef AI_RIDERSEQUENCEINFO_H
#define AI_RIDERSEQUENCEINFO_H

// How each of the riders' animation sequences is played, by its id (SSX Tricky's gRiderSequenceInfo; this game's
// record is shorter). The table is at 0x2AC2C0, defined in ai/boarderanim.
struct tRiderSequenceInfo {
    /* 0x0 */ int Anim; // a row of kPlayerClipCodes (descriptive name)
    /* 0x4 */ int AnimCategory;
    /* 0x8 */ unsigned int Flags; // descriptive name
    bool isTurn() const { return AnimCategory == 1; } // descriptive name
};
extern const tRiderSequenceInfo gRiderSequenceInfo[];

#endif
