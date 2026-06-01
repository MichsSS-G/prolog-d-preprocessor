#!/usr/bin/env bash

set -e

cd "$(dirname "$0")/.."

echo "Prolog-D Preprocessor"
echo

read -rp "Enter input .pld file path: " INPUT_FILE
read -rp "Enter output .pl file path: " OUTPUT_FILE

echo
echo "Configuring CMake..."
cmake -S . -B build

echo
echo "Building project..."
cmake --build build

echo
echo "Running preprocessor..."

if [ -f "build/prolog_d_preprocessor" ]; then
    ./build/prolog_d_preprocessor "$INPUT_FILE" "$OUTPUT_FILE"
elif [ -f "build/Debug/prolog_d_preprocessor" ]; then
    ./build/Debug/prolog_d_preprocessor "$INPUT_FILE" "$OUTPUT_FILE"
else
    echo "Executable file was not found."
    exit 1
fi

echo
echo "Done. Output file: $OUTPUT_FILE"