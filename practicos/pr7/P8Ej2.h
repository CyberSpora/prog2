#ifndef SET
#define SET

#include <stdio.h>
#include <stdlib.h>

struct rep_conjunto;
typedef rep_conjunto * conjunto ;

conjunto crearConjunto (int cantidad);

bool estaLleno (conjunto c);

/*precondiccion: 
- i no pertenece a c
- estaLleno(c) = false
*/
void agregar (int i, conjunto &c);

void borrar (int i, conjunto &c);

/*precondiccion: la union de c1 y c2 tiene menos elementos que el maximo*/
conjunto unionConj (conjunto c1, conjunto c2);

conjunto interseccion (conjunto c1, conjunto c2);

conjunto diferencia (conjunto c1, conjunto c2);

bool pertenece (int i, conjunto c);

bool esVacio (conjunto c);

#endif // SET