#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_SentenceUsesParm);
#ifdef SKIP_ASM
// Whether a sentence uses one of its event's parameters.
extern "C" int iSPCH_SentenceUsesParm(VoxSentence* sentence, int id)
{
    int n = NUMPHRASES(sentence);
    int i = 0;
    int found = 0;

    for (; i < n; i++) {
        VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(reinterpret_cast<char*>(sentence) + sentence->phrases[i] * 4);
        int j;

        if ((phrase->key.bankParm & 0xF) == id) {
            found = 1;
            break;
        }
        for (j = 0; j < 4; j++) {
            if ((phrase->parms[j] & 0xF) == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_GetRuleID);
#ifdef SKIP_ASM
// The id of one of an event's rules, or -1.
extern "C" int iSPCH_GetRuleID(VoxEvent* event, unsigned int index)
{
    int result = -1;
    RuleValues entry;
    RuleEntry* rules = reinterpret_cast<RuleEntry*>(reinterpret_cast<char*>(event) + (((event->numsentences * 2 + 3) & 0x3FC) + 0xC));

    if (index < 8) {
        entry.id = rules[index].id;
        entry.parm = rules[index].parm;
        entry.kind = rules[index].kind;
        result = entry.id;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_RuleSet);
#ifdef SKIP_ASM
// Reports the values of the rules the chosen sentence uses.
extern "C" void iSPCH_RuleSet(VoxEvent* rec, int which, int* args)
{
    if (gSetRuleCallback == 0) {
        return;
    }
    int n = rec->numrules;
    VoxSentence* sentence = reinterpret_cast<VoxSentence*>(reinterpret_cast<char*>(rec) + rec->index[which] * 4);
    RuleEntry* rules = eventRules(rec);

    for (int i = 0; i < n; i++) {
        RuleValues rule;

        rule.id = rules[i].id;
        rule.parm = rules[i].parm;
        rule.kind = rules[i].kind;
        int id = rule.id;
        int parm = rule.parm;
        switch (rule.kind) {
        case 0:
        case 3:
            if (iSPCH_SentenceUsesParm(sentence, parm)) {
                gSetRuleCallback(rec->id, id, args[parm]);
            }
            break;
        case 1:
        case 2:
        case 4:
            break;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_GetRuleSettings);
#ifdef SKIP_ASM
// Asks the game for each rule of an event; returns the bits that are set and stores the unanswered ones in missed.
extern "C" int iSPCH_GetRuleSettings(VoxEvent* rec, int* args, unsigned char* missed)
{
    unsigned char result = 0;
    unsigned char miss = 0;
    int parm;
    int n = rec->numrules;
    RuleEntry* rules = eventRules(rec);

    for (parm = 1; parm < 13; parm++) {
        for (int i = 0; i < n; i++) {
            RuleValues rule;
            int value;
            unsigned char got = 0;

            rule.id = rules[i].id;
            rule.parm = rules[i].parm;
            rule.kind = rules[i].kind;
            int ruleParm = rule.parm;
            if (parm == 12) {
                if (ruleParm != 0) {
                    continue;
                }
                value = 0;
            } else {
                if (ruleParm != parm) {
                    continue;
                }
                value = args[parm];
            }
            unsigned char bit = 1 << (7 - i);
            int id = rule.id;
            if (rule.kind == RULEKIND_PARMSET) {
                if (args[ruleParm] != 0) {
                    got = bit;
                }
            } else {
                int answer;

                if (gGetRuleCallback != 0) {
                    answer = gGetRuleCallback(rec->id, id, value);
                } else {
                    answer = -1;
                }
                if (answer == 0) {
                    got = 0;
                } else if (answer > 0) {
                    got = bit;
                } else {
                    miss |= bit;
                }
            }
            result |= got;
        }
    }
    *missed = miss;
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_TestRuleBits);
#ifdef SKIP_ASM
// Whether the rule bits are the ones a sentence needs; the ones in ignore don't matter.
int iSPCH_TestRuleBits(unsigned char value, unsigned char ignore, EventSpec* key)
{
    int care = key->mask & ~ignore;
    return ((key->value ^ value) & care) == 0;
}
#endif
