// From the SSX Tricky decomp (GlitcherOG/SSXTrickyDecomp, commit 14b0829, 2026-12-24), changed to this game's
// layout: the camera data's position half ends four bytes earlier, so the position and every member from Unknown150
// on are four bytes lower. Placeholder names (func_<addr>) are this game's; the Unknown<addr> members keep Tricky's offsets.
#ifndef CAMERA_CAMREGION_H
#define CAMERA_CAMREGION_H

#include "camera/camera.h"

// The regions of the course that have cameras of their own. Descriptive file name.
// The values a region reads from its position half (tCamDataValues, as far as used here).
struct tCamRegionData {
    /* 0x000 */ char Unknown000[0x38];
    /* 0x038 */ float Unknown03C; // the position: x
    /* 0x03C */ char Unknown040[0x28];
    /* 0x064 */ float Unknown068; // y
    /* 0x068 */ char Unknown06C[0x28];
    /* 0x090 */ float Unknown094; // z
    /* 0x094 */ char Unknown098[0x118 - 0x94];
    /* 0x118 */ tCamRegionData* Unknown11C; // the position half's own start
    /* 0x11C */ char Unknown11C_[0x14C - 0x11C];
    /* 0x14C */ float Unknown150; // the radius of the region
    /* 0x150 */ int Unknown154;   // an index into cBxCamera's targets
    /* 0x154 */ char Unknown158[0x170 - 0x154];
    /* 0x170 */ int Unknown174;   // whether the region is a cylinder; a sphere if not
    /* 0x174 */ float Unknown178; // its length
    /* 0x178 */ float Unknown17C; // its turn about z
    /* 0x17C */ float Unknown180; // and about y
    /* 0x180 */ int Unknown184;   // whether the target has to be in the state func_00163468 looks at first
    /* 0x184 */ float Unknown188; // how far the target has to be then
    /* 0x188 */ int Unknown18C;   // whether the target's rider has to be in state 5 or 6
    /* 0x18C */ int Unknown190;   // the stage area the position is relative to, 0 for none
};

// SSX Tricky's CamRegion.
class CamRegion : public cOfflineObject {
public:
    CamRegion(const char* name, void** file, void** fallback);
    CamRegion(tCamRegionData* data) { Data = data; } // over a record already found
    int func_00163468(tCamTarget* targets);
    int func_00163570(tCamTarget* targets);
    int func_00163C68(tCamTarget* targets, tCamTarget* others, int kind);

    /* 0x4 */ tCamRegionData* Data;
};

#endif /* CAMERA_CAMREGION_H */
