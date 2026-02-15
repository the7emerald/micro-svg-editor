cmake_minimum_required(VERSION 3.16)
project(MicroSVGEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON) # Handles signals and slots
set(CMAKE_AUTOUIC ON) # Handles .ui files
set(CMAKE_AUTORCC ON) # Handles .qrc resource files

find_package(Qt5 REQUIRED COMPONENTS Widgets)

file(GLOB_RECURSE SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h
)

add_executable(MicroSVGEditor ${SOURCES})

target_link_libraries(MicroSVGEditor Qt5::Widgets)

target_include_directories(MicroSVGEditor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/hFiles)