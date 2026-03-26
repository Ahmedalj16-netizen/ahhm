#include "../include/graphics.h"
#include <math.h>
#include <stdlib.h>

ParticleSystem initParticleSystem(void) {
    ParticleSystem ps;
    ps.particleCount = 0;
    for (int i = 0; i < PARTICLE_MAX; i++) {
        ps.particles[i].life = 0;
    }
    return ps;
}

void addParticle(ParticleSystem *ps, float x, float y, Color color) {
    if (ps->particleCount < PARTICLE_MAX) {
        Particle *p = &ps->particles[ps->particleCount];
        p->x = x;
        p->y = y;
        p->vx = (rand() % 200 - 100) * 0.01f;
        p->vy = (rand() % 200 - 100) * 0.01f;
        p->life = 1.0f;
        p->color = color;
        ps->particleCount++;
    }
}

void updateParticles(ParticleSystem *ps) {
    for (int i = 0; i < ps->particleCount; i++) {
        Particle *p = &ps->particles[i];
        p->x += p->vx;
        p->y += p->vy;
        p->life -= 0.02f;
        
        // Supprimer les particules mortes
        if (p->life <= 0) {
            ps->particles[i] = ps->particles[ps->particleCount - 1];
            ps->particleCount--;
            i--;
        }
    }
}

void drawParticles(ParticleSystem ps) {
    for (int i = 0; i < ps.particleCount; i++) {
        Particle p = ps.particles[i];
        Color c = p.color;
        c.a = (unsigned char)(p.life * 255);
        DrawCircle((int)p.x, (int)p.y, 3, c);
    }
}

void drawGradientBackground(int screenWidth, int screenHeight) {
    // Gradient vertical moderne bleu-noir
    for (int y = 0; y < screenHeight; y++) {
        float ratio = (float)y / screenHeight;
        Color color = {
            (unsigned char)(30 + ratio * 20),
            (unsigned char)(30 + ratio * 40),
            (unsigned char)(80 + ratio * 80),
            255
        };
        DrawLine(0, y, screenWidth, y, color);
    }
}

void drawGlowEffect(Rectangle rec, float intensity, Color color) {
    // Glow externe
    for (int i = 20; i > 0; i--) {
        float alpha = intensity * (20 - i) / 20;
        Color glowColor = {color.r, color.g, color.b, (unsigned char)(alpha * 50)};
        DrawRectangleLinesEx(
            (Rectangle){rec.x - i, rec.y - i, rec.width + i * 2, rec.height + i * 2},
            1,
            glowColor
        );
    }
}

float getTextBounceAnimation(float time) {
    return sinf(time * 6.28f) * 5;  // Oscillation douce
}

void drawGameModern(Game game, int screenWidth, int screenHeight, ParticleSystem ps) {
    // Fond dégradé
    drawGradientBackground(screenWidth, screenHeight);
    
    // Ligne de milieu animée
    float pulseAmount = sinf(GetTime() * 3) * 0.5f + 0.5f;
    for (int y = 0; y < screenHeight; y += 20) {
        Color midlineColor = {
            (unsigned char)(100 + pulseAmount * 55),
            (unsigned char)(200 + pulseAmount * 55),
            255,
            (unsigned char)(150 + pulseAmount * 50)
        };
        DrawLine(screenWidth / 2, y, screenWidth / 2, y + 10, midlineColor);
    }
    
    // Raquette 1 avec glow
    drawGlowEffect(getPaddleRect(game.paddle1), 0.6f, (Color){100, 150, 255, 255});
    DrawRectangleGradientH(
        (int)game.paddle1.x, (int)game.paddle1.y,
        (int)game.paddle1.width, (int)game.paddle1.height,
        (Color){100, 150, 255, 255},
        (Color){80, 120, 200, 255}
    );
    
    // Raquette 2 avec glow
    drawGlowEffect(getPaddleRect(game.paddle2), 0.6f, (Color){255, 100, 150, 255});
    DrawRectangleGradientH(
        (int)game.paddle2.x, (int)game.paddle2.y,
        (int)game.paddle2.width, (int)game.paddle2.height,
        (Color){255, 100, 150, 255},
        (Color){200, 80, 120, 255}
    );
    
    // Balle avec glow
    drawGlowEffect(getBallRect(game.ball), 1.0f, (Color){255, 200, 100, 255});
    DrawCircleGradient((int)game.ball.x, (int)game.ball.y, game.ball.radius,
                       (Color){255, 255, 150, 255},
                       (Color){255, 200, 100, 255});
    
    // Particules
    drawParticles(ps);
    
    // Score avec style
    char scoreText[50];
    sprintf(scoreText, "%d   :   %d", game.score1, game.score2);
    
    int textWidth = MeasureText(scoreText, 50);
    DrawText(scoreText, (screenWidth - textWidth) / 2, 20, 50,
             (Color){200, 255, 200, 255});
}

void drawMainMenuModern(int screenWidth, int screenHeight, Button *playButton, Button *quitButton) {
    // Fond dégradé
    drawGradientBackground(screenWidth, screenHeight);
    
    // Titre avec animation
    const char *title = "PONG";
    int titleWidth = MeasureText(title, 100);
    float bounceY = getTextBounceAnimation(GetTime());
    
    DrawText(title, (screenWidth - titleWidth) / 2,
             (int)(screenHeight / 4 + bounceY), 100,
             (Color){100, 200, 255, 255});
    
    // Glow autour du titre
    for (int i = 10; i > 0; i--) {
        DrawText(title, (screenWidth - titleWidth) / 2,
                 (int)(screenHeight / 4 + bounceY), 100,
                 (Color){100, 200, 255, (unsigned char)(30 - i * 3)});
    }
    
    // Sous-titre
    const char *subtitle = "~ Modern Arcade Game ~";
    int subtitleWidth = MeasureText(subtitle, 25);
    DrawText(subtitle, (screenWidth - subtitleWidth) / 2,
             screenHeight / 4 + 130, 25,
             (Color){150, 200, 255, 200});
    
    // Boutons améliorés
    drawButton(*playButton);
    drawButton(*quitButton);
    
    // Instructions en bas
    const char *instructions = "Press SPACE to play or click buttons";
    int instWidth = MeasureText(instructions, 16);
    DrawText(instructions, (screenWidth - instWidth) / 2,
             screenHeight - 50, 16,
             (Color){150, 150, 200, 150});
}
