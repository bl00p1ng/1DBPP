#ifndef constructivo_H
#define constructivo_H

//Definir los tipos tanto de abstracciones como de funciones / comportamiento


//Instancia (Clase sin métodos / atributos)
typedef struct Instancia{
    char nombre_instancia[100]; //Arreglo
    int capacidad;
    int numero_items;
    int * items;
} Instancia;

//Item
typedef struct Item{
    int id;
    int peso;
    struct Item * sig;   
}Item;

//Contenedor
typedef struct Contenedor{
    Item * cabeza;
    Item * cola;    
    int peso_acumulado;
    int numero_items;
    struct Contenedor * sig;   
}Contenedor;

//Solución
typedef struct Solucion{
    Contenedor * cabeza;
    Contenedor * cola;    
    int numero_contenedores;
}Solucion;

//Enumeración para tipos de ordenamiento en constructivos
typedef enum TipoOrdenamiento{
    DESCENDENTE,   // Mayor a menor peso (BFD clásico)
    ASCENDENTE,    // Menor a mayor peso
    POR_RATIO,     // Por ratio peso/capacidad descendente
    ORIGINAL       // Sin ordenar (orden de entrada)
} TipoOrdenamiento;

//Enumeración para criterios de selección de bin
typedef enum CriterioSeleccion{
    BEST_FIT,      // Mejor ajuste (minimiza espacio residual)
    FIRST_FIT      // Primer ajuste (primer bin donde quepa)
} CriterioSeleccion;

//Estructura auxiliar para ordenamiento de ítems por peso
typedef struct ItemIndexado{
    int id;        // Índice original del ítem en la instancia
    int peso;      // Peso del ítem
    double ratio;  // Ratio peso/capacidad (para ordenamiento por ratio)
} ItemIndexado;

//Estructura de solución basada en arrays para búsqueda local eficiente
//Representa la asignación de cada ítem a un bin específico
typedef struct SolucionArray{
    int * asignacion_bins;     // Array: asignacion_bins[item_id] = bin_id
    int * peso_bins;           // Array: peso acumulado de cada bin
    int * capacidad_residual;  // Array: espacio libre en cada bin
    int numero_bins;           // Número total de bins utilizados
    int capacidad_bin;         // Capacidad de cada bin
    int numero_items;          // Número total de ítems
    int * pesos_items;         // Pesos de los ítems
} SolucionArray;

//Pool de memoria para reducir malloc/free
typedef struct MemoryPool{
    int * buffer_asignaciones;     // Buffer pre-alocado para asignaciones
    int * buffer_pesos;            // Buffer pre-alocado para pesos
    int * buffer_capacidades;      // Buffer pre-alocado para capacidades
    int * buffer_items_indexados;  // Buffer pre-alocado para ItemIndexado
    int capacidad_maxima_items;    // Tamaño máximo soportado
    int capacidad_maxima_bins;     // Máximo de bins soportados
} MemoryPool;

//Funciones / Comportamiento - Constructivos básicos
void mostrar_instancia(Instancia * instancia);
void next_fit(Instancia * instancia);
void best_fit_decreasing(Instancia * instancia);
void mostrar_solucion(Solucion * solucion);
void liberar_solucion(Solucion * solucion);

//Funciones - Búsqueda Local Determinística
void bfd_with_local_search(Instancia * instancia);
SolucionArray * bfd_to_array(Instancia * instancia);
SolucionArray * best_fit_with_ordering(Instancia * instancia, TipoOrdenamiento tipo);
SolucionArray * first_fit_with_ordering(Instancia * instancia, TipoOrdenamiento tipo);
void local_search_deterministic(SolucionArray * solucion);
int try_swap_items(SolucionArray * solucion, int item1, int item2);
int try_relocate_item(SolucionArray * solucion, int item_id);
int try_empty_bin(SolucionArray * solucion, int bin_target);
void compactar_bins(SolucionArray * solucion);
int calcular_bins_usados(SolucionArray * solucion);
void liberar_solucion_array(SolucionArray * solucion);

//Funciones - Multi-Start Determinístico (Exploración)
void multi_start_deterministic(Instancia * instancia);
void multi_start_parallel(Instancia * instancia);
SolucionArray * copiar_solucion(SolucionArray * original);

//Funciones - Lower Bound y Optimizaciones (Fase 3)
int calcular_lower_bound(Instancia * instancia);
void multi_start_parallel_optimized(Instancia * instancia);

//Funciones - Pool de Memoria (Fase 4)
MemoryPool * crear_memory_pool(int max_items, int max_bins);
void liberar_memory_pool(MemoryPool * pool);
SolucionArray * best_fit_with_ordering_pooled(Instancia * instancia, TipoOrdenamiento tipo, MemoryPool * pool);
SolucionArray * bin_packing_pooled(Instancia * instancia, TipoOrdenamiento orden, CriterioSeleccion criterio, MemoryPool * pool);
void multi_start_parallel_con_pool(Instancia * instancia);
void multi_start_parallel_optimizado_final(Instancia * instancia);

//Solver adaptativo
void solver_adaptativo(Instancia * instancia);
SolucionArray * solver_adaptativo_array(Instancia * instancia);

#endif

