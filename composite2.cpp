#include "prefix.h"
#include "composite2.h"
#include "utility.h"
#include "texture.h"

composite2::composite2() {
    setName("Flower");

    // ====== PETALS ======
     petal1 = new extrusion("petal.txt", "extrusion_path.txt");
     petal1->setColour(0.65f, 0.16f, 0.16f, 0.8); // Yellow
    petal1->setShininess(30.0f);
   //  petal1->setScale(2);
    // petal1->setPosition(0.1, -0.5, -0.2);
     petal1->setRotation('z', -45);
     //petal1->setRotation('x', 90);
     petal1->setDeformation(1.9, 0.9, 0.1);
   // petal1->useSmoothShading();
    petal1->setParent(this);

    petal2 = new extrusion("petal.txt", "extrusion_path.txt");
    petal2->setColour(0.65f, 0.16f, 0.16f, 0.8);
    petal2->setShininess(30.0f);
    //petal2->setScale(2);
   // petal2->setPosition(0.0, 0.9, -0.2);
   // petal2->setRotation('z', 30);
  //  petal2->setRotation('x', 90);
    petal2->setDeformation(1.9, 0.9, 0.1);
    petal2->useSmoothShading();
    petal2->setParent(this);

    petal3 = new extrusion("petal.txt", "extrusion_path.txt");
    petal3->setColour(0.65f, 0.16f, 0.16f, 0.8);
    petal3->setShininess(30.0f);
    //petal3->setScale(2);
    //petal3->setPosition(-0.9, -0.5, -0.2);
    petal3->setRotation('z', -90);
   // petal3->setRotation('x', 90);
    petal3->setDeformation(1.9, 0.9, 0.1);
    petal3->useSmoothShading();
    petal3->setParent(this);

    petal4 = new extrusion("petal.txt", "extrusion_path.txt");
    petal4->setColour(0.65f, 0.16f, 0.16f, 0.8);
    petal4->setShininess(30.0f);
    //petal4->setScale(2);
    //petal4->setPosition(0.0, -0.9, -0.2);
    petal4->setRotation('z', -135);
   // petal4->setRotation('x', 90);
    petal4->setDeformation(1.9, 0.9, 0.1);
    petal4->useSmoothShading();
    petal4->setParent(this);

    petal5 = new extrusion("petal.txt", "extrusion_path.txt");
    petal5->setColour(0.65f, 0.16f, 0.16f, 0.8);
    petal5->setShininess(30.0f);
   // petal5->setScale(2);
    //petal5->setPosition(0.7, 0.7, -0.2);
    petal5->setRotation('z', 45);
  //  petal5->setRotation('x', 90);
    petal5->setDeformation(1.9, 0.9, 0.1);
    petal5->useSmoothShading();
    petal5->setParent(this);

   petal6 = new extrusion("petal.txt", "extrusion_path.txt");
    petal6->setColour(0.65f, 0.16f, 0.16f, 0.8);
    petal6->setShininess(30.0f);
   // petal6->setScale(2);
   // petal6->setPosition(-0.7, 0.7, -0.2);
    petal6->setRotation('z', 90);
   // petal6->setRotation('x', 90);
    petal6->setDeformation(1.9, 0.9, 0.1);
    petal6->useSmoothShading();
    petal6->setParent(this);

    petal7 = new extrusion("petal.txt", "extrusion_path.txt");
    petal7->setColour(0.65f, 0.16f, 0.16f, 0.8);
    petal7->setShininess(30.0f);
    //petal7->setScale(2);
    // petal6->setPosition(-0.7, 0.7, -0.2);
    petal7->setRotation('z', 135);
   // petal7->setRotation('x', 90);
    petal7->setDeformation(1.9, 0.9, 0.1);
    petal7->useSmoothShading();
    petal7->setParent(this);


    petal8 = new extrusion("petal.txt", "extrusion_path.txt");
    petal8->setColour(0.65f, 0.16f, 0.16f, 0.8);
    petal8->setShininess(30.0f);
  //  petal8->setScale(2);
    // petal6->setPosition(-0.7, 0.7, -0.2);
    petal8->setRotation('z', 180);
   // petal8->setRotation('x', 90);
    petal8->setDeformation(1.9, 0.9, 0.1);
    petal8->useSmoothShading();
    petal8->setParent(this);

    // ====== STABLE ======
    stable = new cylinder;
    stable->setColour(0.1f, 0.8f, 0.4f);
    stable->setShininess(30.0f);
    stable->setScale(0.5);
    stable->setRotation('x', 90);
    stable->setDeformation(0.08, 2.8, 0.08);
    stable->setPosition(0.0, -0.07, -1.2);
    stable->setParent(this);

    // ====== INSIDE SPHERES ======

    vase = new sweep("vase.txt", 20);
    vase->setColour(0.1f, 0.16f, 0.16f, 0.5);
    vase->setPosition(-0.0, 0.0, -3.2);
    vase->setRotation('x',90);
    vase->setScale(1.8);
    vase->setDeformation(0.5, 2.0, 0.5);
    vase->setParent(this);

    

      this->setPosition(1.0f, -9.5f, 0.2f);  
    // this->setRotation('x', 45.0f);  
     this->setScale(0.5);
     this->setRotation('x', -60);
     //this->setPosition(0.0, 0.0, 0.5);
     
}

void composite2::hide() {
    petal1->hide();
    petal2->hide();
    petal3->hide();
    petal4->hide();
    petal5->hide();
    petal6->hide();
    stable->hide();
   

    bloomAmount = 0.1f;
    bloomSpeed = -0.8f; // Adjust for faster/slower bloom

   
}

void composite2::show() {
    petal1->show();
    petal2->show();
    petal3->show();
    petal4->show();
    petal5->show();
    petal6->show();
    stable->show();
    
}
void composite2::update(float time) {
    // Bloom animation parameters
    float bloomStart = 24.2f;
    float bloomEnd = 32.0f;
    float bloomAmount;

    if (time < bloomStart)
        bloomAmount = 0.0f;
    else if (time > bloomEnd)
        bloomAmount = 1.0f;
    else
        bloomAmount = (time - bloomStart) / (bloomEnd - bloomStart);

    // Closed and open angles for each petal (adjust as you like)
    float closedAngles[8] = {-10, 10, -20, 15, -25, 15, -17, 17 };
    float openAngles[8] = { 0, 315,  45,  270 , 90, 225, 135, 180 };

    // Animate only the petals
    petal1->setRotation('z', closedAngles[0] + (openAngles[0] - closedAngles[0]) * bloomAmount);
    petal2->setRotation('z', closedAngles[1] + (openAngles[1] - closedAngles[1]) * bloomAmount);
    petal3->setRotation('z', closedAngles[2] + (openAngles[2] - closedAngles[2]) * bloomAmount);
    petal4->setRotation('z', closedAngles[3] + (openAngles[3] - closedAngles[3]) * bloomAmount);
    petal5->setRotation('z', closedAngles[4] + (openAngles[4] - closedAngles[4]) * bloomAmount);
    petal6->setRotation('z', closedAngles[5] + (openAngles[5] - closedAngles[5]) * bloomAmount);
    petal7->setRotation('z', closedAngles[6] + (openAngles[6] - closedAngles[6]) * bloomAmount);
    petal8->setRotation('z', closedAngles[7] + (openAngles[7] - closedAngles[7]) * bloomAmount);

    
}