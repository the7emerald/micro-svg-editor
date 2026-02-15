#!/usr/bin/env bash
set -e
debugMode=$1

APP=MicroSVGEditor

cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel $(nproc)

if [ "$debugMode" = true ]; then
echo "Running in debug mode"
gdb -tui ./build/$APP
else 
echo "Running in normal mode"
./build/$APP
fi