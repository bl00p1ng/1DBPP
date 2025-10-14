#!/bin/bash

# ============================================================================
# Benchmark Rápido - Muestra Representativa
# ============================================================================
# Propósito: Evaluar desempeño baseline antes de optimizaciones
# Muestra: 2 instancias por tamaño (120, 250, 500, 1000) + 2 Augmented
# Total: 10 instancias para ejecución rápida
# ============================================================================

echo "==================================================================="
echo "BENCHMARK RÁPIDO - Baseline"
echo "==================================================================="
echo "Fecha: $(date)"
echo ""

# Limpiar logs anteriores
rm -f benchmark_baseline.log benchmark_summary.txt

echo "Instancia,Bins_Usados,Tiempo_seg" > benchmark_summary.txt

# Función para ejecutar y medir
run_test() {
    local instance=$1
    local name=$(basename "$instance")
    echo -n "Procesando: $name ... "

    START=$(date +%s.%N)
    RESULT=$(python3 main_sin_dll.py "$instance" 2>&1)
    END=$(date +%s.%N)

    ELAPSED=$(echo "$END - $START" | bc)
    BINS=$(echo "$RESULT" | awk '{print $NF}')

    echo "$RESULT" >> benchmark_baseline.log
    echo "${name},${BINS},${ELAPSED}" >> benchmark_summary.txt

    echo "✓ ($BINS bins, ${ELAPSED}s)"
}

# === PRUEBAS ===
echo "[1/5] Falkenauer U120 (120 items)..."
run_test "./instancias/Falkenauer_U/Falkenauer_u120_00.txt"
run_test "./instancias/Falkenauer_U/Falkenauer_u120_10.txt"

echo ""
echo "[2/5] Falkenauer U250 (250 items)..."
run_test "./instancias/Falkenauer_U/Falkenauer_u250_00.txt"
run_test "./instancias/Falkenauer_U/Falkenauer_u250_10.txt"

echo ""
echo "[3/5] Falkenauer U500 (500 items)..."
run_test "./instancias/Falkenauer_U/Falkenauer_u500_00.txt"
run_test "./instancias/Falkenauer_U/Falkenauer_u500_10.txt"

echo ""
echo "[4/5] Falkenauer U1000 (1000 items)..."
run_test "./instancias/Falkenauer_U/Falkenauer_u1000_00.txt"
run_test "./instancias/Falkenauer_U/Falkenauer_u1000_10.txt"

echo ""
echo "[5/5] Augmented..."
run_test "./instancias/Augmented/201_2500_DI_0.txt"
run_test "./instancias/Augmented/402_10000_DI_0.txt"

echo ""
echo "==================================================================="
echo "COMPLETADO - Resumen:"
echo "==================================================================="
column -t -s',' benchmark_summary.txt
echo ""
echo "Logs guardados en:"
echo "  - benchmark_baseline.log (output completo)"
echo "  - benchmark_summary.txt  (CSV con métricas)"
echo "==================================================================="
