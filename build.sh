#!/bin/bash
# Script de compilation et exécution du jeu Pong
# Pour Linux et Mac

echo ""
echo "========================================"
echo "  Compilation du jeu PONG avec Raylib"
echo "========================================"
echo ""

# Créer le répertoire build s'il n'existe pas
if [ ! -d "build" ]; then
    echo "Création du répertoire build..."
    mkdir build
fi

# Se placer dans le répertoire build
cd build

# Exécuter CMake
echo ""
echo "Configuration du projet avec CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Compiler le projet
echo ""
echo "Compilation du projet..."
cmake --build . --config Release

# Revenir au répertoire racine
cd ..

echo ""
echo "========================================"
echo "  Compilation terminée !"
echo "========================================"
echo ""

# Lancer le jeu
echo "Lancement du jeu..."
if [ -f "./build/PongGame" ]; then
    ./build/PongGame
else
    echo "Erreur: Le fichier exécutable n'a pas été trouvé."
    echo "Vérifiez la compilation ci-dessus."
fi
