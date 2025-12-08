/* Crea la cola vacia*/
QEnt crearQ();

/* Inserta el entero x en la Cola q*/
void encolar(int x, QEnt &q);

/* Devuelve true si y solo si la Cola q esta vacia*/
bool esVaciaQ(QEnt q);

/* Devuelve el elemento mas antiguo de la Cola q
Pre: !esVaciaQ(q) */
int primero(QEnt q);

/* Remueve de la Cola q el elemento mas antiguo.
Pre: !esVaciaQ(q) */
void desencolar(QEnt &q);

/* Libera la Cola q*/
void destruir(QEnt &q);