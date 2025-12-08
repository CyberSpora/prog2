//O(log n)
void filtradoAscendenteRec(T *arreglo, uint pos) {
    if ((pos > 1) && arreglo[pos / 2] > arreglo[pos]) {
        T swap = arreglo[pos];
        arreglo[pos] = arreglo[pos / 2];
        arreglo[pos / 2] = swap;
        pos /= 2;
        filtradoAscendenteRec(arreglo, pos);
    }
}

void filtradoDescendenteRec(T *arreglo, uint n, uint pos) {
    if (2 * pos <= n) {
        uint hijo = 2 * pos;
        if ((hijo + 1 <= n) && (arreglo[hijo + 1] < arreglo[hijo]))
            hijo = hijo + 1;
        if (arreglo[hijo] < arreglo[pos]) {
            T swap = arreglo[pos];
            arreglo[pos] = arreglo[hijo];
            arreglo[hijo] = swap;
            pos = hijo;
            filtradoDescendenteRec(arreglo, n, pos);
        }
    }
}

//O(n log n)
void construirHeapFA(T *arreglo, uint n){
    for (uint i = 1; i <= n; i++){
        filtradoAscendenteRec(arreglo, i);
    }
}

void construirHeapFD(T *arreglo, uint n){
    for (uint i = n/2; i >= 1; i--){
        filtradoDescendenteRec(arreglo, n, i);
    }
}

//con filtrado descendente
//primer elemento el mas grande
void heapSort(T *arreglo, uint n){
    construirHeapFD(arreglo , n);
    for (uint i = 1; i < n; i++){
        T min = arreglo[1];
        arreglo[1] = arreglo[n-i+1];
        arreglo[n-i+1] = min;
        filtradoDescendenteRec(arreglo, n - i, 1);
    }
}

// [4, 7, 1, 3, 8, 10]
// --
// [1, 3, 4, 7, 8, 10]

// [10, 3, 4, 7, 8, 1]
// [3, 7, 4, 10, 8, [1]]
// [4, 7, 8, 10, [3, 1]]
// //i = 3
// [10, 7, 8, [4, 3, 1]]
// [7, 10, 8, [4, 3, 1]]
// //i=4
// [8, 10, [7, 4, 3, 1]]
// //i=5
// [10, 8, 7, 4, 3, 1]