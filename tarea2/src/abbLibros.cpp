
#include "../include/abbLibros.h"

struct rep_abbLibros {
    TLibro lib;
    rep_abbLibros * izq;
    rep_abbLibros *der;
};

TABBLibros crearTABBLibrosVacio(){
    TABBLibros nuevo = NULL;
    return nuevo;
}

void insertarLibroTABBLibros(TABBLibros &abbLibros, TLibro libro){
    if (abbLibros == NULL) {
        abbLibros = new rep_abbLibros;
        abbLibros->lib = libro;
        abbLibros->der = NULL;
        abbLibros->izq = NULL;
    } else{
        if (isbnTLibro(libro) < isbnTLibro(abbLibros->lib)){
            insertarLibroTABBLibros(abbLibros->izq,libro);
        } else {
            insertarLibroTABBLibros(abbLibros->der,libro);
        }
    }
}

void imprimirTABBLibros(TABBLibros abbLibros){
    if (abbLibros != NULL){
        if(abbLibros->izq == NULL){ // el subarbol izquierdo esta vacio o ya fue impreso
            imprimirTLibro(abbLibros->lib); // imprmimo el elemento ( es el menor)
            imprimirTABBLibros(abbLibros->der); //imprimo los siguientes
        } else if (abbLibros->der == NULL){ // derecha vacio
            imprimirTABBLibros(abbLibros->izq); // imprimo el izquierdo
            imprimirTLibro(abbLibros->lib); // y despues la raiz;
        } else { // izq != NULL y der != NULL
            imprimirTABBLibros(abbLibros->izq); // imprimo el izq
            imprimirTLibro(abbLibros->lib); // despues el actual
            imprimirTABBLibros(abbLibros->der); // y final mente el der
        }
    } // si es vacio no hay nada que imprimir
}

void liberarTABBLibros(TABBLibros &abbLibros){
    if (abbLibros != NULL) {
        if (abbLibros->der == NULL){
            liberarTLibro(abbLibros->lib); // libero el libro
            liberarTABBLibros(abbLibros->izq); // libero el izquierdo
            delete abbLibros;
            abbLibros = NULL; // libero la raiz
        } else if (abbLibros->izq == NULL){
            liberarTABBLibros(abbLibros->der); // libero el derecho 
            liberarTLibro(abbLibros->lib); // libero el libro
            delete abbLibros;
            abbLibros = NULL; //libero la raiz
        } else {
            liberarTABBLibros(abbLibros->der); // libero der
            liberarTABBLibros(abbLibros->izq); // libero izq
            liberarTLibro(abbLibros->lib); // libero el libro
            delete abbLibros;
            abbLibros = NULL; // libero raiz
        }
    }
}

bool existeLibroTABBLibros(TABBLibros abbLibros, int isbn){
    if (abbLibros != NULL) {
        if (isbnTLibro(abbLibros->lib) == isbn){
            return true;
        } else if (isbn < isbnTLibro(abbLibros->lib)){
            return existeLibroTABBLibros(abbLibros->izq,isbn);
        } else { // isbn > isbnTLibro(abbLibros->lib)
            return existeLibroTABBLibros(abbLibros->der,isbn);
        }
    }
    return false;
}

TLibro obtenerLibroTABBLibros(TABBLibros abbLibros, int isbn){
    if (isbnTLibro(abbLibros->lib) == isbn){
        return abbLibros->lib;
    } else if (isbn < isbnTLibro(abbLibros->lib)){
        return obtenerLibroTABBLibros(abbLibros->izq,isbn);
    } else { // isbn > isbnTLibro(abbLibros->lib)
        return obtenerLibroTABBLibros(abbLibros->der,isbn);
    }   
}

nat alturaTABBLibros(TABBLibros abbLibros){
    nat altura = 0;
    if (abbLibros != NULL){
        nat alturader = 1 + alturaTABBLibros(abbLibros->der);
        nat alturaizq = 1 + alturaTABBLibros(abbLibros->izq);
        if (alturader > alturaizq){
            return alturader;
        } else {
            return alturaizq;
        }
    }
    return altura;
}

TLibro maxISBNLibroTABBLibros(TABBLibros abbLibros){ // abb no vacío
    while(abbLibros->der != NULL){
        abbLibros = abbLibros->der;
    }
    return abbLibros->lib;
}

