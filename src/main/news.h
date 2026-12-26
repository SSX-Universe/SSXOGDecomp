// Descriptive file name: what a race opened or beat, for the result screens (gNews), and the two kinds of best list.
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
    /* 0x4 */ tNewsType Type;
    /* 0x8 */ int Value;
};
extern tNews gNews[];
extern int gNumNews;

// The kinds of best list: cGameData::getRecords' first argument.
enum tRecordListKind { kRecordList_Race, kRecordList_Showoff };

// A new best-list entry of the race just run, noted for the overlay (descriptive name).
struct tRecordTable; // main/gametable.h
struct tRecordEntry;
struct tNewRecord {
    /* 0x0 */ int Index; // the rider, -1 when unused
    /* 0x4 */ tRecordListKind Kind;
    /* 0x8 */ tRecordTable* Records; // the list it is in
    /* 0xC */ tRecordEntry* New;
};
extern tNewRecord gNewRecords[5];

int getShowoffMedal(int value, int track); // main/raceprogress
int getRaceMedal(int value);

#endif /* MAIN_NEWS_H */
