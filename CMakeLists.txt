cmake_minimum_required(VERSION 3.16)

project(MyProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find libraries
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# Create executable
add_executable(MyProject
    algorithm.cpp
)

# Compiler flags
target_compile_options(MyProject PRIVATE
    -Wall
    -Wextra
)

# Link libraries
target_link_libraries(MyProject PRIVATE
    glfw
    OpenGL::GL
)