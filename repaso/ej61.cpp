#include "avl.h"

struct NodoAVL{
    int dato;
    NodoAVL* izq, *der;
    int altura;
}

// funcion auxiliar para calcular maximo entre a y b

int max(int a, int b){
    return (a > b) ? a : b; // si a > b retorna a
}

TAVL vacio(){
    TAVL nuevo = NULL;

    return nuevo;
}

int alturaAVL(TAVL a){
    int alt = 0;
    if (A != NULL){
        alt = a->altura;
    }
    return alt;
}

//Pre-condicion: z != null
//z->izq != null
void rotarDerecha(TAVL &l){                
    TAVL k = l->izq;                       //    _l_
    TAVL B = k->der;                       //  _k_  C
                                           // A   B
    k->der = l;
    l->izq = B;

    l->altura = max(alturaAVL(l->izq),alturaAVL(l->der)+1);
    k->altura = max(alturaAVL(k->izq),alturaAVL(k->der)+1);
}

//Pre-condicion: z != null
//z->der != null
void rotarIzquierda(TAVL &k){

    TAVL l = k->der; //  _k_
    TAVL B = l->izq; // A  _l_
                     //   B   C
    l->izq = k;
    k->der = B;

    l->altura = max(alturaAVL(l->izq),alturaAVL(l->der)+1);
    k->altura = max(alturaAVL(k->izq),alturaAVL(k->der)+1);

}

void insertarAVL(int x, TAVL &A){

    // insertar ABB
    if(A == NULL){
        A = new NodoAVL;
        A->dato = x;
        A->der = NULL;
        A->izq = NULL;
    } else {
        if (x < A->dato ){
            insertarABB(x,A->izq);
            // comprobar que sigua siendo un AVL
            A->altura = max( alturaAVL(A->izq), alturaAVL(A->der)+1);
            // condicion de estructura
            CE = alturaAVL(A->izq) - alturaAVL(A->der);

            if( CE > 1) {

            }


            // arreglar estructura post order
        } else{
            insertarABB(x,A->der);
            // arreglar estructura post order
        }
    }
    }

    // rotar izquierda o derecha dependiendo donde se rompe la condicion de estructura
    
}

void borrarAVL(int x, TAVL &A){
    
}

void reajusteIzq(TAVL &A){
    if (alturaAVL(A->der) == alturaAVL(A->izq) + 2){
        if (alturaAVL(A->der->izq) > alturaAVL(A->der->der))
            rotarDerecha(A->der);
        rotarIzquierda(A);
    } else {
        A->altura = max(alturaAVL(A->izq), alturaAVL(A->der)) + 1;
    }
}




/*
 soluciones

a) TAVL k = l->izq;
    TAVL B = k->der;

    k->der = l;
    l->izq = B;

    l->altura = max(alturaAVL(l->izq), alturaAVL(l->der)) + 1;
    k->altura = max(alturaAVL(k->izq), alturaAVL(k->der)) + 1;

    l = k;

b)if (A == NULL){
        A = new NodoAVL;
        A->dato = x;
        A->izq = A->der = NULL;
        A->altura = 1;
    } else {
        if (x < A->dato){
            insertarAVL(x, A->izq);
            //si cambia la altura de mi arbol izquierde puede cambiar mi altura
            A->altura = max(alturaAVL(A->izq), alturaAVL(A->der)) + 1;

            int FB = alturaAVL(A->izq) - alturaAVL(A->der);

            int (FB > 1){
                if (alturaAVL(A->izq->izq) > alturaAVL(A->izq->der))
                    //subarbol izquierdo del subarbol izquierdo quedo muy "grande"
                    rotarDerecha(A);
                else {
                    rotarIzquierda(A->izq);
                    rotarDerecha(A);
                }
            }
        }
        else {
            //x >= A->dato
            insertarAVL(x, A->der);

            A->altura = max(alturaAVL(A->izq), alturaAVL(A->der)) + 1;

            int FB = alturaAVL(A->izq) - alturaAVL(A->der);

            if (FB < -1) {
                //solo puede aumentar la altura del subarbol derecho
                if (alturaAVL(A->der->der) > alturaAVL(A->der->izq))
                    //subarbol derecho del subarbol derecho muy "grande"
                rotarIzquierda(A);
                else {
                    //subarbol izquierdo del subarbol derecho muy "grande"
                    rotarDerecha(A->der);
                    rotarIzquierda(A);
                }
            }
        }
    }

c) if (A != NULL){
        if (x > A->dato){
            borrarAVL(x, A->der);
            reajusteDer(A);
        } else if ((x < A->dato) || (A->izq != NULL && A->der != NULL)){
            if (x == A->dato){
                x = maxAVL(A->izq);
                A->dato = x;
            }
            borrarAVL(x, A->izq);
            reajusteIzq(A);
        } else {
            //(x == A->dato) && ((A->izq == NULL) || (A->der == NULL))
            NodoAVL * aBorrar = A;
            if (A->izq == NULL)
                A = A->der;
            else
                A = A->izq;
            delete aBorrar;
        }
    }

d)  TAVL l = k->der;
    TAVL B = l->izq;

    k->der = B;
    l->izq = k;

    l->altura = max(alturaAVL(l->izq), alturaAVL(l->der)) + 1;
    k->altura = max(alturaAVL(k->izq), alturaAVL(k->der)) + 1;

    k = l;
*/