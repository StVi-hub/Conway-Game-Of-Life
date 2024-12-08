cmake_minimum_required(VERSION 3.29.6)
project(01_Project)

include(FetchContent)

set(CMAKE_CXX_STANDARD 20)

# Set the SFML include directory
include_directories("C:/Users/steve/OneDrive/Documentos/01 Cesi/Libraries/SFML-2.6.2 t/SFML-2.6.2/include")

# Find and link SFML
set(SFML_DIR "C:/Users/steve/OneDrive/Documentos/01 Cesi/Libraries/SFML-2.6.2 t/SFML-2.6.2/lib/cmake/SFML")
find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

# Main project executable
add_executable(01_Project main.cpp
        Cell.cpp
        Cell.h
        Grid.cpp
        Grid.h
        GameOfLife.cpp
        GameOfLife.h
        SaveFile.h
        SaveFile.cpp
        Interface.cpp
        Interface.h)

target_link_libraries(01_Project sfml-graphics sfml-window sfml-system)

add_custom_command(TARGET 01_Project POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "C:/Users/steve/OneDrive/Documentos/01 Cesi/Libraries/SFML-2.6.2 t/SFML-2.6.2/bin"
        $<TARGET_FILE_DIR:01_Project>)

# Test executable
add_executable(test_Manager test_Manager.cpp
        Cell.cpp
        Cell.h
        Grid.cpp
        Grid.h
        GameOfLife.cpp
        GameOfLife.h
        SaveFile.h
        SaveFile.cpp
        Interface.cpp
        Interface.h)

target_link_libraries(test_Manager sfml-graphics sfml-window sfml-system)

add_custom_command(TARGET test_Manager POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "C:/Users/steve/OneDrive/Documentos/01 Cesi/Libraries/SFML-2.6.2 t/SFML-2.6.2/bin"
        $<TARGET_FILE_DIR:test_Manager>)

# Debug executable
add_executable(debug_Manager debug/Debugmain.cpp
        debug/DebugCell.cpp
        debug/DebugCell.h
        debug/DebugGrid.cpp
        debug/DebugGrid.h
        debug/DebugGameOfLife.cpp
        debug/DebugGameOfLife.h
        debug/DebugSaveFile.h
        debug/DebugSaveFile.cpp
        debug/DebugInterface.cpp
        debug/DebugInterface.h)

target_link_libraries(debug_Manager sfml-graphics sfml-window sfml-system)

add_custom_command(TARGET debug_Manager POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "C:/Users/steve/OneDrive/Documentos/01 Cesi/Libraries/SFML-2.6.2 t/SFML-2.6.2/bin"
        $<TARGET_FILE_DIR:debug_Manager>)