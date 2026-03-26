📚 DOCUMENTATION TECHNIQUE - PONG MODERNE API
==============================================

## 📦 MODULES ET APIS

### 1️⃣ MODULE GAME (game.h / game.c)
═════════════════════════════════════

**Énumérations:**

```c
typedef enum {
    MENU,
    GAMEPLAY,
    GAME_OVER,
    PAUSED
} GameState;

typedef enum {
    SINGLE_PLAYER,  // vs IA
    TWO_PLAYERS     // Multijoueur local
} GameMode;
```

**Structure Game:**

```c
typedef struct {
    GameState state;
    GameMode mode;
    Paddle paddle1;
    Paddle paddle2;
    Ball ball;
    int score1, score2;
    int maxScore;       // Par défaut: 5
    int winner;         // 0=aucun, 1=joueur1, 2=joueur2
    float timer;
} Game;
```

**Fonctions:**

```c
// Initialiser une partie
Game initGame(int screenWidth, int screenHeight);

// Mettre à jour l'état du jeu
void updateGame(Game *game, int screenWidth, int screenHeight);

// Dessiner le jeu
void drawGame(Game game, int screenWidth, int screenHeight);

// Vérifier les collisions
void checkCollisions(Game *game, int screenWidth, int screenHeight);

// Réinitialiser une partie
void resetGame(Game *game, int screenWidth, int screenHeight);
```

---

### 2️⃣ MODULE PADDLE (paddle.h / paddle.c)
═══════════════════════════════════════════

**Structure Paddle:**

```c
typedef struct {
    float x;           // Position horizontale
    float y;           // Position verticale
    float width;       // 10 pixels
    float height;      // 100 pixels
    float speed;       // 450 pixels/seconde
    float dy;          // Vitesse verticale courante
} Paddle;
```

**Fonctions:**

```c
// Créer une raquette
Paddle createPaddle(float x, float y, float width, float height, float speed);

// Mettre à jour (collision avec limites)
void updatePaddle(Paddle *paddle, float screenHeight);

// Afficher la raquette
void drawPaddle(Paddle paddle);

// Contrôle Joueur 1 (Z/S)
void controlPlayer1(Paddle *paddle);

// Contrôle Joueur 2 (↑/↓)
void controlPlayer2(Paddle *paddle);

// IA intelligente multi-niveaux
void updateAI(Paddle *paddle, float ballY, float ballHeight);

// Obtenir le rectangle de collision
Rectangle getPaddleRect(Paddle paddle);
```

**Comportement IA:**

```
Distance balle → raquette:
├─ Si loin (>40px)
│  └─ Réaction complète (90% vitesse)
├─ Si moyen (20-40px)
│  └─ Suivi classique
└─ Si proche (<20px)
   └─ Ajustement fin (60% vitesse)
```

---

### 3️⃣ MODULE BALL (ball.h / ball.c)
═══════════════════════════════════════

**Structure Ball:**

```c
typedef struct {
    float x;           // Position X
    float y;           // Position Y
    float radius;      // 8 pixels
    float dx;          // Vitesse X (pixels/s)
    float dy;          // Vitesse Y (pixels/s)
    float speed;       // Vitesse initiale: 400 px/s
    float maxSpeed;    // Vitesse max: 800 px/s
} Ball;
```

**Fonctions:**

```c
// Créer une balle
Ball createBall(float screenWidth, float screenHeight);

// Réinitialiser au centre
void resetBall(Ball *ball, float screenWidth, float screenHeight);

// Mettre à jour la position
void updateBall(Ball *ball, float screenWidth, float screenHeight);

// Afficher la balle
void drawBall(Ball ball);

// Augmenter la vitesse (5%)
void increaseBallSpeed(Ball *ball);

// Obtenir le rectangle de collision
Rectangle getBallRect(Ball ball);
```

**Physique de la balle:**

