struct TinfoCP{
    T elem;
    int prio;
}

struct nodoCP {
    TinfoCP info;
    nodoLCP * sig;
}

struct cabezal {
    nodoCP* primero;
    nodoCP* prioritario;
}

typedef cabezal * ColaPrio;

/* Retorna una Cola de Prioridad de elementos de tipo T vacia
O(1) */
ColaPrio crearCP();

/* Inserta 'elemento' en 'cp' con prioridad 'p'
O(1) */
void insertarCP(T elemento, int p, ColaPrio &cp);

/* Elimina el elemento prioritario de 'cp'.
Si esVacia(cp) la operación no tiene efecto
O(n) */
void eliminarPrioritario(ColaPrio &cp);

/* Retorna 'true' si y solo si 'cp' esta vacia
O(1) */
bool esVaciaCP(ColaPrio cp);

/* Retorna el elemento prioritario de 'cp'.
Pre-condición: !esVacia(cp). 
O(1) */
T prioritarioCP(ColaPrio cp);