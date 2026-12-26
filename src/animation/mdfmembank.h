// The rider models' memory and the table of a rider's textures. Descriptive file name (SSX Tricky's decomp has cMdfMemBank's file under it).
#ifndef ANIMATION_MDFMEMBANK_H
#define ANIMATION_MDFMEMBANK_H

// Six pools ("MdfPool") that hand out 128-byte aligned blocks and are only emptied whole; each rider's model uses the
// one with the rider's number (descriptive names).
void resetMdfPool(int pool);
void createMdfPools();
void freeMdfPools();
char* allocFromMdfPool(unsigned int pool, int size);

// The four-letter names of a rider's textures and the ids the graphics manager gave them (cBoarder's Textures, 0x60
// bytes). SSX Tricky's class; its names there are descriptive too.
class cBoarderTextures {
public:
    cBoarderTextures();
    ~cBoarderTextures();
    void reset();
    // Enters the seven names of a rider's textures and makes room for them.
    void createTextures();
    void loadTextureFile(const char* path);   // adds the textures of a shape file
    void loadTextures(void* shapes);          // the same, of one in memory
    void updateTextureFile(const char* path); // replaces the data of the textures that the file has
    void updateTextures(void* shapes);        // the same, from one in memory
    int addName(const char* name);            // the index of a name; it is added when it is new
    int getTextureId(int index);
    int findTextureId(const char* name); // -1 when there is none

    enum { kMaxTextures = 10 };

    /* 0x00 */ int NumTextures;
    /* 0x04 */ char Names[kMaxTextures][5];
    /* 0x38 */ int TextureIds[kMaxTextures]; // -1 when there is none
};

#endif /* ANIMATION_MDFMEMBANK_H */
