#ifndef FE_FE3DCHARSELSCREEN_H
#define FE_FE3DCHARSELSCREEN_H

class cPS2GraphicsMan;
extern int gCharSelCursor;
void movieFlipDisplayBuffers(cPS2GraphicsMan* state, int value); // flips the pages
void blankForMovie();
void restoreAfterMovie();
int playMovie(const char* name);
// Descriptive names: what toggleCheat turns on and off (tFE3DButtonCode::Code).
enum tCheatCode {
    kCheat_UnlockAll = 0,
    kCheat_RidersWalk = 3,
    kCheat_UnusedFlag = 4,
    kCheat_ShowTips = 5,
    kCheat_MaxStats = 6,
    kCheat_Board = 7, // with the full stats
    kCheat_10 = 10, // does nothing
    kCheat_None = 11
};
extern "C" int checkCheatCodes(int* code);
void toggleCheat(int which);

#endif /* FE_FE3DCHARSELSCREEN_H */
