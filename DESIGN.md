# DESIGN — LLVM Register Allocator

## Problem Statement

A CPU has a fixed number of physical registers (e.g., 4). A compiler must map an unbounded set of SSA virtual variables to these registers. If two variables are **live at the same time**, they cannot share a register. The goal is to minimize **spills** (variables written to memory because no register is free).

---

## Approach: Chaitin's Graph-Coloring Algorithm

Graph coloring is the classical approach used in production compilers (GCC, early LLVM). The key insight:

- **Variables = graph nodes**
- **Interference (simultaneously live) = edges**
- **Physical registers = colors**
- **Register allocation = graph k-coloring**

Graph k-coloring is NP-complete in general, but Chaitin's heuristic works well in practice.

---

## Algorithm Phases

### 1. Parsing (LLVM IR → Instructions)
Parse lines that define SSA variables (`%N = op ...`) and extract:
- `def`: the variable being defined
- `use`: SSA variables referenced on the right-hand side

Supported opcodes: `add`, `sub`, `mul`, `sdiv`, `load`

### 2. Liveness Analysis (Dataflow)
Classic backward dataflow equations computed iteratively:

```
LIVE-OUT[i] = LIVE-IN[i+1]
LIVE-IN[i]  = USE[i] ∪ (LIVE-OUT[i] − DEF[i])
```

Iterates until a fixed point (no change).

### 3. Interference Graph
Two variables interfere if:
- One is defined while the other is in `LIVE-OUT` (def-out interference), **or**
- Both are simultaneously in `LIVE-IN` of the same instruction (live-in co-presence)

### 4. Graph Coloring (Simplify + Select)

**Simplify**: Repeatedly remove any node with degree < k and push onto a stack. If no such node exists (potential spill), remove the highest-degree node.

**Select**: Pop nodes from the stack; assign the lowest color not used by any already-colored neighbor. If all k colors are taken, mark as SPILL.

### 5. Visualization
Emit a Graphviz `.dot` file with:
- Nodes labeled with variable name and assigned register
- Fill color per register (8-color palette)
- Spilled nodes shown in red

---

## Alternatives Considered

| Alternative | Why Not Chosen |
|---|---|
| **Linear Scan** (LLVM's default) | Faster but less optimal; harder to demonstrate conceptually |
| **Briggs' variant** (optimistic coloring) | More complex; adds coalescing and rematerialization |
| **Iterated Register Coalescing (IRC)** | Full production algorithm; too complex for a standalone demo |
| **SSA-based coloring** | Requires phi-node handling; out of scope |

---

## Limitations

- Handles only straight-line code (no branches/loops/phi-nodes)
- Liveness is intra-block only
- Spill code insertion (load/store generation) is not implemented — only detection
- Coalescing (merging move-related variables) is not performed
