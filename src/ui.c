#include "../include/ui.h"

Button createButton(float x, float y, float width, float height, const char *text) {
    Button button;
    button.rect = (Rectangle){x, y, width, height};
    button.text = text;
    button.hovered = false;
    return button;
}

void updateButton(Button *button, Vector2 mousePos) {
    button->hovered = CheckCollisionPointRec(mousePos, button->rect);
}

void drawButton(Button button) {
    if (button.hovered) {
        DrawRectangleRec(button.rect, (Color){100, 100, 255, 255});
    } else {
        DrawRectangleRec(button.rect, (Color){50, 50, 150, 255});
    }
    
    DrawRectangleLinesEx(button.rect, 2, WHITE);
    
    int textWidth = MeasureText(button.text, 20);
    DrawText(button.text, 
             (int)(button.rect.x + button.rect.width / 2 - textWidth / 2),
             (int)(button.rect.y + button.rect.height / 2 - 10),
             20, WHITE);
}

void drawMainMenu(int screenWidth, int screenHeight, Button *playButton, Button *quitButton) {
    DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
    
    // Titre
    const char *title = "PONG";
    int titleWidth = MeasureText(title, 80);
    DrawText(title, (screenWidth - titleWidth) / 2, screenHeight / 4, 80, WHITE);
    
    // Sous-titre
    const char *subtitle = "Arcade Game";
    int subtitleWidth = MeasureText(subtitle, 30);
    DrawText(subtitle, (screenWidth - subtitleWidth) / 2, screenHeight / 4 + 100, 30, (Color){200, 200, 200, 255});
    
    // Boutons
    drawButton(*playButton);
    drawButton(*quitButton);
}

void drawScore(int score1, int score2, float screenWidth) {
    char scoreText[50];
    sprintf(scoreText, "%d  :  %d", score1, score2);
    
    int textWidth = MeasureText(scoreText, 40);
    DrawText(scoreText, (int)(screenWidth / 2 - textWidth / 2), 30, 40, WHITE);
}

void drawGameOver(int screenWidth, int screenHeight, int score1, int score2, int winner, Button *playAgainButton, Button *quitButton) {
    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 150});
    
    // Message de fin
    const char *gameOverText = "GAME OVER";
    int gameOverWidth = MeasureText(gameOverText, 60);
    DrawText(gameOverText, (screenWidth - gameOverWidth) / 2, screenHeight / 4, 60, WHITE);
    
    // Affichage du gagnant
    char winnerText[100];
    if (winner == 1) {
        sprintf(winnerText, "Player 1 Wins! (%d - %d)", score1, score2);
    } else if (winner == 2) {
        sprintf(winnerText, "Player 2 Wins! (%d - %d)", score1, score2);
    } else {
        sprintf(winnerText, "AI Wins! (%d - %d)", score1, score2);
    }
    
    int winnerWidth = MeasureText(winnerText, 30);
    DrawText(winnerText, (screenWidth - winnerWidth) / 2, screenHeight / 2 - 50, 30, (Color){100, 255, 100, 255});
    
    // Boutons
    drawButton(*playAgainButton);
    drawButton(*quitButton);
}

void drawPauseScreen(int screenWidth, int screenHeight) {
    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 150});
    
    const char *pauseText = "PAUSED";
    int pauseWidth = MeasureText(pauseText, 60);
    DrawText(pauseText, (screenWidth - pauseWidth) / 2, screenHeight / 2 - 30, 60, WHITE);
    
    const char *resumeText = "Press P to Resume";
    int resumeWidth = MeasureText(resumeText, 20);
    DrawText(resumeText, (screenWidth - resumeWidth) / 2, screenHeight / 2 + 50, 20, (Color){200, 200, 200, 255});
}
