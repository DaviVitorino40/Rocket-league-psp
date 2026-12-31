#ifndef PHYSICS_H
#define PHYSICS_H

typedef struct {
    float x, y;
    float vx, vy;
} Ball;

void physics_update(Ball *ball, float dt);

#endif
