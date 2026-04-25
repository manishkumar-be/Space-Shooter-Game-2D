#include "enemy_spaceship.h"
#include <GL/glut.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "game_logic.h"
#include "asteroid_explosion.h"
#include <cmath>
#include <algorithm>

std::vector<EnemyShip> enemies;
std::vector<EnemyBullet> enemyBullets;

GLuint enemyTexture = 0;
GLuint advancedEnemyTexture = 0;  // Add a separate variable for advanced enemy texture
int texWidth, texHeight;

void initEnemyTexture(const char* imagePath) {
    int nrChannels;
    unsigned char* data = stbi_load(imagePath, &texWidth, &texHeight, &nrChannels, 0);
    if (data) {
        glGenTextures(1, &enemyTexture);
        glBindTexture(GL_TEXTURE_2D, enemyTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0,
            nrChannels == 4 ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
}
void initAdvancedEnemyTexture(const char* imagePath) {
    int nrChannels;
    unsigned char* data = stbi_load(imagePath, &texWidth, &texHeight, &nrChannels, 0);
    if (data) {
        glGenTextures(1, &advancedEnemyTexture);  // Load a separate texture for advanced enemies
        glBindTexture(GL_TEXTURE_2D, advancedEnemyTexture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0,
            nrChannels == 4 ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
}


void spawnEnemy(bool advanced) {
    EnemyShip e = {
        rand() % (800 - 60),
        600 - 60,
        50, 40,
        rand() % 2 == 0 ? 1 : -1,
        true,
        advanced
    };
    enemies.push_back(e);
}

void fireElectroSpread(int originX, int originY) {
    float angles[] = { 0.0f, -0.15f, 0.15f };

    for (float angle : angles) {
        EnemyBullet b;
        b.x = originX;
        b.y = originY;
        b.width = 6;
        b.height = 15;
        b.dx = angle * 8.0f;
        b.dy = -6.0f;
        b.damage = 2;
        b.isElectro = true;
        b.isCurved = (angle != 0.0f);  // Curve only side bullets
        b.curvePhase = 0.0f;
        enemyBullets.push_back(b);
    }
}

void updateEnemies(int windowWidth, int windowHeight) {
    for (auto& e : enemies) {
        if (!e.active) continue;

        e.x += e.dir * 2;
        if (e.x <= 0 || e.x + e.width >= windowWidth)
            e.dir *= -1;

        if (rand() % 100 < 2) {
            if (e.isAdvanced)
                fireElectroSpread(e.x + e.width / 2, e.y);
            else {
                enemyBullets.push_back({
                    static_cast<float>(e.x + e.width / 2 - 3),
                    static_cast<float>(e.y),
                    6, 15,
                    0.0f, -8.0f,
                    1,
                    false, false, 0.0f
                    });
            }
        }
    }

    for (auto& b : enemyBullets) {
        if (b.isCurved) {
            b.curvePhase += 0.15f;
            b.x += sin(b.curvePhase) * 2.0f;  // Curving left/right
        }
        else {
            b.x += b.dx;
        }
        b.y += b.dy;
    }

    enemyBullets.erase(std::remove_if(enemyBullets.begin(), enemyBullets.end(),
        [windowHeight](EnemyBullet& b) { return b.y + b.height < 0; }),
        enemyBullets.end());
}

void drawEnemies() {
    glEnable(GL_TEXTURE_2D);

    for (auto& e : enemies) {
        if (!e.active) continue;

        if (e.isAdvanced) {
            glBindTexture(GL_TEXTURE_2D, advancedEnemyTexture);  // Use advanced enemy texture
        }
        else {
            glBindTexture(GL_TEXTURE_2D, enemyTexture);  // Use regular enemy texture
        }

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glColor4f(1, 1, 1, 1);
        glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex2f(e.x, e.y);
        glTexCoord2f(1, 0); glVertex2f(e.x + e.width, e.y);
        glTexCoord2f(1, 1); glVertex2f(e.x + e.width, e.y + e.height);
        glTexCoord2f(0, 1); glVertex2f(e.x, e.y + e.height);
        glEnd();
    }

    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

void drawEnemyBullets() {
    for (auto& b : enemyBullets) {
        if (b.isElectro)
            glColor3f(0.2f, 0.6f, 1.0f);  // Electric blue
        else
            glColor3f(1.0f, 0.0f, 0.0f);  // Regular red

        glBegin(GL_QUADS);
        glVertex2f(b.x, b.y);
        glVertex2f(b.x + b.width, b.y);
        glVertex2f(b.x + b.width, b.y + b.height);
        glVertex2f(b.x, b.y + b.height);
        glEnd();
    }
}

std::vector<EnemyShip>& getEnemies() {
    return enemies;
}

std::vector<EnemyBullet>& getEnemyBullets() {
    return enemyBullets;
}

void resetEnemies() {
    enemies.clear();
    enemyBullets.clear();
}
