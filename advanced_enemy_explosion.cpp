#include "advanced_enemy_explosion.h"
#include <GL/glut.h>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

std::vector<AdvancedEnemyExplosion> advExplosions;

void spawnAdvancedEnemyExplosion(float x, float y) {
    advExplosions.emplace_back(x, y);
}

void updateAdvancedEnemyExplosions() {
    for (auto it = advExplosions.begin(); it != advExplosions.end();) {
        it->timer--;
        if (it->timer <= 0)
            it = advExplosions.erase(it);
        else
            ++it;
    }
}

void drawStar(float cx, float cy, float innerRadius, float outerRadius, int points) {
    float angle = M_PI / points;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);  // Center
    for (int i = 0; i <= 2 * points; ++i) {
        float r = (i % 2 == 0) ? outerRadius : innerRadius;
        float a = i * angle;
        float x = cx + cos(a) * r;
        float y = cy + sin(a) * r;
        glVertex2f(x, y);
    }
    glEnd();
}

void drawAdvancedEnemyExplosions() {
    for (auto& e : advExplosions) {
        float t = e.timer / 30.0f;
        glPushMatrix();
        glTranslatef(e.x, e.y, 0);
        glColor4f(1.0f, 0.5f, 0.2f, t);  // Orange-ish with fade
        drawStar(0, 0, 5.0f * (1.0f - t), 15.0f * (1.0f - t), 5);
        glPopMatrix();
    }
}
