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
// Opens a file on the card (sceMcOpen); the descriptor is the sync's result.
int func_00251158(int port, int slot, const char* name, int mode);
// Changes the current directory (sceMcChdir).
int func_00251240(int port, int slot, const char* name);
// Closes, reads and writes an open file (sceMcClose, sceMcRead, sceMcWrite).
int func_00251278(int fd);
int func_00251428(int fd, void* buffer, int size);
int func_00251500(int fd, const void* buffer, int size);
// Deletes a file or an empty directory (sceMcDelete).
int func_00251BB0(int port, int slot, const char* name);
// Formats the card (sceMcFormat).
int func_00251B20(int port, int slot);

#ifdef __cplusplus
}
#endif

#endif /* LIBMC_H */
