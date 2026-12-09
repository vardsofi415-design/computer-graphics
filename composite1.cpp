#include "prefix.h"
#include "composite1.h"
#include "utility.h"
#include "texture.h"

extern vector<object3d*> gShapeVector;
extern float gCurrentFrameTime;

composite1::composite1()
{
	setName("Butterfly");

	// ====== BODY ======
	body = new sphere(30);
	body->setColour(0.1f, 0.0f, 0.1f);  // Dark gray
	body->setShininess(30.0f);
	body->setScale(0.5);
	body->setPosition(0.9, -0.5, -0.2);
	body->setRotation('z', -90);
	body->setDeformation(0.091, 0.9, 0.1);  // Stretched body
	body->useSmoothShading();
	body->setParent(this);

	// ====== ABD ======
	abdomen = new sweep("abdomen.txt", 16);
	abdomen->setColour(0.8f, 0.8f, 0.0f, 0.8f);
	abdomen->setShininess(30.0f);
	abdomen->setScale(0.2);  // slightly smaller than body
	abdomen->setRotation('z', 90);  // match body rotation
	//abdomen->setRotation('x', 10);   // gentle upward curve (optional)
	abdomen->setPosition(0.5, -0.5, -0.2); // shifted back from body
	abdomen->setParent(this);



	// ====== HEAD ======
	head = new sphere(20);
	head->setColour(0.1f, 0.1f, 0.1f);
	head->setPosition(1.3, -0.5, -0.2);
	//head->setDeformation(0.091, 0.9, 0.1);
	head->setRotation('z', -45);
	head->setScale(0.05);
	head->setParent(this);

	// ====== ANTENNAE CYLINDERS ======
	Lantennae = new cylinder(20);
	Lantennae->setColour(0.1f, 0.0f, 0.1f);  // Matches body color
	Lantennae->setPosition(1.5f, -0.5f, -0.23f);  // Starts at head position
	Lantennae->setRotation('z', -90);  // Points backward-left 
	//Lantennae->setRotation('y', 15);   // Slight upward tilt
	Lantennae->setDeformation(0.01f, 0.15f, 0.01f);  // Thin and elegant
	Lantennae->setParent(this);  // Parented to head for natural movement



	Rantennae = new cylinder(20);
	Rantennae->setColour(0.1f, 0.0f, 0.1f);  // Dark gray to match body
	Rantennae->setPosition(1.5f, -0.5f, -0.18f);  // Positioned at head (slightly lower)
	Rantennae->setRotation('z', -90);   // Angled backward (mirrored)
	//Rantennae->setRotation('x', 15);   // Slight upward tilt
    Rantennae->setDeformation(0.01f, 0.15f, 0.01f);  // Thin and elongated
	Rantennae->setParent(this);

	// ====== ANTENNAE TIPS (SPHERES) ======
	upLant = new sphere(30);
	upLant->setColour(0.8f, 0.8f, 0.0f);  // Yellow tips (common in butterflies)
	upLant->setPosition(1.65f, -0.5f, -0.23f);  // At end of left antenna
	upLant->setScale(0.02f);
	upLant->setParent(this);

	upRant = new sphere(30);
	upRant->setColour(0.8f, 0.8f, 0.0f);  // Yellow tips
	upRant->setPosition(1.65f, -0.5f, -0.18f);  // At end of right antenna
	upRant->setScale(0.02f);
	upRant->setParent(this);


	// ====== LEFT WING (extrusion) ======
	lWing = new extrusion("wings.txt", "extrusion_path.txt");
	lWing->setColour(0.0f, 0.0f, 0.5f, 0.4f);
	//lWing->setScale(0.3), (0.3), (0.02);   // flatten the Z for thin wing
	lWing->setRotation('z', 45);
	lWing->setPosition(-0.05, -0.5, -0.2);  // Left of body
	lWing->setRotation('x', -20);
	//lWing->setRotation('y', 15);
	lWing->setDeformation(1, 1, 0.01);
	lWing->setParent(this);


	// ====== RIGHT WING (extrusion) ======
	rWing = new extrusion("wings.txt", "extrusion_path.txt");
	//rWing->setScale(0.3), (0.1), (0.02);
	rWing->setColour(0.0f, 0.0f, 0.5f, 0.4f);
	rWing->setPosition(-0.05, -0.5, -0.2);
	rWing->setRotation('z', 45);
	rWing->setRotation('x', 20);
	rWing->setDeformation(1, 1, 0.01);
	rWing->setParent(this);

    wingAngle = 0.0f;
    wingDirection = 2;

	//this->setPosition(-9.0f, -6.5f, -0.5f);  // Starting at left edge, slightly higher
	this->setRotation('z', 25.0f);  // Slight upward tilt (20 degrees)
	this->setScale(0.7);
}

void composite1::hide() {
    body->hide();
    head->hide();
    upRant->hide();
    upLant->hide();
    Rantennae->hide();
    Lantennae->hide();
    lWing->hide();
    rWing->hide();
}

void composite1::show() {
    body->show();
    head->show();
    upRant->show();
    upLant->show();
    Rantennae->show();
    Lantennae->show();
    lWing->show();
    rWing->show();
}

void composite1::flapWings(float time) {
	//-7.0f, -6.5f, -0.5f -9.0f, -6.5f, -0.5f
	// natural butterfly flapping parameters
	const float maxFlapAngle = 360.0f;  //
	const float flapSpeed = 35.0f;     // Flapping frequency (higher = faster flaps)
	const float bodyBobbing = 0.04f;   // Body movement amplitude

	// Smooth sinusoidal flapping with slight randomness
	float flap = sin(time * flapSpeed) * maxFlapAngle;

	// Asymmetric wing motion (butterflies don't flap perfectly symmetrically)
	float leftFlap = flap * (0.9f + 0.1f * sin(time * 1.f));
	float rightFlap = flap * (0.9f + 0.1f * sin(time * 1.9f));

	// Applying wing rotations with slight forward/backward tilt
	lWing->setRotation('z', 45 + leftFlap);  // Base rotation + flapping
	lWing->setRotation('x', -20 + leftFlap * 0.1f); // Dynamic tilt

	rWing->setRotation('z', 45 - rightFlap);
	rWing->setRotation('x', 20 - rightFlap * 0.1f);

}
