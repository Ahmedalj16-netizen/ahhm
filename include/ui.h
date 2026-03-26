#ifndef UI_H
#define UI_H

#include "raylib.h"

typedef struct {
    Rectangle rect;
    const char *text;
    bool hovered;
} Button;

// Fonction pour créer un bouton
Button createButton(float x, float y, float width, float height, const char *text);

// Fonction pour vérifier si un bouton est survol (hovered)
void updateButton(Button *button, Vector2 mousePos);

// Fonction pour dessiner un bouton
void drawButton(Button button);

// Fonction pour dessiner le menu principal
void drawMainMenu(int screenWidth, int screenHeight, Button *playButton, Button *quitButton);

// Fonction pour dessiner le score en haut de l'écran
void drawScore(int score1, int score2, float screenWidth);

// Fonction pour dessiner l'écran de fin de partie
void drawGameOver(int screenWidth, int screenHeight, int score1, int score2, int winner, Button *playAgainButton, Button *quitButton);

// Fonction pour dessiner l'écran de pause
void drawPauseScreen(int screenWidth, int screenHeight);

#endif
