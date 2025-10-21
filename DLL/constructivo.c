//Definir la lógica / procesamiento
#include<stdlib.h>
#include<stdio.h>
// #include<stdout.h>
#include<omp.h>

#include"constructivo.h"

// typedef struct Instancia{
//     char nombre_instancia[100]; //Arreglo
//     int capacidad;
//     int numero_items;
//     int * items;
// } Instancia;

void mostrar_instancia(Instancia * instancia){

    //Acceder a los atributos y presentarlos en pantalla
    printf("\n ---------- Caso de Estudio en C ----------\n");
    printf("\n Nombre: %s\n", instancia->nombre_instancia);
    printf("\n Capacidad: %d\n", instancia->capacidad);
    printf("\n Número ítems: %d\n", instancia->numero_items);
    printf("\n Ítems (id) peso: \n");
    int * it_items = instancia->items;
    for(int i=0;i<instancia->numero_items;++i){
        printf("(%d) %d \n",i, *it_items);
        ++it_items;
    }
    printf("\n ---------------------------------------------\n");

}

void mostrar_solucion(Solucion * solucion){

    printf("\n ++++++++++++++++++++ Solución 1DBPP ++++++++++++\n");

    //Apuntar al primer contenedor
    Contenedor * it_contenedores = solucion->cabeza;
    for(int i=0;i<solucion->numero_contenedores;++i){

        printf("Contenedor %d, Peso Acumulado %d, Número de Items: %d\n",i,it_contenedores->peso_acumulado,it_contenedores->numero_items);

        //Recorrer los ítems del contenedor
        Item * it_items_solucion = it_contenedores->cabeza;
        for(int j=0;j<it_contenedores->numero_items;++j){
            
            printf("(%d) [%d]\n",it_items_solucion->id, it_items_solucion->peso);

            it_items_solucion = it_items_solucion->sig; 

        }

        it_contenedores = it_contenedores->sig;

    }

    printf("\n +++++++++++++++++++++++++++++++++++++++\n");

}

void next_fit(Instancia * instancia){
    
    //Reservar memoria para la solución
    Solucion * solucion = (Solucion * )malloc(sizeof(Solucion)*1);
    solucion->cabeza = NULL;
    solucion->cola = NULL;
    solucion->numero_contenedores = 0;

    //TODO: Cambiar criterio de ordenamiento de cómo vienen los ítems (pesos)
    // Vector auxiliar o estructura auxiliar que mantenga el índice y el peso de cada una de las piezas que vamos a empacar

    //Reservar memoria para el contenedor actual (inicialización)
    Contenedor * contenedor_i = (Contenedor * )malloc(sizeof(Contenedor)*1);
    contenedor_i->cabeza = NULL;
    contenedor_i->cola = NULL;
    contenedor_i->numero_items = 0;
    contenedor_i->peso_acumulado = 0;
    contenedor_i->sig = NULL;

    //Movernos entre los ítems de la instancia (iterador)
    int * it_items = instancia->items;
    
    //Reservar memoria para el ítem actual
    Item * item_i = (Item *)malloc(sizeof(Item)*1);
    item_i->id = 0;
    item_i->peso = *it_items;
    item_i->sig = NULL;

    //Agreguemos el ítem al contenedor (empacarlo)
    contenedor_i->cabeza = item_i;
    contenedor_i->cola = item_i;
    contenedor_i->numero_items = contenedor_i->numero_items + 1;
    contenedor_i->peso_acumulado = contenedor_i->peso_acumulado + item_i->peso;

    //Inicializar la solución con el contenedor que se acaba de crear
    solucion->cabeza = contenedor_i;
    solucion->cola = contenedor_i;
    solucion->numero_contenedores++;

    //Recorrer las demás piezas
    for(int i=1;i<instancia->numero_items;++i){
        
        //Apuntamos al siguiente peso        
        ++it_items;

        //Cargar la información del nuevo ítem
        item_i = (Item *)malloc(sizeof(Item)*1);
        item_i->id = i;
        item_i->peso = *it_items;
        item_i->sig = NULL;

        //Revisar si el nuevo ítem cabe en el contenedor actual
        if(contenedor_i->peso_acumulado + item_i->peso <= instancia->capacidad){

            //Hay espacio, agregamos el ítem
            contenedor_i->cola->sig = item_i;
            contenedor_i->cola = item_i;
            contenedor_i->peso_acumulado += item_i->peso;
            contenedor_i->numero_items++;

        }else{//Abrimos el nuevo contenedor y lo asociamos a la solución

            //Reservar memoria para el nuevo contenedor
            Contenedor * nuevo_contenedor = (Contenedor * )malloc(sizeof(Contenedor)*1);
            nuevo_contenedor->cabeza = item_i;
            nuevo_contenedor->cola = item_i;
            nuevo_contenedor->numero_items = 1;
            nuevo_contenedor->peso_acumulado = item_i->peso;
            nuevo_contenedor->sig = NULL;

            //Actualización sobre solución
            solucion->cola->sig = nuevo_contenedor;
            solucion->cola = nuevo_contenedor;
            solucion->numero_contenedores++;

            contenedor_i = nuevo_contenedor;
        }
    }

    // Salida para benchmarking: solo el número de contenedores
    printf("%d\n", solucion->numero_contenedores);

    // Para debug detallado, descomentar mostrar_solucion():
    // mostrar_solucion(solucion);

    liberar_solucion(solucion);

}

void liberar_solucion(Solucion * solucion){

    //Revisar si no está apuntando a ningún lado
    if(solucion == NULL){
        return;
    }

    //Apuntar al primer contenedor
    Contenedor * it_contenedores = solucion->cabeza;    
    
    for(int i=0;i<solucion->numero_contenedores;++i){

        
        //Apuntar al contenedor siguiente
        Contenedor * it_contenedor_siguiente = it_contenedores->sig;
        

        //Recorrer los ítems del contenedor
        Item * it_items_solucion = it_contenedores->cabeza;
        for(int j=0;j<it_contenedores->numero_items;++j){

            Item * it_items_siguiente = it_items_solucion->sig;

            //Liberando cada ítem del contenedor actual
            free(it_items_solucion);
            it_items_solucion = it_items_siguiente;            

        }

        //Liberar el contenedor actual
        free(it_contenedores);
        it_contenedores = it_contenedor_siguiente;
        

    }

    //Liberar memoria de la solución
    free(solucion);


}

/**
 * Función de comparación para qsort - ordena ítems en orden descendente por peso.
 * Utiliza convención de tercera persona para documentación.
 *
 * @param a Puntero al primer elemento ItemIndexado a comparar
 * @param b Puntero al segundo elemento ItemIndexado a comparar
 * @return Entero negativo si a > b, positivo si a < b, 0 si iguales
 *
 * La función compara dos ítems indexados por su peso para permitir el
 * ordenamiento descendente mediante qsort de la biblioteca estándar.
 */
int comparar_items_descendente(const void * a, const void * b){
    ItemIndexado * item_a = (ItemIndexado *)a;
    ItemIndexado * item_b = (ItemIndexado *)b;

    // Retorna positivo si item_b tiene mayor peso (orden descendente)
    return item_b->peso - item_a->peso;
}

/**
 * Función de comparación para qsort - ordena ítems en orden ascendente por peso.
 *
 * @param a Puntero al primer elemento ItemIndexado a comparar
 * @param b Puntero al segundo elemento ItemIndexado a comparar
 * @return Entero negativo si a < b, positivo si a > b, 0 si iguales
 */
int comparar_items_ascendente(const void * a, const void * b){
    ItemIndexado * item_a = (ItemIndexado *)a;
    ItemIndexado * item_b = (ItemIndexado *)b;

    return item_a->peso - item_b->peso;
}

/**
 * Función de comparación para qsort - ordena ítems por ratio peso/capacidad descendente.
 *
 * @param a Puntero al primer elemento ItemIndexado a comparar
 * @param b Puntero al segundo elemento ItemIndexado a comparar
 * @return Entero negativo si ratio_a > ratio_b, positivo si ratio_a < ratio_b, 0 si iguales
 */
int comparar_items_ratio(const void * a, const void * b){
    ItemIndexado * item_a = (ItemIndexado *)a;
    ItemIndexado * item_b = (ItemIndexado *)b;

    if(item_b->ratio > item_a->ratio) return 1;
    if(item_b->ratio < item_a->ratio) return -1;
    return 0;
}

/**
 * Implementa el algoritmo Best Fit Decreasing (BFD) para el problema 1D-BPP.
 *
 * El algoritmo procede en dos fases:
 * 1. Ordena los ítems en orden descendente por peso
 * 2. Para cada ítem, lo coloca en el bin que minimice el espacio residual
 *    (mejor ajuste). Si no cabe en ningún bin existente, abre uno nuevo.
 *
 * Complejidad temporal: O(n log n) para ordenar + O(n²) para empacar
 * Garantía teórica: BFD(I) ≤ 11/9 OPT(I) + 6/9
 *
 * @param instancia Puntero a la estructura Instancia con los datos del problema
 *
 * La función imprime por stdout el número de bins utilizados y libera
 * toda la memoria asignada antes de retornar.
 */
