#include "physics.h"

void physics_update(Ball *ball, float dt) {
    ball->x += ball->vx * dt;
    ball->y += ball->vy * dt;
    ball->vy += 500.0f * dt;

    if (ball->y > 240) {
        ball->y = 240;
        ball->vy = -ball->vy * 0.8f;
    }
    if (ball->x < 0 || ball->x > 480) {
        ball->vx = -ball->vx;
    }
}
