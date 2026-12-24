#ifndef LIBMC_H
#define LIBMC_H

// Sony's memory card library (libmc 1.6.3), as far as util/bxps2memcard calls it. The functions are still
// unnamed in this executable; the Sony names in the comments come from the arguments (SSX Tricky's decomp has the
// same calls) and are leads.
#ifdef __cplusplus
extern "C" {
#endif

// Waits for or polls the last call; its result goes to *result (sceMcSync).
int func_00251638(int mode, int* cmd, int* result);
// Asks for the card's type, free space and format flag (sceMcGetInfo).
int func_00251780(int port, int slot, int* type, int* free, int* format);
// Reads up to maxEntries directory entries matching name into table (sceMcGetDir).
int func_002518C8(int port, int slot, const char* name, unsigned int mode, int maxEntries, void* table);
// Formats the card (sceMcFormat).
int func_00251B20(int port, int slot);

#ifdef __cplusplus
}
#endif

#endif /* LIBMC_H */
