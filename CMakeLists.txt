cmake_minimum_required(VERSION 3.10)
project(CourseworkBase)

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
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/demos
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/demos/advanced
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

    # Demo source files
    CourseworkBase/src/demos/BouncingBall.cpp
    CourseworkBase/src/demos/BouncingBallMain.cpp
    CourseworkBase/src/demos/SimpleDemo.cpp
    CourseworkBase/src/demos/MazeDemoMain.cpp
    CourseworkBase/src/demos/MazeDemoObject.cpp
    CourseworkBase/src/demos/MazeDemoTileManager.cpp
    CourseworkBase/src/demos/Scykc5Engine.cpp
    CourseworkBase/src/demos/Scykc5TileManager.cpp
    CourseworkBase/src/demos/GameplayLogic.cpp
    CourseworkBase/src/demos/AlphaImage.cpp
    CourseworkBase/src/demos/Player.cpp
    CourseworkBase/src/demos/Bomb.cpp
    CourseworkBase/src/demos/Explosion.cpp
    CourseworkBase/src/demos/Cart.cpp
    CourseworkBase/src/demos/PlayingState.cpp
    CourseworkBase/src/demos/Enemy.cpp
    CourseworkBase/src/demos/RandomEnemy.cpp
    CourseworkBase/src/demos/ChaserEnemy.cpp
    CourseworkBase/src/demos/PredictorEnemy.cpp
    CourseworkBase/src/demos/MenuState.cpp
    CourseworkBase/src/demos/WinState.cpp
    CourseworkBase/src/demos/LoseState.cpp
    CourseworkBase/src/demos/PausedState.cpp
    CourseworkBase/src/demos/PowerUp.cpp
    CourseworkBase/src/demos/SaveManager.cpp
    CourseworkBase/src/demos/NameEntryState.cpp
    CourseworkBase/src/demos/HowToPlayState.cpp

    # Advanced demo source files
    CourseworkBase/src/demos/advanced/DraggingDemo.cpp
    CourseworkBase/src/demos/advanced/FlashingDemo.cpp
    CourseworkBase/src/demos/advanced/ImageMappingDemo.cpp
    CourseworkBase/src/demos/advanced/StarfieldDemo.cpp
    CourseworkBase/src/demos/advanced/ZoomingDemo.cpp
)

# Optional: Enable address sanitizer for debugging (comment out if not needed)
# Uncomment the following lines to enable memory error detection
# add_compile_options(-g -fsanitize=address)
# add_link_options(-fsanitize=address)

add_executable(SDL2_App ${SOURCE_FILES})
target_link_libraries(SDL2_App ${SDL2_LIBRARY} ${SDL2_TTF_LIBRARY} ${SDL2_IMAGE_LIBRARY})

add_executable(GameplayLogicTests
    tests/GameplayLogicTests.cpp
    CourseworkBase/src/demos/GameplayLogic.cpp
)
target_include_directories(GameplayLogicTests PRIVATE
    ${PROJECT_SOURCE_DIR}/CourseworkBase
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/framework
    ${PROJECT_SOURCE_DIR}/CourseworkBase/include/demos
)

add_custom_command(TARGET SDL2_App PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/CourseworkBase/resources ${CMAKE_CURRENT_BINARY_DIR}/resources
    COMMENT "Copying resources to build directory..."
)
