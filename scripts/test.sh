#!/bin/sh
set -eu

# Generate build files and run tests
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure