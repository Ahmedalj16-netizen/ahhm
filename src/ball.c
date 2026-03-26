#include "../include/ball.h"
#include <math.h>
#include <stdlib.h>
#include <time.h>

Ball createBall(float screenWidth, float screenHeight) {
    Ball ball;
    ball.radius = 8;
    ball.speed = 400;
    ball.maxSpeed = 800;
    ball.x = screenWidth / 2;
    ball.y = screenHeight / 2;
    
    // Vitesse initiale aléatoire
    srand(time(NULL));
    float angle = (float)(rand() % 60 - 30) * 3.14159f / 180.0f;  // Entre -30 et 30 degrés
    ball.dx = ball.speed * cosf(angle);
    ball.dy = ball.speed * sinf(angle);
    if (rand() % 2 == 0) ball.dx = -ball.dx;
    
    return ball;
}

void resetBall(Ball *ball, float screenWidth, float screenHeight) {
    ball->x = screenWidth / 2;
    ball->y = screenHeight / 2;
    
    // Vitesse initiale aléatoire
    float angle = (float)(rand() % 60 - 30) * 3.14159f / 180.0f;
    ball->dx = ball->speed * cosf(angle);
    ball->dy = ball->speed * sinf(angle);
    if (rand() % 2 == 0) ball->dx = -ball->dx;
}

void updateBall(Ball *ball, float screenWidth, float screenHeight) {
    // Mise à jour de la position
    ball->x += ball->dx * GetFrameTime();
    ball->y += ball->dy * GetFrameTime();
    
    // Rebond sur le haut et le bas
    if (ball->y - ball->radius < 0 || ball->y + ball->radius > screenHeight) {
        ball->dy = -ball->dy;
        if (ball->y - ball->radius < 0) {
            ball->y = ball->radius;
        } else {
            ball->y = screenHeight - ball->radius;
        }
    }
}

void drawBall(Ball ball) {
    DrawCircle((int)ball.x, (int)ball.y, ball.radius, WHITE);
}

void increaseBallSpeed(Ball *ball) {
    float speed = sqrtf(ball->dx * ball->dx + ball->dy * ball->dy);
    if (speed < ball->maxSpeed) {
        float newSpeed = fminf(speed * 1.05f, ball->maxSpeed);
        float ratio = newSpeed / speed;
        ball->dx *= ratio;
        ball->dy *= ratio;
    }
}

Rectangle getBallRect(Ball ball) {
    return (Rectangle){ball.x - ball.radius, ball.y - ball.radius, ball.radius * 2, ball.radius * 2};
}
