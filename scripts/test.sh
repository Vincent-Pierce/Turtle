#!/bin/sh
set -eu

# Generate build files and run tests
cmake -S . -B build -DCLI11_PRECOMPILED=ON
cmake --build build

# Run this interactive test directly so prompts and acknowledgments appear live.
./build/smoke_test \
    --gtest_filter=InterpreterTest.ExecutionVisitorStepsThroughProgramAndRestoresMementos

# CTest captures test output, so leave the interactive test out of this run.
ctest --test-dir build --output-on-failure --verbose \
    -E ExecutionVisitorStepsThroughProgramAndRestoresMementos
