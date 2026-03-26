#include "raylib.h"
#include "include/game.h"
#include "include/ui.h"
#include "include/audio.h"
#include "include/graphics.h"
#include <stdio.h>

int main(void) {
    // Configuration de la fenêtre
    const int screenWidth = 1200;
    const int screenHeight = 600;
    const char *windowTitle = "PONG - Modern Arcade Game";
    
    InitWindow(screenWidth, screenHeight, windowTitle);
    SetTargetFPS(60);
    
    // Initialisation du jeu
    Game game = initGame(screenWidth, screenHeight);
    
    // Initialisation des systèmes
    ParticleSystem particles = initParticleSystem();
    AudioManager audio = initAudio();
    
    // Initialisation des boutons du menu
    Button playButton = createButton(
        screenWidth / 2 - 110, screenHeight / 2 + 80, 220, 60, "PLAY"
    );
    Button quitButton = createButton(
        screenWidth / 2 - 110, screenHeight / 2 + 160, 220, 60, "QUIT"
    );
    Button playAgainButton = createButton(
        screenWidth / 2 - 130, screenHeight / 2 + 100, 260, 60, "PLAY AGAIN"
    );
    Button gameOverQuitButton = createButton(
        screenWidth / 2 - 110, screenHeight / 2 + 180, 220, 60, "QUIT"
    );
    
    // Variables pour le menu de mode de jeu
    int modeSelection = 0;  // 0 = Single Player, 1 = Two Players
    bool inModeSelection = false;
    
    // Boucle principale
    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();
        
        // Mise à jour des particules
        updateParticles(&particles);
        
        // ===== GESTION DU MENU =====
        if (game.state == MENU) {
            if (!inModeSelection) {
                // Menu principal
                updateButton(&playButton, mousePos);
                updateButton(&quitButton, mousePos);
                
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_SPACE)) {
                    if (playButton.hovered || IsKeyPressed(KEY_SPACE)) {
                        inModeSelection = true;
                        modeSelection = 0;
                    } else if (quitButton.hovered) {
                        break;
                    }
                }
                
                BeginDrawing();
                drawMainMenuModern(screenWidth, screenHeight, &playButton, &quitButton);
                EndDrawing();
            } else {
                // Sélection du mode de jeu
                BeginDrawing();
                drawGradientBackground(screenWidth, screenHeight);
                
                const char *modeTitle = "SELECT GAME MODE";
                int modeWidth = MeasureText(modeTitle, 50);
                DrawText(modeTitle, (screenWidth - modeWidth) / 2, 80, 50, (Color){100, 200, 255, 255});
                
                if (modeSelection == 0) {
                    // Single Player sélectionné
                    DrawRectangleLines(screenWidth / 2 - 220, 250, 440, 80, (Color){100, 255, 100, 255});
                    DrawRectangle(screenWidth / 2 - 220, 250, 440, 80, (Color){100, 255, 100, 50});
                    DrawText("SINGLE PLAYER (vs IA)", screenWidth / 2 - 200, 275, 35, (Color){100, 255, 100, 255});
                    DrawText("TWO PLAYERS", screenWidth / 2 - 150, 380, 35, (Color){150, 150, 200, 200});
                } else {
                    // Two Players sélectionné
                    DrawText("SINGLE PLAYER (vs IA)", screenWidth / 2 - 200, 275, 35, (Color){150, 150, 200, 200});
                    DrawRectangleLines(screenWidth / 2 - 220, 360, 440, 80, (Color){100, 255, 100, 255});
                    DrawRectangle(screenWidth / 2 - 220, 360, 440, 80, (Color){100, 255, 100, 50});
                    DrawText("TWO PLAYERS", screenWidth / 2 - 150, 385, 35, (Color){100, 255, 100, 255});
                }
                
                const char *instructions = "UP/DOWN to select, ENTER to confirm";
                int instWidth = MeasureText(instructions, 18);
                DrawText(instructions, (screenWidth - instWidth) / 2, 500, 18, (Color){150, 200, 255, 200});
                
                EndDrawing();
                
                // Gestion des entrées pour la sélection du mode
                if (IsKeyPressed(KEY_UP)) modeSelection = 0;
                if (IsKeyPressed(KEY_DOWN)) modeSelection = 1;
                if (IsKeyPressed(KEY_ENTER)) {
                    game.mode = (modeSelection == 0) ? SINGLE_PLAYER : TWO_PLAYERS;
                    game.state = GAMEPLAY;
                    inModeSelection = false;
                }
            }
        }
        // ===== GESTION DU JEU =====
        else if (game.state == GAMEPLAY) {
            // Gestion de la pause
            if (IsKeyPressed(KEY_P)) {
                game.state = PAUSED;
            }
            
            // Mise à jour du jeu
            updateGame(&game, screenWidth, screenHeight);
            
            // Ajouter des particules à la collision
            static int lastScore1 = 0, lastScore2 = 0;
            if (game.score1 > lastScore1 || game.score2 > lastScore2) {
                for (int i = 0; i < 10; i++) {
                    addParticle(&particles, game.ball.x, game.ball.y, (Color){255, 200, 100, 255});
                }
                lastScore1 = game.score1;
                lastScore2 = game.score2;
            }
            
            // Dessin
            BeginDrawing();
            drawGameModern(game, screenWidth, screenHeight, particles);
            EndDrawing();
        }
        // ===== GESTION DE LA PAUSE =====
        else if (game.state == PAUSED) {
            if (IsKeyPressed(KEY_P)) {
                game.state = GAMEPLAY;
            }
            
            BeginDrawing();
            drawGameModern(game, screenWidth, screenHeight, particles);
            drawPauseScreen(screenWidth, screenHeight);
            EndDrawing();
        }
        // ===== GESTION DU GAME OVER =====
        else if (game.state == GAME_OVER) {
            updateButton(&playAgainButton, mousePos);
            updateButton(&gameOverQuitButton, mousePos);
            
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (playAgainButton.hovered) {
                    resetGame(&game, screenWidth, screenHeight);
                    game.state = MENU;
                    inModeSelection = false;
                    particles = initParticleSystem();
                } else if (gameOverQuitButton.hovered) {
                    break;
                }
            }
            
            BeginDrawing();
            drawGameModern(game, screenWidth, screenHeight, particles);
            drawGameOver(screenWidth, screenHeight, game.score1, game.score2, game.winner, &playAgainButton, &gameOverQuitButton);
            EndDrawing();
        }
    }
    
    // Fermeture
    unloadAudio(&audio);
    CloseWindow();
    return 0;
}
