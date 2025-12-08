struct tipo_t {
    int dato; //unico
    float orden; //prioridad
}

struct estructura_t {
    tipo_t heap[M+1];
    uint tope;

    uint posiciones[M];
}

void filtradoAscendente(estructura_t &s, uint pos){
    tipo_t swap = s.heap[pos];
    while ((pos > 1) && (s.heap[pos/2].orden > swap.orden)){
        s.heap[pos] = s.heap[pos/2];
        s.posiciones[s.heap[pos].dato] = pos; //actualizar la posicion en el arreglo que me dice la casilla en la que esta cada dato
        pos /= 2;
    }
    s.heap[pos] = swap;
    s.posiciones[s.heap[pos].dato] = pos; //
}

void filtradoDescendente(estructura_t &s, uint pos){
    tipo_t swap = s.heap[pos];
    uint n = s.tope;
    bool stop = false;
    while (2 * pos <= n && !stop){
        uint hijo = 2*pos;
        if ((hijo + 1 <= n) && (s.heap[hijo+1].orden < s.heap[hijo].orden))
            hijo = hijo + 1;
        if (s.heap[hijo].orden < swap.orden){
            s.heap[pos] = s.heap[hijo];
            s.posiciones[s.heap[pos].dato] = pos;
            pos = hijo;
        } else {
            stop = true;
        }
    }
    s.heap[pos] = swap;
    s.posiciones[s.heap[pos].dato] = pos;
}

void iniciarEstructura(estructura_t &s){
    s.tope = 0;
    for (uint i = 0; i < M; i++){
        s.posiciones[i] = 0;
    }
}

void insertar(int dato, float orden, estructura_t &s){
    s.tope++;
    s.heap[s.tope] = (tipo_t) {dato, orden};
    s.posiciones[dato] = s.tope;
    filtradoAscendente(s, s.tope);
}

void eliminarMin(estructura_t &s){
    if (s.tope > 0){
        s.heap[1] = s.heap[tope];
        s.posiciones[s.heap[1].dato] = 1;
        s.tope--;
        if (s.tope > 1)
            filtradoDescendente(s, 1);
    }
}

//Pre-condicion: s.posiciones[dato] != 0 
void modificarOrden(int dato, float orden, estructura_t &s){
    uint pos = s.posiciones[dato];
    float orden_anterior = s.heap[pos].orden;
    s.heap[pos].orden = orden;
    if (orden_anterior > orden)
        filtradoAscendente(s, pos);
    else if (orden_anterior < orden)
        filtradoDescendente(s, pos);
}

// modificarOrden(0, 0.5, s)
// modificarOrden(4, 20, s)