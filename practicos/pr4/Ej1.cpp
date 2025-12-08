
#include <iostream>


struct nodo {
    int elem ;
    nodo * sig ;
};
typedef nodo * lista ;  

int ultimo ( lista l) {
    while(l->sig != NULL) 
    {
        l = l->sig;
    }
    return l->elem;
}

void insOrden ( int x, lista & l) {
    lista nuevo = new nodo;
    nuevo->elem = x;


    if (l == NULL || l->elem >= x){
        nuevo->sig = l;
        l = nuevo;
    } else {
        lista aux = l;
        while (aux->sig != NULL && aux->sig->elem < x){
            aux = aux->sig;
        
        }
        nuevo->sig = aux->sig;
        aux->sig = nuevo;
    }

}



void insFinal ( int x, lista & l ) {

    lista nuevo = new nodo;
    nuevo->elem = x;
    nuevo->sig = NULL;
    
    if (l == NULL){
        l= nuevo;
    } else {
        lista aux = l;
        while (aux->sig != NULL)
        {
            aux = aux->sig;
        }
        aux->sig = nuevo;
    }

}