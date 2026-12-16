#!/bin/bash
set -e
echo "building..."
echo "always make sure to read install scripts before running"
mkdir build && cd build/ #making build dir for cmake
CMake ..
make

echo "run with ./build/karatsuba"
