import pprint as pp
from copy import copy
import random
import sys

from lectorInstancias import cargarInstanciaFalkenauerU
from constructivos import (constructivoTamanioDescendente,
                           constructivoTamanioAscendente)
from vecindarios import swap_basico

# * Formato en el cual se encuentran las instancias
# * Lector de las instancias (formato)
# * Representar una solución -> Codificación (orden de empacado)
# * Plantear un constructivo (varios) -> Priorizar, explicitar solución, función objetivo (qué tan buena es la solución)

# Temas segundo corte
# --------------------
# Explotación -> Vecindario
# Exploración -> Vecindarios más amplios


if __name__ == "__main__":    
    
    
    
    # Elección manual de la instancia
    # instancia = cargarInstanciaFalkenauerU(rutaArchivo="instancias/Falkenauer_U/Falkenauer_u120_00.txt")
    # instancia = cargarInstanciaFalkenauerU(rutaArchivo="instancias/Falkenauer_U/Falkenauer_u250_00.txt")
    # instancia = cargarInstanciaFalkenauerU(rutaArchivo="instancias/Falkenauer_U/Falkenauer_dummy_explotacion.txt")
    
    # Por argumentos de entrada del CLI del sistema
    rutaInstanica = sys.argv[1]
    
    instancia = cargarInstanciaFalkenauerU(rutaArchivo=rutaInstanica)
    
    # # Generación dummy para explotación (snippet auxiliar)
    # listado_piezas = copy(instancia['piezas'])
    # elegidas = []
    # for _ in range(20):
    #     elegidas.append(random.choice(listado_piezas))
    # print(elegidas)
    # input()
    
    fo_descendente, _, _, codificada_descendente = constructivoTamanioDescendente(instancia=instancia)
    # fo_ascendente, _, _, codificada_ascendente = constructivoTamanioAscendente(instancia=instancia)
    
    
    
    # # Diagnóstico de explitación
    # print(f"fo_descendente -> {fo_descendente}")
    # print(f"fo_ascendente -> {fo_ascendente}")  
    
    # print("codificación ascendente: ")
    
    # print(codificada_ascendente)    
    
    # print("->Explotación de ascendente")
    # swap_basico(codificada_ascendente, 
    #             fo_ascendente, 
    #             constructivoTamanioAscendente,
    #             instancia) 
    
    # print("->Explotación de descendente")
    # fo_swap_basico, numero_mejoras = swap_basico(codificada_descendente, 
    #             fo_descendente, 
    #             constructivoTamanioDescendente,
    #             instancia) 
    
    # print(f"{rutaInstanica} {fo_descendente} {fo_swap_basico} {numero_mejoras}")
    
    
    print(f"{rutaInstanica} {fo_descendente}")
    
    
    
    
    
    
    
    
    

