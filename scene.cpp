#include "prefix.h"
#include "constants.h" // system-wide constants
#include "utility.h" // general utility functions
#include "light.h"
#include "camera.h"
#include "texture.h"
#include "scene.h"
#include "snd.h"
#include "skybox.h"
#include "fog.h"
#include "viewfrustum.h"
#include "composite1.h"
#include "composite2.h"
// #includes for geometry
#include "sweep.h"
#include "extrusion.h"
#include "cube.h"
#include "pyramid.h"
#include "sphere.h"
#include "torus.h"
#include "terrain.h"
#include "billboard.h"
#include "plane.h"
#include "tsphere.h"
#include "cylinder.h"
#include "disc.h"
#include "table.h"
#include "sun.h"
#include "chairs.h"
#include "person.h"
#include "room.h"
#include "tcube.h"
#include "forest.h"
#include "ghost.h"
// -----------------------------------------------------------------------------------------
// global variables
// -----------------------------------------------------------------------------------------
extern ProgramMode gProgramMode; // initially, we're not animating
extern cameraClass gCamera; // the camera
extern object3d* gSky; // the global skybox
extern fog* gFog; // the global fog
extern viewfrustum* gViewFrustum; // the global view frustum object
extern float gCurrentFrameTime; // the time that the current animation frame was started
extern vector<object3d*> gShapeVector;
typedef vector<object3d*>::iterator shapeVectorIterator;
float camDistance = 50;

// -----------------------------------------------------------------------------------------
// variables that represent 3D objects being used in the animation
// -----------------------------------------------------------------------------------------
// these are really global variables, but you shouldn't need to access them from anywere
// except in this file
// -----------------------------------------------------------------------------------------
  
// pointer of shapes defined here

composite1* Butterfly;
composite2* Flower;
table* tb;
sun* sn;
chairs* chair1, *chair2;
texture* text,*tRoad,*lk;
terrain* theGround;
tcube* road1, * road2;
person* guy;
room* rm;
forest* fr;
ghost* myGhost;
snd*sound,*sound3;
tsphere* lake;

// some lights
light* ambient, * light0, * light1, * light2;

// -----------------------------------------------------------------------------------------
// constructScene
// -----------------------------------------------------------------------------------------
// This function constructs the objects required for the animation.  It is only called once
// when the program is first run.
// Use this to create child objects and bind them to their parents.
// -----------------------------------------------------------------------------------------
void constructScene()
{
	// create the lights first
	ambient = new light(GL_LIGHT_MODEL_AMBIENT);
	light0 = new light(GL_LIGHT0);
	light1 = new light(GL_LIGHT1);
	///Add 3D objects here
	
	Butterfly = new composite1;
	Butterfly->setColour(0.65f, 0.16f, 0.16f, 1.0f);// brown
	Butterfly->setRotation('z', 20.0f);
	gShapeVector.push_back(Butterfly);

	Flower = new composite2;
	Flower->setColour(0.65f, 0.16f, 0.16f, 1.0f);
	Flower->setRotation('y', -30);
	Flower->setRotation('x', -90);
	//Flower->setRotation('z', 20.0f);
	//Flower->update(deltaTime);
	gShapeVector.push_back(Flower);

	tb=new table;

	sn = new sun;
	
	chairs* chair1 = new chairs;
	chair1->setPosition(-1.0, -12.0, 0.1); // Position for first chair
	chair1->setRotation('y', 90);
	gShapeVector.push_back(chair1);

	chairs* chair2 = new chairs;
	chair2->setPosition(3.0, -12.0, 0.1); // Position for second chair
	chair2->setRotation('y', 270);
	gShapeVector.push_back(chair2);

	guy = new person;
	gShapeVector.push_back(guy);


	rm = new room;
	
	fr = new forest(500);
	
	
	text = new texture("sky11-6.jpg");
	theGround = new terrain("ground.bmp");
	theGround->setPosition(0.0, -14.0, 0.0);
	theGround->setScale(2);
	theGround->setTexture(text);
	text = new texture("the_ground.bmp");

	lk = new texture("lake.jpg");
	lake = new tsphere;
	lake->setTexture(lk);
	lake->setColour(0.4f, 0.6f, 1.0f);
	lake->setDeformation(0.6f, 0.01f, 0.6f);
	lake->setScale(12);
	lake->setPosition(-8.3, -12.1, 2.3);

	gSky = new skybox("sky11-");

	myGhost = new ghost;

	tRoad = new texture("the_ground.bmp");
	road1 = new tcube;
	road1->setTexture(tRoad);
	road1->setColour(1.0f, 1.0f, 1.0f);
	road1->setDeformation(0.1f, 15.1f, 15.0f);
	road1->setPosition(1.5, -12.5, -0.5);
	road1->setRotation('z', 90);

  
  sound = new snd("sound.ogg");
  sound3 = new snd("ghost.ogg");

	
}
// -----------------------------------------------------------------------------------------
// resetScene
// -----------------------------------------------------------------------------------------
// This function is called whenever the animation is restarted.  Use it to reset objects
// to their starting position or size, or to reset any aspects of the objects that
// might have been altered during an animation sequence.
// -----------------------------------------------------------------------------------------
void resetScene()
{
	// initialise the camera
	// 
	  gCamera.setPosition(-13.1, 3.8, 40);//5, 15, -2, 
	  gCamera.setTarget(0, 0, 0);
	ambient->setColour(0.5, 0.5, 0.5, 1.0);
	light0->turnOn();
	light0->setPosition(-10, 10, 5);
	light0->setColour(0.7, 0.7, 0.7, 1.0);
	light0->setSpecularColour(0.7, 0.7, 0.7, 1.0);
	light0->makePositional();
	light0->setLinearAttenuation(0.1);
	light1->turnOn();
	light1->setPosition(10, 10, -5);
	light1->setColour(0.7, 0.7, 0.7, 1.0);
	light1->setSpecularColour(0.7, 0.7, 0.7, 1.0);
	light1->makePositional();
	light1->setLinearAttenuation(0.1);

	//reset all objects to their starting position
	
	Butterfly->hide();
	Butterfly->setPosition(4 * cos_d(0), 0.0, 4 * sin_d(0)); // becomes (4, 0, 0)
	myGhost->hide();
	guy->hide();

}
// -----------------------------------------------------------------------------------------
// animateForNextFramei
// -----------------------------------------------------------------------------------------
// This function is called to animate objects ready for the next frame
// -----------------------------------------------------------------------------------------

