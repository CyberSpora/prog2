#include <iostream>
#include <math.h>
typedef unsigned int uint;

struct nodoLista
{
    int dato;
    nodoLista * sig;
};
typedef nodoLista * Lista;

Lista comunes(Lista l1, Lista l2)
{
    Lista res = NULL;
    Lista nodo, auxFin;
    while (l1 != NULL && l2 != NULL){
        if (l1->dato == l2->dato){
           nodo = new nodoLista;
           nodo->dato = l1->dato;
           nodo->sig = NULL; 
           if (res == NULL){
                res = nodo;
                auxFin = nodo;
           }
           else {
                auxFin->sig = nodo;
                auxFin = nodo;
           } 
           l2 = l2->sig;
           l1 = l1->sig;
        } else if (l1->dato < l2->dato){
            l1 = l1->sig;
        } else {
            l2 = l2->sig;
        }
    }
    return res;
}




res -> [] -> [] -> [] -> [] -> [] -> [nodo] -> NULL
                                        ^
                                        |
                                    auxFin