cmake_minimum_required(VERSION 3.29.6)

project(01_Project)

# Use CMake's built-in variable to define the SFML path
# If the SFML path is provided via environment variables, it will be used.
# Otherwise, it will use a default relative path.

# Set the path for SFML
if(NOT DEFINED ENV{SFML_DIR})
    set(SFML_DIR "${CMAKE_SOURCE_DIR}/../Libraries/SFML-2.6.2_t/SFML-2.6.2/lib/cmake/SFML")
else()
    set(SFML_DIR $ENV{SFML_DIR})
endif()

# Check if SFML_DIR exists
if(EXISTS ${SFML_DIR})
    message(STATUS "Using SFML from ${SFML_DIR}")
else()
    message(FATAL_ERROR "SFML directory not found. Set the SFML_DIR environment variable or provide a relative path.")
endif()

# Use the SFML directory to find SFML
find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)

# Include SFML headers using the relative path
include_directories(${SFML_DIR}/../../include)

# Add the main executable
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

# Copy SFML binaries post-build
add_custom_command(TARGET 01_Project POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${SFML_DIR}/../../bin"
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
        "${SFML_DIR}/../../bin"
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
        "${SFML_DIR}/../../bin"
        $<TARGET_FILE_DIR:debug_Manager>)
