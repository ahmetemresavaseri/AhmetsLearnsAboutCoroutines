#!/bin/bash
# Build script for shared library example

echo "=== Building Shared Library Example ==="

echo "Step 1: Compiling with -fPIC..."
# TODO: Add gcc -fPIC commands

echo "Step 2: Creating shared library..."
# TODO: Add gcc -shared command

echo "Step 3: Compiling main program..."
# TODO: Add gcc command with -L. -lstring_utils

echo "Step 4: Setting up library path..."
echo "Run with: LD_LIBRARY_PATH=. ./stringprog"
echo "Or rebuild with rpath: gcc main.c -L. -lstring_utils -Wl,-rpath,. -o stringprog"
