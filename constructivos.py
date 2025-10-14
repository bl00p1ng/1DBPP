import pprint as pp
from copy import copy # Todas las listas en Python son por referencia (copias)


# Codificaciones
# --------------

# -> Explícita: Lista de listas
# Ventajas: fácil de observar, calibración de la implementación, no requiere esfuerzo de decodificación
# Desventajas: variaciones a la solución (exploración como en la explotación)
# [
#     # Bin 1
#     [4, 5],
#     # Bin 2
#     [20, 98, 3],
#     # Bin 3
#     [7],
#     # .
#     # .
#     # .    
# ]

# Vector con el orden de empacado de las piezas (subíndice)
# [ 10, 8 , 4, ... ]

solucion = [87, 108, 65, 21, 100, 20, 57, 30, 113, 96, 49, 18, 84, 41, 32, 75, 85, 64, 111, 88, 13, 48, 19, 52, 115, 103, 60, 59, 12, 45, 62, 80, 67, 54, 95, 89, 104, 93, 82, 14, 91, 39, 46, 35, 112, 10, 44, 5, 66, 56, 1, 8, 7, 74, 0, 94, 53, 117, 42, 105, 55, 17, 114, 33, 51, 29, 79, 28, 27, 15, 24, 98, 99, 3, 102, 37, 47, 106, 23, 101, 50, 63, 116, 73, 25, 86, 6, 68, 34, 77, 90, 78, 2, 76, 26, 118, 83, 97, 71, 69, 119, 58, 40, 16, 22, 92, 70, 81, 9, 72, 31, 110, 43, 38, 4, 107, 11, 109, 36, 61]

def pesoEmpacado(contenedor:list, instancia:dict)->int:
    pesoAcumulado:int = 0    
    for pieza in contenedor:
        pesoAcumulado += instancia['piezas'][pieza]    
    return pesoAcumulado


def constructivoTamanioAscendente(instancia:dict, orden_decodificar:list = None)->tuple:
    
    # Información de la solución
    numero_contenedores = 0
    solucion_codificada = []
    solucion_explicita = []
    
    # Primer paso del constructivo -> priorización de las piezas
    lote_ordenado_piezas = []
    if orden_decodificar is None:
        lote_indexado_piezas = [ (i, peso_pieza) for i, peso_pieza in enumerate(instancia['piezas']) ]
        lote_ordenado_piezas = sorted(lote_indexado_piezas, key=lambda x:x[1])
    else:
        for index in orden_decodificar:
            lote_ordenado_piezas.append((index,instancia['piezas'][index]))
    
    # # Salida piezas ordenadas
    # pp.pprint(lote_ordenado_piezas)    
    
    solucion_codificada:list
    if orden_decodificar is None:
        solucion_codificada = list(map(lambda x:x[0], lote_ordenado_piezas))
    else:
        solucion_codificada = orden_decodificar
        
    
    # Segunda fase: construir la solución según la priorización
    for i,pieza in enumerate(lote_ordenado_piezas):
        
        # Abrir el primer contenedor con la primera pieza sin revisar
        if i == 0:
            solucion_explicita.append([pieza[0]])
            numero_contenedores += 1
        else:
            # Revisar si cabe en cualquiera de los que ha sido abierto
            empacado = False
            for i in range(len(solucion_explicita)):
                if pesoEmpacado(solucion_explicita[i], instancia) + pieza[1] <= instancia['capacidad']:
                    solucion_explicita[i].append(pieza[0])
                    empacado = True
                    break
            if not empacado:
                solucion_explicita.append([pieza[0]])
                numero_contenedores += 1
                
    # Para observación -> Eliminar para benchmarking y despliegue de la solución
    solucion_explicita_ampliada = copy(solucion_explicita)
    for contenedor in solucion_explicita_ampliada:
        contenedor.append(pesoEmpacado(contenedor, instancia))
    
    # Retornar detalles de la solución generada por el constructivo
    return numero_contenedores, solucion_explicita, solucion_explicita_ampliada, solucion_codificada


def constructivoTamanioDescendente(instancia:dict, orden_decodificar:list = None)->tuple:
    
    # Información de la solución
    numero_contenedores = 0
    solucion_codificada = []
    solucion_explicita = []
    
    # Primer paso del constructivo -> priorización de las piezas
    lote_ordenado_piezas = []
    if orden_decodificar is None:
        lote_indexado_piezas = [ (i, peso_pieza) for i, peso_pieza in enumerate(instancia['piezas']) ]
        lote_ordenado_piezas = sorted(lote_indexado_piezas, key=lambda x:x[1], reverse=True)
    else:
        for index in orden_decodificar:
            lote_ordenado_piezas.append((index,instancia['piezas'][index]))
    
    # # Salida piezas ordenadas
    # pp.pprint(lote_ordenado_piezas)    
    
    solucion_codificada:list
    if orden_decodificar is None:
        solucion_codificada = list(map(lambda x:x[0], lote_ordenado_piezas))
    else:
        solucion_codificada = orden_decodificar
        
    
    # Segunda fase: construir la solución según la priorización
    for i,pieza in enumerate(lote_ordenado_piezas):
        
        # Abrir el primer contenedor con la primera pieza sin revisar
        if i == 0:
            solucion_explicita.append([pieza[0]])
            numero_contenedores += 1
        else:
            # Revisar si cabe en cualquiera de los que ha sido abierto
            empacado = False
            for i in range(len(solucion_explicita)):
                if pesoEmpacado(solucion_explicita[i], instancia) + pieza[1] <= instancia['capacidad']:
                    solucion_explicita[i].append(pieza[0])
                    empacado = True
                    break
            if not empacado:
                solucion_explicita.append([pieza[0]])
                numero_contenedores += 1
                
    # Para observación -> Eliminar para benchmarking y despliegue de la solución
    solucion_explicita_ampliada = copy(solucion_explicita)
    for contenedor in solucion_explicita_ampliada:
        contenedor.append(pesoEmpacado(contenedor, instancia))
    
    # Retornar detalles de la solución generada por el constructivo
    return numero_contenedores, solucion_explicita, solucion_explicita_ampliada, solucion_codificada