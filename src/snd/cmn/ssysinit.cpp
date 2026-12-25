#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

extern int gSndOptsDefaultsSet[]; // whether SNDSYS_getopts has set the defaults yet
extern char* kSndAuthor[]; // the library's author string
extern "C" void SNDI_buildazimuthgains(void);
extern "C" void SNDI_fxrestore(int flags, int value, int first, int second, int third);

// Retail has the bodies of SNDSYS_getopts and SNDSYS_setopts inside SNDSYSI_init as well as in the functions
// themselves: these inline helpers give both.
// Fills options with the current settings, setting the defaults up on the first call. Returns the output capabilities'
// result then. Inline: retail has it inside SNDSYSI_init too, and emits the body at the end of the file.
static inline int getopts(SNDSYSOPTS* options)
{
    int result = 0;
    if (gSndOptsDefaultsSet[0] == 0) {
        result = SNDPLATFORM_outputcaps();
        gSndOptsDefaultsSet[0] = 1;
        getSndGlobals()->sso.set.maxbanks = 16;
        getSndGlobals()->prevset = getSndGlobals()->sso.set;
    }
    *options = getSndGlobals()->sso;
    return result;
}

// Applies the caller's settings and callbacks, sets the output up from them, and keeps a copy of the settings.
static inline int setopts(SNDSYSOPTS* options)
{
    getSndGlobals()->sso.set = options->set;
    getSndGlobals()->sso.vec = options->vec;
    SNDPLATFORM_outputset();
    getSndGlobals()->prevset = getSndGlobals()->sso.set;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYSI_init);
#ifdef SKIP_ASM
// Starts the library on a heap of size bytes. 0, or the platform's negative error. The flags are not used.
extern "C" int SNDSYSI_init(void* heap, int size, int)
{
    int result;

    kSndAuthor[0][0] = 'S';
    if (getSndGlobals()->installed) {
        return 0;
    }
    SNDI_memclear(heap, size);
    SNDMEMI_init(heap, size);
    if (getSndGlobals()->voicestotal == 0) {
        result = getopts(&getSndGlobals()->sso);
        if (result < 0) {
            return result;
        }
        setopts(&getSndGlobals()->sso);
    }
    getSndGlobals()->chan = static_cast<CHANPUB*>(SNDMEMI_allocz(getSndGlobals()->voicestotal * sizeof(CHANPUB)));
    getSndGlobals()->banklist = static_cast<BANKLIST*>(SNDMEMI_allocz(getSndGlobals()->sso.set.maxbanks * sizeof(BANKLIST)));
    if (getSndGlobals()->Unknown90 == 0) {
        getSndGlobals()->Unknown90 = SNDSYSI_100hzserver;
    }
    SNDI_mutexalloc();
    getSndGlobals()->audiotick = 0;
    getSndGlobals()->mastervol = 127;
    getSndGlobals()->numuserdataclients = 0;
    getSndGlobals()->numserverclients100hz = 0;
    getSndGlobals()->numserverclients = 0;
    result = SNDPLATFORM_init();
    if (result < 0) {
        SNDPLATFORM_restore();
        SNDI_mutexfree();
        return result;
    }
    getSndGlobals()->installed = 1;
    if (getSndGlobals()->sso.set.outputchannels == 2) {
        getSndGlobals()->srcchancfg3d[1][0] = 0xC000;
        getSndGlobals()->srcchancfg3d[1][1] = 0x4000;
    } else {
        getSndGlobals()->srcchancfg3d[1][0] = 0xE000;
        getSndGlobals()->srcchancfg3d[1][1] = 0x2000;
    }
    SNDI_buildazimuthgains();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_restore);
#ifdef SKIP_ASM
// Shuts the library down. Returns the most of its heap that was in use, in percent, or -10 if it isn't installed.
extern "C" int SNDSYS_restore()
{
    if (!getSndGlobals()->installed) {
        return -10;
    }
    SNDI_fxrestore(0, 0, 0, -1, -1);
    if (getSndGlobals()->UnknownD4) {
        getSndGlobals()->UnknownD4();
    }
    if (getSndGlobals()->UnknownE0) {
        getSndGlobals()->UnknownE0();
    }
    if (getSndGlobals()->streamrestore) {
        getSndGlobals()->streamrestore();
    }
    if (getSndGlobals()->midirestore) {
        getSndGlobals()->midirestore();
    }
    SNDstopall();
    if (getSndGlobals()->bankremove) {
        getSndGlobals()->bankremove(-1);
    }
    SNDPLATFORM_restore();
    SNDMEMI_free(getSndGlobals()->chan);
    SNDMEMI_free(getSndGlobals()->banklist);
    getSndGlobals()->installed = 0;
    SNDI_mutexfree();
    return SNDMEMI_percentused();
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_getopts);
#ifdef SKIP_ASM
extern "C" int SNDSYS_getopts(SNDSYSOPTS* options)
{
    return getopts(options);
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_setopts);
#ifdef SKIP_ASM
extern "C" int SNDSYS_setopts(SNDSYSOPTS* options)
{
    return setopts(options);
}
#endif

#ifdef SKIP_ASM
// The unit's initialised data (retail's values; scripts/check_data.py compares them).
int gSndOptsDefaultsSet[1] = { 0 };

char* kSndAuthor[1] = { "SNDAUTHOR: Dave Mercier, Tuesday 02:38PM Jun 27, 2000, V6.1" };
#endif
