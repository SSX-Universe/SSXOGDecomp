#ifndef FE_FE3DCHARSELSCREEN_H
#define FE_FE3DCHARSELSCREEN_H

class cPS2GraphicsMan;
extern int gCharSelCursor;
void movieFlipDisplayBuffers(cPS2GraphicsMan* state, int value); // flips the pages
void blankForMovie();
void restoreAfterMovie();
int playMovie(const char* name);
extern "C" int checkCheatCodes(int* code);
void toggleCheat(int which);

#endif /* FE_FE3DCHARSELSCREEN_H */
