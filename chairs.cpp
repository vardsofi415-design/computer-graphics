#include "prefix.h"
#include "chairs.h"

chairs::chairs() {
    setName("Chair");

    // Seat
    seat = new cube;
    seat->setColour(0.2f, 0.4f, 0.2f); // Wood color
    seat->setDeformation(0.6f, 0.1f, 0.7f);  // Wide, thin
    seat->setPosition(0.0f, 0.5f, 0.0f);
    seat->setParent(this);

    // Back
    back = new cube;
    back->setColour(0.2f, 0.4f, 0.2f);
    back->setDeformation(0.5f, 0.7f, 0.1f);  // Tall, thin
    back->setPosition(0.0f, 1.3f, -0.6f);
    back->setParent(this);

    // Leg 1 (Front Left)
    leg1 = new cube;
    leg1->setColour(0.5f, 0.25f, 0.1f);
    leg1->setDeformation(0.1f, 0.5f, 0.1f);
    leg1->setPosition(-0.3f, 0.08f, 0.3f);
    leg1->setParent(this);

    // Leg 2 (Front Right)
    leg2 = new cube;
    leg2->setColour(0.5f, 0.25f, 0.1f);
    leg2->setDeformation(0.1f, 0.5f, 0.1f);
    leg2->setPosition(0.3f, 0.08f, 0.3f);
    leg2->setParent(this);

    // Leg 3 (Back Left)
    leg3 = new cube;
    leg3->setColour(0.5f, 0.25f, 0.1f);
    leg3->setDeformation(0.1f, 0.5f, 0.1f);
    leg3->setPosition(-0.3f, 0.08f, -0.3f);
    leg3->setParent(this);

    // Leg 4 (Back Right)
    leg4 = new cube;
    leg4->setColour(0.5f, 0.25f, 0.1f);
    leg4->setDeformation(0.1f, 0.5f, 0.1f);
    leg4->setPosition(0.3f, 0.08f, -0.3f);
    leg4->setParent(this);

    this->setRotation('y', 90);
    //this->setPosition(3.0, -10.2, -0.4);
    
    

}

void chairs::hide() {
    seat->hide();
    back->hide();
    leg1->hide();
    leg2->hide();
    leg3->hide();
    leg4->hide();
}

void chairs::show() {
    seat->show();
    back->show();
    leg1->show();
    leg2->show();
    leg3->show();
    leg4->show();
}