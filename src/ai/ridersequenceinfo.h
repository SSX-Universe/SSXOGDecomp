#ifndef AI_RIDERSEQUENCEINFO_H
#define AI_RIDERSEQUENCEINFO_H

// What kind of sequence it is (SSX 3's type name; the values' names are descriptive).
enum tAIAnimCategoryID { kAnimCategory_None = -1, kAnimCategory_Turn = 1 };

// A row of kPlayerClipCodes. An enum: retail loads it across stores of ints (descriptive name).
enum tAIAnimClipID { kAnimClip_None = -1 };

// How each of the riders' animation sequences is played, by its id (SSX Tricky's gRiderSequenceInfo; this game's
// record is shorter). The table is at 0x2AC2C0, defined in ai/boarderanim.
struct tRiderSequenceInfo {
    /* 0x0 */ tAIAnimClipID Anim; // a row of kPlayerClipCodes (descriptive name)
    /* 0x4 */ tAIAnimCategoryID AnimCategory;
    /* 0x8 */ unsigned int Flags; // descriptive name
    bool isTurn() const { return AnimCategory == 1; } // descriptive name
};
// A record from its three numbers.
#define RIDER_SEQUENCE(clip, category, flags) \
    { static_cast<tAIAnimClipID>(clip), static_cast<tAIAnimCategoryID>(category), flags }
extern const tRiderSequenceInfo gRiderSequenceInfo[];

#endif
