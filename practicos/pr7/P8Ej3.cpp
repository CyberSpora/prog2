#include <iostream>
#include <math.h>
typedef unsigned int uint;

struct rep_conjunto {
    bool * elems;
    int max;
};
typedef rep_conjunto * conjunto;

conjunto crearConjunto ( int cant_elems ) {
    conjunto res = new rep_conjunto;
    res->elems = new bool[cant_elems+1];
    res->max = cant_elems;
    for (int i = 1; i <= cant_elems; i++)
    {
        res->elems[i] = false;
    };
    return res;
}

void agregar ( unsigned int i, conjunto &c) {
    c->elems[i] = true;
}

void borrar ( unsigned int i, conjunto &c) {
    c->elems[i] = false;
}

conjunto union_PALABRA_RESERVADA ( conjunto c1 , conjunto c2 ) {
    conjunto res = crearConjunto(c1->max);
    for (int i = 1; i <= c1->max; i++){
        res->elems[i] = c1->elems[i] || c2->elems[i];
    }
    return res;
}

conjunto interseccion ( conjunto c1 , conjunto c2) {
    conjunto res = crearConjunto(c1->max);
    for (int i = 1; i <= c1->max; i++){
        res->elems[i] = c1->elems[i] && c2->elems[i];
    }
    return res;
}

conjunto diferencia ( conjunto c1 , conjunto c2) {
    conjunto res = crearConjunto(c1->max);
    for (int i = 1; i <= c1->max; i++){
        res->elems[i] = c1->elems[i] && !c2->elems[i];
    }
    return res;
}

bool pertenece ( unsigned int i, const conjunto c) {
    return c->elems[i];
}

bool esVacio ( const conjunto c) {
    int i = 1;
    while (i <= c->max && !c->elems[i])
    {
        i++;
    }
    return i > c->max;
}

void destruir (conjunto &c) {
    delete []c->elems;
    delete c;
}           