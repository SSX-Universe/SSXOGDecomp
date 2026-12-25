// The events sound/bxspeech and the file after it (_Unknown/tu_001F2AB0) send to the speech library.
#ifndef SOUND_BXSPEECH_H
#define SOUND_BXSPEECH_H

#include "common.h"

// An event for the speech library: its number, then up to eleven values. (The real name isn't known.)
struct tSpeechEvent {
    tSpeechEvent()
    {
        for (int i = 11; i >= 0; i--) {
            Data[i] = 0;
        }
    }

    /* 0x00 */ int Data[12];
};

extern "C" int iSPCH_AddEvent(tSpeechEvent* event); // the speech library takes an event (unnamed)

#endif /* SOUND_BXSPEECH_H */
