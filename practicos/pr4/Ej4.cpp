#include <iostream>
typedef unsigned int uint;

struct nodo {
    int elem ;
    nodo * sig ;
};
typedef nodo * lista ;


int elemento (uint p , lista l){
    while (p > 0 )
    {
        p--;
        l = l->sig;
    }
    return l->elem;
}

bool estaDefinido ( uint p , lista l) {
    while (l != NULL && p > 0 )
    {
        p--;
        l = l->sig;
    }
    return p == 0;
}