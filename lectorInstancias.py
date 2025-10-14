import os


def cargarInstanciaFalkenauerU(rutaArchivo:str)->dict:
    
    instancia:dict = dict()
    instancia['piezas'] = []
    
    with open(rutaArchivo,"r") as f:        
        for i,linea in enumerate(f.readlines()):
            valor_linea = int(linea.strip())            
            # Numero de piezas
            if i == 0:
                instancia['numero_piezas'] = valor_linea
            elif i==1:
                instancia['capacidad'] = valor_linea
            else:# Piezas
                instancia['piezas'].append(valor_linea)   
    
    return instancia