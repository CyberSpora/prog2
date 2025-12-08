struct cabecera {
    int primero, ultimo;
    int cant, max;
    int* datos;
}

typedef cabecera * QEnt;

/* Crea la cola vacia con capacidad max*/
QEnt crearQ(int max){
    QEnt q = new cabecera;
    q->primero = 0;
    q->ultimo = max-1;
    q->cant = 0;
    q->max = max;
    q->datos = new int[max];
    return q;
}

/* Inserta el entero x en la Cola q
Pre: !estaLlenaQ(q)*/
void encolar(int x, QEnt &q){
    q->ultimo = (q->ultimo+1)%q->max;
    q->datos[q->ultimo] = x;
    q->cant++;
}

/* Devuelve true si y solo si la Cola q esta vacia*/
bool esVaciaQ(QEnt q){
    return q->cant == 0;
}

/* Devuelve true si y solo si la Cola q esta llena*/
bool estaLlenaQ(QEnt q){
    return  q->cant == q->max;
}

/* Devuelve el elemento mas antiguo de la Cola q
Pre: !esVaciaQ(q) */
int primero(QEnt q){
    return q->datos[q->primero];
}

/* Remueve de la Cola q el elemento mas antiguo.
Pre: !esVaciaQ(q) */
void desencolar(QEnt &q){
    q->primero = (q->primero+1)%q->max;
    q->cant--;
}

/* Libera la Cola q*/
void destruir(QEnt &q){
    delete [] q->datos;
    delete q;
}