cmake_minimum_required(VERSION 3.16)
project(Assignment1)

find_package(Qt5 REQUIRED COMPONENTS Widgets Svg)

add_executable(Assignment1 main.cpp)
target_link_libraries(Assignment1 Qt5::Widgets Qt5::Svg)