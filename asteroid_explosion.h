#pragma once
#ifndef ASTEROID_EXPLOSION_H
#define ASTEROID_EXPLOSION_H

#include <GL/glut.h>
#include <vector>
#include <cmath>

// Explosion struct
struct Explosion {
    int x, y, frame;
    Explosion(int x, int y) : x(x), y(y), frame(0) {}
};

// Declare the explosion list (definition goes in one .cpp file)
extern std::vector<Explosion> explosions;

// Draw a single explosion
void drawExplosion(Explosion& e);

// Update all explosions
void updateExplosions();

#endif // ASTEROID_EXPLOSION_H
