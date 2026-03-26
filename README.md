# 🎮 Jeu PONG - Application Desktop en C avec Raylib

Un jeu Pong classique avec design **moderne**, implémenté en C utilisant la bibliothèque Raylib.

## ✨ Nouvelles Améliorations (Version Moderne)

### 🎨 Design et Graphiques
- ✅ **Gradient Background** dynamique et moderne (bleu-noir)
- ✅ **Effets Glow** autour des raquettes et de la balle
- ✅ **Dégradés de couleurs** pour les raquettes (cyan et rose)
- ✅ **Animations fluides** :
  - Titre qui bounce sur le menu
  - Ligne de milieu pulsante
  - Effets de lumière en temps réel
- ✅ **Balle avec gradient** (jaune-orange)
- ✅ **Menu principal modernisé** avec animations

### 🤖 IA Améliorée
- ✅ **IA intelligente à plusieurs niveaux** :
  - Zone de réaction adaptative
  - Comportement réaliste (l'IA n'est pas parfaite!)
  - Vitesse variable selon la distance de la balle
  - Ajustement fin quand proche du but
- ✅ **IA à 90% de la vitesse du joueur** (compétitive mais juste)

### 🔊 Système Audio
- ✅ **Gestion audio intégrée** (AudioManager)
- ✅ **Architecture pour effets sonores** :
  - Son de collision raquette
  - Son de rebond mur
  - Son de point marqué
  - Son de fin de partie

### ✨ Effets Visuels
- ✅ **Système de particules** :
  - Particules colorées au moment des points
  - Accumulation progressive
  - Disparition fluide avec alpha blending
- ✅ **Mode sélection amélioré** :
  - Visuellement plus attractif
  - Meilleur contraste

## 🎯 Fonctionnalités Principales

✅ **Menu Principal** avec sélection du mode (1 joueur / 2 joueurs)  
✅ **Gameplay complet** avec deux raquettes et balle intelligente  
✅ **Contrôles intuitifs** :
- Joueur 1 (gauche): `Z` (haut) / `S` (bas)
- Joueur 2 (droite): `↑` (haut) / `↓` (bas)

✅ **Système de score** avec remise à zéro de la balle  
✅ **Pause**: Appuyez sur `P`  
✅ **Écran Game Over** avec choix Rejouer/Quitter  
✅ **Collisions réalistes** avec rebonds et augmentation progressive de vitesse  
✅ **Résolution**: 1200x600 pixels, 60 FPS  
✅ **Design moderne** avec couleurs et animations  

## 📋 Architecture du Projet

```
projetc/
├── CMakeLists.txt          # Configuration CMake
├── Makefile                # Alternative Make
├── README.md               # Ce fichier
├── build.bat               # Script Windows
├── build.sh                # Script Linux/Mac
├── include/
│   ├── game.h             # Logique du jeu
│   ├── paddle.h           # Gestion des raquettes
│   ├── ball.h             # Gestion de la balle
│   ├── ui.h               # Interface utilisateur
│   ├── audio.h            # [NOUVEAU] Gestion audio
│   └── graphics.h         # [NOUVEAU] Graphiques modernes
└── src/
    ├── main.c             # Point d'entrée
    ├── game.c             # Logique du jeu
    ├── paddle.c           # Raquettes (IA améliorée)
    ├── ball.c             # Balle intelligente
    ├── ui.c               # UI
    ├── audio.c            # [NOUVEAU] Implémentation audio
    └── graphics.c         # [NOUVEAU] Implémentation graphiques
```

## 🎨 Schéma de Couleurs Moderne

| Élément | Couleur | RGB |
|---------|---------|-----|
| Fond | Dégradé Bleu-Noir | (30-50, 30-70, 80-160) |
| Raquette 1 | Cyan | (100, 150, 255) |
| Raquette 2 | Rose | (255, 100, 150) |
| Balle | Jaune-Orange | (255, 200, 100) |
| Ligne centre | Cyan Pulsante | (100, 200, 255) |
| Particules | Multicolore | Dynamique |

## 🚀 Compilation et Exécution

### Prérequis
- CMake (3.10+)
- Compilateur C (GCC, Clang, MSVC)
- Raylib (téléchargé automatiquement)