void animateForNextFrame(float time, long frame)
{

    if (time >= 8.9f){
	myGhost->show();
	guy->show();
	}
	
	// Animate butterfly position
	if (time <= 23.5) {
		Butterfly->show();
		Butterfly->setPosition(-9.0 * cos_d(time * 80), -6.0, -9.0 * sin_d(time * 80));
		//float moveX = -9.0f + (1.9f - cosf(time)) * 2.5f;
		Butterfly->setRotation('z', 5.0f * sinf(time * 9));
		Butterfly->flapWings(time); // wing animation only
	}
	else if(time > 23.5f && time <= 33.0f) {
	float moveX = -7.5f + (1.9f - cosf(time)) * 2.5f;
	Butterfly->setPosition(moveX, -6.5f, 0.0); // stays at y=1.0
	Butterfly->setRotation('z', 5.0f * sinf(time * 4));
	Butterfly->flapWings(time); // wing animation only
	//Butterfly->setPosition(0.0, -8.3f, 0.5f);
	}
	
	else if (time > 33.0f && time <= 35.2f) {
		// Smooth landing phase
		float t = (time - 33.0f) / (35.0f - 33.0f); // Normalized time [0,1]
		float smoothT = t * t * (3 - 2 * t); // Smoothstep easing

		// From fluttering X to final landing X
		float startX = -2.5f;
		float endX = 0.0f;

		// From fluttering Y to flower level Y
		float startY = -6.5f;
		float endY = -8.45f;

		// From hover Z to flower Z
		float startZ = -0.5f;
		float endZ = 0.5f;

		// Interpolated position
		float posX = startX + (endX - startX) * smoothT;
		float posY = startY + (endY - startY) * smoothT;
		float posZ = startZ + (endZ - startZ) * smoothT;

		Butterfly->setPosition(posX, posY, posZ);
		Butterfly->setRotation('z', 5.0f * sinf(time * 4));
		Butterfly->flapWings(time);
	}
	else if (time > 35.2f && time <= 37.0f) {
		// Landed and flapping gently
		Butterfly->setPosition(0.0f, -8.5f, 0.5f); // Final position
		Butterfly->setRotation('z', 0.0f);
		Butterfly->flapWings(time);
	}
	else if (time > 37.0f && time <= 55.0f) {
		// Fly away to the right and upward
		
		// Butterfly flies away in an upward arc to the right
		float t = time - 37.0f;

		// Create a smooth curved arc: rightward and upward with some depth
		float flyX = 0.0f + t * 0.6f;               // Move right
		float flyY = -8.45f + 0.2f * t - 0.005f * t * t; // Ascend then slowly level out
		float flyZ = 0.3f + 0.1f * sinf(t * 2.0f);  // Slight fluttering in Z

		Butterfly->setPosition(flyX, flyY, flyZ);
		Butterfly->setRotation('z', 10.0f * sinf(time * 4)); // Flap tilt
		Butterfly->flapWings(time);
	
	}
	
	if (time >= 24.2) {
	Flower->update(time);
	float angle = 30.0f * time; // 30 degrees per second
	}
	 sn->update(time);
	 rm->update(time);

	 if (time > 8.9f) {
		 guy->update(time);
		 myGhost->animate(time);
	 } 

	 guy->walking = true;



	// if (time >= 0.0 && !sound->isPlaying())
	//	 sound->startSound();
	 //if (time >= 8.6 && sound->isPlaying())
		// sound->stopSound();

	// if (time >= 8.6 && !sound3->isPlaying())
		// sound3->startSound();
	// if (time >= 15 && sound3->isPlaying())
		// sound3->stopSound();

	 if (time >= 0.0 && !sound->isPlaying())
		 sound->startSound();
	 if (time >= 60.0 && sound->isPlaying())
		 sound->stopSound();

	

	 
	 //1st
	 if (time <= 8.6)
	 {
		 gCamera.setPosition(-13.1, 3.8, 40);		 
	 }
	 //2nd scene
	 if (time > 8.5 && time <= 23.5)
	 {
		 // gCamera.setTarget(10, -7, 10);
		 gCamera.setPosition(7.0 ,-7, -33.1);
		 
	 }
	 //3rd upper
	 if (time > 23.8 && time <= 36.0)
		 gCamera.setPosition(0.1, 0.7, 0.1);

	 if (time > 36.0 && time <= 39.9)
		 gCamera.setPosition(-2.1, -5.8, 25);


	 if (time > 40.0 && time <= 55)
		 gCamera.setPosition(-3.1, 2.8, 40);

	

    if (time >= 50)
        gProgramMode = kpmFinished;
   
}