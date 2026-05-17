# DA Graph Coloring: Register Allocation


## Authors

*   Antonio Faria
*   Dalton Djoesman
*   Isaac Santos
*   **Group:** DA2026_PRJ2_T13_G05

## Features

*   Parse live ranges and register/algorithm configuration from text files.
*   Build interference webs (UFDS merge) and the interference graph.
*   Allocate registers using **basic**, **spilling**, **splitting**, or **free** (basic vs DSATUR) algorithms.
*   Interactive menu or batch mode for automated testing.
*   Export allocation results (webs, register mapping, spilled/split webs).

## Project Structure

The project is organized into several key components:

*   `Data`: Static global state (live ranges, webs, interference edges, graph, register count, algorithm type).
*   `Parser`: Reads range files and register/algorithm configuration files.
*   `Builder`: Builds webs from live ranges (`webBuilder`), interference edges (`edgeBuilder`), and the graph (`graphBuilder`).
*   `Runner`: Runs register allocation (simplification, coloring, spilling, splitting).
*   `Outputter`: Writes the allocation result to a text file.
*   `Menu`: Interactive command-line interface.
*   `main`: Entry point; launches the menu or batch mode (`-b`).
*   `lib/Graph.h`, `lib/UFDS.h`, `lib/MutablePriorityQueue.h`: Graph and utility structures from the DA course.

Example datasets are under `datasets/basic` and `datasets/splitting`. Tests are in `tests/`.

## Compilation

This project uses CMake. Ensure you have CMake and a C++14 compiler installed.

```bash
# From the project root, generate the build files
cmake -B build

# Compile
cmake --build build
```

The executable is `build/Graph_Coloring_DA` (or `Graph_Coloring_DA` in the build directory, depending on the generator).

## Usage

The program can be run in two modes.

### 1. Interactive Mode

Run without arguments to open the menu:

```bash
./build/Graph_Coloring_DA
```

Typical workflow:

1.  Read ranges file.
2.  Read registers file.
3.  Build webs.
4.  Build graph (edges + vertices).
5.  Run program.
6.  Show results.

The menu also allows viewing loaded ranges, registers, and webs.

### 2. Batch Mode

Run with `-b` and three file paths (ranges, registers, output):

```bash
./build/Graph_Coloring_DA -b <ranges.txt> <registers.txt> <allocation.txt>
```

Example:

```bash
./build/Graph_Coloring_DA -b datasets/basic/ranges/ranges1.txt datasets/basic/registers/registers2.txt output.txt
```

*   `<ranges.txt>`: Live ranges per variable (lines with `+` / `-` markers).
*   `<registers.txt>`: Number of registers and algorithm (`basic`, `spilling`, `splitting`, `free`).
*   `<allocation.txt>`: Output path for the allocation file.

### Tests

```bash
bash tests/run_all_tests.sh
```

Requires a built binary (`build/Graph_Coloring_DA` or `./Graph_Coloring_DA` in the project root).

## Algorithm and Model

Register allocation is modeled as **graph coloring** on an **interference graph**: each web is a vertex; an edge means two webs cannot share the same register at overlapping program points.

### Graph Construction

1.  **Live ranges** are read from the ranges file (variable name, live lines, start/end markers).
2.  **`webBuilder`** merges overlapping ranges of the same variable (UFDS) into **webs**.
3.  **`edgeBuilder`** adds interference edges between webs active on the same line (except valid start/end patterns).
4.  **`graphBuilder`** creates the graph used by the allocation algorithms.

### Solving

**`Runner::run()`** selects the algorithm from the registers file:

| Algorithm   | Description |
| ----------- | ----------- |
| `basic`     | Chaitin-style simplification with *k* registers; fails if no vertex has degree &lt; *k*. |
| `spilling`  | Like basic, but spills the highest-degree web (mark `-2`) when stuck. |
| `splitting` | Like basic, but splits a web into two when stuck (incremental graph update). |
| `free`      | Colors without a fixed *k* (basic and DSATUR); picks the fewer colors; checks against *k* if set. |

After simplification, vertices are **colored** in stack order (register index stored in `Vertex::num`).

### Input Format (registers file)

```
registers: 2
algorithm: basic
```

Optional limit for spilling/splitting: `algorithm: splitting, 1` (max one spill/split).

## Documentation

API documentation (Doxygen):

```bash
doxygen Doxyfile
```

Open `Documentation/html/index.html`. For PDF: `make -C Documentation/latex`.
