#ifndef ENEMY_SPACESHIP_H
#define ENEMY_SPACESHIP_H

#include <vector>

struct EnemyShip {
    float x, y;
    int width, height;
    int dir;
    bool active;
    bool isAdvanced;
};

struct EnemyBullet {
    float x, y;
    int width, height;
    float dx, dy;
    int damage;
    bool isElectro;
    bool isCurved;
    float curvePhase;
};

// Function declarations
void initEnemyTexture(const char* imagePath);
void initAdvancedEnemyTexture(const char* imagePath);
void spawnEnemy(bool advanced);
void updateEnemies(int windowWidth, int windowHeight);
void drawEnemies();
void drawEnemyBullets();
std::vector<EnemyShip>& getEnemies();
std::vector<EnemyBullet>& getEnemyBullets();
void resetEnemies();

#endif
