#ifndef SPCH_INTERNAL_H
#define SPCH_INTERNAL_H

#include "spch.h"
#include "lib/spch/spchpriv.h"

struct EventDat;
struct EventKey;
struct EventSpec;
struct PhraseKey;
struct PhrasePickInfo;
struct RuleTable;
struct SampleRequest;
struct SentencePickInfo;
struct UnkEventRec;
struct UnkIdList;
struct UnkSlotRef;
struct VoxDat;
struct VoxPhrase;
struct VoxSentence;

extern "C" {
void SPCH_FreeBankTable(void);
void SPCH_ResetBankTable(void);
VOXBANKHDR** SPCH_InitBankMem(int count);
int SPCH_InitBankTable(int count);
unsigned short* iSPCH_FindEvent(int key);
void SPCH_AddEventV(int first, int count, ...);
void SPCH_ClearEventQueue(void);
int iSPCH_AddEvent(int* data);
int iSPCH_ChooseSingleSentence(int index);
int iSPCH_AddEventDat(VoxDat* bank, int key);
int SPCH_AddEventDB(VoxDat* bank, unsigned int key);
int SPCH_AddDefaultEventDB(VoxDat* bank);
VOXBANKHDR* SPCH_GetBankPtr(int index);
int iSPCH_FindInsertPosition(void);
int iSPCH_FindBank(unsigned short id);
int iSPCH_FindSubBank(unsigned short id, unsigned short subId);
int iSPCH_TestSubBankBounds(int index, int value);
void iSPCHBank_AddToQueue(VOXBANKHDR* slot, int value);
int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* slot, int value);
int SPCH_Choose(int);
int iSPCH_PlayChosen(int);
int iSPCH_OneChosen(int a);
long spchGetTick(void);
void iSPCH_ClearEvent(unsigned int index);
unsigned short* iSPCH_SearchEventDat(VoxDat* b, unsigned int id);
int iSPCH_FindEventDatInfo(int bank, EventDat** out);
void iSPCH_SplitEventKey(int key, int* bank, int* event);
int iSPCH_MakeEventKey(int bank, int event);
int iSPCH_GetEventDatValue(int key, int* out);
int iSPCH_GetFilterLength(int key);
void iSPCH_InitEventQueue(void);
int iSPCH_FindEventSlot(unsigned int level, int slot, int flag);
int iSPCH_CheckLastEventIndex(int index);
void iSPCH_InitFollowData(UnkIdList* list);
int iSPCH_EventInFollowGroup(unsigned short id, UnkIdList* list);
int SPCH_GetEventCount(int index);
int iSPCH_Callback_EventRule(int a);
void SPCH_PlaySpeech(void);
int SPCH_ChooseSpeech(void);
void iSPCH_InitEventDat(void);
void iSPCH_InitInGame(void);
void SPCH_InitRuleCallbacks(int a, int b);
void SPCH_InitReparmCallback(int callback);
void SPCH_InitEventRuleCallback(int callback);
int iSPCH_Rand(int range, int tag);
int iSPCH_GetPhraseBank(PhraseKey* key, unsigned int* table, UnkSlotRef* out);
void iSPCH_ClearCycleBit(VOXBANKHDR* bank, int bit);
int iSPCH_TestBit(unsigned char* map, int bit);
int iSPCH_ConvertTime(int a);
int iSPCH_DecodeWeight(unsigned char a);
int iSPCH_RepeatEvent(UnkEventRec* rec, int channel);
int iSPCH_ShortRuleStatus(VoxSentence* r, int kind);
int iSPCH_IterateChoice(VoxSentence* r, PhrasePickInfo* entries);
void iSPCH_InitSentencePickInfo(SentencePickInfo* q);
void iSPCH_InitSentenceChoice(void);
void iSPCH_SaveChosenSentence(SentencePickInfo* q, int key, int w0, VoxSentence* rec, int b8, int* data);
void SPCH_SetPreLoadTicks(int value);
unsigned int iSPCH_EACrandom(void);
void iSPCH_SeedRandom(unsigned int seed);
int iSPCH_FindRecentRand(unsigned short v, int n, unsigned short t);
void iSPCH_AddRecentRand(unsigned short value, unsigned short tag);
void iSPCH_InitRandom(unsigned int seed);
int iSPCH_GetRuleID(RuleTable* table, unsigned int index);
int iSPCH_TestRuleBits(unsigned char value, unsigned char ignore, EventSpec* key);
void iSPCH_InitSampleRequest(SampleRequest* obj);
int iSPCH_GetSampleSizeData(VOXBANKHDR* bank, int index, SampleRequest* out);
void iSPCH_SetCycleBits(VOXBANKHDR* bank);
int iSPCH_ChooseEventSearch(UnkIdList* follow, int slot);
int iSPCH_ChooseEvent(int slot);
void iSPCH_ClearOldEvents(int index);
int iSPCH_SentenceUsesParm(VoxSentence* sentence, int id);
void iSPCH_RuleSet(UnkEventRec* rec, int which, int* args);
int iSPCH_GetRuleSettings(UnkEventRec* rec, int* args, unsigned char* missed);
int iSPCH_MatchSample(int bank, SampleRequest* sample, VoxPhrase* phrase, int* values);
int iSPCH_CheckTemplateSample(PhrasePickInfo* pick, VOXBANKHDR* bank, int sample);
int iSPCH_SampleExists(PhrasePickInfo* pick, VOXBANKHDR* bank, int sample);
int iSPCH_ChooseSamples(SentencePickInfo* q, PhrasePickInfo* pick, VoxPhrase* phrase, int* values);
int iSPCH_SentenceLength(VoxSentence* sentence, SentencePickInfo* q);
void iSPCH_OrderSentences(UnkEventRec* rec, unsigned char* order);
int iSPCH_SentenceGetChoices(SentencePickInfo* q, VoxSentence* sentence, int* values, int settings, int missed, int mode);
void iSPCH_RandomizeSentencePicks(VoxSentence* sentence, SentencePickInfo* q);
int iSPCH_ChooseSentenceIteratively(VoxSentence* sentence, SentencePickInfo* q, int limit);
int iSPCH_PickPhraseSample(SentencePickInfo* q, VoxPhrase* phrase, PhrasePickInfo* pick);
int iSPCH_SentenceMakeChoice(SentencePickInfo* q, VoxSentence* sentence, int mode, int limit);
void iSPCH_ConstantRuleSet(UnkEventRec* rec, VoxSentence* sentence, int first);
int iSPCH_MakeSampleRequests(VoxSentence* sentence, int key, int first);
int iSPCH_ChooseSentence(int* data);
}

extern "C" int iSPCH_GetBankNumber(VoxDat* bank);

#endif
