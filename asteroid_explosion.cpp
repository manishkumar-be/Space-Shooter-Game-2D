#include "asteroid_explosion.h"

std::vector<Explosion> explosions;

void drawExplosion(Explosion& e) {
    float radius = e.frame * 2.5f;
    int segments = 20;
    glColor3f(1.0f - e.frame * 0.05f, 0.5f, 0.0f);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(e.x, e.y);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * 3.1415926f * i / segments;
        float dx = radius * cos(angle);
        float dy = radius * sin(angle);
        glVertex2f(e.x + dx, e.y + dy);
    }
    glEnd();
}

void updateExplosions() {
    for (auto it = explosions.begin(); it != explosions.end(); ) {
        it->frame++;
        if (it->frame > 20)
            it = explosions.erase(it);
        else
            ++it;
    }
}
