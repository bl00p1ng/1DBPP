# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a university optimization project implementing solutions for the **1D Bin Packing Problem (1DBPP)**. The codebase contains constructive heuristics and neighborhood search algorithms to minimize the number of bins needed to pack items of varying sizes.

## Running the Code

### C/Python Hybrid (RECOMMENDED - uses C for performance)

**Always compile first after any C code changes:**
```bash
make compilar
```

Run Next Fit constructive (implemented in C):
```bash
python3 main.py <path_to_instance>
```

Output format: `<instance_path> <num_bins>`

Example:
```bash
python3 main.py ./instancias/Falkenauer_U/Falkenauer_u120_00.txt
# Output: ./instancias/Falkenauer_U/Falkenauer_u120_00.txt 67
```

### Python Implementation (for comparison/debugging)

Run FFD constructive (pure Python):
```bash
python3 main_sin_dll.py <path_to_instance>
```

### Benchmarking

Quick benchmark (10 representative instances, 1-2 min):
```bash
./benchmark_rapido.sh
```
Generates: `benchmark_baseline.log` and `benchmark_summary.txt`

Complete benchmark (80 Falkenauer instances, 5-15 min):
```bash
./benchmark_completo.sh
```
Generates: `benchmark_completo.log` and `benchmark_completo_summary.txt`

Compare results:
```bash
python3 comparar_resultados.py baseline_original.txt benchmark_summary.txt
```

**Workflow:**
1. Run baseline: `./benchmark_rapido.sh`
2. Save: `cp benchmark_summary.txt baseline_original.txt`
3. Make optimizations
4. Re-run and compare results

### Batch Processing

Run multiple instances:
```bash
./lote_constructivo.sh
```

### Testing C Implementation Standalone

Compile and run C executable:
```bash
make main_test
```

## Architecture

### Core Components

**[lectorInstancias.py](lectorInstancias.py)**: Instance file parser
- `cargarInstanciaFalkenauerU()` reads Falkenauer format instance files
- Returns dictionary with `numero_piezas`, `capacidad`, and `piezas` (list of item weights)

**[constructivos.py](constructivos.py)**: Constructive heuristics
- `constructivoTamanioDescendente()` - First Fit Decreasing (FFD) heuristic
- `constructivoTamanioAscendente()` - First Fit Increasing heuristic
- Both support two modes:
  - Generate and decode a default sorting (pass `orden_decodificar=None`)
  - Decode a custom ordering (pass list of item indices)
- Return tuple: `(num_bins, explicit_solution, explicit_with_weights, encoded_solution)`

**[vecindarios.py](vecindarios.py)**: Neighborhood search operators
- `swap_basico()` - Basic swap neighborhood for local search
- Evaluates all pairwise swaps in the packing order
- Uses hill climbing to find better solutions
- Returns `(best_objective, num_improvements)`

**[main_sin_dll.py](main_sin_dll.py)**: Main entry point for pure Python version
- Loads instance from command-line argument
- Runs FFD constructive
- Outputs: `<instance_path> <num_bins>`

**[main.py](main.py)**: Main entry point for C/Python hybrid (RECOMMENDED)
- Uses `ctypes` to interface with C shared library in [DLL/](DLL/)
- Defines `Instancia` structure matching C struct
- Calls `best_fit_decreasing()` from C for bin packing (current)
- Also has `next_fit()` available for comparison

### C Implementation ([DLL/](DLL/))

**[constructivo.h](DLL/constructivo.h)**: Type definitions
- `Instancia` - problem instance (capacity, items)
- `Item` - linked list node for item in a bin
- `Contenedor` - linked list node for a bin containing items
- `Solucion` - linked list of bins
- `ItemIndexado` - auxiliary structure for sorting items by weight

**[constructivo.c](DLL/constructivo.c)**: C implementations

*Constructivos:*
- `bfd_with_local_search()` - **BFD + Local Search (CURRENT)** - constructivo + explotación determinística
  - Phase 1: Best Fit Decreasing para solución inicial
  - Phase 2: Búsqueda local con operadores swap y relocate
  - Totalmente determinístico (sin aleatoriedad)
- `best_fit_decreasing()` - BFD básico sin búsqueda local
- `next_fit()` - Next Fit heuristic (baseline)

*Búsqueda Local Determinística:*
- `local_search_deterministic()` - ciclo de mejora con First Improvement
- `try_swap_items()` - intercambia ítems entre bins si mejora balance
- `try_relocate_item()` - mueve ítem a bin con mejor ajuste
- `compactar_bins()` - elimina bins vacíos y reindexar
- `calcular_bins_usados()` - cuenta bins utilizados

*Estructuras de Datos:*
- `SolucionArray` - representación con arrays para acceso O(1) durante búsqueda local
- `bfd_to_array()` - convierte solución BFD a formato array
- `liberar_solucion_array()` - libera memoria de SolucionArray

*Auxiliares:*
- `comparar_items_descendente()` - qsort comparator
- `mostrar_instancia()` - display instance
- `mostrar_solucion()` - display solution (commented)
- `liberar_solucion()` - free memory

### Solution Encoding

The codebase uses **permutation encoding** (order-based representation):
- Solution = list of item indices representing packing order
- Example: `[87, 108, 65, 21, ...]` means pack items in this sequence
- Decoder (constructive) converts order into explicit bin assignments

### Instance Format (Falkenauer)

Text files with:
- Line 1: Number of items
- Line 2: Bin capacity
- Lines 3+: Item weights (one per line)

### Instance Sets

- **Falkenauer_U/**: Standard benchmark instances (120, 250, 500, 1000 items)
- **Augmented/**: Additional instances with format `<items>_<capacity>_DI_<variant>.txt`

## Development Patterns

### Adding a New Constructive Heuristic

1. Add function to [constructivos.py](constructivos.py) following the signature:
   ```python
   def mi_constructivo(instancia:dict, orden_decodificar:list = None)->tuple:
       # Return: (num_bins, explicit_solution, explicit_with_weights, encoded_solution)
   ```
2. The function must handle two modes: sorting internally or decoding a provided order
3. Use `pesoEmpacado()` helper to calculate bin weight

### Adding a New Neighborhood Operator

1. Add function to [vecindarios.py](vecindarios.py)
2. Accept: `orden_empacado` (current solution), `fo_orden_empacado` (objective value), `decodificacion` (decoder function), `instancia`
3. Explore neighborhood by modifying `orden_empacado`
4. Return: `(best_objective, num_improvements)`

### Adding C Constructive to DLL

1. Declare function in [DLL/constructivo.h](DLL/constructivo.h)
2. Implement in [DLL/constructivo.c](DLL/constructivo.c)
3. Map function signature in [main.py](main.py) using `ctypes`
4. Recompile with `make compilar`