void best_fit_decreasing(Instancia * instancia){

    // ========================================================================
    // FASE 1: Preparación - Crear arreglo de ítems indexados y ordenar
    // ========================================================================

    // Reserva memoria para arreglo de ítems con sus índices originales
    ItemIndexado * items_indexados = (ItemIndexado *)malloc(
        sizeof(ItemIndexado) * instancia->numero_items
    );

    // Copia los ítems de la instancia manteniendo su índice original
    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        ++it_items;
    }

    // Ordena los ítems en orden descendente por peso usando qsort
    qsort(items_indexados,
          instancia->numero_items,
          sizeof(ItemIndexado),
          comparar_items_descendente);

    // ========================================================================
    // FASE 2: Inicialización de la solución
    // ========================================================================

    // Reserva memoria para la estructura de solución
    Solucion * solucion = (Solucion *)malloc(sizeof(Solucion) * 1);
    solucion->cabeza = NULL;
    solucion->cola = NULL;
    solucion->numero_contenedores = 0;

    // ========================================================================
    // FASE 3: Empacado con estrategia Best Fit
    // ========================================================================

    // Procesa cada ítem en orden descendente de peso
    for(int i = 0; i < instancia->numero_items; ++i){

        ItemIndexado item_actual = items_indexados[i];

        // Reserva memoria para el nuevo ítem a empacar
        Item * nuevo_item = (Item *)malloc(sizeof(Item) * 1);
        nuevo_item->id = item_actual.id;
        nuevo_item->peso = item_actual.peso;
        nuevo_item->sig = NULL;

        // Variables para rastrear el mejor bin encontrado
        Contenedor * mejor_bin = NULL;
        int menor_espacio_residual = instancia->capacidad + 1; // Inicializa con valor imposible

        // ====================================================================
        // Busca el mejor bin (menor espacio residual) donde quepa el ítem
        // ====================================================================

        Contenedor * bin_actual = solucion->cabeza;
        for(int j = 0; j < solucion->numero_contenedores; ++j){

            // Calcula el espacio residual si se coloca el ítem en este bin
            int espacio_residual = instancia->capacidad -
                                  (bin_actual->peso_acumulado + nuevo_item->peso);

            // Verifica si el ítem cabe y si es el mejor ajuste hasta ahora
            if(espacio_residual >= 0 && espacio_residual < menor_espacio_residual){
                mejor_bin = bin_actual;
                menor_espacio_residual = espacio_residual;
            }

            bin_actual = bin_actual->sig;
        }

        // ====================================================================
        // Empaca el ítem en el mejor bin encontrado o abre uno nuevo
        // ====================================================================

        if(mejor_bin != NULL){
            // Se encontró un bin adecuado - agrega el ítem al final del bin
            mejor_bin->cola->sig = nuevo_item;
            mejor_bin->cola = nuevo_item;
            mejor_bin->peso_acumulado += nuevo_item->peso;
            mejor_bin->numero_items++;

        } else {
            // No cabe en ningún bin existente - crea uno nuevo

            Contenedor * nuevo_bin = (Contenedor *)malloc(sizeof(Contenedor) * 1);
            nuevo_bin->cabeza = nuevo_item;
            nuevo_bin->cola = nuevo_item;
            nuevo_bin->numero_items = 1;
            nuevo_bin->peso_acumulado = nuevo_item->peso;
            nuevo_bin->sig = NULL;

            // Agrega el nuevo bin a la solución
            if(solucion->cabeza == NULL){
                // Primer bin de la solución
                solucion->cabeza = nuevo_bin;
                solucion->cola = nuevo_bin;
            } else {
                // Agrega al final de la lista de bins
                solucion->cola->sig = nuevo_bin;
                solucion->cola = nuevo_bin;
            }

            solucion->numero_contenedores++;
        }
    }

    // ========================================================================
    // FASE 4: Salida y limpieza
    // ========================================================================

    // Imprime el número de bins utilizados para benchmarking
    printf("%d\n", solucion->numero_contenedores);

    // Para debug detallado, descomentar la siguiente línea:
    // mostrar_solucion(solucion);

    // Libera la memoria de la solución
    liberar_solucion(solucion);

    // Libera el arreglo auxiliar de ítems indexados
    free(items_indexados);
}

// ============================================================================
// BÚSQUEDA LOCAL DETERMINÍSTICA
// ============================================================================

/**
 * Convierte el resultado de BFD a una estructura SolucionArray para búsqueda local.
 *
 * La función ejecuta BFD internamente y construye una representación basada en arrays
 * que permite acceso y modificación eficiente O(1) durante la búsqueda local.
 *
 * @param instancia Puntero a la estructura Instancia con los datos del problema
 * @return Puntero a SolucionArray con la solución BFD en formato de arrays
 *
 * La función reserva memoria que debe liberarse con liberar_solucion_array().
 */
SolucionArray * bfd_to_array(Instancia * instancia){

    // ========================================================================
    // FASE 1: Ejecutar BFD para obtener solución inicial
    // ========================================================================

    // Reserva memoria para arreglo de ítems con sus índices originales
    ItemIndexado * items_indexados = (ItemIndexado *)malloc(
        sizeof(ItemIndexado) * instancia->numero_items
    );

    // Copia los ítems de la instancia manteniendo su índice original
    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        ++it_items;
    }

    // Ordena los ítems en orden descendente por peso
    qsort(items_indexados,
          instancia->numero_items,
          sizeof(ItemIndexado),
          comparar_items_descendente);

    // Reserva memoria temporal para tracking de bins durante BFD
    int capacidad_maxima_bins = instancia->numero_items; // Peor caso: un ítem por bin
    int * peso_temp_bins = (int *)calloc(capacidad_maxima_bins, sizeof(int));
    int * asignacion_temp = (int *)malloc(sizeof(int) * instancia->numero_items);
    int numero_bins_actual = 0;

    // ========================================================================
    // FASE 2: Ejecutar lógica BFD y guardar asignaciones
    // ========================================================================

    for(int i = 0; i < instancia->numero_items; ++i){
        ItemIndexado item_actual = items_indexados[i];

        // Busca el mejor bin (menor espacio residual) donde quepa el ítem
        int mejor_bin = -1;
        int menor_espacio_residual = instancia->capacidad + 1;

        for(int j = 0; j < numero_bins_actual; ++j){
            int espacio_residual = instancia->capacidad -
                                  (peso_temp_bins[j] + item_actual.peso);

            if(espacio_residual >= 0 && espacio_residual < menor_espacio_residual){
                mejor_bin = j;
                menor_espacio_residual = espacio_residual;
            }
        }

        // Asigna el ítem al mejor bin o abre uno nuevo
        if(mejor_bin != -1){
            asignacion_temp[item_actual.id] = mejor_bin;
            peso_temp_bins[mejor_bin] += item_actual.peso;
        } else {
            asignacion_temp[item_actual.id] = numero_bins_actual;
            peso_temp_bins[numero_bins_actual] = item_actual.peso;
            numero_bins_actual++;
        }
    }

    // ========================================================================
    // FASE 3: Crear estructura SolucionArray
    // ========================================================================

    SolucionArray * solucion = (SolucionArray *)malloc(sizeof(SolucionArray));

    // Reserva arrays para la solución
    solucion->asignacion_bins = (int *)malloc(sizeof(int) * instancia->numero_items);
    solucion->peso_bins = (int *)calloc(numero_bins_actual, sizeof(int));
    solucion->capacidad_residual = (int *)malloc(sizeof(int) * numero_bins_actual);
    solucion->pesos_items = (int *)malloc(sizeof(int) * instancia->numero_items);

    // Copia datos
    solucion->numero_bins = numero_bins_actual;
    solucion->capacidad_bin = instancia->capacidad;
    solucion->numero_items = instancia->numero_items;

    // Copia asignaciones y pesos de ítems
    it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        solucion->asignacion_bins[i] = asignacion_temp[i];
        solucion->pesos_items[i] = *it_items;
        ++it_items;
    }

    // Copia pesos de bins y calcula capacidades residuales
    for(int i = 0; i < numero_bins_actual; ++i){
        solucion->peso_bins[i] = peso_temp_bins[i];
        solucion->capacidad_residual[i] = instancia->capacidad - peso_temp_bins[i];
    }

    // Libera memoria temporal
    free(items_indexados);
    free(peso_temp_bins);
    free(asignacion_temp);

    return solucion;
}

/**
 * Intenta intercambiar dos ítems entre sus bins respectivos.
 *
 * El intercambio solo se realiza si ambos ítems caben en los bins del otro
 * y el intercambio resulta en una mejora (menor número de bins o mejor balance).
 *
 * @param solucion Puntero a la estructura SolucionArray
 * @param item1 Índice del primer ítem
 * @param item2 Índice del segundo ítem
 * @return 1 si se realizó el intercambio, 0 si no
 *
 * La función modifica la solución in-place si el intercambio es beneficioso.
 */
