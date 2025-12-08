#include <iostream>


struct nodo {
    int elem ;
    nodo * sig ;
};
typedef nodo * lista ;

lista intercalar ( lista l , lista p){
    lista res, aux, nuevo, dummy = new nodo;
    res = dummy;
    while(l != NULL && p != NULL)
    {
        nuevo = new nodo;
        if (l->elem < p->elem){
            nuevo->elem = l->elem;
            aux->sig = nuevo;
            aux = aux->sig;
            l = l->sig;
        } else {
            nuevo->elem = p->elem;
            aux->sig = nuevo;
            aux = aux->sig;
            p = p->sig;
        }
    }
    while(l!= NULL)
    {
        nuevo = new nodo;
        nuevo->elem = l->elem;
        aux->sig = nuevo;
        aux = aux->sig;
        l = l->sig;
    }
    while(p!= NULL)
    {
        nuevo = new nodo;
        nuevo->elem = p->elem;
        aux->sig = nuevo;
        aux = aux->sig;
        p = p->sig;
    }

    aux->sig = NULL;
    res = res->sig;
    delete dummy;

    return res;
}