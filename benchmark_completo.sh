#!/bin/bash

# ============================================================================
# Benchmark Completo - Todas las Instancias Falkenauer_U
# ============================================================================
# Propósito: Evaluación exhaustiva del desempeño
# Muestra: 20 instancias × 4 tamaños = 80 instancias
# Tiempo estimado: depende del tamaño, puede tomar varios minutos
# ============================================================================

echo "==================================================================="
echo "BENCHMARK COMPLETO - Todas las Instancias Falkenauer_U"
echo "==================================================================="
echo "Fecha: $(date)"
echo "ADVERTENCIA: Este benchmark puede tomar varios minutos"
echo ""

# Limpiar logs anteriores
rm -f benchmark_completo.log benchmark_completo_summary.txt

echo "Instancia,Bins_Usados,Tiempo_seg" > benchmark_completo_summary.txt

# Función para ejecutar y medir
run_test() {
    local instance=$1
    local name=$(basename "$instance")
    echo -n "  $name ... "

    START=$(date +%s.%N)
    RESULT=$(python3 main_sin_dll.py "$instance" 2>&1)
    END=$(date +%s.%N)

    ELAPSED=$(echo "$END - $START" | bc)
    BINS=$(echo "$RESULT" | awk '{print $NF}')

    echo "$RESULT" >> benchmark_completo.log
    echo "${name},${BINS},${ELAPSED}" >> benchmark_completo_summary.txt

    printf "✓ (%3s bins, %7.4fs)\n" "$BINS" "$ELAPSED"
}

# === PRUEBAS ===
echo "Procesando Falkenauer U120 (20 instancias)..."
for i in $(seq -f "%02g" 0 19); do
    run_test "./instancias/Falkenauer_U/Falkenauer_u120_${i}.txt"
done

echo ""
echo "Procesando Falkenauer U250 (20 instancias)..."
for i in $(seq -f "%02g" 0 19); do
    run_test "./instancias/Falkenauer_U/Falkenauer_u250_${i}.txt"
done

echo ""
echo "Procesando Falkenauer U500 (20 instancias)..."
for i in $(seq -f "%02g" 0 19); do
    run_test "./instancias/Falkenauer_U/Falkenauer_u500_${i}.txt"
done

echo ""
echo "Procesando Falkenauer U1000 (20 instancias)..."
for i in $(seq -f "%02g" 0 19); do
    run_test "./instancias/Falkenauer_U/Falkenauer_u1000_${i}.txt"
done

echo ""
echo "==================================================================="
echo "COMPLETADO"
echo "==================================================================="
echo ""
echo "Generando estadísticas..."
echo ""

# Calcular estadísticas por tamaño
for size in 120 250 500 1000; do
    echo "--- Falkenauer U${size} ---"

    # Extraer datos para este tamaño
    grep "u${size}" benchmark_completo_summary.txt > temp_${size}.txt

    # Bins
    bins_avg=$(awk -F',' '{sum+=$2; count++} END {printf "%.2f", sum/count}' temp_${size}.txt)
    bins_min=$(awk -F',' '{print $2}' temp_${size}.txt | sort -n | head -1)
    bins_max=$(awk -F',' '{print $2}' temp_${size}.txt | sort -n | tail -1)

    # Tiempo
    time_avg=$(awk -F',' '{sum+=$3; count++} END {printf "%.4f", sum/count}' temp_${size}.txt)
    time_min=$(awk -F',' '{print $3}' temp_${size}.txt | sort -n | head -1)
    time_max=$(awk -F',' '{print $3}' temp_${size}.txt | sort -n | tail -1)

    printf "  Bins:   min=%s  max=%s  avg=%s\n" "$bins_min" "$bins_max" "$bins_avg"
    printf "  Tiempo: min=%ss  max=%ss  avg=%ss\n" "$time_min" "$time_max" "$time_avg"
    echo ""

    rm temp_${size}.txt
done

echo "Logs guardados en:"
echo "  - benchmark_completo.log         (output completo)"
echo "  - benchmark_completo_summary.txt (CSV con métricas)"
echo ""
echo "Para análisis detallado:"
echo "  column -t -s',' benchmark_completo_summary.txt | less"
echo "==================================================================="
