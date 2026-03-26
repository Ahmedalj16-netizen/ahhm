#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"

typedef struct {
    Sound paddleHit;      // Son quand la balle touche une raquette
    Sound wallBounce;     // Son quand la balle touche un mur
    Sound score;          // Son quand on marque un point
    Sound gameOver;       // Son de fin de partie
    bool enabled;         // Audio activé/désactivé
} AudioManager;

// Initialiser l'audio
AudioManager initAudio(void);

// Charger les sons de synthèse (générés dynamiquement)
void loadSynthSounds(AudioManager *audio);

// Jouer un son
void playSound(AudioManager *audio, Sound sound);

// Contrôler le volume
void setMasterVolume(float volume);

// Nettoyer les ressources audio
void unloadAudio(AudioManager *audio);

#endif
