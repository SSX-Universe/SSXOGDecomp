#ifndef BXASSERT_H
#define BXASSERT_H

// This game's build kept its assertions' tests: the failure handler compiled to an empty inline function, and the
// compiler left the loads and branches of the condition in place (a single dead load for a one-field test, an
// unused slt/sltiu for a comparison). SSX Tricky's build has none of this, so code ported from it lacks the
// assertions. The names are descriptive (the file's too); the original macro and handler are not known.
inline void assertFailed() {}
#define ASSERT(cond) \
    if (!(cond)) \
        assertFailed()

#endif /* BXASSERT_H */
