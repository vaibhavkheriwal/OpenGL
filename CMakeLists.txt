cmake_minimum_required(VERSION 3.20)
project(OpenGL LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
add_executable(run_opengl
    src/window.cpp
    src/gl.c
)
target_include_directories(run_opengl
    PRIVATE 
    include
)
target_link_libraries(run_opengl
    PRIVATE
    glfw
    glm::glm
    "-framework OpenGL"
)