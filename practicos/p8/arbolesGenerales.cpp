#include <stdio.h>

struct nodoAG {
    int dato;
    nodoAG *pH;
    nodoAG *sH;
};

typedef nodoAG *AG;

// Crea un árbol hoja con el entero x
AG arbolHoja(int x) {
    AG nodo = new nodoAG;
    nodo->dato = x;
    nodo->pH = NULL;
    nodo->sH = NULL;
    return nodo;
}

// Verifica si el árbol es una hoja (no tiene hijos)
bool esArbolHoja(AG ag) {
    if (ag == NULL) return false;
    return (ag->pH == NULL);
}

// Verifica si el entero x pertenece al árbol
bool pertenece(AG ag, int x) {
    if (ag == NULL) return false;
    if (ag->dato == x) return true;
    return pertenece(ag->sH, x) || pertenece(ag->pH, x);
}

// Función auxiliar para buscar un nodo con dato x
AG buscarNodo(AG ag, int x) {
    if (ag == NULL) return NULL;
    if (ag->dato == x) return ag;
    AG encontrado = buscarNodo(ag->sH, x);
    if (encontrado != NULL) return encontrado;
    return buscarNodo(ag->pH, x);
}

// Inserta h como primer hijo de p si p existe y h no existe
void insertar(AG &ag, int h, int p) {
    if (ag == NULL) return;
    if (pertenece(ag, h)) return;
    AG padre = buscarNodo(ag, p);
    if (padre == NULL) return;
    AG nuevo = new nodoAG;
    nuevo->dato = h;
    nuevo->pH = NULL;
    nuevo->sH = padre->pH;
    padre->pH = nuevo;
}

// Función auxiliar para encontrar el padre de x
AG encontrarPadre(AG ag, int x) {
    if (ag == NULL) return NULL;
    AG hijo = ag->pH;
    while (hijo != NULL) {
        if (hijo->dato == x) {
            return ag;
        }
        hijo = hijo->sH;
    }
    hijo = ag->pH;
    while (hijo != NULL) {
        AG encontrado = encontrarPadre(hijo, x);
        if (encontrado != NULL) return encontrado;
        hijo = hijo->sH;
    }
    return NULL;
}

// (e) Elimina x si es una hoja y no es la raíz
void borrar(AG &ag, int x) {
    if (ag == NULL) return;
    if (ag->dato == x) return;
    AG padre = encontrarPadre(ag, x);
    if (padre == NULL) return;
    AG anterior = NULL;
    AG hijo = padre->pH;
    while (hijo != NULL) {
        if (hijo->dato == x) {
            if (esArbolHoja(hijo)) {
                if (anterior == NULL) {
                    padre->pH = hijo->sH;
                } else {
                    anterior->sH = hijo->sH;
                }
                delete hijo;
                return;
            } else {
                return;
            }
        }
        anterior = hijo;
        hijo = hijo->sH;
    }
}

// Función auxiliar para liberar toda la memoria de un subárbol
void liberarArbol(AG &ag) {
    if (ag == NULL) return;
    liberarArbol(ag->pH);
    liberarArbol(ag->sH);
    delete ag;
    ag = NULL;
}

// Elimina x y todo su subárbol si no es la raíz
void borrarSub(AG &ag, int x) {
    if (ag == NULL) return;
    if (ag->dato == x) return;
    AG padre = encontrarPadre(ag, x);
    if (padre == NULL) return;
    AG anterior = NULL;
    AG hijo = padre->pH;
    while (hijo != NULL) {
        if (hijo->dato == x) {
            if (anterior == NULL) {
                padre->pH = hijo->sH;
            } else {
                anterior->sH = hijo->sH;
            }
            liberarArbol(hijo);
            return;
        }
        anterior = hijo;
        hijo = hijo->sH;
    }
}