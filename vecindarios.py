import pprint as pp
from copy import copy

# Todos los vecinos bajo esta estrategia (después consideramos dónde evaluar)
def swap_basico(orden_empacado:list, 
                fo_orden_empacado:int, 
                decodificacion:callable,
                instancia:dict)->tuple:    
    
    # Estado general para iniciar una incumbente
    # fo_incumbente = float('inf')
    # solucion_incumbente = []
    
    # Explotación, iniciamos con S_0 (recibido por referencia)
    fo_incumbente = fo_orden_empacado
    solucion_incumbente = copy(orden_empacado)
    
    # Generar los vecinos y actualizar la incumebte
    mejoras = 0
    for i in range(len(orden_empacado)):
        j = i+1
        while j < len(orden_empacado):
            nuevo_orden = copy(orden_empacado)
            nuevo_orden[i], nuevo_orden[j] = nuevo_orden[j], nuevo_orden[i]
            
            fo_nuevo_orden, _, _, _ = decodificacion(instancia, nuevo_orden)
            
            # Condicional cambia si es maximización
            if fo_nuevo_orden < fo_incumbente:
                
                # # Salida temporal para observar cuando se presenten mejoras
                # print()
                # print(f"fo_incumbente -> {fo_incumbente}")
                # print(f"solucion_incumbente -> {solucion_incumbente}")
                # print(f"fo_nuevo_orden -> {fo_nuevo_orden}")
                # print(f"nuevo_orden -> {nuevo_orden}")                
                # print()
                # # input()
                
                solucion_incumbente = nuevo_orden
                fo_incumbente = fo_nuevo_orden
                mejoras += 1
            
            else:
                
                # # Salida temporal para observar cuando se presenten mejoras
                # print()
                # print(f"*** fo_incumbente -> {fo_incumbente}")
                # print(f"*** solucion_incumbente -> {solucion_incumbente}")
                # print(f"*** fo_nuevo_orden -> {fo_nuevo_orden}")
                # print(f"*** nuevo_orden -> {nuevo_orden}")                
                # print()
                # input()
                
                pass
                
            
            j+=1
    
    # print(f"mejoras -> {mejoras}")
    return fo_incumbente, mejoras
    
            
            
            
            
    
    
    