### Windows
```bash
cd c:\Users\HP\Desktop\projetc
build.bat
```

### Linux/Mac
```bash
cd ~/Desktop/projetc
bash build.sh
```

### Make (tous systèmes)
```bash
make run
```

## 🎮 Contrôles Complets

| Action | Touche(s) |
|--------|-----------|
| Joueur 1 - Haut | `Z` |
| Joueur 1 - Bas | `S` |
| Joueur 2 - Haut | `↑` |
| Joueur 2 - Bas | `↓` |
| Menu - Haut/Bas | `↑` / `↓` |
| Menu - Confirmer | `ENTER` ou `SPACE` |
| Menu - Jouer | `SPACE` |
| Pause | `P` |
| Reprendre | `P` |
| Quitter | Clic bouton ou fermer fenêtre |

## 🎨 Spécifications Techniques

### Structures de Données

**Paddle** (Raquette)
```c
typedef struct {
    float x;              // Position X
    float y;              // Position Y
    float width;          // 10px
    float height;         // 100px
    float speed;          // 450 px/s
    float dy;             // Vitesse verticale
} Paddle;
```

**Ball** (Balle)
```c
typedef struct {
    float x;              // Position X
    float y;              // Position Y
    float radius;         // 8px
    float dx;             // Vitesse X
    float dy;             // Vitesse Y
    float speed;          // Initiale: 400 px/s
    float maxSpeed;       // Max: 800 px/s
} Ball;
```

**Game** (État du jeu)
```c
typedef struct {
    GameState state;      // MENU, GAMEPLAY, GAME_OVER, PAUSED
    GameMode mode;        // SINGLE_PLAYER, TWO_PLAYERS
    Paddle paddle1;       // Joueur 1
    Paddle paddle2;       // Joueur 2 ou IA
    Ball ball;            // La balle
    int score1, score2;   // Scores
    int maxScore;         // 5 points
    int winner;           // Numéro gagnant
} Game;
```

**ParticleSystem** (Particules)
```c
typedef struct {
    float x, y;           // Position
    float vx, vy;         // Vélocité
    float life;           // 0-1 (durée de vie)
    Color color;          // Couleur
} Particle;
```

### Paramètres de Jeu

| Paramètre | Valeur |
|-----------|--------|
| Résolution | 1200 x 600 |
| FPS | 60 |
| Score maximal | 5 |
| Rayon balle | 8px |
| Vitesse initiale | 400 px/s |
| Vitesse max | 800 px/s |
| Vitesse raquette | 450 px/s |
| IA vitesse | 90% du joueur |
| Particules max | 100 |

## 🤖 Système d'IA Avancé

L'IA du mode un joueur:
- **Niveau 1**: Détection de zone (réaction zone morte)
- **Niveau 2**: Ajustement fin (quand proche)
- **Vitesse variable**: Suivant la distance de la balle
- **Réalisme**: L'IA ne peut pas réagir instantanément

## 📈 Changelog

### Version 2.0 - Moderne (Actuelle)
- ✅ Graphiques modernisés avec dégradés et glow
- ✅ Système de particules animées
- ✅ Animations fluides du menu
- ✅ IA multi-niveaux améliorée
- ✅ Architecture audio intégrée
- ✅ Couleurs vibrantes et thématiques
- ✅ Effets visuels en temps réel

### Version 1.0 - Classique
- ✅ Gameplay fonctionnel
- ✅ Menu de sélection
- ✅ Système de score
- ✅ IA basique

## 🎯 Améliorations Futures

- 🔊 **Effets sonores réels** (WAV/OGG)
- ⚡ **Niveaux de difficulté** progressifs
- 📊 **Leaderboard** local
- 🎨 **Thèmes personnalisables**
- 👥 **Mode réseau multijoueur**
- 🏆 **Système de récompenses**
- 📸 **Screenshots/Replay**
- 🎮 **Support manette**

## 📝 Licence

Projet éducatif - Libre d'utilisation et de modification.

## 🚀 À Propos

**PONG Modern** - Une interprétation moderne du classique arcade.  
Créé avec **Raylib** - https://www.raylib.com/  
Made with ❤️ in C

---

> **Conseil**: Compilez en Release pour de meilleures performances graphiques!
> ```bash
> cmake --build . --config Release
> ```
