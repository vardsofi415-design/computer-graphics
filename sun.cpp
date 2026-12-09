#include "prefix.h"
#include "sun.h"

sun::sun() {
    setName("Sun");

    // Center circle
    center = new sphere(20);
    center->setColour(1.0f, 0.85f, 0.1f, 1.0f); // Bright yellow
    center->setDeformation(0.7f, 0.1f, 0.7f);   // Flat, round
    center->setPosition(0.0,-0.75,0.0);
    center->setRotation('x', -90);
    center->setParent(this);

    // Rays (extruded wavy shapes, you need to create "sun_ray.txt" and "sun_ray_path.txt")
    // Place 12 rays around the sun, alternating long and short, and rotate each accordingly

    ray1 = new extrusion("sun.txt", "extrusion_path.txt");
    ray1->setColour(1.0f, 0.85f, 0.1f);
    ray1->setDeformation(1.0f, 1.0f, 0.01f); // Long
    ray1->setPosition(0.1,0.02,0.0);
    ray1->setRotation('z',180*atan(0.05));
   // ray1->setRotation('x', -15);
    ray1->setParent(this);

    ray2 = new extrusion("sun.txt", "extrusion_path.txt");
    ray2->setColour(1.0f, 0.85f, 0.1f);
    ray2->setDeformation(0.6f, 0.5f, 0.01f); // Short
    ray2->setPosition(0.6, -0.3, 0.0);
    ray2->setRotation('z', -45);
    ray2->setParent(this);

    ray3 = new extrusion("sun.txt", "extrusion_path.txt");
    ray3->setColour(1.0f, 0.85f, 0.1f);
    ray3->setDeformation(1.0f, 1.0f, 0.01f);//long
    ray3->setPosition(0.75, -0.9, 0.0);
    ray3->setRotation('z', -80);
    ray3->setParent(this);

    ray4 = new extrusion("sun.txt", "extrusion_path.txt");
    ray4->setColour(1.0f, 0.85f, 0.1f);
    ray4->setDeformation(0.6f, 0.5f, 0.01f);//short
    ray4->setPosition(0.45, -1.4, 0.0);
    ray4->setRotation('z', -130);
    ray4->setParent(this);

    ray5 = new extrusion("sun.txt", "extrusion_path.txt");
    ray5->setColour(1.0f, 0.85f, 0.1f);
    ray5->setDeformation(1.0f, 1.0f, 0.01f);//long
    ray5->setPosition(-0.2, -1.5, 0.0);
    ray5->setRotation('z', -175);
    ray5->setParent(this);

    ray6 = new extrusion("sun.txt", "extrusion_path.txt");
    ray6->setColour(1.0f, 0.85f, 0.1f);
    ray6->setDeformation(0.6f, 0.5f, 0.01f);//short
    ray6->setPosition(-0.7, -1.2, 0.0);
    ray6->setRotation('z', -230);
    ray6->setParent(this);

    ray7 = new extrusion("sun.txt", "extrusion_path.txt");
    ray7->setColour(1.0f, 0.85f, 0.1f);
    ray7->setDeformation(1.0f, 1.0f, 0.01f);//long
    ray7->setPosition(-0.75, -0.6, 0.0);
    ray7->setRotation('z', 90);
    ray7->setParent(this);

    ray8 = new extrusion("sun.txt", "extrusion_path.txt");;
    ray8->setColour(1.0f, 0.85f, 0.1f);
    ray8->setDeformation(0.6f, 0.5f, 0.01f);
    ray8->setPosition(-0.5,-0.1,0.0);
    ray8->setRotation('z', 45);
    ray8->setParent(this);

    this->setPosition(-20.0, 9.0, 2.8);
    this->setScale(2.5);
    this->setRotation('z', 10);

}

void sun::hide() {
    center->hide();
    ray1->hide();
    ray2->hide();
    ray3->hide();
    ray4->hide();
    ray5->hide();
    ray6->hide();
    ray7->hide();
    ray8->hide();
  
  
   

}

void sun::show() {
    center->show();
    ray1->show();
    ray2->show();
    ray3->show();
    ray4->show();
    ray5->show();
    ray6->show();
    ray7->show();
    ray8->show();
    
}

void sun::update(float time) {
    float amplitude = 0.06f; // how far rays move in/out
    float speed =5.0f;      // how fast rays pulse

    // Animate each ray's position with a sine wave (use your original base positions)
    ray1->setPosition(0.1 + amplitude * sinf(speed * time + 0), 0.02 + amplitude * cosf(speed * time + 0), 0.0);
    ray2->setPosition(0.6 + amplitude * sinf(speed * time + 1), -0.3 + amplitude * cosf(speed * time + 1), 0.0);
    ray3->setPosition(0.75 + amplitude * sinf(speed * time + 2), -0.9 + amplitude * cosf(speed * time + 2), 0.0);
    ray4->setPosition(0.45 + amplitude * sinf(speed * time + 3), -1.4 + amplitude * cosf(speed * time + 3), 0.0);
    ray5->setPosition(-0.2 + amplitude * sinf(speed * time + 4), -1.5 + amplitude * cosf(speed * time + 4), 0.0);
    ray6->setPosition(-0.7 + amplitude * sinf(speed * time + 5), -1.2 + amplitude * cosf(speed * time + 5), 0.0);
    ray7->setPosition(-0.75 + amplitude * sinf(speed * time + 6), -0.6 + amplitude * cosf(speed * time + 6), 0.0);
    ray8->setPosition(-0.5 + amplitude * sinf(speed * time + 7), -0.1 + amplitude * cosf(speed * time + 7), 0.0);
}