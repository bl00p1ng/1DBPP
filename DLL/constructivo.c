/*
 * Solver 1D-BPP con múltiples estrategias heurísticas y búsqueda local.
 * Implementa constructivos (BFD, FFD), explotación (búsqueda local) y
 * exploración (multi-start paralelo con OpenMP).
 */

#include<stdlib.h>
#include<stdio.h>
#include<omp.h>
#include"constructivo.h"

void mostrar_instancia(Instancia * instancia){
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
    Contenedor * it_contenedores = solucion->cabeza;
    for(int i=0;i<solucion->numero_contenedores;++i){
        printf("Contenedor %d, Peso Acumulado %d, Número de Items: %d\n",
               i,it_contenedores->peso_acumulado,it_contenedores->numero_items);
        Item * it_items_solucion = it_contenedores->cabeza;
        for(int j=0;j<it_contenedores->numero_items;++j){
            printf("(%d) [%d]\n",it_items_solucion->id, it_items_solucion->peso);
            it_items_solucion = it_items_solucion->sig;
        }
        it_contenedores = it_contenedores->sig;
    }
    printf("\n +++++++++++++++++++++++++++++++++++++++\n");
}

/* Implementa heurística Next Fit.
 * Complejidad: O(n)
 * Ratio de aproximación: 2 * OPT
 * Coloca cada ítem en el bin actual si cabe, sino abre uno nuevo. */
void next_fit(Instancia * instancia){
    Solucion * solucion = (Solucion *)malloc(sizeof(Solucion));
    solucion->cabeza = NULL;
    solucion->cola = NULL;
    solucion->numero_contenedores = 0;

    Contenedor * contenedor_i = (Contenedor *)malloc(sizeof(Contenedor));
    contenedor_i->cabeza = NULL;
    contenedor_i->cola = NULL;
    contenedor_i->numero_items = 0;
    contenedor_i->peso_acumulado = 0;
    contenedor_i->sig = NULL;

    int * it_items = instancia->items;
    Item * item_i = (Item *)malloc(sizeof(Item));
    item_i->id = 0;
    item_i->peso = *it_items;
    item_i->sig = NULL;

    contenedor_i->cabeza = item_i;
    contenedor_i->cola = item_i;
    contenedor_i->numero_items++;
    contenedor_i->peso_acumulado += item_i->peso;

    solucion->cabeza = contenedor_i;
    solucion->cola = contenedor_i;
    solucion->numero_contenedores++;

    for(int i=1; i<instancia->numero_items; ++i){
        ++it_items;
        item_i = (Item *)malloc(sizeof(Item));
        item_i->id = i;
        item_i->peso = *it_items;
        item_i->sig = NULL;

        if(contenedor_i->peso_acumulado + item_i->peso <= instancia->capacidad){
            contenedor_i->cola->sig = item_i;
            contenedor_i->cola = item_i;
            contenedor_i->peso_acumulado += item_i->peso;
            contenedor_i->numero_items++;
        } else {
            Contenedor * nuevo_contenedor = (Contenedor *)malloc(sizeof(Contenedor));
            nuevo_contenedor->cabeza = item_i;
            nuevo_contenedor->cola = item_i;
            nuevo_contenedor->numero_items = 1;
            nuevo_contenedor->peso_acumulado = item_i->peso;
            nuevo_contenedor->sig = NULL;

            solucion->cola->sig = nuevo_contenedor;
            solucion->cola = nuevo_contenedor;
            solucion->numero_contenedores++;
            contenedor_i = nuevo_contenedor;
        }
    }

    printf("%d\n", solucion->numero_contenedores);
    liberar_solucion(solucion);
}

void liberar_solucion(Solucion * solucion){
    if(solucion == NULL) return;

    Contenedor * it_contenedores = solucion->cabeza;
    for(int i=0; i<solucion->numero_contenedores; ++i){
        Contenedor * it_contenedor_siguiente = it_contenedores->sig;
        Item * it_items_solucion = it_contenedores->cabeza;
        for(int j=0; j<it_contenedores->numero_items; ++j){
            Item * it_items_siguiente = it_items_solucion->sig;
            free(it_items_solucion);
            it_items_solucion = it_items_siguiente;
        }
        free(it_contenedores);
        it_contenedores = it_contenedor_siguiente;
    }
    free(solucion);
}

