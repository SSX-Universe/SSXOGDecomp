#include "common.h"

#ifdef SKIP_ASM
#include "snd_platform.h"
#include "snd_mix.h"
#include "snd_stream.h"
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetoverhead);
#ifdef SKIP_ASM
extern "C" int SNDPLATFORM_packetoverhead(void)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplaycreate);
#ifdef SKIP_ASM
extern "C" int SNDPLATFORM_packetplaycreate(int handle, void* mem)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplay);
#ifdef SKIP_ASM
// Starts the voices of a packet player through the software mixer; it does nothing for a hardware voice.
extern "C" int SNDPLATFORM_packetplay(int chan, int voice, int rendermode, int timemult, int pad2, int lowpass,
                                      int highpass, SNDSAMPLEFORMAT* format, unsigned short* azimuth, void** ptsdata)
{
    CHANPUB* channel = &sndgs.chan[voice];
    SNDPLATVOICE* plat = &SndDrvPs2.voice[voice];
    int i;

    channel->samplerate = format->samplerate;
    channel->frames = 0;
    plat->rendermode = rendermode;
    plat->numchan = format->channels;
    if (!(plat->rendermode & RENDERMODE_SPU) && (plat->rendermode & RENDERMODE_MAINCPU)) {
        for (i = 0; i < plat->numchan; i++) {
            MIX_playinit(channel->voices[i] - platsettings()->voicesspu, format->samplerep, 0, 0, ptsdata[i],
                         plat->numchan, channel->frames, -1, -1, i);
        }
        SNDPLATFORM_setpitch(channel->voices[0]);
        SNDPLATFORM_set3dpos(channel->voices[0]);
        SNDPLATFORM_setfxlevel(channel->voices[0], 0);
        SNDPLATFORM_timemult(channel->voices[0], timemult);
        SNDDRV_setcliplevel(channel->voices[0], pad2);
        SNDPLATFORM_lowpass(channel->voices[0], lowpass);
        SNDPLATFORM_highpass(channel->voices[0], highpass);
        for (i = 0; i < plat->numchan; i++) {
            MIX_play(channel->voices[i] - platsettings()->voicesspu);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplaydestroy);
#ifdef SKIP_ASM
extern "C" int SNDPLATFORM_packetplaydestroy(int handle)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getmastervoice);
#ifdef SKIP_ASM
// The voice that owns a voice (itself when it has no owner).
extern "C" int SNDDRV_getmastervoice(int voice)
{
    voice += platsettings()->voicesspu;
    CHANPUB* v = &sndgs.chan[voice];
    return v->masterchan == -1 ? voice : v->masterchan;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getsamplechan);
#ifdef SKIP_ASM
// Which of its owner's extra channels a voice is (0 if none).
extern "C" int SNDDRV_getsamplechan(int voice)
{
    voice += platsettings()->voicesspu;
    CHANPUB* v = &sndgs.chan[voice];
    if (v->masterchan == -1) {
        return 0;
    }
    CHANPUB* owner = &sndgs.chan[v->masterchan];
    for (int i = 1; i < 2; i++) {
        if (owner->voices[i] == voice) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", func_00234210);
#ifdef SKIP_ASM
extern "C" void func_00234210(void)
{
}
#endif
