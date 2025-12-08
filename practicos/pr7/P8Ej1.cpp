#include <iostream>
#include <math.h>
typedef unsigned int uint;

struct nodoTDA {
    int dato;
    nodoTDA *sig;
};
struct cabezalTDA {
    nodoTDA* * elems;
    int max;
};
typedef cabezalTDA * TablaDA ;

// Crea una TDA vacía
TablaDA crearTDA ( int max ){
    TablaDA t = new cabezalTDA;
    t->max = max;
    t->elems = new nodoTDA*[max];
    for (int i = 0; i < max; i++)
    {
        t->elems[i] = NULL;
    }
    return t;
}

int h(int x);

// Inserta x en t
void insertarTDA ( int x, TablaDA &t){
    nodoTDA *nuevo = new nodoTDA;
    nuevo->dato = x;
    int pos = h(x);
    nuevo->sig = t->elems[pos];
    t->elems[pos] = nuevo;
}

// Devuelve si x pertenece a t
bool perteneceTDA ( int x, TablaDA t){
}

// Borra x de t. Considera repetidos .
void borrarTDA ( int x, TablaDA &t){
}