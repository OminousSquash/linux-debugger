#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
IMAGE="linux-debugger-build"

docker build -t "$IMAGE" "$SCRIPT_DIR"

docker run --rm \
    -v "$SCRIPT_DIR":/debugger \
    "$IMAGE" \
    bash -c "
        make -C ext/libelfin clean 2>/dev/null || true
        rm -rf build
        cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
        cmake --build build
    "

echo "Build complete. Binary at: build/debugger"
