# Max-Flow-DA: Scientific Conference Paper Assignment


## Authors

*   Antonio Faria
*   Dalton Djoesman
*   Isaac Santos
*   **Group:** DA2026_PRJ1_T13_G05

## Features



## Project Structure

The project is organized into several key components:

*   `Data`: A static class holding all global data, including lists of submissions (`file`), reviewers (`reviewer`), and configuration parameters (`parameters`, `control`).
*   `Parser`: Responsible for reading and parsing the input data file.
*   `GraphBuilder`: Constructs the bipartite flow network based on the parsed data and compatibility rules.
*   `Runner`: Orchestrates the main logic, including running the Edmonds-Karp algorithm and performing risk analysis.
*   `Outputter`: Generates the final assignment file in `.csv` format.
*   `Menu`: Provides the interactive command-line interface for the user.
*   `main`: The entry point of the application, handling command-line arguments and launching either the batch mode or the interactive menu.

## Compilation

This project uses CMake to manage the build process. Ensure you have CMake and a C++ compiler installed.

First, generate the build files using CMake, then compile the project.

```bash
# From the project root, generate the build files (e.g., Makefile)
cmake -B .

# Compile the project using make or the cmake build tool
make
# or
cmake --build .
```

## Usage

The program can be run in two modes.

### 1. Interactive Mode

Run the executable without any arguments to launch the interactive menu.

```bash
./maxflow
```

The menu provides options to:
1.  Load a dataset file.
2.  View and manage submissions.
3.  View and manage reviewers.
4.  View and edit model parameters (e.g., min reviews per paper).
5.  Configure execution controls (e.g., enable risk analysis, set output filename).
6.  Build the flow network graph.
7.  Run the assignment and risk analysis algorithms.
8.  Display the results.

### 2. Batch Mode

Run the executable with the `-b` flag followed by the input and output file paths for direct processing. This is useful for scripting and automation.

```bash
./maxflow -b <path/to/input_data.txt> <path/to/output_assignments.csv>
```

*   `<path/to/input_data.txt>`: The path to the file containing conference data.
*   `<path/to/output_assignments.csv>`: The path where the resulting `.csv` file will be saved.

## Algorithm and Model

The assignment problem is modeled as a maximum flow problem on a directed graph.

### Graph Construction

### Solving

### Risk Analysis
