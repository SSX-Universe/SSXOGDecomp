#ifndef CAMERA_CAMCONTROL_H
#define CAMERA_CAMCONTROL_H

#include "bx/bxobjnode.h"

// The camera control node (RTTI name in SSX Tricky).
class cCamControl : public cBxObjNode {
public:
    cCamControl(int bucket);
    virtual ~cCamControl();
    virtual void update();
    virtual void render(); // empty
};

class cBxCamera;
extern int gReplayCameraRider; // the rider it follows
extern cBxCamera gReplayCamera; // the replay camera
extern void* gpTrackCameraFile; // the loaded camera files: the track's and the common one
extern void* gpCommonCameraFile;
extern int gReplayCameraOn; // whether the replay camera is the only one
void setReplayCameraMode(int mode);
void getReplayCamera(float* yaw, float* pitch, float* distance, float* fieldOfView, int* rider);
void setReplayCamera(float yaw, float pitch, float distance, float fieldOfView, int rider, int update);
void addPlayerCamera(void*, void* object);
void startReplayCamera(int on);
int getReplayCameraMode();
void moveReplayCamera(int command, float scale);
void nextReplayCamera(int);

#endif /* CAMERA_CAMCONTROL_H */
