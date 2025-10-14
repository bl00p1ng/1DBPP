//Definir la lógica / procesamiento
#include<stdlib.h>
#include<stdio.h>

#include"constructivo.h"

int main(){

    printf("\nESTOY EN EL MAIN!!!\n");

    //Reserva de una Instancia (reservas de nodos de las listas del constructivo)
    Instancia * instancia = (Instancia *)malloc(sizeof(Instancia)*1);
    instancia->capacidad = 400;
    instancia->numero_items = 3;
    // char * nombre = "hola";
    // instancia->nombre_instancia = nombre;
    
    int * pesos = (int *)malloc(sizeof(int)*3);
    int * it_pesos = pesos;
    *it_pesos = 120;
    ++it_pesos;
    *it_pesos = 90;
    ++it_pesos;
    *it_pesos = 55;
    ++it_pesos;

    instancia->items = pesos;

    mostrar_instancia(instancia);
    
    

    //Inicializar una solución
    // typedef struct Solucion{
    //     Contenedor * cabeza;
    //     Contenedor * cola;    
    //     int numero_contenedores;
    // }Solucion;

    Solucion * solucion = (Solucion * )malloc(sizeof(Solucion)*1);
    solucion->cabeza = NULL;
    solucion->cola = NULL;
    solucion->numero_contenedores = 0;

    // typedef struct Contenedor{
    //     Item * cabeza;
    //     Item * cola;    
    //     int peso_acumulado;
    //     int numero_items;
    //     struct Contenedor * sig;   
    // }Contenedor;
    Contenedor * contenedor_1 = (Contenedor * )malloc(sizeof(contenedor_1)*1);
    contenedor_1->cabeza = NULL;
    contenedor_1->cola = NULL;
    contenedor_1->numero_items = 0;
    contenedor_1->peso_acumulado = 0;
    contenedor_1->sig = NULL;

    //Crear dos ítems para agregarlos al contenedor
    //Item
    // typedef struct Item{
    //     int id;
    //     int peso;
    //     struct Item * sig;   
    // }Item;
    Item * item_1 = (Item *)malloc(sizeof(Item)*1);
    item_1->id = 7;
    item_1->peso = 30;
    item_1->sig = NULL;

    Item * item_2 = (Item *)malloc(sizeof(Item)*1);
    item_2->id = 15;
    item_2->peso = 90;
    item_2->sig = NULL;

    //Agregar el item_1 al contenedor 1
    contenedor_1->cabeza = item_1;
    contenedor_1->cola = item_1;
    contenedor_1->numero_items++;
    contenedor_1->peso_acumulado += item_1->peso;

    //Agregar el item_2 al contenedor 1 (ya tiene un ítem)
    contenedor_1->cola->sig = item_2;
    contenedor_1->cola = item_2;
    contenedor_1->numero_items++;
    contenedor_1->peso_acumulado += item_2->peso;

    //Si cerramos el contenedor lo agregamos a la solución
    solucion->cabeza = contenedor_1;
    solucion->cola = contenedor_1;
    solucion->numero_contenedores++;



    // Terminación sin errores
    return 0;

    



}