#include "../include/paddle.h"
#include <math.h>

Paddle createPaddle(float x, float y, float width, float height, float speed) {
    Paddle paddle;
    paddle.x = x;
    paddle.y = y;
    paddle.width = width;
    paddle.height = height;
    paddle.speed = speed;
    paddle.dy = 0;
    return paddle;
}

void updatePaddle(Paddle *paddle, float screenHeight) {
    paddle->y += paddle->dy;
    
    // Limiter la raquette aux limites de l'écran
    if (paddle->y < 0) {
        paddle->y = 0;
    }
    if (paddle->y + paddle->height > screenHeight) {
        paddle->y = screenHeight - paddle->height;
    }
}

void drawPaddle(Paddle paddle) {
    DrawRectangleRec((Rectangle){paddle.x, paddle.y, paddle.width, paddle.height}, WHITE);
}

void controlPlayer1(Paddle *paddle) {
    paddle->dy = 0;
    
    if (IsKeyDown(KEY_Z)) {
        paddle->dy = -paddle->speed;
    }
    if (IsKeyDown(KEY_S)) {
        paddle->dy = paddle->speed;
    }
}

void controlPlayer2(Paddle *paddle) {
    paddle->dy = 0;
    
    if (IsKeyDown(KEY_UP)) {
        paddle->dy = -paddle->speed;
    }
    if (IsKeyDown(KEY_DOWN)) {
        paddle->dy = paddle->speed;
    }
}

void updateAI(Paddle *paddle, float ballY, float ballHeight) {
    float paddleCenter = paddle->y + paddle->height / 2;
    float ballCenter = ballY;
    
    // IA intelligente avec multiple niveaux
    float threshold = 40;      // Zone de réaction
    float speedMultiplier = 0.90f;  // Vitesse de l'IA
    
    paddle->dy = 0;
    
    float diff = ballCenter - paddleCenter;
    
    // Si la balle est loin, l'IA réagit plus lentement (comportement plus réaliste)
    if (fabsf(diff) > threshold) {
        if (diff < 0) {
            paddle->dy = -paddle->speed * speedMultiplier;
        } else {
            paddle->dy = paddle->speed * speedMultiplier;
        }
    } else if (fabsf(diff) > threshold / 2) {
        // Ajustement fin quand proche du but
        paddle->dy = (diff > 0 ? 1 : -1) * paddle->speed * speedMultiplier * 0.6f;
    }
}

Rectangle getPaddleRect(Paddle paddle) {
    return (Rectangle){paddle.x, paddle.y, paddle.width, paddle.height};
}