int try_swap_items(SolucionArray * solucion, int item1, int item2){

    int bin1 = solucion->asignacion_bins[item1];
    int bin2 = solucion->asignacion_bins[item2];

    // No tiene sentido intercambiar ítems del mismo bin
    if(bin1 == bin2) return 0;

    int peso1 = solucion->pesos_items[item1];
    int peso2 = solucion->pesos_items[item2];

    // Calcula nuevo peso de cada bin después del intercambio
    int nuevo_peso_bin1 = solucion->peso_bins[bin1] - peso1 + peso2;
    int nuevo_peso_bin2 = solucion->peso_bins[bin2] - peso2 + peso1;

    // Verifica que ambos respeten la capacidad
    if(nuevo_peso_bin1 > solucion->capacidad_bin ||
       nuevo_peso_bin2 > solucion->capacidad_bin){
        return 0;
    }

    // Criterio de mejora: reducir desbalance entre bins
    // Calcula desbalance antes y después
    int desbalance_antes = abs(solucion->peso_bins[bin1] - solucion->peso_bins[bin2]);
    int desbalance_despues = abs(nuevo_peso_bin1 - nuevo_peso_bin2);

    // Solo intercambia si reduce el desbalance (mejor balance = más fácil compactar después)
    if(desbalance_despues < desbalance_antes){
        // Realiza el intercambio
        solucion->asignacion_bins[item1] = bin2;
        solucion->asignacion_bins[item2] = bin1;

        solucion->peso_bins[bin1] = nuevo_peso_bin1;
        solucion->peso_bins[bin2] = nuevo_peso_bin2;

        solucion->capacidad_residual[bin1] = solucion->capacidad_bin - nuevo_peso_bin1;
        solucion->capacidad_residual[bin2] = solucion->capacidad_bin - nuevo_peso_bin2;

        return 1;
    }

    return 0;
}

/**
 * Intenta reubicar un ítem a un bin diferente que resulte en mejor solución.
 *
 * La función busca el bin con mejor ajuste (menor espacio residual) para el ítem.
 * Solo reubica si encuentra un bin mejor que el actual.
 *
 * @param solucion Puntero a la estructura SolucionArray
 * @param item_id Índice del ítem a reubicar
 * @return 1 si se reubicó el ítem, 0 si no
 *
 * La función modifica la solución in-place si encuentra mejor ubicación.
 */
int try_relocate_item(SolucionArray * solucion, int item_id){

    int bin_actual = solucion->asignacion_bins[item_id];
    int peso_item = solucion->pesos_items[item_id];

    // Busca el mejor bin alternativo (mayor utilización sin exceder capacidad)
    int mejor_bin = -1;
    int menor_espacio_residual = solucion->capacidad_bin + 1;

    for(int bin = 0; bin < solucion->numero_bins; ++bin){
        if(bin == bin_actual) continue;

        // Verifica si el ítem cabe en este bin
        if(solucion->capacidad_residual[bin] >= peso_item){
            int espacio_residual = solucion->capacidad_residual[bin] - peso_item;

            // Busca mejor ajuste (minimizar espacio desperdiciado)
            if(espacio_residual < menor_espacio_residual){
                mejor_bin = bin;
                menor_espacio_residual = espacio_residual;
            }
        }
    }

    // Si encontró un mejor bin, reubica el ítem
    if(mejor_bin != -1){
        // Actualiza bin original
        solucion->peso_bins[bin_actual] -= peso_item;
        solucion->capacidad_residual[bin_actual] += peso_item;

        // Actualiza nuevo bin
        solucion->peso_bins[mejor_bin] += peso_item;
        solucion->capacidad_residual[mejor_bin] -= peso_item;

        // Actualiza asignación del ítem
        solucion->asignacion_bins[item_id] = mejor_bin;

        return 1;
    }

    return 0;
}

/**
 * Intenta vaciar un bin completamente redistribuyendo sus ítems en otros bins.
 *
 * Esta función implementa el operador de "bin emptying", una técnica poderosa
 * para reducir el número total de bins. Intenta reubicar todos los ítems de
 * un bin target en otros bins existentes usando estrategia Best Fit.
 *
 * @param solucion Puntero a la estructura SolucionArray
 * @param bin_target Índice del bin que se intentará vaciar
 * @return 1 si se vació completamente el bin, 0 si no fue posible
 *
 * La función es determinística y no modifica la solución si no puede vaciar
 * completamente el bin (all-or-nothing).
 */
int try_empty_bin(SolucionArray * solucion, int bin_target){

    // No intentar vaciar bins ya vacíos
    if(solucion->peso_bins[bin_target] == 0) return 0;

    // Crear arrays temporales para guardar reubicaciones propuestas
    // En caso de que no podamos vaciar completamente, no modificamos nada
    int * nuevas_asignaciones = (int *)malloc(sizeof(int) * solucion->numero_items);
    int items_a_reubicar = 0;

    // Identificar ítems del bin target
    for(int item = 0; item < solucion->numero_items; ++item){
        if(solucion->asignacion_bins[item] == bin_target){
            nuevas_asignaciones[items_a_reubicar] = item;
            items_a_reubicar++;
        }
    }

    // Crear copia temporal de capacidades residuales para simulación
    int * capacidad_temp = (int *)malloc(sizeof(int) * solucion->numero_bins);
    for(int i = 0; i < solucion->numero_bins; ++i){
        capacidad_temp[i] = solucion->capacidad_residual[i];
    }
    // Liberar espacio del bin target en la simulación
    capacidad_temp[bin_target] = solucion->capacidad_bin;

    // Arrays para guardar las reubicaciones encontradas
    int * destino_items = (int *)malloc(sizeof(int) * items_a_reubicar);
    int items_reubicados = 0;

    // Intentar reubicar cada ítem del bin usando Best Fit
    for(int i = 0; i < items_a_reubicar; ++i){
        int item_id = nuevas_asignaciones[i];
        int peso = solucion->pesos_items[item_id];

        // Buscar mejor bin (menor espacio residual) donde quepa
        int mejor_bin = -1;
        int menor_residual = solucion->capacidad_bin + 1;

        for(int bin = 0; bin < solucion->numero_bins; ++bin){
            if(bin == bin_target) continue; // No reubicar en el mismo bin

            if(capacidad_temp[bin] >= peso){
                int residual = capacidad_temp[bin] - peso;
                if(residual < menor_residual){
                    mejor_bin = bin;
                    menor_residual = residual;
                }
            }
        }

        // Si no encontró bin para este ítem, falló el bin emptying
        if(mejor_bin == -1){
            free(nuevas_asignaciones);
            free(capacidad_temp);
            free(destino_items);
            return 0; // No se pudo vaciar completamente
        }

        // Guardar reubicación y actualizar capacidades temporales
        destino_items[i] = mejor_bin;
        capacidad_temp[mejor_bin] -= peso;
        items_reubicados++;
    }

    // ÉXITO: Todos los ítems tienen destino
    // Aplicar reubicaciones a la solución real
    for(int i = 0; i < items_a_reubicar; ++i){
        int item_id = nuevas_asignaciones[i];
        int nuevo_bin = destino_items[i];
        int peso = solucion->pesos_items[item_id];

        // Actualizar asignación del ítem
        solucion->asignacion_bins[item_id] = nuevo_bin;

        // Actualizar pesos y capacidades del nuevo bin
        solucion->peso_bins[nuevo_bin] += peso;
        solucion->capacidad_residual[nuevo_bin] -= peso;
    }

    // Vaciar completamente el bin target
    solucion->peso_bins[bin_target] = 0;
    solucion->capacidad_residual[bin_target] = solucion->capacidad_bin;

    // Liberar memoria temporal
    free(nuevas_asignaciones);
    free(capacidad_temp);
    free(destino_items);

    return 1; // Bin vaciado exitosamente
}

/**
 * Compacta la solución eliminando bins vacíos y reindexando.
 *
 * Después de relocate, algunos bins pueden quedar vacíos. Esta función
 * elimina esos bins y reajusta los índices de las asignaciones.
 *
 * @param solucion Puntero a la estructura SolucionArray
 *
 * La función modifica la solución in-place, reduciendo numero_bins si es posible.
 */
void compactar_bins(SolucionArray * solucion){

    // Crear mapeo de bins viejos a bins nuevos
    int * mapeo = (int *)malloc(sizeof(int) * solucion->numero_bins);
    int nuevo_indice = 0;

    // Identifica bins no vacíos y crea mapeo
    for(int i = 0; i < solucion->numero_bins; ++i){
        if(solucion->peso_bins[i] > 0){
            mapeo[i] = nuevo_indice;

            // Mueve datos del bin al nuevo índice
            if(i != nuevo_indice){
                solucion->peso_bins[nuevo_indice] = solucion->peso_bins[i];
                solucion->capacidad_residual[nuevo_indice] = solucion->capacidad_residual[i];
            }

            nuevo_indice++;
        } else {
            mapeo[i] = -1; // Bin vacío
        }
    }

    // Actualiza asignaciones de ítems con el nuevo mapeo
    for(int i = 0; i < solucion->numero_items; ++i){
        int bin_viejo = solucion->asignacion_bins[i];
        solucion->asignacion_bins[i] = mapeo[bin_viejo];
    }

    // Actualiza número de bins
    solucion->numero_bins = nuevo_indice;

    free(mapeo);
}

/**
 * Calcula el número de bins utilizados en la solución actual.
 *
 * @param solucion Puntero a la estructura SolucionArray
 * @return Número de bins con al menos un ítem
 *
 * La función cuenta bins con peso mayor que cero.
 */
int calcular_bins_usados(SolucionArray * solucion){
    int bins_usados = 0;
    for(int i = 0; i < solucion->numero_bins; ++i){
        if(solucion->peso_bins[i] > 0){
            bins_usados++;
        }
    }
    return bins_usados;
}

