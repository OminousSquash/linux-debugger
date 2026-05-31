#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

docker run --rm -it \
    --cap-add=SYS_PTRACE \
    -v "$SCRIPT_DIR":/debugger \
    -e LD_LIBRARY_PATH=/debugger/ext/libelfin/elf:/debugger/ext/libelfin/dwarf \
    -w /debugger \
    linux-debugger-build \
    bash
