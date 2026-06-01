# IMPLEMENTATION — LLVM Register Allocator

## Source File

`src/regalloc.cpp` — Single-file C++ implementation (~310 lines)

---

## Data Structures

### `Instruction`
```cpp
struct Instruction {
    int lineno;
    string raw;       // original LLVM IR line
    string op;        // add / sub / mul / sdiv / load
    string def;       // %N (variable defined)
    vector<string> use;      // %M, %K (variables used)
    set<string> live_in;     // dataflow result
    set<string> live_out;
};
```

### `Result`
```cpp
struct Result {
    map<string, int> color;  // variable → register index (-1 = spill)
    bool spill;
};
```

---

## Key Functions

### `isSSA(string t)`
Returns `true` if token starts with `%` — used to filter LLVM SSA variables from type tokens (`i32`, `nsw`, `ptr`, etc.).

### `parseLine(string line, int lineno)`
Tokenizes an LLVM IR line. If the pattern is `%N = ...`, sets `def = %N` and scans remaining tokens for SSA uses. Handles trailing commas and parentheses via `cleanToken`.

### `livenessAnalysis(vector<Instruction>& instrs)`
Iterative backward dataflow. Terminates when no `live_in` or `live_out` set changes between passes. Worst-case O(n²) iterations, O(n) in practice for linear code.

### `buildGraph(vector<Instruction>& instrs)`
Returns `map<string, set<string>>` — adjacency list representation.

Two passes:
1. **def vs live-out**: For each instruction, `def` interferes with every variable in `live-out`.
2. **live-in co-presence**: Every pair of simultaneously live-in variables interferes.

Graph is undirected — every edge is inserted in both directions.

### `colorGraph(map<string, set<string>> graph, int k)`

**Simplify phase:**
```
while graph not empty:
    if node with degree < k exists:
        push it, remove from graph
    else:
        push highest-degree node (potential spill candidate)
```

**Select phase:**
```
while stack not empty:
    pop node
    collect colors used by already-colored neighbors
    assign lowest color not in that set
    if all k colors used → mark SPILL
```

### `writeDOT(graph, color)`
Writes a Graphviz file with `node [style=filled]`. Each node gets:
- Label: `%var\nRi` or `%var\nSPILL`
- Fill color from an 8-color palette (index = register number), or red for spills.

---

## LLVM IR Handling Details

The parser filters only lines containing `add`, `sub`, `mul`, `sdiv`, or `load` — this skips `alloca`, `call`, `ret`, metadata, and attribute lines. This is intentional: those instructions don't create SSA data-flow that the allocator needs to model.

Input format expected (real LLVM IR from `clang -S -emit-llvm -O1`):
```llvm
%6 = add nsw i32 %5, %4
%7 = mul nsw i32 %6, %5
```

### Why `-O1`?
At `-O0`, clang emits many `alloca`/`load`/`store` pairs instead of direct SSA. `-O1` promotes these to SSA values, giving a cleaner interference graph.

---

## Build

```bash
g++ -O2 -std=c++17 -o regalloc src/regalloc.cpp
```

No external dependencies. Standard library only.
