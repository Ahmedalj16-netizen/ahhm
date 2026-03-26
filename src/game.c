#include "../include/game.h"

Game initGame(int screenWidth, int screenHeight) {
    Game game;
    game.state = MENU;
    game.mode = SINGLE_PLAYER;
    game.score1 = 0;
    game.score2 = 0;
    game.maxScore = 5;
    game.winner = 0;
    game.timer = 0;
    
    // Initialiser les raquettes
    game.paddle1 = createPaddle(20, screenHeight / 2 - 50, 10, 100, 450);
    game.paddle2 = createPaddle(screenWidth - 30, screenHeight / 2 - 50, 10, 100, 450);
    
    // Initialiser la balle
    game.ball = createBall(screenWidth, screenHeight);
    
    return game;
}

void checkCollisions(Game *game, int screenWidth, int screenHeight) {
    Rectangle ballRect = getBallRect(game->ball);
    Rectangle paddle1Rect = getPaddleRect(game->paddle1);
    Rectangle paddle2Rect = getPaddleRect(game->paddle2);
    
    // Collision avec la raquette 1
    if (CheckCollisionRecs(ballRect, paddle1Rect) && game->ball.dx < 0) {
        game->ball.dx = -game->ball.dx;
        game->ball.x = game->paddle1.x + game->paddle1.width + game->ball.radius;
        
        // Ajouter de l'effet en fonction de la position sur la raquette
        float hitPos = (game->ball.y - game->paddle1.y) / game->paddle1.height;
        game->ball.dy += (hitPos - 0.5f) * 200;
        
        increaseBallSpeed(game);
    }
    
    // Collision avec la raquette 2
    if (CheckCollisionRecs(ballRect, paddle2Rect) && game->ball.dx > 0) {
        game->ball.dx = -game->ball.dx;
        game->ball.x = game->paddle2.x - game->ball.radius;
        
        float hitPos = (game->ball.y - game->paddle2.y) / game->paddle2.height;
        game->ball.dy += (hitPos - 0.5f) * 200;
        
        increaseBallSpeed(game);
    }
    
    // La balle sort à gauche
    if (game->ball.x < 0) {
        game->score2++;
        resetBall(&game->ball, screenWidth, screenHeight);
        
        if (game->score2 >= game->maxScore) {
            game->state = GAME_OVER;
            game->winner = (game->mode == TWO_PLAYERS) ? 2 : 2;
        }
    }
    
    // La balle sort à droite
    if (game->ball.x > screenWidth) {
        game->score1++;
        resetBall(&game->ball, screenWidth, screenHeight);
        
        if (game->score1 >= game->maxScore) {
            game->state = GAME_OVER;
            game->winner = 1;
        }
    }
}

void updateGame(Game *game, int screenWidth, int screenHeight) {
    if (game->state == GAMEPLAY) {
        // Contrôle du joueur 1
        controlPlayer1(&game->paddle1);
        updatePaddle(&game->paddle1, screenHeight);
        
        // Contrôle du joueur 2 ou IA
        if (game->mode == TWO_PLAYERS) {
            controlPlayer2(&game->paddle2);
        } else {
            updateAI(&game->paddle2, game->ball.y, game->ball.radius * 2);
        }
        updatePaddle(&game->paddle2, screenHeight);
        
        // Mise à jour de la balle
        updateBall(&game->ball, screenWidth, screenHeight);
        
        // Vérification des collisions
        checkCollisions(game, screenWidth, screenHeight);
    }
}

void drawGame(Game game, int screenWidth, int screenHeight) {
    // Effacer l'écran
    ClearBackground(BLACK);
    
    if (game.state == MENU) {
        // Le menu sera dessiné dans main.c
    } else if (game.state == GAMEPLAY || game.state == PAUSED) {
        // Ligne de milieu
        for (int y = 0; y < screenHeight; y += 20) {
            DrawLine(screenWidth / 2, y, screenWidth / 2, y + 10, WHITE);
        }
        
        // Raquettes et balle
        drawPaddle(game.paddle1);
        drawPaddle(game.paddle2);
        drawBall(game.ball);
        
        // Score
        drawScore(game.score1, game.score2, screenWidth);
    } else if (game.state == GAME_OVER) {
        // Le game over sera dessiné dans main.c
    }
}

void resetGame(Game *game, int screenWidth, int screenHeight) {
    game->state = GAMEPLAY;
    game->score1 = 0;
    game->score2 = 0;
    game->winner = 0;
    game->ball = createBall(screenWidth, screenHeight);
    game->paddle1 = createPaddle(20, screenHeight / 2 - 50, 10, 100, 450);
    game->paddle2 = createPaddle(screenWidth - 30, screenHeight / 2 - 50, 10, 100, 450);
}
