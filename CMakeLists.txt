cmake_minimum_required(VERSION 3.22)
project(physicsEngine)

set(CMAKE_CXX_STANDARD 20)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(physicsEngine main.cpp)

target_link_libraries(physicsEngine PRIVATE sfml-graphics)