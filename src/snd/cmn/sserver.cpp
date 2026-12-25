#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_timerservice);
#ifdef SKIP_ASM
// 91.0%: same logic, checked against the assembly; register choice and instruction order differ
// Runs the 100 Hz server as often as needed to keep up with a timer calling this at hz.
extern "C" void SNDSYSI_timerservice(int hz)
{
    if (D_0029A808.installed && !D_0029A808.Unknown82) {
        if (hz != D_0029A808.currenttimerhz) {
            D_0029A808.currenttimerhz = hz;
            D_0029A808.audiotick = 0;
            D_0029A808.servertick = 0;
        }
        if (D_0029A808.incritical) {
            D_0029A808.Unknown11A++;
            return;
        }
        D_0029A808.Unknown82 = 1;
        D_0029A808.servertick++;
        unsigned int target = D_0029A808.servertick * 100 / hz;
        while (target >= D_0029A808.audiotick) {
            D_0029A808.Unknown90();
        }
        D_0029A808.Unknown82 = 0;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_100hzserver);
#ifdef SKIP_ASM
// Runs the 100 Hz clients, then steps every playing voice's LFOs, fade and envelope.
extern "C" void SNDSYSI_100hzserver(void)
{
    D_0029A808.audiotick++;
    iSNDserve();
    for (int client = 0; client < D_0029A808.numserverclients100hz; client++) {
        D_0029A808.serverclient100hz[client]();
    }
    for (int i = 0; i < D_0029A808.voicestotal; i++) {
        CHANPUB* chan = &D_0029A808.chan[i];
        if (chan->status == 1 && chan->handle >= 0) {
            if (chan->ppitchlfo) {
                if (++chan->curpitchlfoentry >= chan->pitchlfolength) {
                    chan->curpitchlfoentry = 0;
                }
                chan->detunepitch = 0;
                iSNDcalcpitch(i);
                SNDPLATFORM_setpitch(i);
            }
            int update = 0;
            if (chan->pvollfo) {
                update = 1;
                if (++chan->curvollfoentry >= chan->vollfolength) {
                    chan->curvollfoentry = 0;
                }
            }
            if (chan->fadePer100Hz != 0) {
                chan->programmedVol += chan->fadePer100Hz;
                update = 1;
                if (chan->fadePer100Hz < 0) {
                    if (chan->programmedVol <= chan->fadeTargetVol) {
                        chan->programmedVol = chan->fadeTargetVol;
                        chan->fadePer100Hz = 0;
                    }
                } else {
                    if (chan->programmedVol >= chan->fadeTargetVol) {
                        chan->programmedVol = chan->fadeTargetVol;
                        chan->fadePer100Hz = 0;
                    }
                }
                if (chan->programmedVol < 0) {
                    SNDstop(chan->handle);
                    continue;
                }
            }
            chan->envduration--;
            if (chan->envpertick != 0) {
                chan->envvol += chan->envpertick;
                update = 1;
            }
            if (chan->envduration == 0) {
                if (++chan->curenvelope >= chan->numenvelopes) {
                    SNDstop(chan->handle);
                    continue;
                }
                ENVELOPE* envelope = &chan->paenvelope[chan->curenvelope];
                chan->envduration = envelope->duration;
                if (chan->envduration < 0) {
                    chan->envduration = 0x7FFFFFFF;
                }
                chan->envpertick = ((envelope->targetvol << 16) - chan->envvol) / chan->envduration;
            }
            if (update) {
                iSNDcalcvol(i);
                if (chan->handle >= 0) {
                    SNDPLATFORM_setvol(i);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_leavecritical);
#ifdef SKIP_ASM
extern "C" void SNDSYS_leavecritical(void)
{
    D_0029A808.incritical--;
    SNDI_mutexunlock();
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_entercritical);
#ifdef SKIP_ASM
extern "C" void SNDSYS_entercritical(void)
{
    SNDI_mutexlock();
    D_0029A808.incritical++;
}
#endif
