#ifndef SPCH_H
#define SPCH_H

// EA's speech library (SPCH), exposed as plain C.
#ifdef __cplusplus
extern "C" {
#endif

// The speech library's start-up calls (names from SSX 3).
int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, unsigned int type);
int SPCH_Init(int (*sampleRequest)(int), int gameSeed, int sampleDataRate);

// Adds a loaded bank header to the library and returns its bank handle.
int SPCH_AddBank(void* header);

// Takes a bank out of the library; its memory stays the caller's.
void SPCH_FreeBank(int bank);

// Plays the sentences that are chosen for a channel. Returns the number of phrases.
int SPCH_Play(int channel);

// Shuts the speech library down.
void SPCH_Deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* SPCH_H */
