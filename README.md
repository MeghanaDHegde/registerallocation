# LLVM Register Allocator — Graph Coloring (Chaitin's Algorithm)

## What Is This?

This project implements a **register allocator** for LLVM IR using **Chaitin's graph-coloring algorithm**. It takes an LLVM IR (`.ll`) file as input and performs:

1. **Parsing** — Extracts SSA instructions (`add`, `sub`, `mul`, `sdiv`, `load`)
2. **Liveness Analysis** — Computes `LIVE-IN` and `LIVE-OUT` sets per instruction
3. **Interference Graph** — Builds a graph where nodes are variables and edges mean "live at the same time"
4. **Graph Coloring** — Colors the graph with `k` colors (= physical registers); spills if impossible
5. **DOT Visualization** — Outputs a colored `graph.dot` file for Graphviz

---

## Requirements

- `g++` (C++17 or later)
- `graphviz` (optional, for visualization): `sudo apt install graphviz`

---

## How to Build

```bash
./scripts/build.sh
```

This compiles `src/regalloc.cpp` into `./regalloc`.

---

## How to Run

```bash
./scripts/run.sh <input.ll> <num_registers>
```

**Examples:**
```bash
./scripts/run.sh testcases/test1.ll 4    # 2 variables, 4 registers → no spill
./scripts/run.sh testcases/test2.ll 4    # 4 variables, 4 registers → no spill
./scripts/run.sh testcases/test3.ll 3    # 6 variables, 3 registers → spill expected
./scripts/run.sh testcases/test4.ll 2    # 3 variables, 2 registers → spill
./scripts/run.sh testcases/test5.ll 2    # long reuse chain, 2 registers → spill
./scripts/run.sh testcases/test6.ll 4    # 3 base vars, 4 registers → no spill
```

After running, generate the interference graph image:
```bash
dot -Tpng graph.dot -o graph.png
```

---

## Output

- **Terminal**: Parsed instructions, liveness sets, interference graph, register assignments or SPILL markers
- **`graph.dot`**: Graphviz file with color-coded nodes (each color = one physical register, red = spilled)

---

## Project Structure

```
regalloc/
├── src/
│   └── regalloc.cpp        # Main source (parser + liveness + coloring)
├── testcases/
│   ├── test1.ll             # 2-var: a+b, (a+b)*b
│   ├── test2.ll             # 4-var: multiple ops
│   ├── test3.ll             # 6-var: high pressure (spill at k=3)
│   ├── test4.ll             # 3-var with reuse
│   ├── test5.ll             # Reuse chain — spill at k=2
│   └── test6.ll             # 3 base vars, long chain
├── scripts/
│   ├── build.sh
│   └── run.sh
├── demo/
│   ├── graph.png            # Sample interference graph output
│   └── graph.dot            # Corresponding DOT source
├── README.md
├── DESIGN.md
├── IMPLEMENTATION.md
└── EVALUATION.md
```
