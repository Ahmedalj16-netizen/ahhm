@echo off
REM Script de compilation et exécution du jeu Pong
REM Pour Windows

echo.
echo ========================================
echo   Compilation du jeu PONG avec Raylib
echo ========================================
echo.

REM Créer le répertoire build s'il n'existe pas
if not exist build (
    echo Création du répertoire build...
    mkdir build
)

REM Se placer dans le répertoire build
cd build

REM Exécuter CMake
echo.
echo Configuration du projet avec CMake...
cmake .. -G "Visual Studio 16 2019" -A x64

REM Compiler le projet
echo.
echo Compilation du projet...
cmake --build . --config Release

REM Revenir au répertoire racine
cd ..

echo.
echo ========================================
echo   Compilation terminée !
echo ========================================
echo.

REM Lancer le jeu
echo Lancement du jeu...
pause
.\build\Release\PongGame.exe

pause