/* Comparadores para qsort */
int comparar_items_descendente(const void * a, const void * b){
    ItemIndexado * item_a = (ItemIndexado *)a;
    ItemIndexado * item_b = (ItemIndexado *)b;
    return item_b->peso - item_a->peso;
}

int comparar_items_ascendente(const void * a, const void * b){
    ItemIndexado * item_a = (ItemIndexado *)a;
    ItemIndexado * item_b = (ItemIndexado *)b;
    return item_a->peso - item_b->peso;
}

int comparar_items_ratio(const void * a, const void * b){
    ItemIndexado * item_a = (ItemIndexado *)a;
    ItemIndexado * item_b = (ItemIndexado *)b;
    if(item_b->ratio > item_a->ratio) return 1;
    if(item_b->ratio < item_a->ratio) return -1;
    return 0;
}

/* Implementa Best Fit Decreasing (BFD).
 * Complejidad: O(n log n) ordenar + O(n²) empacar
 * Ratio de aproximación: BFD(I) ≤ 11/9 OPT(I) + 6/9
 * Ordena ítems descendente y coloca cada uno en el bin con menor espacio residual. */
void best_fit_decreasing(Instancia * instancia){
    ItemIndexado * items_indexados = (ItemIndexado *)malloc(sizeof(ItemIndexado) * instancia->numero_items);
    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        ++it_items;
    }

    qsort(items_indexados, instancia->numero_items, sizeof(ItemIndexado), comparar_items_descendente);

    Solucion * solucion = (Solucion *)malloc(sizeof(Solucion));
    solucion->cabeza = NULL;
    solucion->cola = NULL;
    solucion->numero_contenedores = 0;

    for(int i = 0; i < instancia->numero_items; ++i){
        ItemIndexado item_actual = items_indexados[i];
        Item * nuevo_item = (Item *)malloc(sizeof(Item));
        nuevo_item->id = item_actual.id;
        nuevo_item->peso = item_actual.peso;
        nuevo_item->sig = NULL;

        Contenedor * mejor_bin = NULL;
        int menor_espacio_residual = instancia->capacidad + 1;

        Contenedor * bin_actual = solucion->cabeza;
        for(int j = 0; j < solucion->numero_contenedores; ++j){
            int espacio_residual = instancia->capacidad - (bin_actual->peso_acumulado + nuevo_item->peso);
            if(espacio_residual >= 0 && espacio_residual < menor_espacio_residual){
                mejor_bin = bin_actual;
                menor_espacio_residual = espacio_residual;
            }
            bin_actual = bin_actual->sig;
        }

        if(mejor_bin != NULL){
            mejor_bin->cola->sig = nuevo_item;
            mejor_bin->cola = nuevo_item;
            mejor_bin->peso_acumulado += nuevo_item->peso;
            mejor_bin->numero_items++;
        } else {
            Contenedor * nuevo_bin = (Contenedor *)malloc(sizeof(Contenedor));
            nuevo_bin->cabeza = nuevo_item;
            nuevo_bin->cola = nuevo_item;
            nuevo_bin->numero_items = 1;
            nuevo_bin->peso_acumulado = nuevo_item->peso;
            nuevo_bin->sig = NULL;

            if(solucion->cabeza == NULL){
                solucion->cabeza = nuevo_bin;
                solucion->cola = nuevo_bin;
            } else {
                solucion->cola->sig = nuevo_bin;
                solucion->cola = nuevo_bin;
            }
            solucion->numero_contenedores++;
        }
    }

    printf("%d\n", solucion->numero_contenedores);
    liberar_solucion(solucion);
    free(items_indexados);
}

/* Convierte solución BFD a representación basada en arrays.
 * Facilita búsqueda local con acceso O(1) en lugar de O(n) con listas enlazadas.
 * Retorna SolucionArray con asignación bins[item_id] = bin_id. */
