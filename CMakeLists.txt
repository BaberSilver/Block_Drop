cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(BUILD_SHARED_LIBS OFF)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(main
    src/main.cpp
    src/Game.cpp
    src/Board.cpp
    src/Renderer.cpp
    src/ShapeLibrary.cpp
    src/Audio.cpp
    src/Match.cpp
    src/Settings.cpp
    src/Storage.cpp
    src/Menus.cpp
    src/GameInput.cpp
    src/GameMenus.cpp)
target_compile_features(main PRIVATE cxx_std_17)
target_link_libraries(main PRIVATE SFML::Graphics SFML::Audio)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)

add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:main>/assets)
add_dependencies(main copy_assets)

install(TARGETS main RUNTIME DESTINATION .)
install(DIRECTORY assets DESTINATION .)
set(CPACK_PACKAGE_NAME Tetris)
set(CPACK_GENERATOR ZIP)
include(CPack)