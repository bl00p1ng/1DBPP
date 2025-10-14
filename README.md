# Guía de Benchmarking

Esta guía explica cómo usar los scripts de benchmark para evaluar el desempeño de la aplicación 1DBPP.

## Scripts Disponibles

### 1. `benchmark_rapido.sh` - Pruebas Rápidas (RECOMENDADO)

**Propósito:** Obtener una evaluación rápida del desempeño baseline antes de hacer optimizaciones.

**Muestra:** 10 instancias representativas:
- 2 instancias U120 (120 items)
- 2 instancias U250 (250 items)
- 2 instancias U500 (500 items)
- 2 instancias U1000 (1000 items)
- 2 instancias Augmented

**Tiempo estimado:** 1-2 minutos

**Uso:**
```bash
./benchmark_rapido.sh
```

**Outputs:**
- `benchmark_baseline.log` - Output completo de cada ejecución
- `benchmark_summary.txt` - CSV con métricas: instancia, bins usados, tiempo

---

### 2. `benchmark_completo.sh` - Pruebas Exhaustivas

**Propósito:** Evaluación completa de todas las instancias Falkenauer_U.

**Muestra:** 80 instancias:
- 20 instancias U120
- 20 instancias U250
- 20 instancias U500
- 20 instancias U1000

**Tiempo estimado:** 5-15 minutos (depende del hardware)

**Uso:**
```bash
./benchmark_completo.sh
```

**Outputs:**
- `benchmark_completo.log` - Output completo
- `benchmark_completo_summary.txt` - CSV con todas las métricas
- Estadísticas agregadas por tamaño (min, max, avg)

---

### 3. `testing.sh` - Script Original

Script original del proyecto. Actualmente configurado para pruebas individuales.

---

## Workflow Recomendado

### Paso 1: Establecer Baseline

Antes de hacer cualquier optimización:

```bash
# Ejecutar benchmark rápido
./benchmark_rapido.sh

# Guardar resultados como baseline
cp benchmark_baseline.log baseline_original.log
cp benchmark_summary.txt baseline_original.txt
```

### Paso 2: Realizar Optimizaciones

Modifica el código según tus mejoras (por ejemplo: algoritmos más eficientes, paralelización, etc.)

### Paso 3: Re-evaluar

```bash
# Ejecutar el mismo benchmark
./benchmark_rapido.sh

# Comparar resultados
diff baseline_original.txt benchmark_summary.txt
```

### Paso 4: Validación Completa (Opcional)

Si los resultados rápidos muestran mejoras significativas:

```bash
# Ejecutar benchmark completo para validar
./benchmark_completo.sh

# Analizar resultados detallados
column -t -s',' benchmark_completo_summary.txt | less
```

---

## Análisis de Resultados

### Ver resumen formateado:
```bash
column -t -s',' benchmark_summary.txt
```

### Extraer tiempos promedio:
```bash
awk -F',' 'NR>1 {sum+=$3; count++} END {print "Tiempo promedio:", sum/count, "segundos"}' benchmark_summary.txt
```

### Extraer bins promedio:
```bash
awk -F',' 'NR>1 {sum+=$2; count++} END {print "Bins promedio:", sum/count}' benchmark_summary.txt
```

### Comparar dos runs:
```bash
# Usando Python para análisis más detallado
python3 << 'EOF'
import csv

def read_results(filename):
    with open(filename) as f:
        reader = csv.DictReader(f)
        return list(reader)

baseline = read_results('baseline_original.txt')
current = read_results('benchmark_summary.txt')

print("\nComparación de Resultados:")
print("-" * 70)
print(f"{'Instancia':<40} {'Baseline':<10} {'Actual':<10} {'Mejora'}")
print("-" * 70)

for b, c in zip(baseline, current):
    baseline_bins = int(b['Bins_Usados'])
    current_bins = int(c['Bins_Usados'])
    diff = baseline_bins - current_bins

    symbol = "✓" if diff > 0 else ("✗" if diff < 0 else "=")

    print(f"{b['Instancia']:<40} {baseline_bins:<10} {current_bins:<10} {symbol} {diff:+d}")
EOF
```

---

## Métricas a Observar

1. **Bins Usados** - Objetivo principal (minimizar)
2. **Tiempo de Ejecución** - Eficiencia del algoritmo
3. **Escalabilidad** - Cómo crece el tiempo con el tamaño de la instancia

---

## Notas

- Los scripts usan `main_sin_dll.py` (versión Python pura) para evitar dependencias de la DLL de C
- Todos los scripts son ejecutables (`chmod +x` ya aplicado)
- Los archivos de log se sobrescriben en cada ejecución
- Usa `benchmark_rapido.sh` para iteraciones rápidas durante desarrollo
- Usa `benchmark_completo.sh` para validación final antes de entregar
