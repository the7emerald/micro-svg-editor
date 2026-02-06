cmake_minimum_required(VERSION 3.16)
project(A1)

find_package(Qt5 REQUIRED COMPONENTS Widgets Svg)

add_executable(A1 main.cpp)
target_link_libraries(A1 Qt5::Widgets Qt5::Svg)