#ifndef BALL_H
#define BALL_H

#include "raylib.h"

typedef struct {
    float x;
    float y;
    float radius;
    float dx;  // Vitesse horizontale
    float dy;  // Vitesse verticale
    float speed;
    float maxSpeed;
} Ball;

// Fonction pour créer une balle
Ball createBall(float screenWidth, float screenHeight);

// Fonction pour réinitialiser la balle au centre
void resetBall(Ball *ball, float screenWidth, float screenHeight);

// Fonction pour mettre à jour la position de la balle
void updateBall(Ball *ball, float screenWidth, float screenHeight);

// Fonction pour dessiner la balle
void drawBall(Ball ball);

// Fonction pour augmenter la vitesse graduellement
void increaseBallSpeed(Ball *ball);

// Fonction pour obtenir le rectangle de collision
Rectangle getBallRect(Ball ball);

#endif
