#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern "C" {
void func_00208848(void* block);
void func_00242EF8(void);
}
extern int D_002C5B2C; // SN114LIB_INIT_MAGIC once the library is started
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Deinit);
#ifdef SKIP_ASM
extern "C" void SPCH_Deinit(void)
{
    if (D_002C5B2C == SN114LIB_INIT_MAGIC) {
        D_002C5B2C = 0;
        D_002C5B18 = 0;
        D_002C5B1C = 0;
        D_002C5B20 = 0;
        D_002C5B28 = 0;
        func_00242EF8();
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
    if (D_002C5B2C == SN114LIB_INIT_MAGIC) {
        D_002C5B1C = reinterpret_cast<int (*)(int, int, int)>(a);
        D_002C5B20 = reinterpret_cast<void (*)(int, int, int)>(b);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_00242DE8);
#ifdef SKIP_ASM
extern "C" void func_00242DE8(int callback)
{
    if (D_002C5B2C == SN114LIB_INIT_MAGIC) {
        D_002C5B24 = reinterpret_cast<int (*)(int, int*)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_00242E08);
#ifdef SKIP_ASM
extern "C" void func_00242E08(int callback)
{
    if (D_002C5B2C == SN114LIB_INIT_MAGIC) {
        D_002C5B28 = reinterpret_cast<int (*)(int)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_00242E28);
#ifdef SKIP_ASM
// 71.1%: same logic, checked against the assembly; register choice and instruction order differ
// Tried the ?: and if forms: retail has movn and a sign extension where ours has sltu.
// Starts the bank table once the library is started. 1 when it could be allocated.
extern "C" long func_00242E28(int count)
{
    int result = 0;

    if (D_002C5B2C == SN114LIB_INIT_MAGIC) {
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
    D_002C5B18 = reinterpret_cast<int (*)(SamplePlayInfo*)>(sampleRequest);
    D_002C5B40 = sampleDataRate;
    D_002C5B3C = gameSeed;
    D_002C5B1C = 0;
    D_002C5B20 = 0;
    D_002C5B28 = 0;
    iSPCH_InitRandom(gameSeed);
    iSPCH_InitSentenceChoice();
    func_00242878(0);
    D_002C5B44 = 0;
    iSPCH_InitEventDat();
    iSPCH_InitInGame();
    func_00242EE8();
    iSPCH_InitEventQueue();
    D_002C5B2C = SN114LIB_INIT_MAGIC;
    return 1;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_00242EE8);
#ifdef SKIP_ASM
extern "C" void func_00242EE8(void)
{
    D_002C5B30 = 0;
    D_002C5B34 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_00242EF8);
#ifdef SKIP_ASM
extern "C" void func_00242EF8(void)
{
    if (D_002C5B30) {
        func_00208848(D_002C5B30);
    }
    D_002C5B30 = 0;
    D_002C5B34 = 0;
}
#endif

#ifdef SKIP_ASM
// The unit's small variables.
int (*D_002C5B18)(SamplePlayInfo* info) = 0;
int (*D_002C5B1C)(int event, int rule, int value) = 0;
void (*D_002C5B20)(int event, int rule, int value) = 0;
int (*D_002C5B24)(int attempt, int* data) = 0;
int (*D_002C5B28)(int key) = 0;
int D_002C5B2C = 0;
int D_002C5B40 = 0;
#endif
