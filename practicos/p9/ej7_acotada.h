/* Retorna una Cola de Prioridad de elementos de tipo T vacia que puede contener hasta 'capacidad' elementos */
ColaPrio crearCP(uint capacidad);

/* Inserta 'elemento' en 'cp' con prioridad 'p'
Precondición: !estaLlenaCP(cp) */
void insertarCP(T elemento, int p, ColaPrio &p);

/* Elimina el elemento prioritario de 'cp'.
Si esVacia(cp) la operación no tiene efecto */
void eliminarPrioritario(ColaPrio &cp);

/* Retorna 'true' si y solo si 'cp' esta vacia */
bool esVaciaCP(ColaPrio cp);

/* Retorna 'true' si y solo si 'cp' esta llena */
bool estaLlenaCP(ColaPrio cp);

/* Retorna el elemento prioritario de 'cp'.
Pre-condición: !esVacia(cp). */
T prioritarioCP(ColaPrio cp);