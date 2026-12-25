// SSX Tricky's cEffectsLoader (bx/appman.h there): the particle and effect textures, loaded from
// data/textures/particle.ssh by its constructor (visualfx/fxloader). This game has 34 of them (Tricky 38) and the game,
// not the application, keeps the object (cGame at 0x7C).
#ifndef VISUALFX_EFFECTSLOADER_H
#define VISUALFX_EFFECTSLOADER_H

#include "bxassert.h"

class cEffectsLoader {
public:
    cEffectsLoader();
    ~cEffectsLoader(); // empty (main/game has the copy)

    int get(int index) const // descriptive name
    {
        ASSERT(static_cast<unsigned int>(index) < 34);
        return Textures[index];
    }

    /* 0x00 */ int Textures[34]; // texture ids
};

#endif /* VISUALFX_EFFECTSLOADER_H */
