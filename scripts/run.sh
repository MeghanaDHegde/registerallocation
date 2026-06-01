#!/bin/bash
# run.sh — Run the register allocator on an LLVM IR file

set -e

if [ ! -f "./regalloc" ]; then
    echo "[run] Binary not found. Building first..."
    ./scripts/build.sh
fi

INPUT="${1:-testcases/test1.ll}"
K="${2:-4}"

if [ ! -f "$INPUT" ]; then
    echo "[error] Input file not found: $INPUT"
    echo "Usage: ./scripts/run.sh <input.ll> <num_registers>"
    exit 1
fi

echo "[run] Input      : $INPUT"
echo "[run] Registers (k): $K"
echo "----------------------------------------"

./regalloc "$INPUT" "$K"

echo "----------------------------------------"

if command -v dot &> /dev/null; then
    dot -Tpng graph.dot -o graph.png
    echo "[run] Interference graph saved to graph.png"
else
    echo "[run] Graphviz not installed. To visualize:"
    echo "      sudo apt install graphviz"
    echo "      dot -Tpng graph.dot -o graph.png"
fi
