
#include <GL/glut.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include "stb_image.h"
#include "asteroid.h"
#include "asteroid_explosion.h"
#include "enemy_spaceship.h"
#include "space_background.h"
#include "game_logic.h"
#include "advanced_enemy_explosion.h"
#include "boss.h"

struct Player { 
    int x, y, width, height;
    GLuint textureID;
    Player() : x(400), y(30), width(40), height(40), textureID(0) {}
};

struct Bullet {
    int x, y;
    Bullet(int x, int y) : x(x), y(y) {}
};

struct Asteroid {
    int x, y, width, height, speed;
    Asteroid(int x, int y, int w, int h, int s)
        : x(x), y(y), width(w), height(h), speed(s) {
    }
};

Player player;
Boss boss;
std::vector<Bullet> bullets;
std::vector<Asteroid> asteroids;
const int windowWidth = 800, windowHeight = 600;

GLuint loadTexture(const char* filename) {
    int width, height, channels;
    unsigned char* image = stbi_load(filename, &width, &height, &channels, 4);
    if (!image) {
        std::cerr << "Failed to load texture: " << filename << std::endl;
        return 0;
    }
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
    stbi_image_free(image);
    return texture;
}

void drawPlayer() {
    if (!player.textureID) return;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, player.textureID);
    glColor3f(1, 1, 1);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(player.x, player.y);
    glTexCoord2f(1, 0); glVertex2f(player.x + player.width, player.y);
    glTexCoord2f(1, 1); glVertex2f(player.x + player.width, player.y + player.height);
    glTexCoord2f(0, 1); glVertex2f(player.x, player.y + player.height);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

void spawnAsteroid() {
    if (rand() % 100 < 3) {
        int size = 30 + rand() % 20;
        int x = rand() % (windowWidth - size);
        int speed = 2 + rand() % 3;
        asteroids.emplace_back(x, windowHeight, size, size, speed);
    }
}

void updateAsteroids() {
    for (auto it = asteroids.begin(); it != asteroids.end();) {
        it->y -= it->speed;
        if (it->y + it->height < 0)
            it = asteroids.erase(it);
        else
            ++it;
    }
}

void drawAsteroids() {
    for (auto& a : asteroids) drawAsteroid(a.x, a.y, a.width, a.height);
}

void drawBullets() {
    glColor3f(1.0f, 1.0f, 0.0f);
    for (auto& b : bullets) {
        glBegin(GL_QUADS);
        glVertex2f(b.x - 2, b.y);
        glVertex2f(b.x + 2, b.y);
        glVertex2f(b.x + 2, b.y + 10);
        glVertex2f(b.x - 2, b.y + 10);
        glEnd();
    }
}

void updateBullets() {
    for (auto it = bullets.begin(); it != bullets.end();) {
        it->y += 10;
        if (it->y > windowHeight)
            it = bullets.erase(it);
        else
            ++it;
    }
}

void checkCollisions() {
    auto& enemies = getEnemies();
    auto& enemyBullets = getEnemyBullets();

    for (auto it = asteroids.begin(); it != asteroids.end();) {
        if (it->x < player.x + player.width && it->x + it->width > player.x &&
            it->y < player.y + player.height && it->y + it->height > player.y) {
            explosions.emplace_back(it->x + it->width / 2, it->y + it->height / 2);
            loseLife();
            it = asteroids.erase(it);
        }
        else ++it;
    }

    for (auto bit = bullets.begin(); bit != bullets.end();) {
        bool hit = false;
        for (auto ait = asteroids.begin(); ait != asteroids.end(); ++ait) {
            if (bit->x > ait->x && bit->x < ait->x + ait->width &&
                bit->y > ait->y && bit->y < ait->y + ait->height) {
                explosions.emplace_back(ait->x + ait->width / 2, ait->y + ait->height / 2);
                ait = asteroids.erase(ait);
                bit = bullets.erase(bit);
                increaseScore(5);
                hit = true;
                break;
            }
        }
        if (!hit) ++bit;
    }

    for (auto bit = bullets.begin(); bit != bullets.end();) {
        bool hit = false;
        for (auto eit = enemies.begin(); eit != enemies.end(); ++eit) {
            if (!eit->active) continue;
            if (bit->x > eit->x && bit->x < eit->x + eit->width &&
                bit->y > eit->y && bit->y < eit->y + eit->height) {
                if (eit->isAdvanced)
                    spawnAdvancedEnemyExplosion(eit->x + eit->width / 2, eit->y + eit->height / 2);
                else
                    explosions.emplace_back(eit->x + eit->width / 2, eit->y + eit->height / 2);
                eit->active = false;
                bit = bullets.erase(bit);
                increaseScore(eit->isAdvanced ? 25 : 10);
                hit = true;
                break;
            }
        }
        if (!hit) ++bit;
    }

    for (auto it = enemyBullets.begin(); it != enemyBullets.end();) {
        if (it->x > player.x && it->x < player.x + player.width &&
            it->y > player.y && it->y < player.y + player.height) {
            explosions.emplace_back(player.x + player.width / 2, player.y + player.height / 2);
            loseLife();
            it = enemyBullets.erase(it);
        }
        else ++it;
    }
    if (boss.isActive() && !boss.isDefeated()) {
        for (auto it = bullets.begin(); it != bullets.end();) {
            if (it->x > boss.x && it->x < boss.x + boss.width &&
                it->y > boss.y && it->y < boss.y + boss.height) {
                boss.takeDamage(1, getScoreRef());  // or whatever damage you want
                it = bullets.erase(it);
            }
            else {
                ++it;
            }
        }
    }

}

