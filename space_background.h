#ifndef SPACE_BACKGROUND_H
#define SPACE_BACKGROUND_H

#include <GL/glut.h>
#include <cstdlib>
#include <cmath>

const int NUM_STARS = 100;
float starX[NUM_STARS];
float starY[NUM_STARS];
float starSpeed[NUM_STARS];
float starBrightness[NUM_STARS];
bool starIncreasing[NUM_STARS];

// Nebula animation
float nebulaPulse = 0.0f;
bool pulseIncreasing = true;
float nebulaAngle = 0.0f;
float nebulaColorShift = 0.0f;

// Shooting star variables
bool shootingStarActive = false;
float shootingStarX = 0, shootingStarY = 0;
float shootingStarSpeedX = 0, shootingStarSpeedY = 0;
int shootingStarTimer = 0;
const int SHOOTING_STAR_DURATION = 50;

void initStars(int width, int height) {
    for (int i = 0; i < NUM_STARS; ++i) {
        starX[i] = rand() % width;
        starY[i] = rand() % height;
        starSpeed[i] = 0.5f + static_cast<float>(rand() % 100) / 200.0f;
        starBrightness[i] = static_cast<float>(rand() % 100) / 100.0f;
        starIncreasing[i] = rand() % 2;
    }
}

void spawnShootingStar(int width, int height) {
    shootingStarX = rand() % width;
    shootingStarY = height;
    shootingStarSpeedX = -4.0f - static_cast<float>(rand() % 30) / 10.0f;
    shootingStarSpeedY = -4.0f - static_cast<float>(rand() % 30) / 10.0f;
    shootingStarTimer = SHOOTING_STAR_DURATION;
    shootingStarActive = true;
}

void updateStars(int width, int height) {
    for (int i = 0; i < NUM_STARS; ++i) {
        starY[i] -= starSpeed[i];
        if (starY[i] < 0) {
            starY[i] = height;
            starX[i] = rand() % width;
        }

        // Twinkling
        if (starIncreasing[i]) {
            starBrightness[i] += 0.01f;
            if (starBrightness[i] > 1.0f) {
                starBrightness[i] = 1.0f;
                starIncreasing[i] = false;
            }
        }
        else {
            starBrightness[i] -= 0.01f;
            if (starBrightness[i] < 0.3f) {
                starBrightness[i] = 0.3f;
                starIncreasing[i] = true;
            }
        }
    }

    // Shooting star update
    if (!shootingStarActive && rand() % 200 == 0) {  // 1 in 200 chance each frame
        spawnShootingStar(width, height);
    }

    if (shootingStarActive) {
        shootingStarX += shootingStarSpeedX;
        shootingStarY += shootingStarSpeedY;
        shootingStarTimer--;
        if (shootingStarTimer <= 0 ||
            shootingStarX < 0 || shootingStarY < 0) {
            shootingStarActive = false;
        }
    }
}

void drawStars() {
    glBegin(GL_POINTS);
    for (int i = 0; i < NUM_STARS; ++i) {
        glColor3f(starBrightness[i], starBrightness[i], starBrightness[i]);
        glVertex2f(starX[i], starY[i]);
    }
    glEnd();
}

void drawShootingStar() {
    if (!shootingStarActive) return;

    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(shootingStarX, shootingStarY);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(shootingStarX + 10.0f, shootingStarY + 10.0f);  // Tail
    glEnd();
}

void drawNebula(int width, int height) {
    // Animation state
    if (pulseIncreasing) {
        nebulaPulse += 0.2f;
        if (nebulaPulse > 10.0f) pulseIncreasing = false;
    }
    else {
        nebulaPulse -= 0.2f;
        if (nebulaPulse < -10.0f) pulseIncreasing = true;
    }

    nebulaAngle += 0.2f;
    if (nebulaAngle > 360.0f) nebulaAngle -= 360.0f;

    nebulaColorShift += 0.005f;
    if (nebulaColorShift > 1.0f) nebulaColorShift = 0.0f;

    float centerX = width / 2.0f;
    float centerY = height / 2.0f;
    float baseRadius = (width < height ? width : height) * 0.3f;
    float animatedRadius = baseRadius + nebulaPulse;

    float red = 0.2f + 0.1f * sin(nebulaColorShift * 2 * 3.14159f);
    float green = 0.0f + 0.1f * cos(nebulaColorShift * 2 * 3.14159f);
    float blue = 0.3f + 0.1f * sin(nebulaColorShift * 4 * 3.14159f);

    glBegin(GL_POLYGON);
    glColor4f(red, green, blue, 0.1f);
    for (int i = 0; i <= 100; ++i) {
        float angle = 2 * 3.1415926f * i / 100 + nebulaAngle * 3.14159f / 180.0f;
        float x = centerX + cos(angle) * animatedRadius;
        float y = centerY + sin(angle) * animatedRadius;
        glVertex2f(x, y);
    }
    glEnd();
}

void drawSpaceBackground(int width, int height) {
    glClearColor(0.0f, 0.0f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawNebula(width, height);
    drawStars();
    drawShootingStar();
}

#endif