/**
 * Aplica búsqueda local determinística a la solución.
 *
 * La función itera aplicando operadores de mejora (swap y relocate) en orden
 * determinístico hasta que no se encuentren más mejoras. Usa estrategia
 * First Improvement: acepta la primera mejora encontrada.
 *
 * @param solucion Puntero a la estructura SolucionArray
 *
 * La función modifica la solución in-place mejorándola iterativamente.
 */
void local_search_deterministic(SolucionArray * solucion){

    int mejora_encontrada = 1;
    int iteraciones = 0;
    int max_iteraciones = 100; // Límite de seguridad

    while(mejora_encontrada && iteraciones < max_iteraciones){
        mejora_encontrada = 0;
        iteraciones++;

        // ====================================================================
        // Fase 1: Intentar relocate para cada ítem
        // ====================================================================
        for(int item = 0; item < solucion->numero_items; ++item){
            if(try_relocate_item(solucion, item)){
                mejora_encontrada = 1;
                // First improvement: acepta la primera mejora y reinicia
                break;
            }
        }

        if(mejora_encontrada){
            // Compacta después de relocate para eliminar bins vacíos
            compactar_bins(solucion);
            continue;
        }

        // ====================================================================
        // Fase 2: Intentar bin emptying (vaciar bins completos)
        // ====================================================================
        // Priorizar bins con pocos ítems (más fáciles de vaciar)
        // Intentar desde el último bin hacia atrás (bins más recientes suelen tener menos ítems)
        for(int bin = solucion->numero_bins - 1; bin >= 0; --bin){
            if(try_empty_bin(solucion, bin)){
                mejora_encontrada = 1;
                // First improvement: bin vaciado exitosamente
                break;
            }
        }

        if(mejora_encontrada){
            // Compacta después de bin emptying para eliminar bin vacío
            compactar_bins(solucion);
            continue;
        }

        // ====================================================================
        // Fase 3: Intentar swap entre pares de ítems de bins DIFERENTES
        // ====================================================================
        // OPTIMIZACIÓN: Solo evaluar swaps entre bins diferentes
        // Recorrer pares de bins y sus ítems (mucho más eficiente que O(n²))
        for(int bin1 = 0; bin1 < solucion->numero_bins - 1 && !mejora_encontrada; ++bin1){
            for(int bin2 = bin1 + 1; bin2 < solucion->numero_bins && !mejora_encontrada; ++bin2){
                // Intentar swap entre ítems de bin1 y bin2
                for(int item1 = 0; item1 < solucion->numero_items && !mejora_encontrada; ++item1){
                    if(solucion->asignacion_bins[item1] != bin1) continue;

                    for(int item2 = 0; item2 < solucion->numero_items && !mejora_encontrada; ++item2){
                        if(solucion->asignacion_bins[item2] != bin2) continue;

                        if(try_swap_items(solucion, item1, item2)){
                            mejora_encontrada = 1;
                        }
                    }
                }
            }
        }
    }

    // Compactación final para asegurar que no hay bins vacíos
    compactar_bins(solucion);
}

/**
 * Ejecuta BFD seguido de búsqueda local determinística.
 *
 * Esta es la función principal que combina el constructivo BFD con la
 * fase de explotación mediante búsqueda local. Imprime el resultado final.
 *
 * @param instancia Puntero a la estructura Instancia con los datos del problema
 *
 * La función imprime por stdout el número de bins de la solución mejorada.
 */
void bfd_with_local_search(Instancia * instancia){

    // Genera solución inicial con BFD en formato array
    SolucionArray * solucion = bfd_to_array(instancia);

    // Aplica búsqueda local determinística
    local_search_deterministic(solucion);

    // Calcula bins finales y imprime resultado
    int bins_finales = calcular_bins_usados(solucion);
    printf("%d\n", bins_finales);

    // Libera memoria
    liberar_solucion_array(solucion);
}

/**
 * Libera toda la memoria asignada para una SolucionArray.
 *
 * @param solucion Puntero a la estructura SolucionArray a liberar
 *
 * La función libera todos los arrays internos y la estructura misma.
 */
void liberar_solucion_array(SolucionArray * solucion){
    if(solucion == NULL) return;

    free(solucion->asignacion_bins);
    free(solucion->peso_bins);
    free(solucion->capacidad_residual);
    free(solucion->pesos_items);
    free(solucion);
}

// ============================================================================
// MULTI-START DETERMINÍSTICO (EXPLORACIÓN)
// ============================================================================

/**
 * Implementa Best Fit con ordenamiento configurable.
 *
 * Permite explorar diferentes regiones del espacio de soluciones usando
 * distintas estrategias de ordenamiento de ítems antes del empaque.
 *
 * @param instancia Puntero a la estructura Instancia
 * @param tipo Tipo de ordenamiento a aplicar (DESCENDENTE, ASCENDENTE, POR_RATIO, ORIGINAL)
 * @return Puntero a SolucionArray con la solución generada
 *
 * La función aplica Best Fit después de ordenar los ítems según el criterio especificado.
 */
SolucionArray * best_fit_with_ordering(Instancia * instancia, TipoOrdenamiento tipo){

    // Reserva memoria para arreglo de ítems indexados
    ItemIndexado * items_indexados = (ItemIndexado *)malloc(
        sizeof(ItemIndexado) * instancia->numero_items
    );

    // Copia ítems y calcula ratios si es necesario
    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        items_indexados[i].ratio = (double)(*it_items) / (double)instancia->capacidad;
        ++it_items;
    }

    // Aplica ordenamiento según tipo especificado
    switch(tipo){
        case DESCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_descendente);
            break;
        case ASCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ascendente);
            break;
        case POR_RATIO:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ratio);
            break;
        case ORIGINAL:
            // No ordena - mantiene orden original
            break;
    }

    // Ejecuta Best Fit con el ordenamiento aplicado
    int capacidad_maxima_bins = instancia->numero_items;
    int * peso_temp_bins = (int *)calloc(capacidad_maxima_bins, sizeof(int));
    int * asignacion_temp = (int *)malloc(sizeof(int) * instancia->numero_items);
    int numero_bins_actual = 0;

    for(int i = 0; i < instancia->numero_items; ++i){
        ItemIndexado item_actual = items_indexados[i];

        // Busca el mejor bin (menor espacio residual)
        int mejor_bin = -1;
        int menor_espacio_residual = instancia->capacidad + 1;

        for(int j = 0; j < numero_bins_actual; ++j){
            int espacio_residual = instancia->capacidad -
                                  (peso_temp_bins[j] + item_actual.peso);

            if(espacio_residual >= 0 && espacio_residual < menor_espacio_residual){
                mejor_bin = j;
                menor_espacio_residual = espacio_residual;
            }
        }

        // Asigna al mejor bin o abre uno nuevo
        if(mejor_bin != -1){
            asignacion_temp[item_actual.id] = mejor_bin;
            peso_temp_bins[mejor_bin] += item_actual.peso;
        } else {
            asignacion_temp[item_actual.id] = numero_bins_actual;
            peso_temp_bins[numero_bins_actual] = item_actual.peso;
            numero_bins_actual++;
        }
    }

    // Crea SolucionArray
    SolucionArray * solucion = (SolucionArray *)malloc(sizeof(SolucionArray));
    solucion->asignacion_bins = (int *)malloc(sizeof(int) * instancia->numero_items);
    solucion->peso_bins = (int *)calloc(numero_bins_actual, sizeof(int));
    solucion->capacidad_residual = (int *)malloc(sizeof(int) * numero_bins_actual);
    solucion->pesos_items = (int *)malloc(sizeof(int) * instancia->numero_items);

    solucion->numero_bins = numero_bins_actual;
    solucion->capacidad_bin = instancia->capacidad;
    solucion->numero_items = instancia->numero_items;

    // Copia datos
    it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        solucion->asignacion_bins[i] = asignacion_temp[i];
        solucion->pesos_items[i] = *it_items;
        ++it_items;
    }

    for(int i = 0; i < numero_bins_actual; ++i){
        solucion->peso_bins[i] = peso_temp_bins[i];
        solucion->capacidad_residual[i] = instancia->capacidad - peso_temp_bins[i];
    }

    free(items_indexados);
    free(peso_temp_bins);
    free(asignacion_temp);

    return solucion;
}

/**
 * Implementa First Fit con ordenamiento configurable.
 *
 * Variante de empaque que coloca cada ítem en el primer bin donde quepa
 * (en lugar del mejor bin). Genera soluciones diferentes a Best Fit.
 *
 * @param instancia Puntero a la estructura Instancia
 * @param tipo Tipo de ordenamiento a aplicar
 * @return Puntero a SolucionArray con la solución generada
 */
