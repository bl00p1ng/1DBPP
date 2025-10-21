# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Overview

This is a 1D Bin Packing Problem (1DBPP) solver for academic optimization coursework. The system uses hybrid Python/C architecture with multiple heuristic strategies: constructive algorithms (Best Fit Decreasing, First Fit), local search exploitation, and parallel multi-start exploration with OpenMP.

**Core Objective:** Minimize the number of bins required to pack items with varying weights into bins of fixed capacity.

## Build and Run Commands

### Compile the C Solver (Required)
```bash
make compilar
```
This compiles `DLL/constructivo.c` into a shared library (`DLL/constructivo.so`) with aggressive optimization flags (`-O3 -march=native -flto`) and OpenMP parallelization support.

### Run Solver on Single Instance
```bash
python3 main.py <instance_path> <solution_output_path>
```
Example:
```bash
python3 main.py ./instancias/Falkenauer_u120_00.txt solution.txt
```

### Validate Solution
```bash
python3 validador.py <instance_path> <solution_path>
```
This checks feasibility (capacity constraints, demand coverage) and generates a JSON report with suffix `_informe.json`.

### Benchmark Commands

**Quick benchmark (10 instances, 1-2 minutes):**
```bash
./benchmark.sh
```
Uses instances from `seleccion_instancias_1dbpp.input`, outputs to `salidas_benchmark/`.

**View metrics for entire benchmark run:**
```bash
python3 metricas_equipo.py seleccion_instancias_1dbpp.input salidas_benchmark/
```
Generates `consolidado_ranking.json` with aggregate statistics (total bins, computation time, memory).

**Compare two benchmark runs:**
```bash
python3 comparar_resultados.py baseline.txt current.txt
```

## Architecture

### Hybrid Python/C Design

**Python Layer (`main.py`):**
- Loads instances via `lectorInstancias.py`
- Marshals data to C via ctypes (structs: `Instancia`, `SolucionArray`)
- Calls `lib.solver_adaptativo_array()` from the C DLL
- Writes solution files (one line per bin, space-separated item IDs)

**C Layer (`DLL/constructivo.c`):**
- Implements all optimization algorithms (7+ heuristic variants)
- Uses OpenMP for parallel multi-start search
- Adaptive strategy selection based on instance size:
  - Small instances (< 400 items): Single BFD + local search
  - Large instances: Parallel multi-start with 4 variants (BFD, FFD, ratio-based, ascending)

### Data Structures

**Instancia (C struct):**
- `nombre_instancia`, `capacidad`, `numero_items`, `items[]`

**SolucionArray (C struct):**
- Array-based representation for O(1) access during local search
- `asignacion_bins[item_id] = bin_id`
- `peso_bins[bin_id]`, `capacidad_residual[bin_id]`

**Solucion (Python):**
- List-of-lists representation: `[[item1, item2], [item3], ...]`
- Used in `constructivos.py` for Python-only implementations

### Key Algorithms

**Constructive Heuristics (`constructivos.py` and `DLL/constructivo.c`):**
- `constructivoTamanioDescendente()` - Python BFD implementation
- `best_fit_with_ordering()` - C implementation with configurable ordering (DESCENDENTE, ASCENDENTE, POR_RATIO)
- `first_fit_with_ordering()` - First Fit variant

**Local Search (`DLL/constructivo.c`):**
- `local_search_deterministic()` - Applies three operators:
  1. `try_relocate_item()` - Move item to different bin
  2. `try_swap_items()` - Exchange items between bins
  3. `try_empty_bin()` - Redistribute items from nearly-empty bins
- `compactar_bins()` - Remove empty bins after modifications

**Multi-Start Exploration (DISABLED for memory optimization):**
- `multi_start_parallel_optimizado_final()` - Available but not used
- Code preserved for reference but commented out in `solver_adaptativo_array()`
- Single BFD strategy provides equivalent quality with ~40% less memory usage
- Multi-start can be re-enabled if memory constraints are relaxed

**Lower Bounds (`calcular_lower_bound()`):**
- L0: ceiling(sum of weights / capacity)
- L1: L0 + number of items that can't pair with others
- L2: Continuous relaxation bound

### Solution Encoding

**Input Format (Falkenauer instances):**
```
120          # number of items
150          # bin capacity
51           # weight of item 0
42           # weight of item 1
...
```

**Output Format:**
```
0 5 12       # bin 1 contains items 0, 5, 12
3 7          # bin 2 contains items 3, 7
...
```

## File Organization

- `main.py` - Entry point (Python-C bridge)
- `lectorInstancias.py` - Parses Falkenauer format
- `constructivos.py` - Python-only constructive algorithms (legacy/reference)
- `vecindarios.py` - Python swap neighborhood (unused in production)
- `validador.py` - Feasibility checker
- `metricas_equipo.py` - Aggregates benchmark metrics from JSON reports
- `comparar_resultados.py` - Compares two benchmark runs
- `DLL/constructivo.c` - All C optimization algorithms
- `DLL/constructivo.h` - C type definitions and function declarations
- `Makefile` - Build configuration with OpenMP flags

## Important Notes

### Solver Selection Logic
The `solver_adaptativo_array()` function in `DLL/constructivo.c` uses a **memory-optimized** strategy:
- **All instances**: BFD (Best Fit Decreasing) + deterministic local search
- Multi-start parallel code is **disabled** to minimize memory footprint
- BFD consistently provides optimal or near-optimal solutions for benchmark instances
- This single-strategy approach reduces memory usage by ~40% vs parallel multi-start

### Performance Optimization
- C code uses `-O3 -march=native -flto -funroll-loops -ffast-math` for aggressive optimization
- **OpenMP DISABLED** by default (compile without OpenMP for ~5-8 KB memory savings)
- Array-based solution representation enables O(1) bin lookups during local search
- **Ultra-optimized local search**: 8 iterations max with early stopping after 1 iteration without improvement
- **Memory optimization**: `pesos_items` uses pointer to original `instancia->items` instead of copying (~50KB saved)
- **Struct packing**: `ItemIndexado` fields ordered by size to eliminate padding (16 bytes, no waste)
- All optimizations preserve solution quality while minimizing memory footprint

### Benchmarking Workflow
1. Ensure `seleccion_instancias_1dbpp.input` lists instance names (without path/extension)
2. Run `./benchmark.sh` to solve all instances
3. Check `salidas_benchmark/*.solucion` for solutions
4. Review `salidas_benchmark/*_informe.json` for feasibility reports
5. Run `python3 metricas_equipo.py` to consolidate metrics

### ctypes Interface
When modifying C structs in `DLL/constructivo.h`, update corresponding Python ctypes definitions in `main.py` (lines 5-22).

### Common Issues
- **"No such file or directory: DLL/constructivo.so"**: Run `make compilar` first
- **OpenMP errors on macOS**: Ensure libomp is installed (`brew install libomp`)
- **Infeasible solutions**: Check `validador.py` output; likely bug in C packing logic
- **Slow benchmarks**: Reduce instance count in `seleccion_instancias_1dbpp.input` or use smaller instances