```
Rebond:
├─ Mur haut/bas
│  └─ dy = -dy
├─ Raquette
│  └─ dx = -dx (+ effet y basé sur position du paddle)
└─ Hors limites
   └─ Point marqué + réinitialisation

Accélération:
└─ À chaque collision: vitesse *= 1.05 (max 800 px/s)
```

---

### 4️⃣ MODULE UI (ui.h / ui.c)
═════════════════════════════════

**Structure Button:**

```c
typedef struct {
    Rectangle rect;
    const char *text;
    bool hovered;
} Button;
```

**Fonctions:**

```c
// Créer un bouton
Button createButton(float x, float y, float width, float height,
                    const char *text);

// Vérifier si souris dessus
void updateButton(Button *button, Vector2 mousePos);

// Afficher un bouton
void drawButton(Button button);

// Afficher le menu principal
void drawMainMenu(int screenWidth, int screenHeight,
                  Button *playButton, Button *quitButton);

// Afficher le score
void drawScore(int score1, int score2, float screenWidth);

// Afficher l'écran de fin
void drawGameOver(int screenWidth, int screenHeight,
                  int score1, int score2, int winner,
                  Button *playAgainButton, Button *quitButton);

// Afficher l'écran de pause
void drawPauseScreen(int screenWidth, int screenHeight);
```

**Style des boutons:**

```
État normal      État survolé
├─ Bleu foncé    ├─ Bleu clair
├─ Bordure blanc ├─ Bordure blanc
└─ Texte blanc   └─ Texte blanc (plus visible)
```

---

### 5️⃣ MODULE GRAPHICS (graphics.h / graphics.c) 🆕
══════════════════════════════════════════════════

**Structure Particle:**

```c
typedef struct {
    float x, y;        // Position
    float vx, vy;      // Vélocité
    float life;        // 0.0 à 1.0
    Color color;       // Couleur RGBA
} Particle;

typedef struct {
    Particle particles[PARTICLE_MAX];  // Max 100
    int particleCount;
} ParticleSystem;
```

**Fonctions:**

```c
// Initialiser le système de particules
ParticleSystem initParticleSystem(void);

// Ajouter une particule
void addParticle(ParticleSystem *ps, float x, float y, Color color);

// Mettre à jour les particules
void updateParticles(ParticleSystem *ps);

// Afficher les particules
void drawParticles(ParticleSystem ps);

// Dessiner un fond dégradé
void drawGradientBackground(int screenWidth, int screenHeight);

// Dessiner le jeu avec style moderne
void drawGameModern(Game game, int screenWidth, int screenHeight,
                    ParticleSystem ps);

// Dessiner le menu moderne
void drawMainMenuModern(int screenWidth, int screenHeight,
                        Button *playButton, Button *quitButton);

// Effet de glow autour d'un objet
void drawGlowEffect(Rectangle rec, float intensity, Color color);

// Animation de bounce pour texte
float getTextBounceAnimation(float time);
```

**Effets graphiques:**

```
Gradient Background:
└─ Dégradé vertical noir → bleu (animé)

Glow Effect:
├─ 20 couches de halos
├─ Alpha décroissant
└─ Effet de lumière réaliste

Animations:
├─ Titre: bounce sinusoïdal
├─ Ligne centre: pulse
└─ Particules: fade-out

Dégradés:
├─ Raquette 1: Bleu → Bleu foncé
├─ Raquette 2: Rose → Rose foncé
└─ Balle: Jaune → Orange
```

---

### 6️⃣ MODULE AUDIO (audio.h / audio.c) 🆕
═════════════════════════════════════════

**Structure AudioManager:**

```c
typedef struct {
    Sound paddleHit;      // Collision raquette
    Sound wallBounce;     // Rebond mur
    Sound score;          // Point marqué
    Sound gameOver;       // Fin de partie
    bool enabled;         // Audio activé
} AudioManager;
```

**Fonctions:**

