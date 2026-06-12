cmake_minimum_required(VERSION 3.29.6)
project(ConwaySimulation LANGUAGES CXX)

# 1. C++ Standard & Compiler Configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# This explicitly embeds the standard C++ libraries directly into your app
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++")

# 2. Auto-Download and Compile SFML 2.6.1 (Fixes the Entry Point Error!)
# Building statically means NO MORE DLL COPYING!
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static SFML" FORCE)
include(FetchContent)
FetchContent_Declare(
    SFML
    URL https://github.com/SFML/SFML/archive/refs/tags/2.6.1.zip
)
FetchContent_MakeAvailable(SFML)

# 3. Centralized Source Definitions
set(CORE_SOURCES
    Cell.cpp
    Cell.h
    Grid.cpp
    Grid.h
    GameOfLife.cpp
    GameOfLife.h
    SaveFile.cpp
    SaveFile.h
    Interface.cpp
    Interface.h
)

# 4. Main Executable Target
add_executable(ConwaySimulation main.cpp ${CORE_SOURCES})
target_link_libraries(ConwaySimulation PRIVATE sfml-graphics sfml-window sfml-system)

# 5. Test Executable Target
add_executable(test_Manager test_Manager.cpp ${CORE_SOURCES})
target_link_libraries(test_Manager PRIVATE sfml-graphics sfml-window sfml-system)

# 6. Legacy Debug Target
set(DEBUG_SOURCES
    debug/Debugmain.cpp
    debug/DebugCell.cpp
    debug/DebugCell.h
    debug/DebugGrid.cpp
    debug/DebugGrid.h
    debug/DebugGameOfLife.cpp
    debug/DebugGameOfLife.h
    debug/DebugSaveFile.cpp
    debug/DebugSaveFile.h
    debug/DebugInterface.cpp
    debug/DebugInterface.h
)
add_executable(debug_Manager ${DEBUG_SOURCES})
target_link_libraries(debug_Manager PRIVATE sfml-graphics sfml-window sfml-system)