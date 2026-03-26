cmake_minimum_required(VERSION 3.10)
project(PongGame)

# C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Sources
set(SOURCES
    src/main.c
    src/game.c
    src/paddle.c
    src/ball.c
    src/ui.c
    src/audio.c
    src/graphics.c
)

# Créer l'exécutable
add_executable(${PROJECT_NAME} ${SOURCES})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Raylib
find_package(raylib QUIET)

if (raylib_FOUND)
    target_link_libraries(${PROJECT_NAME} raylib)
else()
    message("Raylib not found. Installing...")
    include(FetchContent)
    FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/releases/download/4.2.0/raylib-4.2.0_win64_msvc16.zip
    )
    FetchContent_MakeAvailable(raylib)
    target_link_libraries(${PROJECT_NAME} raylib)
endif()

# Plateforme Windows spécifique
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE ON
    )
endif()
