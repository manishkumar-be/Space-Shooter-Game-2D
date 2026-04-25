#ifndef BOSS_H
#define BOSS_H

#include <GL/glut.h>
#include <vector>

// Struct for bullets fired by the boss
struct BossBullet {
    float x, y;
    float dx = 0.0f;
    float dy = 0.0f;
};

class Boss {
public:
    Boss();
    void initTexture(const char* filename);
    void activate();
    void draw();
    void drawHealthBar();
    void drawBullets();
    void update(int windowWidth, int playerX, int playerY, int playerW, int playerH, int& lives, int& score);
    void updateBullets(int playerX, int playerY, int playerW, int playerH, int& playerLives);
    void attackPattern();
    void takeDamage(int amount, int& score);
    bool isActive() const;
    bool isDefeated() const;
    void drawText(float x, float y, const char* text, void* font);


    float x, y;
    float width, height;
    float dx;                   // Horizontal movement speed
    float bulletSpeed;          // Speed of boss bullets
    int fireRate;               // Frames between bullet firing
    int fireCooldown;           // Cooldown counter
    int phase;                  // Boss phase (1 to 3)
    int health, maxHealth;
    int attackCooldown;
    int frameCount;
    bool active;
    bool isSpawning;
    bool defeated;
    int attackTimer;
    GLuint textureID;
    std::vector<BossBullet> bullets;

    void radialShot(int count, float speed);
    void allDirectionBeams(int count, float speed);
};

#endif
