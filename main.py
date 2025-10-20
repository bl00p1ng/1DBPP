import pprint as pp
from copy import copy
import random
import sys
import ctypes
import os

from lectorInstancias import cargarInstanciaFalkenauerU
from constructivos import (constructivoTamanioDescendente,
                           constructivoTamanioAscendente)
from vecindarios import swap_basico

# Abstracciones del DLL

# //Instancia (Clase sin métodos / atributos)
# typedef struct Instancia{
#     char nombre_instancia[100]; //Arreglo
#     int capacidad;
#     int numero_items;
#     int * items;
# } Instancia;
class Instancia(ctypes.Structure):
    _fields_ = [
        ("nombre_instancia", ctypes.c_char * 100),
        ("capacidad", ctypes.c_int),
        ("numero_items", ctypes.c_int),
        ("items", ctypes.POINTER(ctypes.c_int)),        
    ]
    
    def __str__(self):
        serializacion = str()
        nombre_instancia = bytes(self.nombre_instancia).decode(errors='ignore').strip("\x00")
        serializacion += f"\n Nombre Instancia -> {nombre_instancia}"
        serializacion += f"\n Capacidad -> {self.capacidad}"
        serializacion += f"\n Numero de Items -> {self.numero_items}"
        for i in range(self.numero_items):
            serializacion += f"\n ({i}) Peso: {self.items[i]}"
        return serializacion    
    

if __name__ == "__main__":    
    
    # Elección manual de la instancia
    # instancia = cargarInstanciaFalkenauerU(rutaArchivo="instancias/Falkenauer_U/Falkenauer_u120_00.txt")
    # instancia = cargarInstanciaFalkenauerU(rutaArchivo="instancias/Falkenauer_U/Falkenauer_u250_00.txt")
    # instancia = cargarInstanciaFalkenauerU(rutaArchivo="instancias/Falkenauer_U/Falkenauer_dummy_explotacion.txt")
    
    # Por argumentos de entrada del CLI del sistema
    rutaInstanica = sys.argv[1]
    nombre_instancia = rutaInstanica.split("/")[-1]    
    
    # Existe la instancia (objeto diccionario)
    instancia_python = cargarInstanciaFalkenauerU(rutaArchivo=rutaInstanica)
    
    # Cargar la librería
    lib = ctypes.CDLL("./DLL/constructivo.so")
    
    # Mapear funciones (signatures de las funciones que hay en el DLL)
    # void mostrar_instancia(Instancia * instancia){
    # def mostrar_instancia(instanca:Instancia)->None
    lib.mostrar_instancia.argtypes = [ctypes.POINTER(Instancia)]
    lib.mostrar_instancia.restype = None
    # ------------------------------------------------------------------------
    # void next_fit(Instancia * instancia){
    lib.next_fit.argtypes = [ctypes.POINTER(Instancia)]
    lib.next_fit.restype = None
    # ------------------------------------------------------------------------
    # void best_fit_decreasing(Instancia * instancia){
    lib.best_fit_decreasing.argtypes = [ctypes.POINTER(Instancia)]
    lib.best_fit_decreasing.restype = None
    # ------------------------------------------------------------------------
    # void bfd_with_local_search(Instancia * instancia){
    lib.bfd_with_local_search.argtypes = [ctypes.POINTER(Instancia)]
    lib.bfd_with_local_search.restype = None
    # ------------------------------------------------------------------------
    # void multi_start_deterministic(Instancia * instancia){
    lib.multi_start_deterministic.argtypes = [ctypes.POINTER(Instancia)]
    lib.multi_start_deterministic.restype = None
    # ------------------------------------------------------------------------
    # void multi_start_parallel(Instancia * instancia){
    lib.multi_start_parallel.argtypes = [ctypes.POINTER(Instancia)]
    lib.multi_start_parallel.restype = None
    # ------------------------------------------------------------------------
    # void multi_start_parallel_optimized(Instancia * instancia){
    lib.multi_start_parallel_optimized.argtypes = [ctypes.POINTER(Instancia)]
    lib.multi_start_parallel_optimized.restype = None
    # ------------------------------------------------------------------------
    # void multi_start_parallel_con_pool(Instancia * instancia){
    lib.multi_start_parallel_con_pool.argtypes = [ctypes.POINTER(Instancia)]
    lib.multi_start_parallel_con_pool.restype = None
    # ------------------------------------------------------------------------
    # void multi_start_parallel_optimizado_final(Instancia * instancia){
    lib.multi_start_parallel_optimizado_final.argtypes = [ctypes.POINTER(Instancia)]
    lib.multi_start_parallel_optimizado_final.restype = None

    # Cargar el diccionario instancia en un objeto compartido por Python y por C
    instancia = Instancia()
    instancia.nombre_instancia = nombre_instancia.encode("utf-8");
    instancia.capacidad = instancia_python['capacidad']
    instancia.numero_items = instancia_python['numero_piezas']

    # Reserva y asignación del atributo dinámico
    arr_ctypes = ctypes.c_int * instancia_python['numero_piezas']
    arr = arr_ctypes(*instancia_python['piezas'])
    instancia.items = ctypes.cast(arr, ctypes.POINTER(ctypes.c_int))

    # # Presentar el objeto mediante una función de Python
    # print("Objeto cargado y creado bajo reglas de C en Python")
    # print(instancia)

    # # Presentar el objeto mediante una función de C
    # lib.mostrar_instancia(ctypes.byref(instancia))

    # Llamar a VERSIÓN FINAL OPTIMIZADA (Pool + BF/FF correcto + función genérica)
    print(f"{rutaInstanica}", end=" ")
    lib.multi_start_parallel_optimizado_final(ctypes.byref(instancia))
    
    
    
    
    
    
    
    

