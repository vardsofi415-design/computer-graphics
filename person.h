#ifndef _PERSON_H
#define _PERSON_H

#include "object3d.h"
#include "cube.h"
#include "sphere.h"
#include "pyramid.h"
#include "extrusion.h"

class person : public object3d {
public:
    person();
    virtual void hide(void);
    virtual void show(void);
    float walkStartTime = 0;
    bool walking = false;
    float walkZ = -5.4f;
    float walkX = 18.0f;
    void update(float time);

private:
    sphere* head;
    pyramid* body;      // T-shirt
    cube* leftArm;
    cube* rightArm;
    cube* leftLeg;   // Shorts
    cube* rightLeg;  // Shorts
    sphere* leftEye;
    sphere* rightEye;
    cube* mouth;
    cube* hair;
    cube* hat;
    extrusion* hbody;
};

#endif