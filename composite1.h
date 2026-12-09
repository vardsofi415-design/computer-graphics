#ifndef _composite1_H
#define _composite1_H

#include "object3d.h"
#include "sphere.h"
#include "cylinder.h"
#include "sweep.h"
#include "plane.h"
#include "pyramid.h"
#include "extrusion.h"

class composite1 : public object3d {
public:
	composite1();
	virtual void hide(void);
	virtual void show(void);
	void flapWings(float time);
	

private:
	sphere* body, * head, * upRant, * upLant;
	cylinder* Rantennae, *Lantennae;
	extrusion* lWing,* rWing;
	sweep* abdomen;

	float wingAngle;
	int wingDirection;
};

#endif
