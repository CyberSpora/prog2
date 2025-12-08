#include <iostream>
#include <math.h>
#include "TAD.h"
typedef unsigned int uint;

bool esPalindromeConSeparador(SNat p) {
    if (esVacia(p)){
        return false;
    }
    SNat pAux = nuevaP();
    while ('-' != top(p)) {
        push(top(p), pAux);
        pop(p);
    }
    pop(p);
    while (!esVacia(p) && !esVacia(pAux) && top(p) == top(pAux)){
        pop(p);
        pop(pAux);
    }
    return esVacia(p) && esVacia(pAux);
}