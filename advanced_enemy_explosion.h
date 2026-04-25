#pragma once
#ifndef ADVANCED_ENEMY_EXPLOSION_H
#define ADVANCED_ENEMY_EXPLOSION_H

#include <vector>

struct AdvancedEnemyExplosion {
    float x, y;
    int timer;
    AdvancedEnemyExplosion(float x, float y) : x(x), y(y), timer(30) {}
};

void spawnAdvancedEnemyExplosion(float x, float y);
void updateAdvancedEnemyExplosions();
void drawAdvancedEnemyExplosions();

#endif // ADVANCED_ENEMY_EXPLOSION_H
