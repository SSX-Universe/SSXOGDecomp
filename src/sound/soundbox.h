#ifndef SOUND_SOUNDBOX_H
#define SOUND_SOUNDBOX_H

// The sound boxes of a course: volumes that make a sound while the first rider is in them. The class is named after its
// allocation "SoundBoxes"; the other names are descriptive.

#include "common.h"
#include "math/vector.h"

// The shapes a volume can have.
enum tBoxVolumeType { kBoxVolume_Box = 0, kBoxVolume_Sphere = 1, kBoxVolume_Cylinder = 2 };

struct tBoxVolume {
    /* 0x00 */ float Centre[3];
    /* 0x0C */ float Min[3];
    /* 0x18 */ float Max[3];
    /* 0x24 */ int Unknown24; // nothing reads it
    /* 0x28 */ float Radius;
    /* 0x2C */ int Unknown2C; // nothing reads it
    /* 0x30 */ int Type; // a tBoxVolumeType
};

// What a sound box does. The two others are asked for, but make no sound.
enum tSoundBoxKind { kSoundBox_Sound = 0, kSoundBox_1 = 1, kSoundBox_2 = 2 };

// Bits of tSoundBox::Flags.
enum tSoundBoxFlag {
    kSoundBox_RiderInside = 1,
    kSoundBox_Active = 2 // it has a cActiveAudio
};

// Size 0x7C. cBXAudio::PlayEmitterSound plays its sound.
struct tSoundBox {
    /* 0x00 */ tBoxVolume Volume;
    /* 0x34 */ short IsLooped; // 1: the sound goes on until it is faded out
    /* 0x36 */ short Kind; // a tSoundBoxKind
    /* 0x38 */ short Bank; // -1 for none; from 0x84 on one of the named banks
    /* 0x3A */ short Patch; // -1 for none
    /* 0x3C */ char Unknown3C[4]; // nothing reads it
    /* 0x40 */ int Flags; // tSoundBoxFlag
    /* 0x44 */ char Unknown44[0x8]; // nothing reads it
    /* 0x4C */ int Ticks; // how long it goes on after the rider has left it; 0 or less for 100
    /* 0x50 */ float VanishDistance; // how far the sound is heard, in centimetres
    /* 0x54 */ char Unknown54; // nothing reads it
    /* 0x55 */ unsigned char SoundVolume;
    /* 0x56 */ char Unknown56[2]; // nothing reads it
    /* 0x58 */ signed char IsPlaced; // 1: the sound comes from the box's centre
    /* 0x5C */ float MinSpeed; // the rider has to be this fast, in a tenth of the unit of his Speed
    /* 0x60 */ char Unknown60[0x1C]; // nothing reads it

    // Retail works these answers out as values.
    bool isPlaced() const { return IsPlaced == 1; }
    bool isKind1() const { return Kind == kSoundBox_1; }
    bool isKind2() const { return Kind == kSoundBox_2; }
};

// The boxes that touch one cell of the course's grid.
struct tSoundBoxCell {
    void clear();

    /* 0x0 */ int Unknown0; // nothing reads it
    /* 0x4 */ int Count;
    /* 0x8 */ int* Items; // their indices in Boxes; in the file, an offset into the grid's Items
};

// The file (.wds): its header, the cells, the items and the boxes.
struct tSoundBoxFile {
    /* 0x00 */ char Unknown00[4]; // nothing reads it
    /* 0x04 */ float Version; // 0.01
    /* 0x08 */ t3Vector Origin;
    /* 0x14 */ int Unknown14; // copied from the file to the grid with the next one, and not read there
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Width;
    /* 0x20 */ int Height;
    /* 0x24 */ char Unknown24[0x4C]; // nothing reads it
    /* 0x70 */ tSoundBoxCell Cells[1];
};

struct tSoundBoxGrid {
    tSoundBoxGrid();
    ~tSoundBoxGrid();
    void purge();
    int getCells(int width, int height); // the address of Cells
    int getCell(int x, int y); // the address of a cell of the course's grid
    int setName(const char* name);
    const char* getName();
    // Inferred: what both the constructor and the destructor do. Only the destructor clears File between them.
    void resetCellSize()
    {
        Version = 0.01f;
        Origin = t3Vector(0.0f, 0.0f, 0.0f);
    }
    void resetGrid()
    {
        Unknown14 = 0;
        Unknown18 = 0;
        Width = 0;
        Height = 0;
    }

    /* 0x00 */ char* File;
    /* 0x04 */ float Version;
    /* 0x08 */ t3Vector Origin;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Width;
    /* 0x20 */ int Height;
    /* 0x24 */ tSoundBoxCell* Cells;
    /* 0x28 */ int* Items;
    /* 0x2C */ tSoundBox* Boxes;
    /* 0x30 */ char Name[0x40];
};

// The member SoundBoxes of gCourseData, as code with a label of its own reads it
extern tSoundBoxGrid* gCourseSoundBoxes[];

extern "C" {
int isPointInVolume(const tBoxVolume* volume, const float* point);
int isPointInBox(const tBoxVolume* volume, const float* point);
int isPointInCylinder(const tBoxVolume* volume, const float* point);
int isPointInSphere(const tBoxVolume* volume, const float* point);
float getDistanceToCentre(const tBoxVolume* volume, const float* point);
int loadBoxGrid(tSoundBoxGrid* boxes, const char* name);
int initBoxGrid(tSoundBoxGrid* grid, tSoundBoxFile* data);
int findBoxCell(tSoundBoxGrid* boxes, const float* position);
}

#endif
