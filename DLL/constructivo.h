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

//Funciones / Comportamiento
void mostrar_instancia(Instancia * instancia);
void next_fit(Instancia * instancia);
void mostrar_solucion(Solucion * solucion);
void liberar_solucion(Solucion * solucion);

#endif

