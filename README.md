# Performance Debugging Tools (C++)

A hands-on collection of small C++ programs demonstrating how to find, diagnose, and understand
performance and correctness problems using the most common Linux debugging and profiling tools:

- **AddressSanitizer / MemorySanitizer / ThreadSanitizer / UndefinedBehaviorSanitizer**
- **Valgrind** (Memcheck)
- **Flame Graphs** (`perf` + Brendan Gregg's `FlameGraph` scripts)
- **Boost Graph Library** (profiling real algorithms such as BFS, DFS, Dijkstra and Kruskal)

Each folder contains intentionally buggy or CPU-heavy sample programs together with the exact
commands needed to reproduce and inspect the problem.

---

## Table of Contents

- [Repository Structure](#repository-structure)
- [Requirements](#requirements)
- [1. Sanitizers](#1-sanitizers)
- [2. Valgrind](#2-valgrind)
- [3. Flame Graphs](#3-flame-graphs)
- [4. Boost Graph Examples](#4-boost-graph-examples)
- [Notes](#notes)

---

## Repository Structure

```
Performance Debugging Tools/
├── sanitizer/
│   ├── address_sanitizer.cpp      # Out-of-bounds array access
│   ├── memory_sanitizer.cpp       # Use of an uninitialized variable
│   ├── thread_sanitizer.cpp       # Data race on a shared counter
│   └── undefined_sanitizer.cpp    # Signed integer overflow
├── valgrind/
│   ├── invalid_access.cpp         # Heap out-of-bounds read
│   ├── memory_leak.cpp            # Allocated memory never freed
│   └── uninitialized.cpp          # Branch on an uninitialized value
├── Flame Graph/
│   ├── flame.cpp                  # CPU-heavy workload used for profiling
│   ├── out.folded                 # Collapsed stack samples
│   ├── flamegraph.svg             # Generated flame graph
│   ├── perf.data                  # Raw `perf record` output
│   └── FlameGraph/                # Vendored Brendan Gregg FlameGraph toolkit
└── Boost Graph/
    ├── graph.cpp                  # Graph traversal demo
    ├── bfs.cpp                    # Breadth/DFS traversal demo
    ├── dfs.cpp                    # Depth-first search with a custom visitor
    ├── Dijstra.cpp                # Dijkstra shortest paths
    ├── kruskal.cpp                # Kruskal minimum spanning tree
    └── connected_component.cpp    # Connected components
```

> Prebuilt binaries (for example `sanitizer/address_sanitizer`) are checked in as well. They are
> Linux ELF executables; rebuild them on your own machine if you are on a different OS/architecture.

---

## Requirements

| Tool | Install (Debian/Ubuntu) | Used for |
| --- | --- | --- |
| `g++` (C++17) | `sudo apt install g++` | Compiling every example |
| Boost headers | `sudo apt install libboost-all-dev` | Boost Graph examples |
| Valgrind | `sudo apt install valgrind` | Memory debugging |
| `perf` | `sudo apt install linux-tools-common linux-tools-generic` | CPU sampling for flame graphs |
| Perl | `sudo apt install perl` | FlameGraph collapse/render scripts |

Sanitizers are built into GCC/Clang, so no extra package is needed.

> `perf` and some sanitizer options may require relaxed kernel settings, e.g.
> `sudo sysctl kernel.perf_event_paranoid=1`. Check your distribution's documentation.

---

## 1. Sanitizers

Compile a program with the matching `-fsanitize=` flag (add `-g` for useful line numbers):

```bash
cd sanitizer

# AddressSanitizer: detects out-of-bounds / use-after-free / buffer overflows
g++ -g -fsanitize=address address_sanitizer.cpp -o address_sanitizer
./address_sanitizer

# MemorySanitizer: detects reads of uninitialized memory (Clang recommended)
clang++ -g -fsanitize=memory memory_sanitizer.cpp -o memory_sanitizer
./memory_sanitizer

# ThreadSanitizer: detects data races
g++ -g -fsanitize=thread thread_sanitizer.cpp -o thread_sanitizer -pthread
./thread_sanitizer

# UndefinedBehaviorSanitizer: detects signed overflow, invalid casts, etc.
g++ -g -fsanitize=undefined undefined_sanitizer.cpp -o undefined_sanitizer
./undefined_sanitizer
```

**What each sample demonstrates**

- `address_sanitizer.cpp` reads `arr[5]` from a 3-element array → **heap/stack-buffer-overflow**.
- `memory_sanitizer.cpp` prints an uninitialized `int` → **use-of-uninitialized-value**.
- `thread_sanitizer.cpp` increments a shared `counter` from two threads → **data race**.
- `undefined_sanitizer.cpp` adds `1` to `INT_MAX` → **signed integer overflow**.

---

## 2. Valgrind

Valgrind runs the binary under an instrumented CPU and reports memory errors without recompiling.
Use `-g` during compilation so reports include source lines.

```bash
cd valgrind

g++ -g invalid_access.cpp -o invalid_access
valgrind --leak-check=full ./invalid_access

g++ -g memory_leak.cpp -o memory_leak
valgrind --leak-check=full ./memory_leak

g++ -g uninitialized.cpp -o uninitialized
valgrind --track-origins=yes ./uninitialized
```

Useful Valgrind flags:

| Flag | Effect |
| --- | --- |
| `--leak-check=full` | Detailed leak report |
| `--track-origins=yes` | Show where uninitialized values came from |
| `--show-leak-kinds=all` | Include still-reachable blocks |
| `--error-exitcode=1` | Make the process fail in CI when errors are found |

**What each sample demonstrates**

- `invalid_access.cpp` reads `arr[5]` from a 5-element heap array → **invalid read**.
- `memory_leak.cpp` allocates `new int(100)` and never deletes it → **definitely lost**.
- `uninitialized.cpp` branches on an uninitialized `x` → **conditional jump depends on uninitialised value**.

---

## 3. Flame Graphs

A flame graph visualizes where CPU time is spent by aggregating sampled stack traces.
The workflow is: **record → collapse → render**.

```bash
cd "Flame Graph"

# 1. Build the workload
g++ -g -O2 flame.cpp -o flame

# 2. Record stack samples (needs perf permissions)
perf record -F 99 -g ./flame
perf script > out.perf

# 3. Collapse stacks into folded format
./FlameGraph/stackcollapse-perf.pl out.perf > out.folded

# 4. Render an interactive SVG
./FlameGraph/flamegraph.pl out.folded > flamegraph.svg
```

Open `flamegraph.svg` in a browser. Each box is a function; its width is proportional to the time
spent in that function (and its callees). Look for the **widest boxes near the top** — those are the
hottest code paths.

The repository already includes a sample `out.folded`, `perf.data`, and the generated
`flamegraph.svg`, so you can inspect the result without running `perf` first.

`Flame Graph/FlameGraph/` is a vendored copy of
[Brendan Gregg's FlameGraph](https://github.com/brendangregg/FlameGraph). It provides
`stackcollapse-*.pl` converters for `perf`, `bpftrace`, `dtrace`, `gdb`, VSProf, and more.

---

## 4. Boost Graph Examples

These are correct, small examples of common graph algorithms implemented with the header-only
Boost Graph Library. They are useful as realistic workloads to profile.

```bash
cd "Boost Graph"

g++ -O2 -std=c++17 graph.cpp -o graph
g++ -O2 -std=c++17 dfs.cpp -o dfs
g++ -O2 -std=c++17 bfs.cpp -o bfs
g++ -O2 -std=c++17 Dijstra.cpp -o Dijstra
g++ -O2 -std=c++17 kruskal.cpp -o kruskal
g++ -O2 -std=c++17 connected_component.cpp -o connected_component

./graph
./Dijstra
./kruskal
./connected_component
```

| File | Algorithm | Notes |
| --- | --- | --- |
| `graph.cpp` | DFS | Custom `discover_vertex` visitor prints traversal order |
| `dfs.cpp` | DFS | Same traversal with an explicit `root_vertex(0)` |
| `bfs.cpp` | Traversal | Currently mirrors the DFS example |
| `Dijstra.cpp` | Dijkstra | Weighted shortest paths from node `0` |
| `kruskal.cpp` | Kruskal | Minimum spanning tree + total cost |
| `connected_component.cpp` | Connected components | Counts components and labels each vertex |

> Boost.Graph is header-only for these examples, but you still need the Boost headers installed.

---

## Notes

- All programs are intentionally simple and self-contained — no build system is required.
- `-O2` keeps the algorithms representative while still producing readable profiles.
- When profiling, compile with `-g` (and usually `-O2`) so stack traces map back to source.
- The prebuilt binaries were generated on Linux; recompile on your platform before running.
- `Boost Graph/bfs.cpp` and `dfs.cpp` currently contain the same DFS logic — a good starting point
  if you want to add a true BFS implementation.

---

## License

This repository is intended for learning and experimentation. The vendored `FlameGraph` toolkit in
`Flame Graph/FlameGraph/` is distributed under its own license (see that directory's `README.md`).
