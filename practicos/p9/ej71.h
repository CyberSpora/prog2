/* Retorna una Cola de Prioridad de elementos de tipo T vacia*/
ColaPrio crearCP();

/* Inserta 'elemento' en 'cp' con prioridad 'p'*/
void insertarCP(T elemento, int p, ColaPrio &cp);

/* Elimina el elemento prioritario de 'cp'.
Si esVacia(cp) la operación no tiene efecto */
void eliminarPrioritario(ColaPrio &cp);

/* Retorna 'true' si y solo si 'cp' esta vacia */
bool esVaciaCP(ColaPrio cp);

/* Retorna el elemento prioritario de 'cp'.
Pre-condición: !esVacia(cp). */
T prioritarioCP(ColaPrio cp);