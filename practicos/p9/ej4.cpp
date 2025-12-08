struct heap {
    int * arreglo;
    int tope;
};

void filtradoAscendente (int * arreglo, int pos){
    int aux = arreglo[pos];
    while ( (pos > 1) && (arreglo[pos/2] > aux) ){
        arreglo[pos] = arreglo[pos/2];
        pos = pos / 2;
    }
    arreglo[pos] = aux;
}

void flitradoDescendente (int * arreglo, int n, int pos){
    int aux = arreglo[pos];
    int hijo = pos * 2;
    while ( (hijo+1 <= n) && (arreglo[hijo] < aux) && (arreglo[hijo+1] < aux)){
       if (arreglo[hijo] <= arreglo[hijo+1]){
            arreglo[pos] = arreglo[hijo];
            pos = hijo;
       } else {
            arreglo[pos] = arreglo[hijo+1];
            pos = hijo + 1;
       }
       hijo = pos * 2;
    }
    if ((hijo = n) && (arreglo[hijo] < arreglo[pos])){
        arreglo[pos] = arreglo[hijo];
        pos = hijo;
    }
    arreglo[pos] = aux;
}

// Precondicion: hay lugar para insertar
void insertar (int dato, heap heap) {
    heap.tope++;
    heap.arreglo[heap.tope] = dato;
    filtradoAscendente(heap.arreglo, heap.tope);
}