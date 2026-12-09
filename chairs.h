#ifndef _CHAIRS_H
#define _CHAIRS_H

#include "object3d.h"
#include "cube.h"

class chairs : public object3d {
public:
    chairs();
    virtual void hide(void);
    virtual void show(void);
  

private:
    cube* seat;
    cube* back;
    cube* leg1;
    cube* leg2;
    cube* leg3;
    cube* leg4;
};

#endif