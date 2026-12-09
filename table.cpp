#include "prefix.h"
#include "table.h"
#include "texture.h"

table::table() {
    setName("Table");

    // Table Top
  
    top = new cube;
    top->setColour(0.6f, 0.3f, 0.1f); // Brown
    top->setDeformation(1.5f, 0.1f, 1.0f);  // Wide, thin, deep
    top->setPosition(0.0f, 0.75f, 0.0f); // Height of table top
    top->setParent(this);
   
    // Leg 1 (Front Left)
    leg1 = new cube;
    leg1->setColour(0.4f, 0.2f, 0.05f);
    leg1->setDeformation(0.1f, 0.75f, 0.1f); // Thin, tall
    leg1->setPosition(-0.65f, 0.09f, 0.45f);
    leg1->setParent(this);

    // Leg 2 (Front Right)
    leg2 = new cube;
    leg2->setColour(0.4f, 0.2f, 0.05f);
    leg2->setDeformation(0.1f, 0.75f, 0.1f);
    leg2->setPosition(0.65f, 0.09f, 0.45f);
    leg2->setParent(this);

    // Leg 3 (Back Left)
    leg3 = new cube;
    leg3->setColour(0.4f, 0.2f, 0.05f);
    leg3->setDeformation(0.1, 0.75, 0.1f);
    leg3->setPosition(-0.65f, 0.09f, -0.45f);
    leg3->setParent(this);

    // Leg 4 (Back Right)
    leg4 = new cube;
    leg4->setColour(0.4f, 0.2f, 0.05f);
    leg4->setDeformation(0.1f, 0.75f, 0.1f);
    leg4->setPosition(0.65f, 0.09, -0.45f);
    leg4->setParent(this);

    this->setPosition(1.0, -11.8, 0.1);

}

void table::hide() {
    top->hide();
    leg1->hide();
    leg2->hide();
    leg3->hide();
    leg4->hide();
}

void table::show() {
    top->show();
    leg1->show();
    leg2->show();
    leg3->show();
    leg4->show();
}