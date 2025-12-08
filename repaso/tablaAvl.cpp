#include "tabla1.h"
/*
implemente ahora el TAD Tabla usando árboles AVL como estructura de datos.
Desarrolle la representación del TAD (repTabla) y el código de las operaciones recuperar y copia, solamente.
Asuma implementadas las otras operaciones del TAD. La representación elegida debería asegurar que  la
operación    cantidad    sea de    O(1) peor caso, recuperar de O(log   2(  n  )) peor caso, y    copia    de O(   n  ) peor caso, siendo    n  
la cantidad de correspondencias. 

*/

struct NAvl{
    int d; // dominio
    float im; // imagen
    int altura;
    NAvl* izq, *der;
};

struct repTabla{
    NAvl* a; // avl de elementos
    int cantidad; 
    int cota; // (opcional)
};


// PRE: pertenece (d,t). POS: Retorna la imagen de d en t.
float recuperar (int d, Tabla t){
    // t != NULL
    NAvl* avl = t->a;
    
    while (avl->d != d){
        if(d > avl->d ){ // si d es mayor al nodo busco en la derecha
            avl = avl->der;
        } else{
            avl = avl->izq; // sino busco en la izquierda
        }
    }
    // cuando lo encontre retorno su imagen
    return avl->im;

}

// funcion auxiliar para copiar AVL que no comparte memoria con a
NAvl* CopiaAVL(NAvl* a){
    if(a != NULL){
        NAvl* c = new NAvl;
        c->altura = a->altura;
        c->d = a->d;
        c->im = a->im;

        c->der = CopiaAVL(a->der);
        c->izq = CopiaAVL(a->izq);

        return c;

    } else {
        return NULL;
    }

}

// POS: Retorna una copia de la tabla t, sin compartir memoria, para la cual se estiman cota correspondencias.
Tabla copia (Tabla t, int cota){
    Tabla copia = new *repTabla;
    copia->cota = cota;
    copia->cantidad = t->cantidad;
    copia->a = CopiaAVL(t->a);
    
    return copia;
}