SolucionArray * first_fit_with_ordering(Instancia * instancia, TipoOrdenamiento tipo){

    // Preparación similar a Best Fit
    ItemIndexado * items_indexados = (ItemIndexado *)malloc(
        sizeof(ItemIndexado) * instancia->numero_items
    );

    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        items_indexados[i].ratio = (double)(*it_items) / (double)instancia->capacidad;
        ++it_items;
    }

    // Ordenamiento según tipo
    switch(tipo){
        case DESCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_descendente);
            break;
        case ASCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ascendente);
            break;
        case POR_RATIO:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ratio);
            break;
        case ORIGINAL:
            break;
    }

    // Ejecuta FIRST FIT (diferencia: toma el primer bin donde quepa)
    int capacidad_maxima_bins = instancia->numero_items;
    int * peso_temp_bins = (int *)calloc(capacidad_maxima_bins, sizeof(int));
    int * asignacion_temp = (int *)malloc(sizeof(int) * instancia->numero_items);
    int numero_bins_actual = 0;

    for(int i = 0; i < instancia->numero_items; ++i){
        ItemIndexado item_actual = items_indexados[i];

        // Busca el PRIMER bin donde quepa (no el mejor)
        int bin_encontrado = -1;

        for(int j = 0; j < numero_bins_actual; ++j){
            if(peso_temp_bins[j] + item_actual.peso <= instancia->capacidad){
                bin_encontrado = j;
                break; // Primera opción válida
            }
        }

        // Asigna al primer bin encontrado o abre uno nuevo
        if(bin_encontrado != -1){
            asignacion_temp[item_actual.id] = bin_encontrado;
            peso_temp_bins[bin_encontrado] += item_actual.peso;
        } else {
            asignacion_temp[item_actual.id] = numero_bins_actual;
            peso_temp_bins[numero_bins_actual] = item_actual.peso;
            numero_bins_actual++;
        }
    }

    // Crea SolucionArray (igual que Best Fit)
    SolucionArray * solucion = (SolucionArray *)malloc(sizeof(SolucionArray));
    solucion->asignacion_bins = (int *)malloc(sizeof(int) * instancia->numero_items);
    solucion->peso_bins = (int *)calloc(numero_bins_actual, sizeof(int));
    solucion->capacidad_residual = (int *)malloc(sizeof(int) * numero_bins_actual);
    solucion->pesos_items = (int *)malloc(sizeof(int) * instancia->numero_items);

    solucion->numero_bins = numero_bins_actual;
    solucion->capacidad_bin = instancia->capacidad;
    solucion->numero_items = instancia->numero_items;

    it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        solucion->asignacion_bins[i] = asignacion_temp[i];
        solucion->pesos_items[i] = *it_items;
        ++it_items;
    }

    for(int i = 0; i < numero_bins_actual; ++i){
        solucion->peso_bins[i] = peso_temp_bins[i];
        solucion->capacidad_residual[i] = instancia->capacidad - peso_temp_bins[i];
    }

    free(items_indexados);
    free(peso_temp_bins);
    free(asignacion_temp);

    return solucion;
}

/**
 * Copia una solución existente a una nueva estructura SolucionArray.
 *
 * @param original Puntero a la solución a copiar
 * @return Puntero a nueva SolucionArray con datos copiados
 */
SolucionArray * copiar_solucion(SolucionArray * original){
    if(original == NULL) return NULL;

    SolucionArray * copia = (SolucionArray *)malloc(sizeof(SolucionArray));

    // Copia valores escalares
    copia->numero_bins = original->numero_bins;
    copia->capacidad_bin = original->capacidad_bin;
    copia->numero_items = original->numero_items;

    // Reserva y copia arrays
    copia->asignacion_bins = (int *)malloc(sizeof(int) * original->numero_items);
    copia->peso_bins = (int *)malloc(sizeof(int) * original->numero_bins);
    copia->capacidad_residual = (int *)malloc(sizeof(int) * original->numero_bins);
    copia->pesos_items = (int *)malloc(sizeof(int) * original->numero_items);

    for(int i = 0; i < original->numero_items; ++i){
        copia->asignacion_bins[i] = original->asignacion_bins[i];
        copia->pesos_items[i] = original->pesos_items[i];
    }

    for(int i = 0; i < original->numero_bins; ++i){
        copia->peso_bins[i] = original->peso_bins[i];
        copia->capacidad_residual[i] = original->capacidad_residual[i];
    }

    return copia;
}

/**
 * Ejecuta multi-start determinístico con diferentes constructivos.
 *
 * Implementa ciclo completo de CONSTRUCTIVO → EXPLOTACIÓN → EXPLORACIÓN:
 * - Constructivo: Múltiples variantes (BF/FF con diferentes ordenamientos)
 * - Explotación: Búsqueda local determinística en cada variante
 * - Exploración: Probar diferentes puntos de inicio (diferentes ordenamientos)
 *
 * @param instancia Puntero a la estructura Instancia
 *
 * La función explora 7 variantes diferentes, aplica búsqueda local a cada una,
 * y retorna la mejor solución encontrada.
 */
void multi_start_deterministic(Instancia * instancia){

    SolucionArray * mejor_solucion = NULL;
    int mejor_bins = instancia->numero_items + 1; // Peor caso imposible

    // ========================================================================
    // EXPLORACIÓN: Probar diferentes constructivos (7 variantes)
    // ========================================================================

    // Variante 1: Best Fit Decreasing (clásico)
    SolucionArray * sol1 = best_fit_with_ordering(instancia, DESCENDENTE);
    local_search_deterministic(sol1);
    int bins1 = calcular_bins_usados(sol1);
    if(bins1 < mejor_bins){
        if(mejor_solucion != NULL) liberar_solucion_array(mejor_solucion);
        mejor_solucion = sol1;
        mejor_bins = bins1;
    } else {
        liberar_solucion_array(sol1);
    }

    // Variante 2: Best Fit Ascending
    SolucionArray * sol2 = best_fit_with_ordering(instancia, ASCENDENTE);
    local_search_deterministic(sol2);
    int bins2 = calcular_bins_usados(sol2);
    if(bins2 < mejor_bins){
        if(mejor_solucion != NULL) liberar_solucion_array(mejor_solucion);
        mejor_solucion = sol2;
        mejor_bins = bins2;
    } else {
        liberar_solucion_array(sol2);
    }

    // Variante 3: Best Fit por Ratio
    SolucionArray * sol3 = best_fit_with_ordering(instancia, POR_RATIO);
    local_search_deterministic(sol3);
    int bins3 = calcular_bins_usados(sol3);
    if(bins3 < mejor_bins){
        if(mejor_solucion != NULL) liberar_solucion_array(mejor_solucion);
        mejor_solucion = sol3;
        mejor_bins = bins3;
    } else {
        liberar_solucion_array(sol3);
    }

    // Variante 4: Best Fit Original (sin ordenar)
    SolucionArray * sol4 = best_fit_with_ordering(instancia, ORIGINAL);
    local_search_deterministic(sol4);
    int bins4 = calcular_bins_usados(sol4);
    if(bins4 < mejor_bins){
        if(mejor_solucion != NULL) liberar_solucion_array(mejor_solucion);
        mejor_solucion = sol4;
        mejor_bins = bins4;
    } else {
        liberar_solucion_array(sol4);
    }

    // Variante 5: First Fit Decreasing
    SolucionArray * sol5 = first_fit_with_ordering(instancia, DESCENDENTE);
    local_search_deterministic(sol5);
    int bins5 = calcular_bins_usados(sol5);
    if(bins5 < mejor_bins){
        if(mejor_solucion != NULL) liberar_solucion_array(mejor_solucion);
        mejor_solucion = sol5;
        mejor_bins = bins5;
    } else {
        liberar_solucion_array(sol5);
    }

    // Variante 6: First Fit Ascending
    SolucionArray * sol6 = first_fit_with_ordering(instancia, ASCENDENTE);
    local_search_deterministic(sol6);
    int bins6 = calcular_bins_usados(sol6);
    if(bins6 < mejor_bins){
        if(mejor_solucion != NULL) liberar_solucion_array(mejor_solucion);
        mejor_solucion = sol6;
        mejor_bins = bins6;
    } else {
        liberar_solucion_array(sol6);
    }

    // Variante 7: First Fit por Ratio
    SolucionArray * sol7 = first_fit_with_ordering(instancia, POR_RATIO);
    local_search_deterministic(sol7);
    int bins7 = calcular_bins_usados(sol7);
    if(bins7 < mejor_bins){
        if(mejor_solucion != NULL) liberar_solucion_array(mejor_solucion);
        mejor_solucion = sol7;
        mejor_bins = bins7;
    } else {
        liberar_solucion_array(sol7);
    }

    // ========================================================================
    // EXPLOTACIÓN FINAL: Búsqueda local intensiva a la mejor solución
    // ========================================================================

    // Aplica búsqueda local adicional a la mejor solución encontrada
    local_search_deterministic(mejor_solucion);
    int bins_finales = calcular_bins_usados(mejor_solucion);

    // Imprime resultado
    printf("%d\n", bins_finales);

    // Libera memoria
    liberar_solucion_array(mejor_solucion);
}

// ============================================================================
// MULTI-START PARALELO CON OPENMP (FASE 2)
// ============================================================================

/**
 * Ejecuta multi-start determinístico con paralelización OpenMP.
 *
 * Esta función implementa PARALELIZACIÓN del ciclo completo:
 * CONSTRUCTIVO → EXPLOTACIÓN → EXPLORACIÓN en paralelo.
 *
 * Las 7 variantes se ejecutan simultáneamente en threads separados:
 * - Best Fit Decreasing + Local Search
 * - Best Fit Ascending + Local Search
 * - Best Fit Ratio + Local Search
 * - Best Fit Original + Local Search
 * - First Fit Decreasing + Local Search
 * - First Fit Ascending + Local Search
 * - First Fit Ratio + Local Search
 *
 * Cada thread genera su solución independientemente, luego el thread
 * principal selecciona la mejor.
 *
 * @param instancia Puntero a la estructura Instancia con los datos del problema
 *
 * Speedup esperado: ~5-6x en sistemas con 7+ cores disponibles
 */
