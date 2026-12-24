#ifndef BXASSERT_H
#define BXASSERT_H

// An assert of the retail build. Retail code loads the operands of a test and then does nothing with them, where
// SSX Tricky's has nothing: the compiler leaves exactly that behind for a call to an empty inline function under a
// condition (the branch goes away only after register allocation, and the loads stay). So the game's assert macro
// called an inline function that is empty in this build. Both names are descriptive, not the original ones.
inline void bxAssertFailed() {}
#define BX_ASSERT(cond)                                                                                              \
    if (!(cond)) {                                                                                                   \
        bxAssertFailed();                                                                                            \
    }

#endif /* BXASSERT_H */
