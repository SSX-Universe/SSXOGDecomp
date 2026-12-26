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

#endif /* CAMERA_CAMCONTROL_H */
