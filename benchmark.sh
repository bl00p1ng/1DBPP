#! /bin/bash

# Variables configurables
CARPETA_SALIDA="salidas_benchmark"
CONSTRUCTIVO="main.py"
ARCHIVO_INSTANCIAS="seleccion_instancias_1dbpp.input"
# ARCHIVO_INSTANCIAS="instancias_completas.input"

# Asegurarse de que la carpeta exista
mkdir -p "./$CARPETA_SALIDA"

# Llamados del constructivo con gtime
cat "$ARCHIVO_INSTANCIAS" | xargs -I {} gtime -f "U=%U S=%S E=%e MaxRSS=%MKB" -o "./$CARPETA_SALIDA/{}.metricas" python3 "$CONSTRUCTIVO" "./instancias/{}.txt" "./$CARPETA_SALIDA/{}.solucion"

# # Llamados del validador
cat "$ARCHIVO_INSTANCIAS" | xargs -I {} python3 validador.py "./instancias/{}.txt" "./$CARPETA_SALIDA/{}.solucion"

# Indicadores generales del grupo
#python3 .\metricas_equipo.py .\benchmark_instancias_completas.input .\salidas_alejandro # Windows
# python3 metricas_equipo.py ./benchmark_instancias_completas.input ./salidas_alejandro # UNIX / Linux
python3 metricas_equipo.py "./$ARCHIVO_INSTANCIAS" "./$CARPETA_SALIDA"