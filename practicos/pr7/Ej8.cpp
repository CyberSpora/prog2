#include <iostream>
#include <math.h>
#include "TAD.h"
typedef unsigned int uint;

void imprimirPorNiveles ( ABBNat t) {
    if (t != NULL){
        QABBNat q = nueva();
        encolar(t, q);
        while (!esVacia(q)){
            ABBNat aux = frente(q);
            printf("%d ", aux->dato);
            if (aux->izq != NULL){
                encolar(aux->izq, q);
            }
            if (aux->der != NULL){
                encolar(aux->der, q);
            }
            desencolar(q);
        }
        borrar(q);
    }
}



void imprimirPorNiveles2 ( ABBNat t) {
    if (t != NULL){
        SNat p = nuevaP();
        QABBNat q = nueva();
        encolar(t, q);
        while (!esVacia(q)){
            ABBNat aux = frente(q);

            push(aux->dato, p);
            
            if (aux->izq != NULL){
                encolar(aux->izq, q);
            }
            if (aux->der != NULL){
                encolar(aux->der, q);
            }
            desencolar(q);
        }
        borrar(q);

        while (!esVacia(p))
        {
            printf("%d", top(p));
            pop(p);
        }
        borrar(p);
        
    }
}

void imprimirPorNiveles3 (AG t) {
    if (t != NULL){
        QAG q = nuevaAG();
        encolar(t, q);
        while (!esVacia(q)){
            AG nodo = frente(q);
            printf("%d ", nodo->dato);
            AG hijos = nodo->pH;
            while (hijos != NULL){
                encolar(hijos, q);
                hijos = hijos->sH;
            }
            desencolar(q);
        }
        borrar(q);
    }
}