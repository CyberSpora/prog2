struct nodoAVL{
    int dato;
    nodoAVL* izq, der;
    int altura;
}

typedef nodoAVL *arbAVL;

int alturaAVL(arbAVL a){
    int alt = 0;
    if (A != NULL){
        alt = a->altura;
    }
    return alt;
}

//Pre-condicion: z != null
//z->izq != null
void rotarDerecha(arbAVL &l){
    arbAVL k = l->izq;
    arbAVL B = k->der;

    k->der = l;
    l->izq = B;

    l->altura = max(alturaAVL(l->izq), alturaAVL(l->der)) + 1;
    k->altura = max(alturaAVL(k->izq), alturaAVL(k->der)) + 1;

    l = k;
}

//Pre-condicion: z != null
//z->der != null
void rotarIzquierda(arbAVL &k){
    arbAVL l = k->der;
    arbAVL B = l->izq;

    k->der = B;
    l->izq = k;

    l->altura = max(alturaAVL(l->izq), alturaAVL(l->der)) + 1;
    k->altura = max(alturaAVL(k->izq), alturaAVL(k->der)) + 1;

    k = l;
}

void insertarAVL(int x, arbAVL &A){
    if (A == NULL){
        A = new nodoAVL;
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
}

void borrarAVL(int x, arbAVL &A){
    if (A != NULL){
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
            nodoAVL * aBorrar = A;
            if (A->izq == NULL)
                A = A->der;
            else
                A = A->izq;
            delete aBorrar;
        }
    }
}

void reajusteIzq(arbAVL &A){
    if (alturaAVL(A->der) == alturaAVL(A->izq) + 2){
        if (alturaAVL(A->der->izq) > alturaAVL(A->der->der))
            rotarDerecha(A->der);
        rotarIzquierda(A);
    } else {
        A->altura = max(alturaAVL(A->izq), alturaAVL(A->der)) + 1;
    }
}