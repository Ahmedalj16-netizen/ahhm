#include "../include/audio.h"
#include <math.h>

// Générer un son simple de test (beep)
Sound generateBeepSound(float frequency, float duration) {
    int sampleRate = 44100;
    int sampleCount = (int)(sampleRate * duration);
    float *samples = (float *)malloc(sampleCount * sizeof(float));
    
    for (int i = 0; i < sampleCount; i++) {
        float t = (float)i / sampleRate;
        samples[i] = sin(2.0f * 3.14159f * frequency * t) * 0.5f;
    }
    
    Sound sound = LoadSoundFromWave((Wave){
        .sampleRate = sampleRate,
        .sampleSize = 32,
        .channels = 1,
        .frameCount = sampleCount,
        .data = (void *)samples
    });
    
    free(samples);
    return sound;
}

AudioManager initAudio(void) {
    AudioManager audio;
    audio.enabled = true;
    
    // Initialiser l'audio
    InitAudioDevice();
    
    // Charger les sons (synthétiques)
    loadSynthSounds(&audio);
    
    return audio;
}

void loadSynthSounds(AudioManager *audio) {
    // Note: Dans une vraie application, on chargerait des fichiers audio
    // Pour cette démo, on génère des sons simples
    
    // Sons générés dynamiquement
    // audio->paddleHit = generateBeepSound(800, 0.1f);
    // audio->wallBounce = generateBeepSound(600, 0.08f);
    // audio->score = generateBeepSound(1200, 0.15f);
    // audio->gameOver = generateBeepSound(400, 0.3f);
}

void playSound(AudioManager *audio, Sound sound) {
    if (audio->enabled) {
        PlaySound(sound);
    }
}

void setMasterVolume(float volume) {
    SetMasterVolume(volume);
}

void unloadAudio(AudioManager *audio) {
    // Décharger les sons
    UnloadSound(audio->paddleHit);
    UnloadSound(audio->wallBounce);
    UnloadSound(audio->score);
    UnloadSound(audio->gameOver);
    
    CloseAudioDevice();
}
