#ifndef _ROOM_H
#define _ROOM_H

#include "object3d.h"
#include "cube.h"
#include "sphere.h"
#include "tcube.h"
#include "texture.h"
class room : public object3d {
public:
    room();
    virtual void hide(void);
    virtual void show(void);
    void update(float time);
    bool opening = false;
    
   

private:
    cube* out,*w1,*w2,*w3,*w4;
    tcube* door;
    texture* Tdoor,*tRoad;
    object3d* doorPivot;
    sphere* holder;
};

#endif