SolucionArray * bfd_to_array(Instancia * instancia){
    ItemIndexado * items_indexados = (ItemIndexado *)malloc(sizeof(ItemIndexado) * instancia->numero_items);
    int * it_items = instancia->items;
    for(int i = 0; i < instancia->numero_items; ++i){
        items_indexados[i].id = i;
        items_indexados[i].peso = *it_items;
        ++it_items;
    }

    qsort(items_indexados, instancia->numero_items, sizeof(ItemIndexado), comparar_items_descendente);

    int capacidad_maxima_bins = instancia->numero_items;
    int * peso_temp_bins = (int *)calloc(capacidad_maxima_bins, sizeof(int));
    int * asignacion_temp = (int *)malloc(sizeof(int) * instancia->numero_items);
    int numero_bins_actual = 0;

    for(int i = 0; i < instancia->numero_items; ++i){
        ItemIndexado item_actual = items_indexados[i];
        int mejor_bin = -1;
        int menor_espacio_residual = instancia->capacidad + 1;

        for(int j = 0; j < numero_bins_actual; ++j){
            int espacio_residual = instancia->capacidad - (peso_temp_bins[j] + item_actual.peso);
            if(espacio_residual >= 0 && espacio_residual < menor_espacio_residual){
                mejor_bin = j;
                menor_espacio_residual = espacio_residual;
            }
        }

        if(mejor_bin != -1){
            asignacion_temp[item_actual.id] = mejor_bin;
            peso_temp_bins[mejor_bin] += item_actual.peso;
        } else {
            asignacion_temp[item_actual.id] = numero_bins_actual;
            peso_temp_bins[numero_bins_actual] = item_actual.peso;
            numero_bins_actual++;
        }
    }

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

/* Operador SWAP: intenta intercambiar dos ítems entre bins diferentes.
 * Criterio: acepta si reduce desbalance de pesos entre bins.
 * Retorna 1 si intercambia, 0 si no. */
int try_swap_items(SolucionArray * solucion, int item1, int item2){
    int bin1 = solucion->asignacion_bins[item1];
    int bin2 = solucion->asignacion_bins[item2];

    if(bin1 == bin2) return 0;

    int peso1 = solucion->pesos_items[item1];
    int peso2 = solucion->pesos_items[item2];

    int nuevo_peso_bin1 = solucion->peso_bins[bin1] - peso1 + peso2;
    int nuevo_peso_bin2 = solucion->peso_bins[bin2] - peso2 + peso1;

    if(nuevo_peso_bin1 > solucion->capacidad_bin ||
       nuevo_peso_bin2 > solucion->capacidad_bin){
        return 0;
    }

    int desbalance_antes = abs(solucion->peso_bins[bin1] - solucion->peso_bins[bin2]);
    int desbalance_despues = abs(nuevo_peso_bin1 - nuevo_peso_bin2);

    if(desbalance_despues < desbalance_antes){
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

/* Operador RELOCATE: intenta mover un ítem a un bin con mejor ajuste.
 * Criterio Best Fit: busca bin con menor espacio residual después de insertar.
 * Retorna 1 si reubica, 0 si no encuentra mejor opción. */
int try_relocate_item(SolucionArray * solucion, int item_id){
    int bin_actual = solucion->asignacion_bins[item_id];
    int peso_item = solucion->pesos_items[item_id];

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

/* Operador BIN EMPTYING: intenta redistribuir todos los ítems de un bin.
 * Estrategia all-or-nothing: solo modifica si puede vaciar completamente.
 * Usa Best Fit para reubicar cada ítem en bins restantes.
 * Retorna 1 si vacía bin exitosamente, 0 si no es posible. */
int try_empty_bin(SolucionArray * solucion, int bin_target){
    if(solucion->peso_bins[bin_target] == 0) return 0;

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

int calcular_bins_usados(SolucionArray * solucion){
    int bins_usados = 0;
    for(int i = 0; i < solucion->numero_bins; ++i){
        if(solucion->peso_bins[i] > 0){
            bins_usados++;
        }
    }
    return bins_usados;
}

/* Búsqueda local determinística con estrategia First Improvement.
 * Aplica secuencialmente: RELOCATE → BIN EMPTYING → SWAP
 * Acepta primera mejora encontrada y reinicia.
 * Termina cuando ningún operador produce mejora o alcanza límite de iteraciones. */
void local_search_deterministic(SolucionArray * solucion){
    int mejora_encontrada = 1;
    int iteraciones = 0;
    int max_iteraciones = 100;

    while(mejora_encontrada && iteraciones < max_iteraciones){
        mejora_encontrada = 0;
        iteraciones++;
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

    compactar_bins(solucion);
}

void bfd_with_local_search(Instancia * instancia){

    SolucionArray * solucion = bfd_to_array(instancia);

    local_search_deterministic(solucion);

    int bins_finales = calcular_bins_usados(solucion);
    printf("%d\n", bins_finales);

    liberar_solucion_array(solucion);
}

void liberar_solucion_array(SolucionArray * solucion){
    if(solucion == NULL) return;

    free(solucion->asignacion_bins);
    free(solucion->peso_bins);
    free(solucion->capacidad_residual);
    free(solucion->pesos_items);
    free(solucion);
}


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

SolucionArray * first_fit_with_ordering(Instancia * instancia, TipoOrdenamiento tipo){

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

void multi_start_deterministic(Instancia * instancia){

    SolucionArray * mejor_solucion = NULL;
    int mejor_bins = instancia->numero_items + 1; // Peor caso imposible

    // ========================================================================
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

    local_search_deterministic(mejor_solucion);
    int bins_finales = calcular_bins_usados(mejor_solucion);

    printf("%d\n", bins_finales);

    liberar_solucion_array(mejor_solucion);
}


void multi_start_parallel(Instancia * instancia){

    // ========================================================================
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


MemoryPool * crear_memory_pool(int max_items, int max_bins){
    MemoryPool * pool = (MemoryPool *)malloc(sizeof(MemoryPool));

    pool->capacidad_maxima_items = max_items;
    pool->capacidad_maxima_bins = max_bins;

    pool->buffer_asignaciones = (int *)malloc(sizeof(int) * max_items);
    pool->buffer_pesos = (int *)malloc(sizeof(int) * max_bins);
    pool->buffer_capacidades = (int *)malloc(sizeof(int) * max_bins);
    pool->buffer_items_indexados = (int *)malloc(sizeof(ItemIndexado) * max_items);

    return pool;
}

void liberar_memory_pool(MemoryPool * pool){
    if(pool == NULL) return;

    free(pool->buffer_asignaciones);
    free(pool->buffer_pesos);
    free(pool->buffer_capacidades);
    free(pool->buffer_items_indexados);
    free(pool);
}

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

    int mejor_idx = 0;
    int mejor_bins = bins_usados[0];

    for(int i = 1; i < NUM_VARIANTES; ++i){
        if(bins_usados[i] < mejor_bins){
            mejor_bins = bins_usados[i];
            mejor_idx = i;
        }
    }

    printf("%d\n", mejor_bins);

    for(int i = 0; i < NUM_VARIANTES; ++i){
        if(soluciones[i] != NULL){
            liberar_solucion_array(soluciones[i]);
        }
    }
}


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
    // ========================================================================

    int lower_bound = L0;
    if(L1 > lower_bound) lower_bound = L1;
    if(L2_estimacion > lower_bound) lower_bound = L2_estimacion;

    return lower_bound;
}

void multi_start_parallel_optimized(Instancia * instancia){

    // ========================================================================
    // ========================================================================

    int lower_bound = calcular_lower_bound(instancia);

    volatile int mejor_encontrado = instancia->numero_items + 1;
    volatile int optimo_alcanzado = 0;

    // ========================================================================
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

/* Solver adaptativo - selecciona estrategia según tamaño de instancia.
 * < 400 items: BFD + búsqueda local (evita overhead de paralelización)
 * >= 400 items: Multi-start paralelo con 7 variantes OpenMP
 * Imprime número de bins en stdout. */
void solver_adaptativo(Instancia * instancia){
    const int UMBRAL_PARALELO = 400;

    if(instancia->numero_items < UMBRAL_PARALELO){
        bfd_with_local_search(instancia);
    } else {
        multi_start_parallel_optimizado_final(instancia);
    }
}

/* Variante que retorna estructura SolucionArray completa.
 * Usado por main.py para generar archivo de solución. */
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

