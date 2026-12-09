#ifndef _SUN_H
#define _SUN_H

#include "object3d.h"
#include "sphere.h"
#include "extrusion.h"


class sun : public object3d {
public:
    sun();
    virtual void hide(void);
    virtual void show(void);
    void update(float time);

private:
    sphere* center; // The sun's core
    extrusion* ray1;
    extrusion* ray2;
    extrusion* ray3;
    extrusion* ray4;
    extrusion* ray5;
    extrusion* ray6;
    extrusion* ray7;
    extrusion* ray8;
  
};

#endif