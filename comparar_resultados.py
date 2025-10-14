#!/usr/bin/env python3
"""
Script para comparar dos resultados de benchmark
Uso: python3 comparar_resultados.py baseline.txt actual.txt
"""

import sys
import csv
from typing import Dict, List

def read_results(filename: str) -> Dict[str, dict]:
    """Lee un archivo CSV de resultados y devuelve un diccionario indexado por instancia"""
    results = {}
    try:
        with open(filename, 'r') as f:
            reader = csv.DictReader(f)
            for row in reader:
                results[row['Instancia']] = {
                    'bins': int(row['Bins_Usados']),
                    'tiempo': float(row['Tiempo_seg'])
                }
    except FileNotFoundError:
        print(f"Error: No se encontró el archivo {filename}")
        sys.exit(1)
    except Exception as e:
        print(f"Error leyendo {filename}: {e}")
        sys.exit(1)

    return results

def comparar_resultados(baseline_file: str, actual_file: str):
    """Compara dos archivos de resultados y muestra diferencias"""

    baseline = read_results(baseline_file)
    actual = read_results(actual_file)

    # Verificar que tengan las mismas instancias
    baseline_keys = set(baseline.keys())
    actual_keys = set(actual.keys())

    if baseline_keys != actual_keys:
        print("ADVERTENCIA: Los archivos no contienen las mismas instancias")
        print(f"  Solo en baseline: {baseline_keys - actual_keys}")
        print(f"  Solo en actual: {actual_keys - baseline_keys}")
        print()

    # Usar solo las instancias comunes
    common_instances = sorted(baseline_keys & actual_keys)

    if not common_instances:
        print("Error: No hay instancias en común para comparar")
        sys.exit(1)

    # Calcular métricas
    total_bins_baseline = 0
    total_bins_actual = 0
    total_tiempo_baseline = 0.0
    total_tiempo_actual = 0.0
    mejoras_bins = 0
    empeoramientos_bins = 0
    mejoras_tiempo = 0
    empeoramientos_tiempo = 0

    print("=" * 90)
    print(f"COMPARACIÓN DE RESULTADOS")
    print("=" * 90)
    print(f"Baseline: {baseline_file}")
    print(f"Actual:   {actual_file}")
    print(f"Instancias comparadas: {len(common_instances)}")
    print("=" * 90)
    print()

    # Encabezado
    print(f"{'Instancia':<40} {'Baseline':<12} {'Actual':<12} {'Δ Bins':<10} {'Δ Tiempo'}")
    print("-" * 90)

    for instancia in common_instances:
        b = baseline[instancia]
        a = actual[instancia]

        diff_bins = b['bins'] - a['bins']
        diff_tiempo = b['tiempo'] - a['tiempo']
        diff_tiempo_pct = (diff_tiempo / b['tiempo'] * 100) if b['tiempo'] > 0 else 0

        # Símbolo para bins
        if diff_bins > 0:
            symbol_bins = "✓"
            mejoras_bins += 1
        elif diff_bins < 0:
            symbol_bins = "✗"
            empeoramientos_bins += 1
        else:
            symbol_bins = "="

        # Símbolo para tiempo
        if diff_tiempo > 0:
            symbol_tiempo = "✓"
            mejoras_tiempo += 1
        elif diff_tiempo < 0:
            symbol_tiempo = "✗"
            empeoramientos_tiempo += 1
        else:
            symbol_tiempo = "="

        # Formato de salida
        baseline_str = f"{b['bins']:>3} bins ({b['tiempo']:>6.4f}s)"
        actual_str = f"{a['bins']:>3} bins ({a['tiempo']:>6.4f}s)"
        diff_bins_str = f"{symbol_bins} {diff_bins:+3d}"
        diff_tiempo_str = f"{symbol_tiempo} {diff_tiempo:+7.4f}s ({diff_tiempo_pct:+6.2f}%)"

        print(f"{instancia:<40} {baseline_str:<12} {actual_str:<12} {diff_bins_str:<10} {diff_tiempo_str}")

        total_bins_baseline += b['bins']
        total_bins_actual += a['bins']
        total_tiempo_baseline += b['tiempo']
        total_tiempo_actual += a['tiempo']

    print("-" * 90)

    # Resumen
    avg_bins_baseline = total_bins_baseline / len(common_instances)
    avg_bins_actual = total_bins_actual / len(common_instances)
    avg_tiempo_baseline = total_tiempo_baseline / len(common_instances)
    avg_tiempo_actual = total_tiempo_actual / len(common_instances)

    diff_bins_total = total_bins_baseline - total_bins_actual
    diff_tiempo_total = total_tiempo_baseline - total_tiempo_actual
    diff_tiempo_pct_total = (diff_tiempo_total / total_tiempo_baseline * 100) if total_tiempo_baseline > 0 else 0

    print()
    print("=" * 90)
    print("RESUMEN")
    print("=" * 90)
    print()

    print("BINS USADOS:")
    print(f"  Baseline total: {total_bins_baseline} bins (promedio: {avg_bins_baseline:.2f})")
    print(f"  Actual total:   {total_bins_actual} bins (promedio: {avg_bins_actual:.2f})")
    print(f"  Diferencia:     {diff_bins_total:+d} bins ({diff_bins_total / total_bins_baseline * 100:+.2f}%)")
    print(f"  Mejoras:        {mejoras_bins} instancias")
    print(f"  Empeoramientos: {empeoramientos_bins} instancias")
    print()

    print("TIEMPO DE EJECUCIÓN:")
    print(f"  Baseline total: {total_tiempo_baseline:.4f}s (promedio: {avg_tiempo_baseline:.4f}s)")
    print(f"  Actual total:   {total_tiempo_actual:.4f}s (promedio: {avg_tiempo_actual:.4f}s)")
    print(f"  Diferencia:     {diff_tiempo_total:+.4f}s ({diff_tiempo_pct_total:+.2f}%)")
    print(f"  Mejoras:        {mejoras_tiempo} instancias")
    print(f"  Empeoramientos: {empeoramientos_tiempo} instancias")
    print()

    # Veredicto
    print("=" * 90)
    print("VEREDICTO:")
    print("=" * 90)

    if diff_bins_total > 0:
        print(f"✓ La versión actual usa {diff_bins_total} bins MENOS que el baseline")
    elif diff_bins_total < 0:
        print(f"✗ La versión actual usa {abs(diff_bins_total)} bins MÁS que el baseline")
    else:
        print("= Mismo número de bins en ambas versiones")

    if diff_tiempo_pct_total > 5:
        print(f"✓ La versión actual es {diff_tiempo_pct_total:.1f}% MÁS RÁPIDA")
    elif diff_tiempo_pct_total < -5:
        print(f"✗ La versión actual es {abs(diff_tiempo_pct_total):.1f}% MÁS LENTA")
    else:
        print(f"= Tiempo similar (diferencia: {diff_tiempo_pct_total:.1f}%)")

    print("=" * 90)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Uso: python3 comparar_resultados.py <baseline.txt> <actual.txt>")
        print()
        print("Ejemplo:")
        print("  python3 comparar_resultados.py baseline_original.txt benchmark_summary.txt")
        sys.exit(1)

    baseline_file = sys.argv[1]
    actual_file = sys.argv[2]

    comparar_resultados(baseline_file, actual_file)