void removerLibroTABBLibros(TABBLibros &abbLibros, int isbn){ //abb no vacio, el isbn esta en el abb
    TABBLibros aux;
    if (isbnTLibro(abbLibros->lib) == isbn){
        if(abbLibros->izq == NULL){
                liberarTLibro(abbLibros->lib);
                aux = abbLibros;
                abbLibros = abbLibros->der;
                delete aux;
                aux = NULL;
            } else if (abbLibros->der == NULL){
                liberarTLibro(abbLibros->lib);
                aux = abbLibros;
                abbLibros = abbLibros->izq;
                delete aux;
                aux = NULL;
            } else {
                TLibro pred = copiarTLibro(maxISBNLibroTABBLibros(abbLibros->izq)); // copio el libro con maximo isbn del subarbol izquierdo
                liberarTLibro(abbLibros->lib); // libero el libro que voy a eliminar
                abbLibros->lib = pred; // reemplazo el libro a eliminar por el anterior
                removerLibroTABBLibros(abbLibros->izq, isbnTLibro(pred)); // elimino el libro que pase a ser la raiz del subarbol izquierdo
            }
    } else {
        if (isbn > isbnTLibro(abbLibros->lib)){
            removerLibroTABBLibros(abbLibros->der,isbn);
        } else {
            removerLibroTABBLibros(abbLibros->izq,isbn);
        }
    }
}

int cantidadTABBLibros(TABBLibros abbLibros){
    if (abbLibros == NULL){
        return 0; //caso base
    } else {
        return 1 + cantidadTABBLibros(abbLibros->izq) + cantidadTABBLibros(abbLibros->der); //llamada recursiva para contar los subarboles izquierdos y derechos
    }
}

void obtenerNesimoLibroTABBLibrosAux(TABBLibros abbLibros, int n, int &k, TLibro &res){
    if (abbLibros != NULL && k > 0) {
        obtenerNesimoLibroTABBLibrosAux(abbLibros->izq, n, k, res); // Primero busco en el subárbol izquierdo
        if (k > 0) { // Si aún no encontré el n-ésimo elemento, verifico si es este
            k--; // Decremento el contador 
            if (k == 0) {
                res = abbLibros->lib; // Este es el n-ésimo elemento
            } else {
                obtenerNesimoLibroTABBLibrosAux(abbLibros->der, n, k, res); // Si aún no es el n-ésimo, busco en el subárbol derecho
            }
        }
    }
}

TLibro obtenerNesimoLibroTABBLibros(TABBLibros abbLibros, int n){ // abb no vacio, n > 0, n <= cantidadTABBLibros(abbLibros)
    int k = n;
    TLibro res = NULL;
    obtenerNesimoLibroTABBLibrosAux(abbLibros, n, k, res);
    return res;
}

TABBLibros filtradoPorGeneroTABBLibros(TABBLibros abbLibros, int genero) {
    TABBLibros res = crearTABBLibrosVacio();
    if (abbLibros != NULL) {
        TABBLibros der = filtradoPorGeneroTABBLibros(abbLibros->der,genero); // filtro el sub arbol derecho
        TABBLibros izq = filtradoPorGeneroTABBLibros(abbLibros->izq,genero); // filtro el sub arbol izquierdo
        if (idGeneroTLibro(abbLibros->lib) == genero) {
            TLibro copia = copiarTLibro(abbLibros->lib); // hago una copia del libro que cumple con el genero
            res = new rep_abbLibros; // creo un nuevo nodo
            res->lib = copia; // asigno la copia del libro
            res->izq = izq; // asigno el subarbol izquierdo filtrado
            res->der = der; // asigno el subarbol derecho filtrado // inserto la copia del libro en el nuevo arbol
        } else if (der == NULL){
            res = izq;
        } else if (izq == NULL){
            res = der;
        } else {
            res = new rep_abbLibros ; // creo un nuevo nodo
            res->izq = izq; // asigno el subarbol izquierdo filtrado
            res->der = der; // asigno el subarbol derecho filtrado
            TLibro maxLibro = maxISBNLibroTABBLibros(res->izq); // obtengo referencia al libro max
            res->lib = copiarTLibro(maxLibro); // copio el libro antes de removerlo
            removerLibroTABBLibros(res->izq, isbnTLibro(maxLibro)); // ahora lo elimino del subarbol
        }
        return res; // retorno el arbol filtrado
    } else {
        return res; // si el arbol original es vacio retorno el arbol vacio
    }
}