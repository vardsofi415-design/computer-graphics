#ifndef _composite2_H
#define _composite2_H

#include "object3d.h"
#include "sphere.h"
#include "cylinder.h"
#include "sweep.h"
#include "plane.h"
#include "pyramid.h"
#include "extrusion.h"

class composite2 : public object3d {
public:
	composite2();
	virtual void hide(void);
	virtual void show(void);
	void update(float time); // Call this every frame

	

private:
	//sphere *in1,*in2,*in3,*in4,*in5;
	cylinder* stable;
	extrusion* petal1, * petal2, * petal3, * petal4, * petal5, * petal6, * petal7, * petal8;
	sweep* vase;
	//pyramid* rSepal, * lSepal;

	float bloomAmount; // 0 = closed, 1 = open
	float bloomSpeed;  // How fast the flower blooms
	
	float wingAngle;
	int wingDirection;
};

#endif