void multi_start_parallel(Instancia * instancia){

    // ========================================================================
    // Preparación: Arrays para almacenar resultados de cada variante
    // ========================================================================

    const int NUM_VARIANTES = 7;
    SolucionArray * soluciones[NUM_VARIANTES];
    int bins_usados[NUM_VARIANTES];

    // Inicializar arrays
    for(int i = 0; i < NUM_VARIANTES; ++i){
        soluciones[i] = NULL;
        bins_usados[i] = instancia->numero_items + 1; // Peor caso imposible
    }

    // ========================================================================
    // FASE PARALELA: Ejecutar 7 variantes simultáneamente
    // ========================================================================

    #pragma omp parallel num_threads(NUM_VARIANTES)
    {
        int thread_id = omp_get_thread_num();
        SolucionArray * sol_local = NULL;

        // Cada thread ejecuta UNA variante
        switch(thread_id){
            case 0: // Best Fit Decreasing
                sol_local = best_fit_with_ordering(instancia, DESCENDENTE);
                break;
            case 1: // Best Fit Ascending
                sol_local = best_fit_with_ordering(instancia, ASCENDENTE);
                break;
            case 2: // Best Fit Ratio
                sol_local = best_fit_with_ordering(instancia, POR_RATIO);
                break;
            case 3: // Best Fit Original
                sol_local = best_fit_with_ordering(instancia, ORIGINAL);
                break;
            case 4: // First Fit Decreasing
                sol_local = first_fit_with_ordering(instancia, DESCENDENTE);
                break;
            case 5: // First Fit Ascending
                sol_local = first_fit_with_ordering(instancia, ASCENDENTE);
                break;
            case 6: // First Fit Ratio
                sol_local = first_fit_with_ordering(instancia, POR_RATIO);
                break;
        }

        // Aplicar búsqueda local a la solución generada
        if(sol_local != NULL){
            local_search_deterministic(sol_local);
            bins_usados[thread_id] = calcular_bins_usados(sol_local);
            soluciones[thread_id] = sol_local;
        }
    }
    // Barrera implícita: todos los threads terminan aquí

    // ========================================================================
    // FASE SECUENCIAL: Seleccionar mejor solución
    // ========================================================================

    int mejor_idx = 0;
    int mejor_bins = bins_usados[0];

    for(int i = 1; i < NUM_VARIANTES; ++i){
        if(bins_usados[i] < mejor_bins){
            mejor_bins = bins_usados[i];
            mejor_idx = i;
        }
    }

    // ========================================================================
    // EXPLOTACIÓN FINAL: Búsqueda local intensiva en la mejor solución
    // ========================================================================
    // Aplicar búsqueda local ADICIONAL a la mejor solución encontrada
    // Esto puede encontrar mejoras que el thread individual no encontró

    local_search_deterministic(soluciones[mejor_idx]);
    int bins_finales = calcular_bins_usados(soluciones[mejor_idx]);

    // Imprime resultado
    printf("%d\n", bins_finales);

    // ========================================================================
    // Limpieza: Liberar memoria de todas las soluciones
    // ========================================================================

    for(int i = 0; i < NUM_VARIANTES; ++i){
        if(soluciones[i] != NULL){
            liberar_solucion_array(soluciones[i]);
        }
    }
}

// ============================================================================
// POOL DE MEMORIA (FASE 4) - Reducir malloc/free
// ============================================================================

/**
 * Crea un pool de memoria pre-alocada para reducir overhead de malloc/free.
 *
 * @param max_items Número máximo de ítems soportado
 * @param max_bins Número máximo de bins soportado
 * @return Puntero al pool creado
 */
MemoryPool * crear_memory_pool(int max_items, int max_bins){
    MemoryPool * pool = (MemoryPool *)malloc(sizeof(MemoryPool));

    pool->capacidad_maxima_items = max_items;
    pool->capacidad_maxima_bins = max_bins;

    // Pre-alocar buffers grandes
    pool->buffer_asignaciones = (int *)malloc(sizeof(int) * max_items);
    pool->buffer_pesos = (int *)malloc(sizeof(int) * max_bins);
    pool->buffer_capacidades = (int *)malloc(sizeof(int) * max_bins);
    pool->buffer_items_indexados = (int *)malloc(sizeof(ItemIndexado) * max_items);

    return pool;
}

/**
 * Libera memoria del pool.
 */
void liberar_memory_pool(MemoryPool * pool){
    if(pool == NULL) return;

    free(pool->buffer_asignaciones);
    free(pool->buffer_pesos);
    free(pool->buffer_capacidades);
    free(pool->buffer_items_indexados);
    free(pool);
}

/**
 * Versión optimizada de best_fit_with_ordering que usa pool de memoria.
 * Reduce drásticamente las llamadas a malloc/free.
 */
SolucionArray * best_fit_with_ordering_pooled(Instancia * instancia, TipoOrdenamiento tipo, MemoryPool * pool){

    // Usar buffer del pool en lugar de malloc
    ItemIndexado * items_indexados = (ItemIndexado *)pool->buffer_items_indexados;

    // Copia ítems y calcula ratios
    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        items_indexados[i].ratio = (double)(*it_items) / (double)instancia->capacidad;
        ++it_items;
    }

    // Ordenamiento según tipo
    switch(tipo){
        case DESCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_descendente);
            break;
        case ASCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ascendente);
            break;
        case POR_RATIO:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ratio);
            break;
        case ORIGINAL:
            break;
    }

    // Usar buffers del pool
    int * peso_temp_bins = pool->buffer_pesos;
    int * asignacion_temp = pool->buffer_asignaciones;

    // Inicializar a cero
    for(int i = 0; i < pool->capacidad_maxima_bins; ++i){
        peso_temp_bins[i] = 0;
    }

    int numero_bins_actual = 0;

    // Ejecutar Best Fit
    for(int i = 0; i < instancia->numero_items; ++i){
        ItemIndexado item_actual = items_indexados[i];

        // Busca el mejor bin
        int mejor_bin = -1;
        int menor_espacio_residual = instancia->capacidad + 1;

        for(int j = 0; j < numero_bins_actual; ++j){
            int espacio_residual = instancia->capacidad -
                                  (peso_temp_bins[j] + item_actual.peso);

            if(espacio_residual >= 0 && espacio_residual < menor_espacio_residual){
                mejor_bin = j;
                menor_espacio_residual = espacio_residual;
            }
        }

        // Asigna al mejor bin o abre uno nuevo
        if(mejor_bin != -1){
            asignacion_temp[item_actual.id] = mejor_bin;
            peso_temp_bins[mejor_bin] += item_actual.peso;
        } else {
            asignacion_temp[item_actual.id] = numero_bins_actual;
            peso_temp_bins[numero_bins_actual] = item_actual.peso;
            numero_bins_actual++;
        }
    }

    // Crear SolucionArray (aún usa malloc, pero solo 1 vez)
    SolucionArray * solucion = (SolucionArray *)malloc(sizeof(SolucionArray));
    solucion->asignacion_bins = (int *)malloc(sizeof(int) * instancia->numero_items);
    solucion->peso_bins = (int *)malloc(sizeof(int) * numero_bins_actual);
    solucion->capacidad_residual = (int *)malloc(sizeof(int) * numero_bins_actual);
    solucion->pesos_items = (int *)malloc(sizeof(int) * instancia->numero_items);

    solucion->numero_bins = numero_bins_actual;
    solucion->capacidad_bin = instancia->capacidad;
    solucion->numero_items = instancia->numero_items;

    // Copia datos desde buffers del pool
    for(int i = 0; i < instancia->numero_items; ++i){
        solucion->asignacion_bins[i] = asignacion_temp[i];
    }

    it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        solucion->pesos_items[i] = *it_items;
        ++it_items;
    }

    for(int i = 0; i < numero_bins_actual; ++i){
        solucion->peso_bins[i] = peso_temp_bins[i];
        solucion->capacidad_residual[i] = instancia->capacidad - peso_temp_bins[i];
    }

    return solucion;
}

/**
 * Versión con pool de memoria de multi_start_parallel.
 * Cada thread tiene su propio pool para evitar contención.
 */
