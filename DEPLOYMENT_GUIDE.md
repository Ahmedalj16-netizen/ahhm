📋 GUIDE DE DÉPLOIEMENT - PONG MODERNE
═════════════════════════════════════════════════════════════════

✅ ÉTAPE 1: GitHub Release (FAIT!)
────────────────────────────────

📍 Repo: https://github.com/Ahmedalj16-netizen/ahhm
✅ Code source poussé
✅ Tous les fichiers disponibles

---

✅ ÉTAPE 2: Instructions pour Joueurs
────────────────────────────────────

🎮 COMMENT JOUER (Option A - Rapide)
────────────────────────────────────

PRÉREQUIS:
  • Windows 10+
  • Git installé
  • MinGW ou Visual Studio (pour compiler)

ÉTAPES:
  1. Clonez le repo:
     git clone https://github.com/Ahmedalj16-netizen/ahhm.git
     cd ahhm

  2. Compilez:
     compile.bat
     
     (ou manuellement: make run)

  3. Jouez! 🎮

---

🎮 COMMENT JOUER (Option B - Via VS Code)
──────────────────────────────────────────

  1. Ouvrez le dossier dans VS Code
  2. Installez extension "C/C++" (Microsoft)
  3. Appuyez F5 (Run/Debug)
  4. Le jeu se lance! 🎮

---

🎮 COMMENT JOUER (Option C - Sans dépendances)
──────────────────────────────────────────────

Si vous n'avez pas de compilateur:
  1. Téléchargez MinGW: https://www.mingw-w64.org/
  2. Installez-le
  3. Suivez Option A

---

📚 DOCUMENTATION DISPONIBLE
────────────────────────────

├─ README.md              → Guide complet
├─ QUICK_START.md         → Démarrage 5 min
├─ TECHNICAL_API.md       → Documentation API
├─ IMPROVEMENTS.md        → Quoi de neuf v2.0
└─ START_HERE.txt         → Commencer ici

---

🎮 CONTRÔLES DE JEU
────────────────────

MENU:
  • Space ou Clic → Jouer
  • ↑/↓            → Naviguer
  • Enter          → Confirmer

JEU:
  • Z / S          → Joueur 1 (haut/bas)
  • ↑ / ↓          → Joueur 2 (haut/bas)
  • P              → Pause

---

✨ CARACTÉRISTIQUES
────────────────────

✓ Jeu Pong complet
✓ IA intelligente
✓ Design moderne (dégradés, glow)
✓ 60 FPS fluide
✓ Mode solo & multijoueur
✓ Cross-platform

---

📊 SPÉCIFICATIONS TECHNIQUES
──────────────────────────

Langage:    C (C99)
Bibliothèque: Raylib 4.2
Résolution:  1200×600 pixels
FPS:         60
Performance: < 10 MB RAM

---

🔧 COMPILATION MANUELLE
────────────────────

WINDOWS:
  • GCC:    gcc -Wall -Wextra -std=c99 -O3 src/*.c -Iinclude -lraylib -o game.exe
  • Make:   make run
  • CMake:  cmake . && cmake --build . --config Release

LINUX:
  • GCC:    gcc -Wall -Wextra -std=c99 -O3 src/*.c -Iinclude -lraylib -lm -lpthread -o game
  • Make:   make run

macOS:
  • Clang:  clang -Wall -Wextra -std=c99 -O3 src/*.c -Iinclude -lraylib -lm -lpthread -o game

---

❓ PROBLÈMES COURANTS
─────────────────────

Q: "GCC n'est pas installé"
A: Installez MinGW (Windows) ou build-essential (Linux)

Q: "Raylib not found"
A: Il será téléchargé automatiquement par CMake
   Ou installez-le: https://www.raylib.com/

Q: "CMake not found"
A: Installez CMake: https://cmake.org/download/

Q: "Ça ne marche pas!"
A: Consultez QUICK_START.md section Troubleshooting

---

📞 SUPPORT
──────────

Issues GitHub: https://github.com/Ahmedalj16-netizen/ahhm/issues
Discussions:   https://github.com/Ahmedalj16-netizen/ahhm/discussions

---

✨ BON JEU! 🎮🏓

═════════════════════════════════════════════════════════════════
