#include "game_logic.h"
#include <GL/glut.h>

int score = 0;
int lives = 30000000000000;
bool gameOver = false;

void resetGame() {
    score = 0;
    lives = 3;
    gameOver = false;
}

void increaseScore(int amount) {
    score += amount;
}

void loseLife() {
    lives--;
    if (lives <= 0) {
        lives = 0;
        gameOver = true;
    }
}
void drawText(float x, float y, const char* text, void* font) {
    glColor3f(1.0f, 1.0f, 1.0f);  // White text
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}
int getScore() {
    return score;
}

int getLives() {
    return lives;
}

bool isGameOver() {
    return gameOver;
}
int& getScoreRef() {
    return score;
}

int& getLivesRef() {
    return lives;
}