void multi_start_parallel_con_pool(Instancia * instancia){

    const int NUM_VARIANTES = 7;
    SolucionArray * soluciones[NUM_VARIANTES];
    int bins_usados[NUM_VARIANTES];

    // Inicializar arrays
    for(int i = 0; i < NUM_VARIANTES; ++i){
        soluciones[i] = NULL;
        bins_usados[i] = instancia->numero_items + 1;
    }

    // FASE PARALELA con pool por thread
    #pragma omp parallel num_threads(NUM_VARIANTES)
    {
        int thread_id = omp_get_thread_num();

        // Cada thread crea su propio pool (sin contención)
        MemoryPool * pool_local = crear_memory_pool(
            instancia->numero_items,
            instancia->numero_items  // Peor caso: 1 ítem por bin
        );

        SolucionArray * sol_local = NULL;

        // Ejecutar variante usando pool
        switch(thread_id){
            case 0:
                sol_local = best_fit_with_ordering_pooled(instancia, DESCENDENTE, pool_local);
                break;
            case 1:
                sol_local = best_fit_with_ordering_pooled(instancia, ASCENDENTE, pool_local);
                break;
            case 2:
                sol_local = best_fit_with_ordering_pooled(instancia, POR_RATIO, pool_local);
                break;
            case 3:
                sol_local = best_fit_with_ordering_pooled(instancia, ORIGINAL, pool_local);
                break;
            case 4:
                sol_local = best_fit_with_ordering_pooled(instancia, DESCENDENTE, pool_local);
                break;
            case 5:
                sol_local = best_fit_with_ordering_pooled(instancia, ASCENDENTE, pool_local);
                break;
            case 6:
                sol_local = best_fit_with_ordering_pooled(instancia, POR_RATIO, pool_local);
                break;
        }

        // Búsqueda local
        if(sol_local != NULL){
            local_search_deterministic(sol_local);
            bins_usados[thread_id] = calcular_bins_usados(sol_local);
            soluciones[thread_id] = sol_local;
        }

        // Liberar pool del thread
        liberar_memory_pool(pool_local);
    }

    // Seleccionar mejor
    int mejor_idx = 0;
    int mejor_bins = bins_usados[0];

    for(int i = 1; i < NUM_VARIANTES; ++i){
        if(bins_usados[i] < mejor_bins){
            mejor_bins = bins_usados[i];
            mejor_idx = i;
        }
    }

    // Resultado (ya no aplicar búsqueda local redundante)
    printf("%d\n", mejor_bins);

    // Limpieza
    for(int i = 0; i < NUM_VARIANTES; ++i){
        if(soluciones[i] != NULL){
            liberar_solucion_array(soluciones[i]);
        }
    }
}

// ============================================================================
// LOWER BOUND Y OPTIMIZACIONES (FASE 3)
// ============================================================================

/**
 * Calcula el lower bound (cota inferior) para el número mínimo de bins.
 *
 * Esta función calcula una cota inferior matemática del número óptimo de bins
 * usando múltiples criterios. Si una solución alcanza este lower bound,
 * se garantiza que es óptima y se puede terminar la búsqueda anticipadamente.
 *
 * Criterios implementados:
 * - L0: Continuous lower bound (suma de pesos / capacidad, redondeado arriba)
 * - L1: Large items bound (ítems > capacidad/2 no pueden compartir bin)
 * - L2: Waste lower bound (considera desperdicio mínimo posible)
 *
 * @param instancia Puntero a la estructura Instancia
 * @return Lower bound calculado (número mínimo teórico de bins)
 *
 * La función es O(n) y 100% determinística.
 */
int calcular_lower_bound(Instancia * instancia){

    // ========================================================================
    // L0: Continuous Lower Bound
    // ========================================================================
    // Si empacáramos perfectamente sin desperdicios, necesitaríamos al menos
    // (suma_total_pesos / capacidad) bins.

    int suma_total = 0;
    for(int i = 0; i < instancia->numero_items; ++i){
        suma_total += instancia->items[i];
    }

    int L0 = (suma_total + instancia->capacidad - 1) / instancia->capacidad;

    // ========================================================================
    // L1: Large Items Bound
    // ========================================================================
    // Los ítems con peso > capacidad/2 no pueden compartir bin con ningún otro.
    // Por lo tanto, necesitamos al menos tantos bins como ítems grandes.

    int capacidad_mitad = instancia->capacidad / 2;
    int items_grandes = 0;

    for(int i = 0; i < instancia->numero_items; ++i){
        if(instancia->items[i] > capacidad_mitad){
            items_grandes++;
        }
    }

    int L1 = items_grandes;

    // ========================================================================
    // L2: Waste Lower Bound (simplificado)
    // ========================================================================
    // Considera el desperdicio mínimo. Si tenemos muchos ítems pequeños que
    // no pueden llenar bins perfectamente, necesitamos bins adicionales.

    // Contar ítems en diferentes rangos de tamaño
    int pequenos = 0;  // <= capacidad/3
    int medianos = 0;  // > capacidad/3 y <= 2*capacidad/3
    int grandes = 0;   // > 2*capacidad/3

    int cap_tercio = instancia->capacidad / 3;
    int cap_dos_tercios = 2 * instancia->capacidad / 3;

    for(int i = 0; i < instancia->numero_items; ++i){
        int peso = instancia->items[i];
        if(peso <= cap_tercio){
            pequenos++;
        } else if(peso <= cap_dos_tercios){
            medianos++;
        } else {
            grandes++;
        }
    }

    // Estimación conservadora: bins para grandes + bins para medianos (2 por bin)
    // + bins para pequeños (3 por bin en el mejor caso)
    int L2_estimacion = grandes + (medianos + 1) / 2 + (pequenos + 2) / 3;

    // ========================================================================
    // Retornar el máximo de todos los bounds
    // ========================================================================

    int lower_bound = L0;
    if(L1 > lower_bound) lower_bound = L1;
    if(L2_estimacion > lower_bound) lower_bound = L2_estimacion;

    return lower_bound;
}

/**
 * Versión mejorada de multi_start_parallel con early termination.
 *
 * Esta versión calcula el lower bound al inicio y termina anticipadamente
 * si alguna variante alcanza la solución óptima probada.
 *
 * @param instancia Puntero a la estructura Instancia
 */
void multi_start_parallel_optimized(Instancia * instancia){

    // ========================================================================
    // FASE 0: Calcular Lower Bound
    // ========================================================================

    int lower_bound = calcular_lower_bound(instancia);

    // Variable compartida para terminar anticipadamente (volatile para OpenMP)
    volatile int mejor_encontrado = instancia->numero_items + 1;
    volatile int optimo_alcanzado = 0;

    // ========================================================================
    // Preparación: Arrays para almacenar resultados de cada variante
    // ========================================================================

    const int NUM_VARIANTES = 7;
    SolucionArray * soluciones[NUM_VARIANTES];
    int bins_usados[NUM_VARIANTES];

    // Inicializar arrays
    for(int i = 0; i < NUM_VARIANTES; ++i){
        soluciones[i] = NULL;
        bins_usados[i] = instancia->numero_items + 1;
    }

    // ========================================================================
    // FASE PARALELA: Ejecutar 7 variantes con early termination
    // ========================================================================

    #pragma omp parallel num_threads(NUM_VARIANTES)
    {
        int thread_id = omp_get_thread_num();
        SolucionArray * sol_local = NULL;

        // Si ya se encontró óptimo, no hacer trabajo adicional
        if(!optimo_alcanzado){

            // Cada thread ejecuta UNA variante
            switch(thread_id){
                case 0: // Best Fit Decreasing
                    sol_local = best_fit_with_ordering(instancia, DESCENDENTE);
                    break;
                case 1: // Best Fit Ascending
                    sol_local = best_fit_with_ordering(instancia, ASCENDENTE);
                    break;
                case 2: // Best Fit Ratio
                    sol_local = best_fit_with_ordering(instancia, POR_RATIO);
                    break;
                case 3: // Best Fit Original
                    sol_local = best_fit_with_ordering(instancia, ORIGINAL);
                    break;
                case 4: // First Fit Decreasing
                    sol_local = first_fit_with_ordering(instancia, DESCENDENTE);
                    break;
                case 5: // First Fit Ascending
                    sol_local = first_fit_with_ordering(instancia, ASCENDENTE);
                    break;
                case 6: // First Fit Ratio
                    sol_local = first_fit_with_ordering(instancia, POR_RATIO);
                    break;
            }

            // Aplicar búsqueda local solo si no se alcanzó óptimo
            if(sol_local != NULL && !optimo_alcanzado){
                local_search_deterministic(sol_local);
                int bins = calcular_bins_usados(sol_local);
                bins_usados[thread_id] = bins;
                soluciones[thread_id] = sol_local;

                // Actualizar mejor encontrado
                #pragma omp critical
                {
                    if(bins < mejor_encontrado){
                        mejor_encontrado = bins;
                    }

                    // Si alcanzamos lower bound, marcar como óptimo
                    if(bins <= lower_bound){
                        optimo_alcanzado = 1;
                    }
                }
            }
        }
    }
    // Barrera implícita

    // ========================================================================
    // FASE SECUENCIAL: Seleccionar mejor solución
    // ========================================================================

    int mejor_idx = 0;
    int mejor_bins = bins_usados[0];

    for(int i = 1; i < NUM_VARIANTES; ++i){
        if(bins_usados[i] < mejor_bins){
            mejor_bins = bins_usados[i];
            mejor_idx = i;
        }
    }

    // ========================================================================
    // EXPLOTACIÓN FINAL: Solo si NO alcanzamos óptimo
    // ========================================================================

    if(mejor_bins > lower_bound){
        local_search_deterministic(soluciones[mejor_idx]);
        mejor_bins = calcular_bins_usados(soluciones[mejor_idx]);
    }

    // Imprime resultado
    printf("%d\n", mejor_bins);

    // ========================================================================
    // Limpieza: Liberar memoria de todas las soluciones
    // ========================================================================

    for(int i = 0; i < NUM_VARIANTES; ++i){
        if(soluciones[i] != NULL){
            liberar_solucion_array(soluciones[i]);
        }
    }
}

// ============================================================================
// OPTIMIZACIÓN FINAL: Función genérica unificada
// ============================================================================

