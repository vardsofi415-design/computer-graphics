#include "prefix.h"
#include "room.h"
#include "object3d.h"


room::room() {
    setName("Room");

    
  //The room outside
    out = new cube;
    out->setColour(1.f, 1.0f, 1.0f, 0.2f);
    out->setScale(5.5);
    out->setPosition(1.0, -7.0, 0.0);
	out->setParent(this);
   
	//Window
	cube* w1 = new cube;
	w1->setColour(0.6f, 0.3f, 0.1f);
	w1->setDeformation(0.01f, 0.06f, 0.7f);
	w1->setPosition(-1.0, 0.3, 0.0);
	w1->setScale(0.5);
	w1->setParent(out);

	cube* w2 = new cube;
	w2->setColour(0.6f, 0.3f, 0.1f);
	w2->setDeformation(0.01, 0.7, 0.06);
	w2->setPosition(-1.0, 0.0, -0.3);
	w2->setScale(0.5);
	w2->setParent(out);

	cube* w3 = new cube;
	w3->setColour(0.6f, 0.3f, 0.1f);
	w3->setDeformation(0.01f, 0.06f, 0.7f);
	w3->setPosition(-1.0, -0.3, 0.0);
	w3->setScale(0.5);
	w3->setParent(out);

	cube* w4 = new cube;
	w4->setColour(0.6f, 0.3f, 0.1f);
	w4->setDeformation(0.01, 0.7, 0.06);
	w4->setPosition(-1.0, 0.0, 0.3);
	w4->setScale(0.5);
	w4->setParent(out); 

	
	float hingeZ = 0.7 - (0.19f / 2.0f);  // Right edge of the door
	
	doorPivot = new object3d;
	doorPivot->setPosition(1.0, -0.40, hingeZ); // Right side of door
	doorPivot->setParent(out);
	float doorOffsetZ = 0.19f / 2.0f;  // Half of door thickness

	

	// Create the door relative to the pivot
	Tdoor = new texture("door.jpg");
	door = new tcube;
	door->setTexture(Tdoor);
	door->setColour(0.4f, 0.2f, 0.05f);
	door->setDeformation(0.01f, 0.6f, 0.19f);



	// Offset door backward so hinge is at the FRONT
	door->setPosition(0.0f, 0.0f, doorOffsetZ);  // offset from hinge
	door->setParent(doorPivot);

	// Door handle
	holder = new sphere(20);
	holder->setColour(0.3, 0.6, 0.2);
	holder->setScale(0.07);
	holder->setPosition(0.0, 0.0, 0.095); // Opposite side of hinge
	holder->setParent(door);

}

void room::hide() {
    out->hide();
    w1->hide();
    w2->hide();
    w3->hide();
    w4->hide();
}

void room::show() {
	out->show();
	w1->show();
	w2->show();
	w3->show();
	w4->show();
}
void room::update(float time) {
	if (time > 23.8 && time <= 36) {
		out->hide();
	}
	if (time > 36) {
		out->show();
	}
	if (time < 20.0f) {
		doorPivot->setRotation('y', 0.0f); // Door is closed
	}
	else if (time >= 20.0f && time < 22.0f) {
		// Open the door over 2 seconds
		float t = (time - 20.0f) / 2.0f;
		doorPivot->setRotation('y', -90.0f * t);
	}
	else if (time >= 22.0f && time < 25.0f) {
		// Door remains fully open
		doorPivot->setRotation('y', -90.0f);
	}
	else if (time >= 25.0f && time < 27.0f) {
		// Close the door smoothly over 2 seconds
		float t = (time - 25.0f) / 2.0f;
		doorPivot->setRotation('y', -90.0f * (1.0f - t));
	}
	else {
		// Fully closed
		doorPivot->setRotation('y', 0.0f);
	}
}