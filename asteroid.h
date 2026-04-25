#ifndef ASTEROID_H
#define ASTEROID_H

#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

void drawAsteroid(int x, int y, int width, int height) {
    glColor3f(0.4f + static_cast<float>(rand() % 10) / 50.0f, 0.3f, 0.2f);

    int segments = 12 + rand() % 4; // random irregularity
    float radius = width / 2.0f;

    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; ++i) {
        float angle = 2.0f * 3.1415926f * i / segments;
        float noise = (rand() % 10) / 40.0f; // makes the shape bumpy
        float dx = (radius + noise * radius) * cos(angle);
        float dy = (radius + noise * radius) * sin(angle);
        glVertex2f(x + radius + dx, y + radius + dy);
    }
    glEnd();

    // Add craters (just small dark circles on top)
    glColor3f(0.2f, 0.2f, 0.2f);
    for (int i = 0; i < 2 + rand() % 3; ++i) {
        float cx = x + radius + (rand() % width - width / 2) / 2.0f;
        float cy = y + radius + (rand() % height - height / 2) / 2.0f;
        float cr = 3 + rand() % 4;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int j = 0; j <= 12; ++j) {
            float a = 2.0f * 3.1415926f * j / 12;
            glVertex2f(cx + cos(a) * cr, cy + sin(a) * cr);
        }
        glEnd();
    }
}

#endif
