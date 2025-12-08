#include "../include/ldePrestamos.h"

struct nodoDoble{
    TPrestamo p;
    nodoDoble * sig;
    nodoDoble * ant;

};

struct rep_ldePrestamos {
    nodoDoble * pri;
    nodoDoble * ult;
};

TLDEPrestamos crearTLDEPrestamosVacia(){
    TLDEPrestamos nueva = new rep_ldePrestamos;
    nueva->pri = NULL;
    nueva->ult = NULL;
    return nueva;
}

void insertarTLDEPrestamos(TLDEPrestamos &ldePrestamos, TPrestamo prestamo){
    nodoDoble* nuevo = new nodoDoble;
    nuevo->p = prestamo;
    if (ldePrestamos->pri == NULL){ //lista vacia
        nuevo->sig = NULL;
        nuevo->ant = NULL;
        ldePrestamos->pri = nuevo;
        ldePrestamos->ult = nuevo;
    } else { // lista no vacía
        nodoDoble* aux = ldePrestamos->pri;
        // Buscar posición: insertar ANTES del primer nodo con fecha mayor
        while (aux != NULL && compararTFechas(fechaRetiroTPrestamo(prestamo), fechaRetiroTPrestamo(aux->p)) > 0) { // busco mientras prestamo sea el mas reciente o hasta que llegue al final
            aux = aux->sig;
        }
        
        if (aux == NULL) { // Insertar al final
            nuevo->sig = NULL;
            nuevo->ant = ldePrestamos->ult;
            ldePrestamos->ult->sig = nuevo;
            ldePrestamos->ult = nuevo;
        } else if (aux->ant == NULL) { // Insertar al principio
            nuevo->sig = ldePrestamos->pri;
            nuevo->ant = NULL;
            ldePrestamos->pri->ant = nuevo;
            ldePrestamos->pri = nuevo;
        } else { // Insertar en el medio
            nuevo->sig = aux;
            nuevo->ant = aux->ant;
            aux->ant->sig = nuevo;
            aux->ant = nuevo;
        }
    }
}


void liberarTLDEPrestamos(TLDEPrestamos &ldePrestamos){
    if (ldePrestamos != NULL){
        nodoDoble* aux = ldePrestamos->pri;
        while (aux != NULL){
            liberarTPrestamo(aux->p);
            nodoDoble* temp = aux;
            if (aux->sig != NULL) {
                aux = aux->sig;
            } else {
                aux = NULL;
            }
            delete temp;
        }
        delete ldePrestamos;
        ldePrestamos = NULL;
    }
}

void imprimirTLDEPrestamos(TLDEPrestamos ldePrestamos){
    printf("LDE Préstamos:\n");
    if (ldePrestamos != NULL) {
        nodoDoble* aux = ldePrestamos->pri;
        while (aux != NULL) {
            imprimirTPrestamo(aux->p);
            aux = aux->sig;
        }
    }
}

void imprimirInvertidoTLDEPrestamos(TLDEPrestamos ldePrestamos){
    printf("LDE Préstamos:\n");
    if (ldePrestamos != NULL) {
        nodoDoble* aux = ldePrestamos->ult;
        while (aux != NULL) {
            imprimirTPrestamo(aux->p);
            aux = aux->ant;
        }
    }
}

nat cantidadTLDEPrestamos(TLDEPrestamos ldePrestamos){
    nat cant = 0;
    if (ldePrestamos != NULL) {
        nodoDoble* aux = ldePrestamos->pri;
        while (aux != NULL) {
            cant++;
            aux = aux->sig;
        }
    }
    return cant;
}

TPrestamo obtenerPrimeroTLDEPrestamos(TLDEPrestamos ldePrestamos){
    return ldePrestamos->pri->p;
}

TPrestamo obtenerUltimoTLDEPrestamos(TLDEPrestamos ldePrestamos){
    return ldePrestamos->ult->p;
}

TPrestamo obtenerNesimoTLDEPrestamos(TLDEPrestamos &ldePrestamos, int n){ // lista no vacia, n=1 es el primero, cantidadprestamos >= n > 0
    nodoDoble* aux = ldePrestamos->pri;
    if (n != 1){
        while (n > 1){
            aux = aux->sig;
            n--;
        }
    }
    return aux->p;
}

// criterio = 0 -> prestamos retornados
// criterio = 1 -> prestamos no retornados

// Helper recursivo: construye una NUEVA lista (copiando préstamos) a partir de 'actual'.
// Retorna el inicio de la lista filtrada y deja en 'tailOut' el último nodo de esa nueva lista.
static nodoDoble* filtrarPrestamosRec(nodoDoble* actual, int criterio, nodoDoble*& Ultimo){
    if (actual == NULL){
        Ultimo = NULL;
        return NULL;
    }

    nodoDoble* UltimoResto = NULL;
    nodoDoble* PrimeroResto = filtrarPrestamosRec(actual->sig, criterio, UltimoResto);
    bool fueRet = fueRetornadoTPrestamo(actual->p); // miro si fue retornado
    bool cumple = (criterio == 0) ? fueRet : !fueRet; // dependiendo del criterio filtro los retornado o los no retornados
    if (cumple){
        TPrestamo copia = copiarTPrestamo(actual->p);// Copiar el préstamo y crear un nodo nuevo
        nodoDoble* nuevo = new nodoDoble;
        nuevo->p = copia; // le pone el préstamo copiado
        nuevo->ant = NULL; // y es el primero
        nuevo->sig = PrimeroResto; // el siguiente es el resto filtrado
        if (PrimeroResto != NULL) { // si el resto no es vacío, enganchamos con el primero
            PrimeroResto->ant = nuevo;
        }
        // El ultimo es el del resto si existe; si no, es el nuevo
        Ultimo = (UltimoResto != NULL) ? UltimoResto : nuevo;
        return nuevo; // nuevo queda como cabeza
    } else {
        // No incluye el actual; la cabeza y cola son las del resto
        Ultimo = UltimoResto;
        return PrimeroResto;
    }
}

TLDEPrestamos filtrarPrestamosTLDEPrestamos(TLDEPrestamos &ldePrestamos, int criterio){
    TLDEPrestamos filtrada = crearTLDEPrestamosVacia();
    if (ldePrestamos != NULL){
        nodoDoble* ultimo = NULL;
        filtrada->pri = filtrarPrestamosRec(ldePrestamos->pri, criterio, ultimo);
        filtrada->ult = ultimo;
    }
    return filtrada;
}


void liberarTLDEPrestamosSoloEstructura(TLDEPrestamos &ldePrestamos){
    if (ldePrestamos != NULL){
        nodoDoble* aux = ldePrestamos->pri;
        while (aux != NULL){
            liberarTPrestamoSoloEstructura(aux->p);
            aux = aux->sig;
        }
        delete ldePrestamos;
        ldePrestamos = NULL; 
    }
}
