#include "prefix.h"
#include "person.h"

person::person() {
    setName("Person");

    // Head
    head = new sphere(20);
    head->setColour(1.0f, 0.85f, 0.6f); // Skin color
    head->setScale(0.25f);
    head->setPosition(0.0f, 1.7f, 0.0f);
    head->setParent(this);

    // Body (T-shirt)
    body = new pyramid;
    body->setColour(0.2f, 0.4f, 0.8f); // Blue T-shirt
    body->setDeformation(0.5f, 0.6f, 0.2f);
    body->setPosition(0.0f, 0.85f, 0.0f);
    body->setParent(this);

    // Left Arm
    leftArm = new cube;
    leftArm->setColour(0.2f, 0.4f, 0.8f); // Same as T-shirt
    leftArm->setDeformation(0.03f, 0.5f, 0.03f);
    leftArm->setPosition(-0.35f, 0.85f, 0.0f);
    leftArm->setRotation('z',-45);
    leftArm->setParent(this);

    // Right Arm
    rightArm = new cube;
    rightArm->setColour(0.2f, 0.4f, 0.8f); // Same as T-shirt
    rightArm->setDeformation(0.03f, 0.5f, 0.03f);
    rightArm->setPosition(0.35f, 0.85f, 0.0f);
    rightArm->setRotation('z', 45);
    rightArm->setParent(this);

    // Left Leg (Shorts)
    leftLeg = new cube;
    leftLeg->setColour(0.1f, 0.2f, 0.5f); // Dark blue shorts
    leftLeg->setDeformation(0.13f, 0.5f, 0.11f);
    leftLeg->setPosition(-0.2f, -0.2f, 0.0f);
    leftLeg->setParent(this);

    // Right Leg (Shorts)
    rightLeg = new cube;
    rightLeg->setColour(0.1f, 0.2f, 0.5f); // Dark blue shorts
    rightLeg->setDeformation(0.13f, 0.5f, 0.11f);
    rightLeg->setPosition(0.2f, -0.2f, 0.0f);
    rightLeg->setParent(this);

    // Eyes
    leftEye = new sphere(10);
    leftEye->setColour(0.1f, 0.1f, 0.1f); // Black
    leftEye->setScale(0.04f);
    leftEye->setPosition(-0.06f, 1.8f, 0.25f);
    leftEye->setParent(this);

    rightEye = new sphere(10);
    rightEye->setColour(0.1f, 0.1f, 0.1f); // Black
    rightEye->setScale(0.04f);
    rightEye->setPosition(0.06f, 1.8f, 0.25f);
    rightEye->setParent(this);

    // Mouth (a small horizontal cube)
    mouth = new cube;
    mouth->setColour(0.8f, 0.3f, 0.3f); // Reddish
    mouth->setDeformation(0.08f, 0.02f, 0.01f);
    mouth->setPosition(0.0f, 1.6f, 0.25f);
    mouth->setParent(this);

    // Hair (a flat cube on top of the head)
    hair = new cube;
    hair->setColour(0.2f, 0.1f, 0.05f); // Brown
    hair->setDeformation(0.5f, 0.01f, 0.5f);
    hair->setPosition(0.0f, 1.85f, 0.0f);
    hair->setParent(this);

    hat = new cube;
    hat->setColour(0.2f, 0.1f, 0.05f); // Brown
    hat->setDeformation(0.3f, 0.1f, 0.3f);
    hat->setPosition(0.0f, 1.95f, 0.0f);
    hat->setParent(this);


    //this->setRotation('y', -90);
    this->setRotation('y', -90);
    this->setPosition(18, -11.6, -5.4);
}

void person::hide() {
    head->hide();
    body->hide();
    leftArm->hide();
    rightArm->hide();
    leftLeg->hide();
    rightLeg->hide();
    leftEye->hide();
    rightEye->hide();
    mouth->hide();
    hair->hide();
    hat->hide();
}

void person::show() {
    head->show();
    body->show();
    leftArm->show();
    rightArm->show();
    leftLeg->show();
    rightLeg->show();
    leftEye->show();
    rightEye->show();
    mouth->show();
    hair->show();
    hair->show();
    hat->show();
}
void person::update(float time) {
    if (!walking) return;

    float speed = 0.2f;
    float step = sin(time * 5.0f) * 20.0f;

    // Phase 1: Walk to door (x: ~12 ? 11)
    if (walkX > 8.9f) {
        walkX -= 0.02f;
        setRotation('y', 0); // face -x
        setPosition(walkX, -15.0f, walkZ);
        leftLeg->setRotation('x', step);
        rightLeg->setRotation('x', -step);
    }

    // Phase 2: Turn and walk forward through door (z: -15 ? -11)
    else if (time > 8.9f && time <= 20.0f) {
        walkZ += 0.02f;
        setRotation('y', 0); // still face forward
        setPosition(walkX, -11.0f, walkZ);
        leftLeg->setRotation('x', step);
        rightLeg->setRotation('x', -step);
    }

    // Phase 3: Walk left into room (x: 11 ? ~3)
    else if (time > 20.0f && time <= 23.0f) {
        walkX -= 0.02f;
        setRotation('y', -90); // turn left
        setPosition(walkX, -11.6f, walkZ);
        leftLeg->setRotation('x', step);
        rightLeg->setRotation('x', -step);
    }

    

    //5. Sit down on chair
    else if (time > 23.0f) {
        setRotation('y', 90);
        setPosition(3.0f, -11.4f, 0.1f); // lowered y for sitting
        leftLeg->setRotation('x', 90);
        rightLeg->setRotation('x', 90);
   
    }
}