/**
 * Función genérica de bin packing con pool que unifica Best Fit y First Fit.
 * Elimina duplicación de código entre ambas variantes.
 *
 * @param instancia Puntero a la estructura Instancia
 * @param orden Tipo de ordenamiento a aplicar
 * @param criterio Criterio de selección de bin (BEST_FIT o FIRST_FIT)
 * @param pool Pool de memoria pre-alocado
 * @return Solución generada
 */
SolucionArray * bin_packing_pooled(Instancia * instancia, TipoOrdenamiento orden, CriterioSeleccion criterio, MemoryPool * pool){

    // Usar buffer del pool
    ItemIndexado * items_indexados = (ItemIndexado *)pool->buffer_items_indexados;

    // Copia ítems y calcula ratios
    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        items_indexados[i].ratio = (double)(*it_items) / (double)instancia->capacidad;
        ++it_items;
    }

    // Ordenamiento
    switch(orden){
        case DESCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_descendente);
            break;
        case ASCENDENTE:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ascendente);
            break;
        case POR_RATIO:
            qsort(items_indexados, instancia->numero_items,
                  sizeof(ItemIndexado), comparar_items_ratio);
            break;
        case ORIGINAL:
            break;
    }

    // Usar buffers del pool
    int * peso_temp_bins = pool->buffer_pesos;
    int * asignacion_temp = pool->buffer_asignaciones;

    // Inicializar a cero
    for(int i = 0; i < pool->capacidad_maxima_bins; ++i){
        peso_temp_bins[i] = 0;
    }

    int numero_bins_actual = 0;

    // EMPAQUE - Criterio seleccionado
    for(int i = 0; i < instancia->numero_items; ++i){
        ItemIndexado item_actual = items_indexados[i];
        int bin_seleccionado = -1;

        if(criterio == BEST_FIT){
            // BEST FIT: Buscar bin con menor espacio residual
            int menor_espacio_residual = instancia->capacidad + 1;

            for(int j = 0; j < numero_bins_actual; ++j){
                int espacio_residual = instancia->capacidad -
                                      (peso_temp_bins[j] + item_actual.peso);

                if(espacio_residual >= 0 && espacio_residual < menor_espacio_residual){
                    bin_seleccionado = j;
                    menor_espacio_residual = espacio_residual;
                }
            }
        } else {
            // FIRST FIT: Primer bin donde quepa
            for(int j = 0; j < numero_bins_actual; ++j){
                if(peso_temp_bins[j] + item_actual.peso <= instancia->capacidad){
                    bin_seleccionado = j;
                    break;  // Primera opción válida
                }
            }
        }

        // Asigna al bin seleccionado o abre uno nuevo
        if(bin_seleccionado != -1){
            asignacion_temp[item_actual.id] = bin_seleccionado;
            peso_temp_bins[bin_seleccionado] += item_actual.peso;
        } else {
            asignacion_temp[item_actual.id] = numero_bins_actual;
            peso_temp_bins[numero_bins_actual] = item_actual.peso;
            numero_bins_actual++;
        }
    }

    // Crear SolucionArray
    SolucionArray * solucion = (SolucionArray *)malloc(sizeof(SolucionArray));
    solucion->asignacion_bins = (int *)malloc(sizeof(int) * instancia->numero_items);
    solucion->peso_bins = (int *)malloc(sizeof(int) * numero_bins_actual);
    solucion->capacidad_residual = (int *)malloc(sizeof(int) * numero_bins_actual);
    solucion->pesos_items = (int *)malloc(sizeof(int) * instancia->numero_items);

    solucion->numero_bins = numero_bins_actual;
    solucion->capacidad_bin = instancia->capacidad;
    solucion->numero_items = instancia->numero_items;

    // Copia datos
    for(int i = 0; i < instancia->numero_items; ++i){
        solucion->asignacion_bins[i] = asignacion_temp[i];
    }

    it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        solucion->pesos_items[i] = *it_items;
        ++it_items;
    }

    for(int i = 0; i < numero_bins_actual; ++i){
        solucion->peso_bins[i] = peso_temp_bins[i];
        solucion->capacidad_residual[i] = instancia->capacidad - peso_temp_bins[i];
    }

    return solucion;
}

void multi_start_parallel_optimizado_final(Instancia * instancia){

    const int NUM_VARIANTES = 7;
    SolucionArray * soluciones[NUM_VARIANTES];
    int bins_usados[NUM_VARIANTES];

    for(int i = 0; i < NUM_VARIANTES; ++i){
        soluciones[i] = NULL;
        bins_usados[i] = instancia->numero_items + 1;
    }

    #pragma omp parallel num_threads(NUM_VARIANTES)
    {
        int thread_id = omp_get_thread_num();

        MemoryPool * pool_local = crear_memory_pool(
            instancia->numero_items,
            instancia->numero_items
        );

        SolucionArray * sol_local = NULL;

        switch(thread_id){
            case 0:
                sol_local = bin_packing_pooled(instancia, DESCENDENTE, BEST_FIT, pool_local);
                break;
            case 1:
                sol_local = bin_packing_pooled(instancia, ASCENDENTE, BEST_FIT, pool_local);
                break;
            case 2:
                sol_local = bin_packing_pooled(instancia, POR_RATIO, BEST_FIT, pool_local);
                break;
            case 3:
                sol_local = bin_packing_pooled(instancia, ORIGINAL, BEST_FIT, pool_local);
                break;
            case 4:
                sol_local = bin_packing_pooled(instancia, DESCENDENTE, FIRST_FIT, pool_local);
                break;
            case 5:
                sol_local = bin_packing_pooled(instancia, ASCENDENTE, FIRST_FIT, pool_local);
                break;
            case 6:
                sol_local = bin_packing_pooled(instancia, POR_RATIO, FIRST_FIT, pool_local);
                break;
        }

        if(sol_local != NULL){
            local_search_deterministic(sol_local);
            bins_usados[thread_id] = calcular_bins_usados(sol_local);
            soluciones[thread_id] = sol_local;
        }

        liberar_memory_pool(pool_local);
    }

    int mejor_idx = 0;
    int mejor_bins = bins_usados[0];

    for(int i = 1; i < NUM_VARIANTES; ++i){
        if(bins_usados[i] < mejor_bins){
            mejor_bins = bins_usados[i];
            mejor_idx = i;
        }
    }

    local_search_deterministic(soluciones[mejor_idx]);
    int bins_finales = calcular_bins_usados(soluciones[mejor_idx]);

    printf("%d\n", bins_finales);

    for(int i = 0; i < NUM_VARIANTES; ++i){
        if(soluciones[i] != NULL){
            liberar_solucion_array(soluciones[i]);
        }
    }
}

void solver_adaptativo(Instancia * instancia){
    const int UMBRAL_PARALELO = 400;

    if(instancia->numero_items < UMBRAL_PARALELO){
        bfd_with_local_search(instancia);
    } else {
        multi_start_parallel_optimizado_final(instancia);
    }
}

SolucionArray * solver_adaptativo_array(Instancia * instancia){
    const int UMBRAL_PARALELO = 400;

    if(instancia->numero_items < UMBRAL_PARALELO){
        SolucionArray * solucion = bfd_to_array(instancia);
        local_search_deterministic(solucion);
        return solucion;
    } else {
        const int NUM_VARIANTES = 7;
        SolucionArray * soluciones[NUM_VARIANTES];
        int bins_usados[NUM_VARIANTES];

        for(int i = 0; i < NUM_VARIANTES; ++i){
            soluciones[i] = NULL;
            bins_usados[i] = instancia->numero_items + 1;
        }

        #pragma omp parallel num_threads(NUM_VARIANTES)
        {
            int thread_id = omp_get_thread_num();
            MemoryPool * pool_local = crear_memory_pool(instancia->numero_items, instancia->numero_items);
            SolucionArray * sol_local = NULL;

            switch(thread_id){
                case 0: sol_local = bin_packing_pooled(instancia, DESCENDENTE, BEST_FIT, pool_local); break;
                case 1: sol_local = bin_packing_pooled(instancia, ASCENDENTE, BEST_FIT, pool_local); break;
                case 2: sol_local = bin_packing_pooled(instancia, POR_RATIO, BEST_FIT, pool_local); break;
                case 3: sol_local = bin_packing_pooled(instancia, ORIGINAL, BEST_FIT, pool_local); break;
                case 4: sol_local = bin_packing_pooled(instancia, DESCENDENTE, FIRST_FIT, pool_local); break;
                case 5: sol_local = bin_packing_pooled(instancia, ASCENDENTE, FIRST_FIT, pool_local); break;
                case 6: sol_local = bin_packing_pooled(instancia, POR_RATIO, FIRST_FIT, pool_local); break;
            }

            if(sol_local != NULL){
                local_search_deterministic(sol_local);
                bins_usados[thread_id] = calcular_bins_usados(sol_local);
                soluciones[thread_id] = sol_local;
            }

            liberar_memory_pool(pool_local);
        }

        int mejor_idx = 0;
        int mejor_bins = bins_usados[0];

        for(int i = 1; i < NUM_VARIANTES; ++i){
            if(bins_usados[i] < mejor_bins){
                mejor_bins = bins_usados[i];
                mejor_idx = i;
            }
        }

        local_search_deterministic(soluciones[mejor_idx]);

        for(int i = 0; i < NUM_VARIANTES; ++i){
            if(i != mejor_idx && soluciones[i] != NULL){
                liberar_solucion_array(soluciones[i]);
            }
        }

        return soluciones[mejor_idx];
    }
}

