#include "Vot.h"

int h(char* le,int cota ){
    return 1;
}

struct NodoHash{
    char* le; // nombre de la lista
    int cant; // votos de la lista
    NodoHash *sig; // siguiente lista
};

struct RepVotacion{
    NodoHash** hash;
    int cota; // maxima cantidad de listas
    int total; // cantidad total de votos
    char* mv; // lista mas votada
    int cmv; // votos de la mas votada
};

// PRE: ‘cant’>0. POS: Devuelve el TAD Votacion vacío, para el cual se estiman ‘cant’ listas electorales diferentes.
Votacion crearVotacion (int cant){ 
    Votacion v = new RepVotacion;
    v->cota = cant;
    v->hash = new NodoHash*[cant];
    for(int i=0; i< cant ; i++){
        v->hash[i] = NULL;
    }
    v->total = 0
    // mv no se modifica porque no hay listas
    return v;
}


// POS: Registra un voto a la lista electoral ‘le’ en ‘v’.
void insertarVoto (Votacion & v, char * le){
    //se asume que v->total < v->cota
    int pos = h(le,v->cota);
    NodoHash* aux = v->hash[pos];
    // buscar si esta le, sino la creo con 0 votos, si está le sumo un voto
    while( aux != NULL && aux->le != le){
        aux = aux->sig;
    }

    if (aux == NULL){
        aux = new NodoHash;
        aux->cant = 1;
        aux->le = le;
        aux->sig = v->hash[pos];
        v->hash[pos] = aux;
    }else{
        aux->cant++; 
    }
    
    if( v->total == 0 || aux->cant > v->cmv ){ // si no hay lista mas votada o esta supera a la actual
        v->mv = aux->le; // entonces actualizo los datos
        v->cmv = aux->cant;
    } 
    v->total++;

};

// POS: Devuelve la cantidad total de votos registrados en ‘v’.  
int cantidad (Votacion v){
    return v->total;
};

// POS: Devuelve la cantidad de votos que tiene la lista electoral ‘le’ en ‘v’.  
int cantVotos (Votacion v, char * le){
    //se asume que está implementada
};

/* PRE: cantidad(v) > 0. POS: Devuelve el nombre de la lista más votada en ‘v’. Si hay empate entre dos o más listas
electorales (más votadas), devuelve el nombre de la primera que llegó a la mayor cantidad de votos. */
char * masVotada (Votacion v){
    return v->mv;
};