#ifndef SND_VOICE_H
#define SND_VOICE_H

#include "snd_internal.h"
#include "snd.h"

// The calls the sound library's per-sound functions make.
extern "C" {
int SNDVOICEI_get(int handle);
int iSNDpatchkey(int voice, int* key); // steps key over the voices of a sound; 0 after the last
int SNDPLATFORM_stop(int key);
void SNDPLATFORM_set3dpos(int key);
int SNDPLATFORM_setpitch(int key);
void SNDPLATFORM_setvol(int key);
void SNDVOICEI_free(int voice);
void iSNDcalcpitch(int key);
void iSNDcalcvol(int key);
void SNDSYS_add100hzclient(void (*client)(void));
int SNDDRV_selectfx(int flags);
int SNDDRV_setfxbuslevel(int flags, int level);
int SNDfxlevel(int handle, int bus, int value);
int SNDI_fxbuslevel(int flags, int value);
int SNDmastervol(int volume);
int SNDautovol(int handle, int fadetime, int volume);
int SNDpitchmult(int handle, int pitch);
}

#endif /* SND_VOICE_H */
