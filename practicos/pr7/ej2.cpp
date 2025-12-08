struct nodoQ{
    int dato;
    nodoQ* sig;
};

struct cabecera {
    nodoQ* primero;
    nodoQ* ultimo;
};

typedef cabecera * QEnt;

/* Crea la cola vacia*/
QEnt crearQ(){
    QEnt q = new cabecera;
    q->primero = NULL;
    q->ultimo = NULL;
    return q;
}

/* Inserta el entero x en la Cola q*/
void encolar(int x, QEnt &q){
    nodoQ* nuevo = new nodoQ;
    nuevo->dato = x;
    nuevo->sig = NULL;

    if (q->primero == NULL)
        q->primero = nuevo;
    else
        q->ultimo->sig = nuevo;

    q->ultimo = nuevo;
}

/* Devuelve true si y solo si la Cola q esta vacia*/
bool esVaciaQ(QEnt q){
    return q->primero == NULL;
}

/* Devuelve el elemento mas antiguo de la Cola q
Pre: !esVaciaQ(q) */
int primero(QEnt q){
    return q->primero->dato;
}

/* Remueve de la Cola q el elemento mas antiguo.
Pre: !esVaciaQ(q) */
void desencolar(QEnt &q){
    nodoQ* aborrar = q->primero;
    q->primero = q->primero->sig;
    delete aborrar;
}

/* Libera la Cola q*/
void destruir(QEnt &q){
    while(q->primero != NULL){
        nodoQ* aborrar = q->primero;
        q->primero = q->primero->sig;
        delete aborrar;
    }
    delete q;
}