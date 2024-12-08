cmake_minimum_required(VERSION 3.30)
project(01_Project)

include(FetchContent)

set(CMAKE_CXX_STANDARD 20)

# Find and link SFML
set(SFML_DIR "C:/Users/maxim/SFML-2.6.2/lib/cmake/SFML")
find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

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
        "C:/Users/maxim/SFML-2.6.2/bin"
        $<TARGET_FILE_DIR:01_Project>)