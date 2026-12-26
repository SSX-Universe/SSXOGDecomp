// Descriptive file name: what a race opened or beat, for the result screens (gNews), and the two kinds of best list.
// main/raceprogress and main/gamedata still have their own copies of these.
#ifndef MAIN_NEWS_H
#define MAIN_NEWS_H

// Descriptive names, from the text that cUnlockedOverlay shows for each and from what main/raceprogress adds.
enum tNewsType {
    kNewsShowoffOpen,
    kNewsRaceOpen,
    kNewsCourseOpen,
    kNewsRiderOpen,
    kNewsBoardOpen,
    kNewsOutfitOpen,
    kNewsBoardAffordable, // the rank points reach a special board; no text: the screen skips this and the next two
    kNewsLevel,           // a new rank: its Value is a tRank
    kNewsMedal,
    kNewsAllTricks,        // a trick book is complete
    kNewsTrickBookEntries, // its Value is how many new entries
    kNumNewsTypes
};
struct tNews {
    /* 0x0 */ int Player;
    /* 0x4 */ int Type; // tNewsType
    /* 0x8 */ int Value;
};
extern tNews gNews[];
extern int gNumNews;

// The kinds of best list: cGameData::getRecords' first argument.
enum tRecordListKind { kRecordList_Race, kRecordList_Showoff };

#endif /* MAIN_NEWS_H */
