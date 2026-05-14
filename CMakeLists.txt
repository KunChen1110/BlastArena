cmake_minimum_required(VERSION 3.10)
project(BlastArena)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# includes cmake/FindSDL2.cmake
set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_image REQUIRED)

include_directories(
    ${SDL2_INCLUDE_DIR}
    ${SDL2_TTF_INCLUDE_DIR}
    ${SDL2_IMAGE_INCLUDE_DIR}
    ${PROJECT_SOURCE_DIR}/CourseworkBase
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/framework
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/game/core
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/game/entities
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/game/rendering
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/game/states
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/game/tiles
)

set(SOURCE_FILES
    # Main entry point
    CourseworkBase/mainfunction.cpp

    # Framework source files
    CourseworkBase/src/framework/BaseEngine.cpp
    CourseworkBase/src/framework/DisplayableObject.cpp
    CourseworkBase/src/framework/DrawingSurface.cpp
    CourseworkBase/src/framework/FontManager.cpp
    CourseworkBase/src/framework/SimpleImage.cpp
    CourseworkBase/src/framework/TileManager.cpp

    # Game core
    CourseworkBase/src/game/core/GameplayLogic.cpp
    CourseworkBase/src/game/core/SaveManager.cpp
    CourseworkBase/src/game/core/Scykc5Engine.cpp

    # Game entities
    CourseworkBase/src/game/entities/Bomb.cpp
    CourseworkBase/src/game/entities/ChaserEnemy.cpp
    CourseworkBase/src/game/entities/Enemy.cpp
    CourseworkBase/src/game/entities/Explosion.cpp
    CourseworkBase/src/game/entities/Player.cpp
    CourseworkBase/src/game/entities/PowerUp.cpp
    CourseworkBase/src/game/entities/PredictorEnemy.cpp
    CourseworkBase/src/game/entities/RandomEnemy.cpp

    # Game rendering helpers
    CourseworkBase/src/game/rendering/AlphaImage.cpp

    # Game states
    CourseworkBase/src/game/states/HighScoreState.cpp
    CourseworkBase/src/game/states/HowToPlayState.cpp
    CourseworkBase/src/game/states/LoseState.cpp
    CourseworkBase/src/game/states/MenuState.cpp
    CourseworkBase/src/game/states/ModeSelectionState.cpp
    CourseworkBase/src/game/states/NameEntryState.cpp
    CourseworkBase/src/game/states/PausedState.cpp
    CourseworkBase/src/game/states/PlayingState.cpp
    CourseworkBase/src/game/states/WinState.cpp

    # Game tiles
    CourseworkBase/src/game/tiles/Scykc5TileManager.cpp
)

# Optional: Enable address sanitizer for debugging (comment out if not needed)
# Uncomment the following lines to enable memory error detection
# add_compile_options(-g -fsanitize=address)
# add_link_options(-fsanitize=address)

add_executable(BlastArena ${SOURCE_FILES})
target_link_libraries(BlastArena ${SDL2_LIBRARY} ${SDL2_TTF_LIBRARY} ${SDL2_IMAGE_LIBRARY})

add_custom_command(TARGET BlastArena PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/CourseworkBase/resources ${CMAKE_CURRENT_BINARY_DIR}/resources
    COMMENT "Copying resources to build directory..."
)
