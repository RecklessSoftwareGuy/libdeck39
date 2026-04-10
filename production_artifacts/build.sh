#!/bin/bash
# Compilation schema for compiling standard C project

# Clean old artifacts
rm -rf production_artifacts/* 2>/dev/null
mkdir -p production_artifacts

echo "Building Application and Test Suite..."
# Using strict constraints specified by project definitions
gcc -Wall -Wextra -Werror -O2 app_build/deck.c app_build/test_deck.c -o production_artifacts/test_suite

if [ $? -eq 0 ]; then
    echo "Build succeeded. Output binary: production_artifacts/test_suite"
else
    echo "Build failed!"
    exit 1
fi
