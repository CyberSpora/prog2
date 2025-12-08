#include <iostream>
#include <math.h>
typedef unsigned int uint;

struct nodoABB
{
    int codigo;
    float salario;
    nodoABB * izq, * der;
};
typedef nodoABB * ABB;

void licenciar(ABB & t, int c){
    if (t != NULL){
        if (t->codigo < c){
            t->salario = 0;
            licenciar(t->der, c);
        }
        licenciar(t->izq, c);
    }
}