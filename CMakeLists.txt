cmake_minimum_required(VERSION 3.16)
project(A1)

set(CMAKE_AUTOMOC ON) # Handles signals and slots
set(CMAKE_AUTOUIC ON) # Handles .ui files
set(CMAKE_AUTORCC ON) # Handles .qrc resource files

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Svg)

file(GLOB SOURCES "src/cppFiles/*.cpp" "src/main.cpp")
file(GLOB HEADERS "src/hFiles/*.h")

add_executable(A1 ${SOURCES} ${HEADERS})

target_link_libraries(A1 Qt5::Widgets Qt5::Svg)

target_include_directories(A1 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/hFiles)