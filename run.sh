#!/usr/bin/env bash
set -e

APP=Assignment1

cmake -S . -B build
cmake --build build
./build/$APP
