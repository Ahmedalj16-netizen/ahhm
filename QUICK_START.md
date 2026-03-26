🚀 DÉMARRAGE RAPIDE - PONG MODERNE
==================================

## ⚡ Installation Rapide (< 5 minutes)

### 🪟 WINDOWS
───────────

1. Ouvrez PowerShell ou CMD (cmd.exe)
2. Naviguez vers le projet:
   ```
   cd c:\Users\HP\Desktop\projetc
   ```
3. Lancez la compilation:
   ```
   build.bat
   ```
4. Le jeu s'exécute automatiquement! 🎮

**Ou manuellement:**
```
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
.\Release\PongGame.exe
```

---

### 🐧 LINUX / 🍎 macOS
──────────────────────

1. Ouvrez Terminal
2. Allez au projet:
   ```
   cd ~/Desktop/projetc
   ```
3. Rendez le script exécutable:
   ```
   chmod +x build.sh
   ```
4. Lancez:
   ```
   ./build.sh
   ```

**Ou manuellement:**
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
./PongGame
```

---

### 📦 AVEC MAKE (tous systèmes)
──────────────────────────────

```bash
cd projetc
make run          # Compile et exécute
make release      # Compile en Release
make debug        # Compile avec debug
make clean        # Nettoie les fichiers générés
make help         # Affiche l'aide
```

---

## 📋 Prérequis

### Windows
- Visual Studio 2019+ (avec C++)
  OU MinGW/GCC
- CMake 3.10+

### Linux
```bash
sudo apt-get install build-essential cmake
```

### macOS
```bash
brew install cmake
```

---

## 🎮 Commandes du Jeu

```
Z     → Joueur 1 - Haut
S     → Joueur 1 - Bas
↑     → Joueur 2 - Haut
↓     → Joueur 2 - Bas
P     → Pause/Reprendre
Space → Jouer (menu)
Enter → Confirmer (sélection)
```

---

## 🆘 Troubleshooting

### Erreur: "CMake not found"
→ Installez CMake depuis https://cmake.org/download/

### Erreur: "Raylib not found"
→ Normal! CMake le télécharge automatiquement
  (prend 1-2 minutes la première fois)

### Erreur de compilation
→ Assurez-vous d'avoir un compilateur C installé:
  - Windows: Visual Studio Community (gratuit)
  - Linux: `sudo apt-get install build-essential`
  - macOS: `xcode-select --install`

### Le jeu ne s'exécute pas
→ Vérifiez que la compilation a réussi
→ L'exécutable est dans: build/Release/ (Windows)
  ou build/ (Linux/Mac)

---

## 🎨 Fichiers de Documentation

- **README.md** - Documentation complète
- **IMPROVEMENTS.md** - Détail des améliorations v2.0
- **QUICK_START.md** - Ce fichier (démarrage rapide)

---

## ✨ Architecture Modulaire

```
src/
├── main.c       - Point d'entrée & boucle principale
├── game.c       - Logique du jeu
├── paddle.c     - Gestion des raquettes (IA incluse)
├── ball.c       - Physique de la balle
├── ui.c         - Interface utilisateur
├── audio.c      - [NOUVEAU] Gestion audio
└── graphics.c   - [NOUVEAU] Graphiques modernes
```

---

## 🎯 Premiers Pas

1. Compilez avec `build.bat` ou `build.sh`
2. Appuyez sur SPACE dans le menu
3. Choisissez votre mode (Solo ou 2 joueurs)
4. Jouez!

---

## 📞 Support

Si vous avez des problèmes:
1. Vérifiez les prérequis
2. Consultez README.md
3. Vérifiez que votre compilateur C fonctionne:
   ```
   gcc --version  (ou clang --version)
   ```

---

**Bon jeu! 🎮🏓**

Pour plus d'infos: Consultez README.md
