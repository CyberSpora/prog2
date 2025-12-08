#ifndef AVL
#define AVL

#include <stdio.h>
#include <stdlib.h>

struct NodoAVL;
typedef NodoAVL * TAVL ;



// predicados

// retorna la altura del arbol
// O(1) en el peor caso
int alturaAVL(TAVL a);

// constructoras

// crea un avl vacio
// O(1) en el peor caso
TAVL vacio();

// inserta el elemento x en el arbol
// O(log(n)) en el peor caso siendo n la cantidad de nodos del arbol
void insertarAVL(int x, TAVL &A);


//destructoras

//borra el elemento x del arbol
// O(log(n)) en el peor caso siendo n la cantidad de nodos del arbol
void borrarAVL(int x, TAVL &A);



#endif // AVL