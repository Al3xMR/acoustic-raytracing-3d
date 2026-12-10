cmake_minimum_required(VERSION 3.16)
project(acoustic_raytracing_3d LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

file(GLOB_RECURSE PROJECT_SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
    external/glad/src/glad.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    external/glad/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    OpenGL::GL
)