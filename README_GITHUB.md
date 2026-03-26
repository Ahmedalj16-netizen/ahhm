# 🎮 PONG Modern

Une interprétation moderne du jeu Pong classique en **C** avec **Raylib**.
Avec design moderne, IA intelligente, et effets visuels attrayants.

[![GitHub](https://img.shields.io/badge/GitHub-Project-blue?logo=github)](https://github.com/Ahmedalj16-netizen/ahhm)
[![Language](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

---

## 🎯 Caractéristiques

| Feature | Détails |
|---------|---------|
| **Gameplay** | Solo (vs IA) ou 2 joueurs |
| **Résolution** | 1200 × 600 pixels |
| **Performance** | 60 FPS constant |
| **Design** | Moderne (dégradés, glow, animations) |
| **IA** | Intelligente multi-niveaux |
| **Plateforme** | Windows, Linux, macOS |

### ✨ Points Forts

✅ Code modulaire (6 modules indépendants)  
✅ IA équilibrée (90% vitesse du joueur)  
✅ Graphiques modernes avec effets  
✅ Système de particules animées  
✅ Architecture audio intégrée  
✅ Documentation exhaustive  
✅ Cross-platform (CMake)  
✅ Performance optimale  

---

## 🚀 Démarrage en 5 Minutes

### Prérequis

- **Windows/Linux/macOS**
- **Compilateur C**: GCC, Clang, ou MSVC
- **Git** (pour cloner)
- **CMake** ou **Make** (optionnel)

### Installation

**1. Clonez le repository:**
```bash
git clone https://github.com/Ahmedalj16-netizen/ahhm.git
cd ahhm
```

**2. Compilez (choisissez 1 option):**

```bash
# Option A: Script (Recommandé)
build.bat          # Windows
bash build.sh      # Linux/macOS

# Option B: Make
make run

# Option C: CMake
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

**3. Lancez le jeu:**
```bash
./PongGame.exe     # Windows
./PongGame         # Linux/macOS
```

---

## 🎮 Contrôles

### Menu
- `SPACE` ou Clic **PLAY** → Démarrer
- `↑` / `↓` → Naviguer
- `ENTER` → Confirmer

### Jeu
- `Z` / `S` → Joueur 1 (Haut/Bas)
- `↑` / `↓` → Joueur 2 (Haut/Bas)
- `P` → Pause
- `Fermer fenêtre` → Quitter

---

## 📁 Structure du Projet

```
pong-modern/
├── src/              # Code source (7 fichiers)
├── include/          # Headers (6 fichiers)
├── CMakeLists.txt   # Configuration CMake
├── Makefile         # Alternative Make
├── README.md        # Ce fichier
└── docs/            # Documentation additionnelle
    ├── QUICK_START.md
    ├── TECHNICAL_API.md
    └── DEPLOYMENT_GUIDE.md
```

### Modules

| Module | Responsabilité |
|--------|-----------------|
| **game.c** | Logique du jeu principal |
| **paddle.c** | Gestion des raquettes & IA |
| **ball.c** | Physique & collisions balle |
| **ui.c** | Interface utilisateur |
| **graphics.c** | Rendu graphique moderne |
| **audio.c** | Gestion audio |

---

## 🎨 Design & Ambiance

### Palette de Couleurs
- **Fond**: Gradient bleu-noir animé
- **Raquette 1**: Cyan lumineux
- **Raquette 2**: Rose lumineux
- **Balle**: Jaune-orange
- **Effets**: Glow et particules

### Animations
- ✨ Titre qui bounce
- ✋ Ligne de milieu pulsante
- 💥 Particules au marquage
- 🌟 Halos lumineux sur les objets

---

## 🤖 IA Intelligente

L'IA utilise un système multi-niveaux:

1. **Détection** (40px) - Réagit à la balle
2. **Suivi** (20-40px) - Suit la trajectoire
3. **Ajustement** (<20px) - Affine le positionnement

**Paramètres:**
- Vitesse: 90% du joueur (compétitif mais juste)
- Comportement: Non-déterministe (naturel)
- Difficulté: Équilibrée

---

## 📊 Spécifications Techniques

```
Langage:        C99 standard
Bibliothèque:   Raylib 4.2
Résolution:     1200 × 600 pixels
FPS:            60 (constant)
Mémoire:        < 10 MB
Particules max: 100
Latence:        < 16ms
```

---

## 📚 Documentation

| Fichier | Contenu |
|---------|---------|
| [QUICK_START.md](QUICK_START.md) | Démarrage rapide (5 min) |
| [TECHNICAL_API.md](TECHNICAL_API.md) | Documentation API complète |
| [DEPLOYMENT_GUIDE.md](DEPLOYMENT_GUIDE.md) | Guide de déploiement |
| [START_HERE.txt](START_HERE.txt) | Point de départ |

---

## 🔧 Compilation Manuelle

### Avec GCC
```bash
gcc -Wall -Wextra -std=c99 -O3 src/*.c -Iinclude -lraylib -lm -lpthread -o PongGame
./PongGame
```

### Avec CMake
```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
./PongGame  # ou ./Release/PongGame.exe sur Windows
```

### Avec Make
```bash
make release
make run
```

---

## 📦 Installation des Dépendances

### Windows
```bash
# Visual Studio (gratuit)
# Téléchargez depuis: https://visualstudio.microsoft.com/
# Ou MinGW: https://www.mingw-w64.org/
```

### Linux
```bash
# Ubuntu/Debian
sudo apt-get install build-essential libraylib-dev cmake

# Fedora/RHEL
sudo dnf install gcc-c++ raylib-devel cmake
```

### macOS
```bash
# Homebrew
brew install cmake raylib
```

---

## ❓ Troubleshooting

**"GCC not found"**
→ Installez un compilateur C (MinGW, Visual Studio, GCC)

**"Raylib not found"**
→ Il sera téléchargé automatiquement par CMake
→ Ou installez-le manuellement

**"CMake not found"**
→ Installez CMake: https://cmake.org/download/
→ Ou utilisez: `make run`

**Application doesnt start**
→ Vérifiez les erreurs de compilation
→ Consultez [DEPLOYMENT_GUIDE.md](DEPLOYMENT_GUIDE.md)

---

## 🎟️ Modes de Jeu

### Solo (vs IA)
- Vous jouez contre une IA intelligente
- Difficulté équilibrée
- Gagnant: Premier à 5 points

### 2 Joueurs
- 2 joueurs humains
- Clavier partagé
- Même mécanique de jeu

---

## 📈 Évolutions Futures

- 🔊 Son 3D et musiques
- 🎮 Support manette
- 🎨 Thèmes personnalisables
- 🏆 Leaderboard
- 🕹️ Niveaux de difficulté
- 👥 Mode réseau

---

## 📝 License

Ce projet est sous license **MIT** - Libre d'utilisation et de modification.

---

## 👤 Auteur

- **Développé par**: Ahmed AlJ16
- **GitHub**: [@Ahmedalj16-netizen](https://github.com/Ahmedalj16-netizen)

---

## 🔗 Liens Utiles

- 🔨 [Raylib](https://www.raylib.com/) - Bibliothèque graphique
- 📘 [Documentation C](https://en.cppreference.com/w/c) - Référence C
- 🎮 [Game Development](https://gamedev.stackexchange.com/) - Forum communauté

---

## 🎉 Contribuer

Les contributions sont bienvenues!

1. Fork le repository
2. Créez une branche (`git checkout -b feature/NouvelleFeature`)
3. Committez vos changements (`git commit -m 'Ajouter NouvelleFeature'`)
4. Pushez vers la branche (`git push origin feature/NouvelleFeature`)
5. Ouvrez une Pull Request

---

**Bon jeu! 🎮🏓**

Amusez-vous bien avec PONG Modern!