```c
// Initialiser l'audio
AudioManager initAudio(void);

// Charger les sons de synthèse
void loadSynthSounds(AudioManager *audio);

// Jouer un son
void playSound(AudioManager *audio, Sound sound);

// Contrôler le volume
void setMasterVolume(float volume);

// Nettoyer les ressources
void unloadAudio(AudioManager *audio);
```

---

## 🎯 FLUX DE PROGRAMME PRINCIPAL
════════════════════════════════════

```
main()
├─ InitWindow(1200, 600, "PONG")
├─ SetTargetFPS(60)
├─ initGame()
├─ initParticleSystem()
├─ initAudio()
│
└─ Boucle principale:
   ├─ MENU
   │  ├─ drawMainMenuModern()
   │  └─ Sélection mode (SINGLE_PLAYER ou TWO_PLAYERS)
   │
   ├─ GAMEPLAY
   │  ├─ updateGame()
   │  ├─ checkCollisions()
   │  ├─ updateParticles()
   │  ├─ drawGameModern()
   │  └─ playSound() si collision
   │
   ├─ PAUSED
   │  ├─ drawGameModern()
   │  └─ drawPauseScreen()
   │
   ├─ GAME_OVER
   │  ├─ drawGameModern()
   │  └─ drawGameOver()
   │
   └─ CloseWindow()
```

---

## 🔄 CICLES D'UPDATE (par frame)

```
60 FPS = ~16.67ms par frame

Frame update:
│
├─ updateParticles()
│  └─ Fade-out alpha (0.02 par frame)
│
├─ (SI GAMEPLAY)
│  ├─ controlPlayer1() / controlPlayer2() ou updateAI()
│  ├─ updatePaddle() × 2
│  ├─ updateBall()
│  ├─ checkCollisions()
│  │  ├─ Paddle collision → playSound, increaseBallSpeed
│  │  ├─ Ball out of bounds → score++, resetBall
│  │  └─ Max score → state = GAME_OVER
│  └─ addParticles() si point
│
└─ drawGame...() / draw...Modere()
```

---

## 📊 PERFORMANCES
═════════════════

```
Résolution     : 1200 x 600
FPS            : 60 (stable)
Max particules : 100
Mémoire        : < 10 MB
Collision/s    : ~10-20 (optimisé)
```

---

## 🔗 INTERACTIONS ENTRE MODULES
═════════════════════════════════

```
main.c
├─ uses: game.h
│  ├─ uses: paddle.h
│  │  └─ calls: controlPlayer1(), controlPlayer2(), updateAI()
│  └─ uses: ball.h
│     └─ calls: resetBall(), updateBall(), increaseBallSpeed()
│
├─ uses: ui.h
│  ├─ uses: graphics.h
│  └─ calls: drawButton(), drawScore(), drawGameOver()
│
├─ uses: graphics.h
│  └─ calls: drawGameModern(), drawMainMenuModern()
│     └─ uses: drawParticles()
│
└─ uses: audio.h
   └─ calls: playSound()
```

---

## 💾 ÉTAT DE PERSISTANCE
════════════════════════════

```
Session (réinitialisé au menu):
├─ Game state
├─ Scores
├─ Particules
└─ Position raquettes/balle

Non persisté:
├─ Leaderboard
├─ Préférences
└─ Sauvegarde
```

---

## 🚀 EXTENSION POSSIBLE

Pour ajouter une:

**Nouvelle fonctionnalité**
1. Créer un header: `include/nouvelle.h`
2. Implémenter: `src/nouvelle.c`
3. Ajouter à CMakeLists.txt
4. Inclure dans main.c
5. Intégrer dans la boucle principale

**Nouveau contrôle**
→ Modifier controlPlayer1/2() ou updateAI()

**Nouveau son**
→ Ajouter Sound dans AudioManager
→ Charger dans loadSynthSounds()
→ Appeler playSound() quand événement

**Nouvel effet graphique**
→ Ajouter dans graphics.c
→ Appeler depuis drawGameModern()

---

**Fin de la documentation technique.**

Pour des questions, consultez les commentaires dans le code source!