void display() {
    drawSpaceBackground(windowWidth, windowHeight);
    drawPlayer();
    drawBullets();
    drawAsteroids();
    drawEnemies();
    drawEnemyBullets();
    for (auto& e : explosions) drawExplosion(e);
    drawAdvancedEnemyExplosions();

    boss.draw();
    boss.drawBullets();

    char buffer[64];
    sprintf_s(buffer, sizeof(buffer), "Score: %d", getScore());
    drawText(10, windowHeight - 30, buffer);
    sprintf_s(buffer, sizeof(buffer), "Lives: %d", getLives());
    drawText(10, windowHeight - 60, buffer);

    glutSwapBuffers();
}

/*void update(int value) {
    if (isGameOver()) {
        std::cout << "Game Over! Final Score: " << getScore() << std::endl;
        exit(0);
    }
    updateStars(windowWidth, windowHeight);
    updateBullets();
    updateAsteroids();
    updateEnemies(windowWidth, windowHeight);
    updateExplosions();
    updateAdvancedEnemyExplosions();
    boss.update(windowWidth, player.x, player.y, player.width, player.height, getLivesRef(), getScoreRef());

    spawnAsteroid();
    if (rand() % 100000 == 0) spawnEnemy(false);
    if (getScore() >= 250 && rand() % 150000 == 0) spawnEnemy(true);
    if (getScore() >= 10 && !boss.isActive() && !boss.isDefeated()) boss.activate();

    checkCollisions();
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}*/
void update(int value) {
    updateStars(windowWidth, windowHeight);
    updateBullets();
    updateAsteroids();
    updateEnemies(windowWidth, windowHeight);
    updateExplosions();
    updateAdvancedEnemyExplosions();
    boss.update(windowWidth, player.x, player.y, player.width, player.height, getLivesRef(), getScoreRef());

    spawnAsteroid();
    if (rand() % 100 == 0) spawnEnemy(false);
    if (getScore() >= 100 && rand() % 150 == 0) spawnEnemy(true);
    if (getScore() >= 0 && !boss.isActive() && !boss.isDefeated()) boss.activate();

    checkCollisions();

    // ✅ Move this check down here:
    if (isGameOver()) {
        std::cout << "Game Over! Final Score: " << getScore() << std::endl;
        exit(0);
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}
 
void keyboard(unsigned char key, int, int) {
    if (key == 'a') player.x = std::max(0, player.x - 30);
    else if (key == 'd') player.x = std::min(windowWidth - player.width, player.x + 30);
    else if (key == ' ') bullets.emplace_back(player.x + player.width / 2, player.y + player.height);
}

void init() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPointSize(2.0f);
    gluOrtho2D(0, windowWidth, 0, windowHeight);
    srand(static_cast<unsigned int>(time(0)));
    initStars(windowWidth, windowHeight);
    initEnemyTexture("assets/enemy_spaceship.png");
    initAdvancedEnemyTexture("assets/advanced_enemy.png");
    boss.initTexture("assets/boss.png");
    player.textureID = loadTexture("assets/player_spaceship.png");
    resetGame();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("2D Space Shooter");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);
    glutMainLoop();
    return 0;
}
