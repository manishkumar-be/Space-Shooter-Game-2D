#include "boss.h"
#include "stb_image.h"
#include <cmath>
#include <iostream>
#include "enemy_spaceship.h"
#include <GL/glut.h>
extern void loseLife();
Boss::Boss()
    : x(300), y(500), width(100), height(100), phase(1), health(15), maxHealth(15),
    attackCooldown(60), frameCount(0), active(false), isSpawning(false),
    defeated(false), textureID(0),
    dx(2), fireRate(60), fireCooldown(0), bulletSpeed(5), attackTimer(0) {
}

void Boss::initTexture(const char* filename) {
    int w, h, channels;
    unsigned char* image = stbi_load(filename, &w, &h, &channels, 4);
    if (!image) {
        std::cerr << "Failed to load boss texture!" << std::endl;
        return;
    }
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
    stbi_image_free(image);
}

void Boss::activate() {
    active = true;
    isSpawning = true;
    frameCount = 0;
    x = 350;
    y = 520;
    defeated = false;
    bullets.clear();
    attackTimer = 0;
}

void Boss::draw() {
    if (!active || defeated) return;

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindTexture(GL_TEXTURE_2D, textureID);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + width, y);
    glTexCoord2f(1, 1); glVertex2f(x + width, y + height);
    glTexCoord2f(0, 1); glVertex2f(x, y + height);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void Boss::drawHealthBar() {
    if (!active || defeated) return;

    float barWidth = 200;
    float healthRatio = static_cast<float>(health) / maxHealth;
    float filledWidth = barWidth * healthRatio;

    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(300, 580);
    glVertex2f(300 + filledWidth, 580);
    glVertex2f(300 + filledWidth, 595);
    glVertex2f(300, 595);
    glEnd();
}

void Boss::update(int windowWidth, int playerX, int playerY, int playerW, int playerH, int& lives, int& score) {
    if (!active || defeated) return;

    x += dx;
    if (x <= 0 || x + width >= windowWidth) {
        dx = -dx;
    }

    if (++attackTimer >= attackCooldown) {
        attackPattern();
        attackTimer = 0;
    }

    updateBullets(playerX, playerY, playerW, playerH, lives);

    if (health <= 0 && !defeated) {
        defeated = true;
        active = false;
        score += 1000;
        bullets.clear();
    }

    if (lives < 0) lives = 0;
}

void Boss::updateBullets(int playerX, int playerY, int playerW, int playerH, int& playerLives) {
    if (!active || defeated) {
        bullets.clear();
        return;
    }

    for (auto it = bullets.begin(); it != bullets.end();) {
        it->x += it->dx;
        it->y += it->dy;

        if (it->x > playerX && it->x < playerX + playerW &&
            it->y > playerY && it->y < playerY + playerH) {
            int damage = (phase == 1) ? 2 : (phase == 2) ? 3 : 5;
            for (int i = 0; i < damage; ++i) {
                loseLife();
            }
            it = bullets.erase(it);
        }
        else if (it->x < 0 || it->x > 800 || it->y < 0 || it->y > 600) {
            it = bullets.erase(it);
        }
        else {
            ++it;
        }
    }
}

void Boss::drawBullets() {
    if (!active || defeated) return;

    glColor3f(1.0f, 0.2f, 0.8f);
    for (auto& b : bullets) {
        glBegin(GL_QUADS);
        glVertex2f(b.x - 3, b.y - 3);
        glVertex2f(b.x + 3, b.y - 3);
        glVertex2f(b.x + 3, b.y + 3);
        glVertex2f(b.x - 3, b.y + 3);
        glEnd();
    }
}

void Boss::attackPattern() {
    if (phase == 1) radialShot(8, 3.0f);
    else if (phase == 2) radialShot(12, 4.0f);
    else allDirectionBeams(16, 5.0f);
}

void Boss::radialShot(int count, float speed) {
    for (int i = 0; i < count; ++i) {
        float angle = 2.0f * 3.14159f * i / count;
        BossBullet b;
        b.x = x + width / 2;
        b.y = y;
        b.dx = cos(angle) * speed;
        b.dy = sin(angle) * speed;
        bullets.push_back(b);
    }
}

void Boss::allDirectionBeams(int count, float speed) {
    for (int i = 0; i < count; ++i) {
        float angle = 2.0f * 3.14159f * i / count;
        BossBullet b;
        b.x = x + width / 2;
        b.y = y + height / 2;
        b.dx = cos(angle) * speed;
        b.dy = sin(angle) * speed;
        bullets.push_back(b);
    }
}

void Boss::takeDamage(int amount, int& score) {
    if (!active) return;
    health -= amount;
    if (health <= 0) {
        if (phase < 3) {
            phase++;
            maxHealth += 5;
            health = maxHealth;
            attackCooldown = (phase == 2) ? 45 : 30;
        }
        else {
            defeated = true;
            active = false;
            score += 1000;
            bullets.clear();
        }
    }
}

bool Boss::isActive() const {
    return active;
}

bool Boss::isDefeated() const {
    return defeated;
}

void Boss::drawText(float x, float y, const char* text, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; ++c) {
        glutBitmapCharacter(font, *c);
    }
}
