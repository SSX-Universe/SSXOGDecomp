#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/* Where splat writes the retail asm. Other versions (configure.py --version) get build/<version>/asm,
 * as in SSX 3's include_asm.h. */
#define ASM_ROOT "asm"

#if !defined(SPLAT) && !defined(M2CTX) && !defined(PERMUTER) && !defined(SKIP_ASM)
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME)                                       \
    __asm__(                                                            \
        ".section .text\n"                                              \
        "   .set noat\n"                                                \
        "   .set noreorder\n"                                           \
        "   .globl\t" #NAME "\n"                                        \
        "   .ent\t" #NAME "\n"                                          \
        "   .include \"" ASM_ROOT "/nonmatchings/" FOLDER "/" #NAME ".s\"\n"     \
        "   .set reorder\n"                                             \
        "   .set at\n"                                                  \
        "   .end\t" #NAME                                               \
    );
#endif
/* For a symbol whose name is too long for a file name (splat's 253-byte limit): splat writes its asm under the
 * `filename:` given in symbol_addrs.txt, so the file is named separately from the symbol. */
#ifndef INCLUDE_ASM_FILE
#define INCLUDE_ASM_FILE(FOLDER, FILE, NAME)                            \
    __asm__(                                                            \
        ".section .text\n"                                              \
        "   .set noat\n"                                                \
        "   .set noreorder\n"                                           \
        "   .globl\t" #NAME "\n"                                        \
        "   .ent\t" #NAME "\n"                                          \
        "   .include \"" ASM_ROOT "/nonmatchings/" FOLDER "/" #FILE ".s\"\n"     \
        "   .set reorder\n"                                             \
        "   .set at\n"                                                  \
        "   .end\t" #NAME                                               \
    );
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)                                    \
    __asm__(                                                            \
        ".section .rodata\n"                                            \
        "    .include \"" ASM_ROOT "/nonmatchings/" FOLDER "/" #NAME ".s\"\n"    \
        ".section .text"                                                \
    )
#endif
__asm__(".include \"include/macro.inc\"\n");
#else
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME)
#endif
#ifndef INCLUDE_ASM_FILE
#define INCLUDE_ASM_FILE(FOLDER, FILE, NAME)
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)
#endif
#endif

#endif /* INCLUDE_ASM_H */