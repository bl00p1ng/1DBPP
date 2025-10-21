# Librerías del sistema
import pprint as pp
from typing import List, Dict, Tuple
import time
import random
import sys
import os
import csv
import json

# Lector de instancias 1DBPP
from lectorInstancias import cargarInstanciaFalkenauerU

# Función que revisa los archivos solución
# -> Infactibilidad empacado de toda la demanda (cobertura)
# -> Infactibilidad de capacidad de contenedores

# -> Cálculo del costo de la solución
def revisar_solucion(caso_empacado:dict,                     
                     ruta_archivo_solucion:str)->dict:
    
    # Representación de infactibilidad
    M = 100000000
    
    # Inicialización de banderas de infactibilidad (se asumen factibilidad en todas las soluciones)    
    infactibilidad_piezas_empacadas: int = 0    
    infactibilidad_capacidad: int = 0
    
    # Variables principales para revisión de factibilidad
    # caso_empacado['piezas']
    # caso_empacado['numero_piezas']    
    # caso_empacado['capacidad']    
    capacidad = caso_empacado['capacidad']
    detalle_piezas = caso_empacado['piezas']
    
    # Preparar colección de control de las piezas
    piezas_pendientes = set(range(caso_empacado['numero_piezas']))
    piezas_empacadas = set()
    
    # Estructura de datos con la solución completa / asignación a contenedores
    contenedores = []
    
    # Costo de la solución / número de contenedores utilizados
    costo_acumulado = 0
    
    # Listado / detalle de contenedores infactibles
    listado_contenedores_infactibles = []
    
    # Abrir archivo para revisión directa de algunas infactibilidades y carga en estructuras de datos para posprocesamiento
    with open(ruta_archivo_solucion) as file:
                
        listado_lineas = file.readlines()        
            
        # Recorrer todas las líneas del archivo
        for i, linea in enumerate(listado_lineas):
            
            linea_limpia = linea.strip().split()
            contenedor_i = []
            peso_contenedor_i = 0
            
            for ii in range(len(linea_limpia)):                
                
                pieza_tipada = int(linea_limpia[ii])
                                
                # Acumular en piezas cubiertas
                piezas_empacadas.add(pieza_tipada)
                
                # Quitar de las piezas pendientes
                piezas_pendientes.remove(pieza_tipada)
                
                # Acumular en el contenedor i-ésimo
                contenedor_i.append(pieza_tipada)
                
                # Acumular el peso para su revisión
                peso_contenedor_i += detalle_piezas[pieza_tipada]
            
            # Revisar factibilidad
            if peso_contenedor_i > capacidad:
                
                # Acumular violaciones de capacidad
                infactibilidad_capacidad +=1 
                
                # Preparar el detalle
                listado_contenedores_infactibles.append({
                    'piezas_empacadas': contenedor_i,
                    'peso_total':peso_contenedor_i,
                    'peso_límite':capacidad,
                })                
            
            # Acumular en la programación
            contenedores.append(contenedor_i)
            
    # Revisar factibilidad de demanda de piezas
    if piezas_pendientes:
        infactibilidad_piezas_empacadas = 1    
                
    # Revisión conjunta de banderas
    solucion_factible = 1
    if any([
        infactibilidad_piezas_empacadas,
        infactibilidad_capacidad        
    ]):
        solucion_factible = 0    
    
    # Informe completo de la instancia
    informe = {
        'FACTIBLE': solucion_factible,
        'costo_solucion':len(contenedores),
        'infactibilidad_capacidad': infactibilidad_capacidad,
        'detalle_infactibilidad_capacidad': listado_contenedores_infactibles if infactibilidad_capacidad else [],
        'infactibilidad_piezas_empacadas': infactibilidad_piezas_empacadas,
        'detalle_piezas_pendientes': list(piezas_pendientes),
    }
    
    # Retornar el informe de la revisión
    return informe


# Sección principal
if __name__ == '__main__':
    
    ruta_instancia = sys.argv[1]    
    caso_empacado = cargarInstanciaFalkenauerU(rutaArchivo=ruta_instancia)            
    
    # # Salida de diagnóstico
    # print()
    # pp.pprint(caso_empacado)
    # print()
    
    ruta_archivo_solucion = sys.argv[2]
    informe = revisar_solucion(caso_empacado,                                
                               ruta_archivo_solucion)
    
    # Preparar el archivo de informe    
    base, ext = os.path.splitext(ruta_archivo_solucion)    
    nueva_ruta = base + "_informe.json"    
    with open(nueva_ruta, "w", encoding="utf-8") as f:
        json.dump(informe, f, indent=4, ensure_ascii=False)
    
    # Salida de diagnóstico del informe
    pp.pprint(informe)
    
    