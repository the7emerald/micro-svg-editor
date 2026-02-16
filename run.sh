#!/usr/bin/env bash
set -e
APP=MicroSVGEditor
BUILD_DIR=build

cmake -S . -B build
cmake --build build --parallel

./$BUILD_DIR/$APP