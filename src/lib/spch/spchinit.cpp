#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern "C" {
void spchFree(void* block);
void SPCH_FreeBankTable(void);
}
extern int gSPCH_Initialized; // SN114LIB_INIT_MAGIC once the library is started
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Deinit);
#ifdef SKIP_ASM
extern "C" void SPCH_Deinit(void)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gSPCH_Initialized = 0;
        gSampleRequestCallback = 0;
        gGetRuleCallback = 0;
        gSetRuleCallback = 0;
        gEventRuleCallback = 0;
        SPCH_FreeBankTable();
        iSPCH_InitEventDat();
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_InitInGame);
#ifdef SKIP_ASM
extern "C" void iSPCH_InitInGame(void)
{
    for (long i = 0; i < 4; i++) {
        gVoxInGame[(int)i].id = -1;
        gVoxInGame[(int)i].value = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_GetSampleDataRate);
#ifdef SKIP_ASM
int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, unsigned int mode)
{
    int size = (sampleRate * sampleBits) / 8;

    switch (mode) {
    case 0:
        break;
    case 1:
        size = size / 10;
        break;
    case 2:
        size = size * 2 / 7;
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitRuleCallbacks);
#ifdef SKIP_ASM
extern "C" void SPCH_InitRuleCallbacks(int a, int b)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gGetRuleCallback = reinterpret_cast<int (*)(int, int, int)>(a);
        gSetRuleCallback = reinterpret_cast<void (*)(int, int, int)>(b);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitReparmCallback);
#ifdef SKIP_ASM
extern "C" void SPCH_InitReparmCallback(int callback)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gReparmCallback = reinterpret_cast<int (*)(int, int*)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitEventRuleCallback);
#ifdef SKIP_ASM
extern "C" void SPCH_InitEventRuleCallback(int callback)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gEventRuleCallback = reinterpret_cast<int (*)(int)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitBankTable);
#ifdef SKIP_ASM
// 85.5%: same logic, checked against the assembly; register choice and instruction order differ
// Tried the ?: and if forms: retail has movn and a sign extension where ours has sltu.
// Starts the bank table once the library is started. 1 when it could be allocated.
extern "C" long SPCH_InitBankTable(int count)
{
    long result = 0;

    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        if (SPCH_InitBankMem(count)) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Init);
#ifdef SKIP_ASM
extern "C" int SPCH_Init(int (*sampleRequest)(int), int gameSeed, int sampleDataRate)
{
    gSampleRequestCallback = reinterpret_cast<int (*)(SamplePlayInfo*)>(sampleRequest);
    gDataRate = sampleDataRate;
    gGameNum = gameSeed;
    gGetRuleCallback = 0;
    gSetRuleCallback = 0;
    gEventRuleCallback = 0;
    iSPCH_InitRandom(gameSeed);
    iSPCH_InitSentenceChoice();
    SPCH_SetPreLoadTicks(0);
    gFilterSetting = 0;
    iSPCH_InitEventDat();
    iSPCH_InitInGame();
    SPCH_ResetBankTable();
    iSPCH_InitEventQueue();
    gSPCH_Initialized = SN114LIB_INIT_MAGIC;
    return 1;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_ResetBankTable);
#ifdef SKIP_ASM
extern "C" void SPCH_ResetBankTable(void)
{
    gVoxBanks = 0;
    gNumBanks = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_FreeBankTable);
#ifdef SKIP_ASM
extern "C" void SPCH_FreeBankTable(void)
{
    if (gVoxBanks) {
        spchFree(gVoxBanks);
    }
    gVoxBanks = 0;
    gNumBanks = 0;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int (*gSampleRequestCallback)(SamplePlayInfo* info) = 0;
int (*gGetRuleCallback)(int event, int rule, int value) = 0;
void (*gSetRuleCallback)(int event, int rule, int value) = 0;
int (*gReparmCallback)(int attempt, int* data) = 0;
int (*gEventRuleCallback)(int key) = 0;
int gSPCH_Initialized = 0;
int gDataRate = 0;
#endif
