#include "common.h"
#include "filesys_internal.h"
#include "string.h"

#ifdef SKIP_ASM
// The parameters of a synchronous load (SSX 3's name). Size 0x10.
struct FILEREQUEST {
    /* 0x0 */ const char* name;
    /* 0x4 */ void* location;
    /* 0x8 */ int parm;
    /* 0xC */ int abortflag;
};

// The parameters of a load of several files (SSX 3's name).
struct FILELISTREQUEST {
    /* 0x00 */ int count;
    /* 0x04 */ const char** names;
    /* 0x08 */ void** results;
    /* 0x0C */ int memFlags;
    /* 0x10 */ int abortflag;
};
extern int D_003BB930; // the priority the synchronous calls queue their operations with (SSX 3's sync_priority)
extern void* (*D_003BB958)(const char* name, int size, int flags); // the file library's allocator
extern int (*D_003BB95C)(void* block);                              // and its free
extern const char* D_003BBA58; // the device FILE_save puts before a name (SSX 3's REAL_filedevice)

int func_0025BCF8(const char* text);                         // strlen
int func_0025BF10(const char* a, const char* b, int length); // strncmp

int loadfileatom(int priority, void* data);
int loadfilesizeatom(int priority, void* data);
int loadfileatatom(int priority, void* data);
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002366C0);

INCLUDE_ASM("realcore/file/cmn/hlsfile", loadbigheaderatom);
#ifdef SKIP_ASM
// Partial (95.5%, SN compiler): only four padding nops before a branch differ.
// FILE_loadbigheader's atom: loads a big file's header into a buffer from the allocation hook, reading 0xA90 bytes
// first and the rest when the header is larger.
int loadbigheaderatom(int priority, void* data)
{
    FILEREQUEST* req = static_cast<FILEREQUEST*>(data);
    int handle;
    char* header;
    unsigned int size;
    char* full;

    if (FILESYS_opensync(req->name, 1, priority, &handle)) {
        header = (char*)D_003BB958(req->name, 0xA90, req->parm);
        if (header != 0) {
            FILESYS_readsync(handle, 0, header, 0xA90, priority - 1);
            if (!BIG_typeofheader(header)) {
                D_003BB95C(header);
                FILESYS_closesync(handle, priority - 1);
                return 0;
            }
            size = BIG_sizeofheader(header);
            if (size > 0xA90) {
                full = (char*)D_003BB958(req->name, size, req->parm);
                if (full == 0) {
                    D_003BB95C(header);
                    FILESYS_closesync(handle, priority - 1);
                    return 0;
                }
                MEM_copy(full, header, 0xA90);
                D_003BB95C(header);
                header = full;
                FILESYS_readsync(handle, 0xA90, header + 0xA90, size - 0xA90, priority - 1);
            }
            FILESYS_closesync(handle, priority - 1);
            return reinterpret_cast<int>(header);
        }
        FILESYS_closesync(handle, priority - 1);
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002368E8);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_00236908);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_00236958);

INCLUDE_ASM("realcore/file/cmn/hlsfile", REAL__loadfileadr_);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_002369F0);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_loadat);
#ifdef SKIP_ASM
int FILE_loadat(const char* name, void* address, int maxsize)
{
    FILEREQUEST req;
    req.name = name;
    req.location = address;
    req.parm = maxsize;
    req.abortflag = 1;
    return FILESYS_atomic(loadfileatatom, func_002CEBB0(name), D_003BB930, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_00236A98);

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterload);
#ifdef SKIP_ASM
int FILE_scatterload(int count, const char** names, void** results, int memFlags)
{
    FILELISTREQUEST req;
    if (count <= 0) {
        return 0;
    }
    req.count = count;
    req.names = names;
    req.results = results;
    req.memFlags = memFlags;
    req.abortflag = 1;
    return FILESYS_atomic(scatterloadatom, func_002CEBB0(names[0]), D_003BB930, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", FILE_scatterloadz);
#ifdef SKIP_ASM
int FILE_scatterloadz(int count, const char** names, void** results, int memFlags)
{
    FILELISTREQUEST req;
    if (count <= 0) {
        return 0;
    }
    req.count = count;
    req.names = names;
    req.results = results;
    req.memFlags = memFlags;
    req.abortflag = 0;
    return FILESYS_atomic(scatterloadatom, func_002CEBB0(names[0]), D_003BB930, &req);
}
#endif

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_00236BB8);

INCLUDE_ASM("realcore/file/cmn/hlsfile", func_00236C08);
