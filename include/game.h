#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "paddle.h"
#include "ball.h"

typedef enum {
    MENU,
    GAMEPLAY,
    GAME_OVER,
    PAUSED
} GameState;

typedef enum {
    SINGLE_PLAYER,
    TWO_PLAYERS
} GameMode;

typedef struct {
    GameState state;
    GameMode mode;
    Paddle paddle1;
    Paddle paddle2;
    Ball ball;
    int score1;
    int score2;
    int maxScore;
    int winner;  // 0 = pas de gagnant, 1 = joueur 1, 2 = joueur 2
    float timer;
} Game;

// Fonction pour initialiser le jeu
Game initGame(int screenWidth, int screenHeight);

// Fonction pour mettre à jour l'état du jeu
void updateGame(Game *game, int screenWidth, int screenHeight);

// Fonction pour dessiner le jeu
void drawGame(Game game, int screenWidth, int screenHeight);

// Fonction pour vérifier les collisions
void checkCollisions(Game *game, int screenWidth, int screenHeight);

// Fonction pour gérer les entrées clavier
void handleInput(Game *game, int screenWidth, int screenHeight);

// Fonction pour réinitialiser le jeu
void resetGame(Game *game, int screenWidth, int screenHeight);

#endif
