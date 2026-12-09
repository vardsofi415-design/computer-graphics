#ifndef _TABLE_H
#define _TABLE_H

#include "object3d.h"
#include "cube.h"

class table : public object3d {
public:
    table();
    virtual void hide(void);
    virtual void show(void);
   

private:
    cube* top;
    cube* leg1;
    cube* leg2;
    cube* leg3;
    cube* leg4;
};

#endif