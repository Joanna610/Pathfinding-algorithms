cmake_minimum_required(VERSION 3.16)

project(Maze)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find libraries
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# Create executable
add_executable(Maze
    src/main.cpp
    
    src/Maze.cpp
    inc/Maze.h
)

# Compiler flags
target_compile_options(Maze PRIVATE
    -Wall
    -Wextra
)

# Link libraries
target_link_libraries(Maze PRIVATE
    glfw
    OpenGL::GL
)

# rm -rf build

# # Generate build files
# cmake -S . -B build

# # Build project
# cmake --build build

# # Run executable (Linux/macOS)
# ./build/Maze