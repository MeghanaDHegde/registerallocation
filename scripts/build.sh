#!/bin/bash
# build.sh — Compile the register allocator

set -e

echo "[build] Compiling src/regalloc.cpp..."
g++ -O2 -std=c++17 -o regalloc src/regalloc.cpp
echo "[build] Done. Binary: ./regalloc"
echo ""
echo "Usage: ./scripts/run.sh <input.ll> <num_registers>"
