import sys
import ctypes
from lectorInstancias import cargarInstanciaFalkenauerU

class Instancia(ctypes.Structure):
    _fields_ = [
        ("nombre_instancia", ctypes.c_char * 100),
        ("capacidad", ctypes.c_int),
        ("numero_items", ctypes.c_int),
        ("items", ctypes.POINTER(ctypes.c_int)),
    ]

class SolucionArray(ctypes.Structure):
    _fields_ = [
        ("asignacion_bins", ctypes.POINTER(ctypes.c_int)),
        ("peso_bins", ctypes.POINTER(ctypes.c_int)),
        ("capacidad_residual", ctypes.POINTER(ctypes.c_int)),
        ("numero_bins", ctypes.c_int),
        ("capacidad_bin", ctypes.c_int),
        ("numero_items", ctypes.c_int),
        ("pesos_items", ctypes.POINTER(ctypes.c_int)),
    ]    
    

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Uso: python3 main.py <instancia_path> <solucion_path>")
        sys.exit(1)

    ruta_instancia = sys.argv[1]
    ruta_salida = sys.argv[2]
    nombre_instancia = ruta_instancia.split("/")[-1]

    instancia_python = cargarInstanciaFalkenauerU(rutaArchivo=ruta_instancia)

    lib = ctypes.CDLL("./DLL/constructivo.so")

    lib.solver_adaptativo_array.argtypes = [ctypes.POINTER(Instancia)]
    lib.solver_adaptativo_array.restype = ctypes.POINTER(SolucionArray)

    lib.liberar_solucion_array.argtypes = [ctypes.POINTER(SolucionArray)]
    lib.liberar_solucion_array.restype = None

    instancia = Instancia()
    instancia.nombre_instancia = nombre_instancia.encode("utf-8")
    instancia.capacidad = instancia_python['capacidad']
    instancia.numero_items = instancia_python['numero_piezas']

    arr_ctypes = ctypes.c_int * instancia_python['numero_piezas']
    arr = arr_ctypes(*instancia_python['piezas'])
    instancia.items = ctypes.cast(arr, ctypes.POINTER(ctypes.c_int))

    solucion_ptr = lib.solver_adaptativo_array(ctypes.byref(instancia))
    solucion = solucion_ptr.contents

    bins = [[] for _ in range(solucion.numero_bins)]
    for item_id in range(solucion.numero_items):
        bin_id = solucion.asignacion_bins[item_id]
        bins[bin_id].append(item_id)

    bins_usados = sum(1 for b in bins if len(b) > 0)

    with open(ruta_salida, 'w') as f:
        for bin_items in bins:
            if len(bin_items) > 0:
                f.write(' '.join(map(str, bin_items)) + '\n')

    lib.liberar_solucion_array(solucion_ptr)

    print(f"{ruta_instancia} {bins_usados}")
    
    
    
    

