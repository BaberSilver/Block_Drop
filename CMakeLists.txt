cmake_minimum_required(VERSION 3.28)
project(BlockDrop VERSION 1.0.1 LANGUAGES CXX)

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

add_executable(BlockDrop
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
target_compile_features(BlockDrop PRIVATE cxx_std_17)
target_link_libraries(BlockDrop PRIVATE SFML::Graphics SFML::Audio)

# On Windows: no console window behind the game, and an icon inside the .exe
if(WIN32)
    enable_language(RC)
    set_target_properties(BlockDrop PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_libraries(BlockDrop PRIVATE SFML::Main)
    target_sources(BlockDrop PRIVATE resources/app.rc)
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT BlockDrop)

add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:BlockDrop>/assets)
add_dependencies(BlockDrop copy_assets)

install(TARGETS BlockDrop RUNTIME DESTINATION .)
install(DIRECTORY assets DESTINATION .)
set(CPACK_PACKAGE_NAME BlockDrop)
set(CPACK_GENERATOR ZIP)
include(CPack)