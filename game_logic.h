#include <GL/glut.h>

#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

extern int score;
extern int lives;
extern bool gameOver;

void resetGame();
void increaseScore(int amount);
void loseLife();
void drawText(float x, float y, const char* text, void* font = GLUT_BITMAP_HELVETICA_18);
int getScore();
int getLives();
bool isGameOver();
int& getScoreRef();
int& getLivesRef();
#endif
