#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "raylib.h"
#include "game.h"

#define PARTICLE_MAX 100

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
    float life;
    Color color;
} Particle;

typedef struct {
    Particle particles[PARTICLE_MAX];
    int particleCount;
} ParticleSystem;

// Initialiser le système de particules
ParticleSystem initParticleSystem(void);

// Ajouter une particule
void addParticle(ParticleSystem *ps, float x, float y, Color color);

// Mettre à jour les particules
void updateParticles(ParticleSystem *ps);

// Dessiner les particules
void drawParticles(ParticleSystem ps);

// Dessiner un dégradé de fond
void drawGradientBackground(int screenWidth, int screenHeight);

// Dessiner les éléments du jeu avec un style moderne
void drawGameModern(Game game, int screenWidth, int screenHeight, ParticleSystem ps);

// Dessiner le menu avec design moderne
void drawMainMenuModern(int screenWidth, int screenHeight, Button *playButton, Button *quitButton);

// Effet de glow autour d'un objet
void drawGlowEffect(Rectangle rec, float intensity, Color color);

// Animation du texte
float getTextBounceAnimation(float time);

#endif
