#ifndef constructivo_H
#define constructivo_H

/* Representa una instancia del problema 1D-BPP */
typedef struct Instancia{
    char nombre_instancia[100];
    int capacidad;
    int numero_items;
    int * items;
} Instancia;

/* Nodo de lista enlazada que representa un ítem dentro de un contenedor */
typedef struct Item{
    int id;
    int peso;
    struct Item * sig;
}Item;

/* Nodo de lista enlazada que representa un bin con sus ítems asignados */
typedef struct Contenedor{
    Item * cabeza;
    Item * cola;
    int peso_acumulado;
    int numero_items;
    struct Contenedor * sig;
}Contenedor;

/* Representa una solución como lista enlazada de contenedores */
typedef struct Solucion{
    Contenedor * cabeza;
    Contenedor * cola;
    int numero_contenedores;
}Solucion;

/* Estrategias de ordenamiento de ítems antes del empaque */
typedef enum TipoOrdenamiento{
    DESCENDENTE,    /* Peso descendente (BFD clásico) */
    ASCENDENTE,     /* Peso ascendente */
    POR_RATIO,      /* Ratio peso/capacidad descendente */
    ORIGINAL        /* Sin ordenar */
} TipoOrdenamiento;

/* Criterios de selección de bin durante el empaque */
typedef enum CriterioSeleccion{
    BEST_FIT,       /* Minimiza espacio residual */
    FIRST_FIT       /* Primera opción factible */
} CriterioSeleccion;

/* Estructura auxiliar para mantener índice original durante ordenamiento.
 * Optimizada para reducir padding: ordenar campos por tamaño descendente. */
typedef struct ItemIndexado{
    double ratio;    // 8 bytes (primero para alineamiento)
    int id;          // 4 bytes
    int peso;        // 4 bytes
} ItemIndexado;      // Total: 16 bytes sin padding

/* Representación basada en arrays para búsqueda local eficiente.
 * Permite acceso O(1) a asignaciones y pesos en lugar de O(n) con listas. */
typedef struct SolucionArray{
    int * asignacion_bins;      /* asignacion_bins[item_id] = bin_id */
    int * peso_bins;            /* Peso acumulado por bin */
    int * capacidad_residual;   /* Espacio libre por bin */
    int numero_bins;
    int capacidad_bin;
    int numero_items;
    int * pesos_items;
} SolucionArray;

/* Pool de memoria prealocada para reducir overhead de malloc/free */
typedef struct MemoryPool{
    int * buffer_asignaciones;
    int * buffer_pesos;
    int * buffer_capacidades;
    int * buffer_items_indexados;
    int capacidad_maxima_items;
    int capacidad_maxima_bins;
} MemoryPool;

/* Funciones de utilidad para debug */
void mostrar_instancia(Instancia * instancia);
void mostrar_solucion(Solucion * solucion);
void liberar_solucion(Solucion * solucion);

/* Heurísticas constructivas básicas */
void next_fit(Instancia * instancia);                      /* O(n), ratio 2-aproximación */
void best_fit_decreasing(Instancia * instancia);           /* O(n²), ratio 11/9 OPT */

/* Constructivo + Explotación */
void bfd_with_local_search(Instancia * instancia);         /* BFD + búsqueda local */
SolucionArray * bfd_to_array(Instancia * instancia);       /* Convierte BFD a formato array */

/* Constructivos con ordenamiento configurable */
SolucionArray * best_fit_with_ordering(Instancia * instancia, TipoOrdenamiento tipo);
SolucionArray * first_fit_with_ordering(Instancia * instancia, TipoOrdenamiento tipo);

/* Operadores de búsqueda local determinística */
void local_search_deterministic(SolucionArray * solucion); /* Aplica relocate, swap y bin emptying */
int try_swap_items(SolucionArray * solucion, int item1, int item2);
int try_relocate_item(SolucionArray * solucion, int item_id);
int try_empty_bin(SolucionArray * solucion, int bin_target);
void compactar_bins(SolucionArray * solucion);             /* Elimina bins vacíos */
int calcular_bins_usados(SolucionArray * solucion);
void liberar_solucion_array(SolucionArray * solucion);

/* Multi-start para exploración del espacio de soluciones */
void multi_start_deterministic(Instancia * instancia);     /* 7 variantes secuenciales */
void multi_start_parallel(Instancia * instancia);          /* 7 variantes paralelas (OpenMP) */
void multi_start_parallel_optimized(Instancia * instancia);/* Con early termination */
void multi_start_parallel_optimizado_final(Instancia * instancia);
SolucionArray * copiar_solucion(SolucionArray * original);

/* Cálculo de cotas inferiores */
int calcular_lower_bound(Instancia * instancia);           /* L0, L1, L2 bounds */

/* Pool de memoria para optimización */
MemoryPool * crear_memory_pool(int max_items, int max_bins);
void liberar_memory_pool(MemoryPool * pool);
SolucionArray * best_fit_with_ordering_pooled(Instancia * instancia, TipoOrdenamiento tipo, MemoryPool * pool);
SolucionArray * bin_packing_pooled(Instancia * instancia, TipoOrdenamiento orden, CriterioSeleccion criterio, MemoryPool * pool);
void multi_start_parallel_con_pool(Instancia * instancia);

/* Solver principal - selecciona estrategia según tamaño de instancia */
void solver_adaptativo(Instancia * instancia);             /* Umbral 400 items */
SolucionArray * solver_adaptativo_array(Instancia * instancia);  /* Retorna solución completa */

#endif

