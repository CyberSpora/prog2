#include <iostream>


// practico para parcial 1 2025 p2 fing:

struct nodoAG {
    int dato ;
    nodoAG * pH ;
    nodoAG * sH ;
};
typedef nodoAG * AG ;


AG arbolHoja(int x){
    AG nuevo = new nodoAG;
    nuevo->ph = NULL;
    nuevo->sH = NULL;
    nuevo->dato = x;
    return nuevo;
}

bool esArbolHoja(AG a){
    if (a != NULL){
        return (a->pH == NULL && a->sH == NULL);
    } else {
        return false;
    }
}

// Dados un árbol y un entero x, retorna true si y solo si x pertenece al árbol.
bool pertenece(AG a, int x){
    if (a != NULL){
        if  (a->dato == x ){
            return true;
        } else {
            return (pertenece(a->pH,x) || pertenece(a->sH,x));
        }
    } else {
        return false;
    }
}
   

// Dados un árbol y dos enteros h y p, inserta a h como el primer hijo de p en el árbol (hijo más
// a la izquierda) si p pertenece al árbol y h no pertenece al árbol. 
// En caso contrario la operación no tiene efecto.
void insertar (AG arbol,AG h, AG p){
    if (pertenece(arbol, p->dato)  && ! pertenece(arbol,h->dato) ){
        if (p->pH != NULL){    
            h->sH = p->pH;
        }
        p->pH = h;
    }
}
// dado un arbol y un elemento retorna el subarbol de x si y solo si pertenece
AG subArbol(AG a, int x){
    if (pertenece(a,x)){
        if (a->dato == x){
            return a;
        } else {
            AG pH = subArbol(a->pH,x);
            if (pH != NULL){
                return pH;
            } else {
                return subArbol(a->sH,x);
            }
        }
    } else {
        return NULL;
    }

}

// Dados un árbol y un entero x, elimina a x del árbol si es una hoja del árbol y no es la raíz
// del mismo. En caso contrario la operación no tiene efecto. Al eliminar el elemento se debe 
// liberar la memoria asignada a él.
void borrar(AG a , int x){
    if (a->dato != x){// si no es la raiz
        AG aborrar = subArbol(a,x);
        if(esArbolHoja(aborrar)){ // si el arbol es hoja (se asume que está)
            delete aborrar;
            aborrar = NULL;
        }
    }
}
void elimTodo(AG & t){
    if (t != NULL){
        elimTodo(t->pH);
        elimTodo(t->sH);
        delete t;
        t = NULL;
    }
}

// Dados un árbol y un entero x, elimina a x del árbol, si pertenece al árbol y no es la raíz
// del mismo. En caso contrario la operación no tiene efecto. Al eliminar el elemento se deberá 
// liberar la memoria asignada a los elementos que están en el subárbol dependiente de éste.
void borrarSub (AG & a , int x){
   if (a != NULL){
        if(a->dato == x){
            AG aborrar = a;
            a = a->sH;
            elimTodo(aborrar->pH);
            delete aborrar;
            aborrar = NULL;
            borrarSub(a,x);
        } else {
            borrarSub(a->pH,x);
            borrarSub(a->sH,x);
        }
   }
}