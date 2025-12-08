struct nodoArbol { int elem ; nodoArbol * izq , * der ;};
typedef struct nodoArbol * ABB ;

/* Devuelve el kesimo menor elemento de 'a '.
    Precondici ó n 1 <= k <= cantidad ( a ) . */
int kesimo ( int k , ABB a ) {
    int result ;
    int c_izq = cantidad (a - > izq ) ;
    if ( c_izq == k - 1)
        result = a - > elem ;
    else if ( c_izq < k - 1)
        result = kesimo ( k - c_izq - 1 , a -> der ) ;
    else
        result = kesimo (k , a -> izq ) ;