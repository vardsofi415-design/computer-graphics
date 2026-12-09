#include "prefix.h"
#include "ghost.h"

ghost::ghost() {
    setName("ghost");
    hbody = new extrusion("ghost.txt", "extrusion_path.txt");
    hbody->setColour(1.0, 1.0, 1.0, 0.9);
    //hbody->setScale(0.6);
    hbody->setDeformation(0.5, 0.5, 0.3);
    hbody->setPosition(-10, -11, -0.1);
    hbody->setRotation('y',90);

    Leye = new sphere(10);
    Leye->setColour(0.1f, 0.1f, 0.1f);   // Black
    Leye->setScale(0.3f);               // Eye size
    Leye->setPosition(0.16f, 0.97f, 0.7f); // X, Y, Z relative to hbody
    Leye->setDeformation(0.5, 0.5, 0.1);
    Leye->setParent(hbody);              // Attach to ghost

    // Right Eye
    Reye = new sphere(10);
    Reye->setColour(0.1f, 0.1f, 0.1f);   // Black
    Reye->setScale(0.3f);
    Reye->setPosition(-0.16f, 0.97f, 0.7f);  // Symmetric to left eye
    Reye->setDeformation(0.5, 0.5, 0.1);
    Reye->setParent(hbody);             // Attach to ghost


}
void ghost::hide() {
    hbody->hide();
    Leye->hide();
    Reye->hide();
}

void ghost::show() {
    hbody->show();
    Leye->show();
    Reye->show();
}
//-15, -11, -4
void ghost::animate(float time) {
    float startTime = 8.9f;
    if (time < startTime) return;

    float t = time - startTime;

    float riseDuration = 3.0f;  // duration of the rising phase
    float bounceHeight = 0.3f;
    float bounceSpeed = 3.0f;
    float speed = 0.9f;

    if (t < riseDuration) {
        // Phase 1: Rising up in place
        float riseStartY = -15.0f;
        float riseEndY = -11.0f;
        float riseY = riseStartY + (riseEndY - riseStartY) * (t / riseDuration);
        hbody->setPosition(-10.0f, riseY, 0.0f); // stays in place horizontally while rising
    }
    else {
        // Phase 2: Movement with bounce and sway
        float moveT = t - riseDuration;
        float moveX = -10.0f + moveT * speed;
        if (moveX > -1.2f) moveX = -1.2f; // Clamp position

        float bounceY = -11.0f + fabs(sinf(moveT * bounceSpeed)) * bounceHeight;
        float swayZ = 0.1f + 0.3f * sinf(moveT * 2.0f);

        hbody->setPosition(moveX, bounceY, swayZ);
    }
}


