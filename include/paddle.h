#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"

typedef struct {
    float x;
    float y;
    float width;
    float height;
    float speed;
    float dy;  // Vitesse de déplacement vertical
} Paddle;

// Fonction pour créer une raquette
Paddle createPaddle(float x, float y, float width, float height, float speed);

// Fonction pour mettre à jour la position de la raquette
void updatePaddle(Paddle *paddle, float screenHeight);

// Fonction pour dessiner la raquette
void drawPaddle(Paddle paddle);

// Fonction pour contrôler le joueur 1 (Z / S)
void controlPlayer1(Paddle *paddle);

// Fonction pour contrôler le joueur 2 (↑ / ↓)
void controlPlayer2(Paddle *paddle);

// Fonction pour l'IA (suit la balle)
void updateAI(Paddle *paddle, float ballY, float ballHeight);

// Fonction pour obtenir le rectangle de collision
Rectangle getPaddleRect(Paddle paddle);

#endif
