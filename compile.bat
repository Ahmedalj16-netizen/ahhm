@echo off
REM Script de compilation direct sans CMake
REM Pour Windows (utilise MinGW/GCC ou Clang)

echo.
echo ========================================
echo Compilation PONG Moderne (Direct)
echo ========================================
echo.

REM Vérifier si GCC est installé
gcc --version >nul 2>&1
if errorlevel 1 (
    echo ERREUR: GCC n'est pas installé!
    echo.
    echo Solutions:
    echo 1. Installez MinGW: https://www.mingw-w64.org/
    echo 2. Ou Visual Studio Community
    echo.
    pause
    exit /b 1
)

REM Créer le dossier build
if not exist "build" mkdir build
cd build

REM Compiler tous les fichiers
echo Compilation en cours...

gcc -Wall -Wextra -std=c99 -O3 ^
    ../src/main.c ^
    ../src/game.c ^
    ../src/paddle.c ^
    ../src/ball.c ^
    ../src/ui.c ^
    ../src/audio.c ^
    ../src/graphics.c ^
    -I../include ^
    -lraylib -lm -lpthread -lws2_32 ^
    -o PongGame.exe

if errorlevel 1 (
    echo.
    echo ERREUR de compilation!
    echo Assurez-vous que Raylib est installé.
    echo.
    pause
    exit /b 1
)

echo.
echo ========================================
echo Compilation réussie!
echo Exécutable: build\PongGame.exe
echo ========================================
echo.

REM Lancer le jeu
echo Lancement du jeu...
pause
.\PongGame.exe

pause
