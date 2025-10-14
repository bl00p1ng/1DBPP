//Definir la lógica / procesamiento
#include<stdlib.h>
#include<stdio.h>
// #include<stdout.h>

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

    // //Salida de diagnóstico
    // printf("\n");
    // printf("\n Solución obtenida con el Next Fit: ");
    // printf("\n Número de Contenedores Utilizado -> %d", solucion->numero_contenedores);
    // printf("\n");

    mostrar_solucion(solucion);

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



