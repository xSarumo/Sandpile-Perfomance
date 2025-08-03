cmake_minimum_required(VERSION 3.10)
project(labwork3)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_subdirectory(ImGui)

add_subdirectory(lib)

add_executable(labwork3 bin/main.cpp)

target_link_libraries(labwork3 PRIVATE ImGui genheap_lib OpenGL::GL glfw)