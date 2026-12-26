#ifndef FE_FE3DMCOVERLAY_H
#define FE_FE3DMCOVERLAY_H

class cPS2MemCard;
void getCardStatus(cPS2MemCard* card, unsigned short* out);
int isMemoryCardOverlayLoaded(const int* object);

#endif /* FE_FE3DMCOVERLAY_H */
