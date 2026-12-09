#ifndef _GHOST_H
#define _GHOST_H

#include "object3d.h"
#include "extrusion.h"
#include "sphere.h"

class ghost : public object3d {
public:
    ghost();
    virtual void hide(void);
    virtual void show(void);
    void animate(float time);


private:
    extrusion* hbody;
    sphere* Leye, * Reye;
};

#endif