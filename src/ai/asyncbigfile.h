// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), then corrected against this
// game's bx/asyncbigfile (0x2191A8-0x21A270): the vtables (0x002BDCE8, 0x002BDCA0) have 8 slots here, where
// Tricky's have 16, and the placeholder names carry this game's addresses.
#ifndef AI_ASYNCBIGFILE_H
#define AI_ASYNCBIGFILE_H

// bx/asyncbigfile holds the out-of-line copies of the inline functions below (#pragma implementation there).
#pragma interface

// Loads files in the background and keeps them until they are asked for. Size 0x14, the vtable pointer last.
// (The class names are Tricky's, from its type info.)
class cAsyncBigFile {
public:
    cAsyncBigFile();
    virtual ~cAsyncBigFile(); // slot 1
    virtual void func_002193E8(const char* path, int flags); // slot 2: empty here; cMemoryBigFile loads the archive
    virtual void func_002193F8(); // slot 3: empty here; cMemoryBigFile frees the archive
    virtual void func_00219528(); // slot 4: starts loading the queued requests
    virtual void func_00219620(char* dest, const char* path); // slot 5: the name a request is kept under
    virtual void func_00219D50(int index); // slot 6: gives a request up
    virtual bool func_002197F0(int index); // slot 7: whether the request is loaded
    virtual char* func_00219818(int index, int flags); // slot 8: the request's data, unpacked
    // Tricky has these two in its vtable; they are empty.
    void func_002193F0(const char* path, int flags);
    void func_00219400();
    int func_00219660(); // how many requests are queued or loading
    int func_002196A0(const char* path, int flags, int callback, int callbackData); // queues a file
    char* func_00219AC0(int index, int flags, const char* name); // the data in a buffer the caller keeps
    // Inline: bx/asyncbigfile has their copies at its end, after cMemoryBigFile's functions.
    void func_0021A158() { Unknown0C = true; }
    void func_0021A168() { Unknown0C = false; }
    int func_0021A170() { return Unknown0C; }
    void func_0021A178() { Unknown08 = 1; }
    void func_0021A188() { Unknown08 = 0; }
    int func_0021A190() { return Unknown08; }
    int func_0021A198() { return Unknown00; }

    /* 0x00 */ int Unknown00; // whether requests may start loading
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // a request is loading (only kept when Unknown0C is set)
    /* 0x0C */ bool Unknown0C; // load one request at a time
    // vtable pointer at 0x10
};

// The same over an archive held in memory. Size 0x18.
class cMemoryBigFile : public cAsyncBigFile {
public:
    cMemoryBigFile();
    virtual ~cMemoryBigFile();
    virtual void func_002193E8(const char* path, int flags);
    virtual void func_002193F8();
    virtual void func_00219528();
    virtual void func_00219620(char* dest, const char* path);
    virtual void func_00219D50(int index);
    virtual bool func_002197F0(int index);
    virtual char* func_00219818(int index, int flags);

    /* 0x14 */ void* Data; // the archive
};

#endif
