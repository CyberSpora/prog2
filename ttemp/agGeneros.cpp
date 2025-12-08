
#include "../include/agGeneros.h"
#include <assert.h>


struct rep_agGeneros {
  int id;
  char nom[MAX_NOMBRE];
  rep_agGeneros* pH;
  rep_agGeneros* sH;
};

TAGGeneros crearTAGGeneros(){
  TAGGeneros n = NULL;
  return n;
}
bool esVacio(TAGGeneros a){
  return a == NULL;
}

void insertarGeneroTAGGeneros(TAGGeneros &arbolGeneros, int idGeneroPadre, int idGenero, const char nombreGenero[MAX_NOMBRE] ){
  if (esVacio(arbolGeneros)) {// si el árbol es vacío, creo el nodo raiz
    arbolGeneros = new rep_agGeneros;
    arbolGeneros->id = idGenero;
    strcpy(arbolGeneros->nom, nombreGenero);
    arbolGeneros->pH = NULL;
    arbolGeneros->sH = NULL;
  } else if (idGeneroPadre == -1) {
    // Insertar nueva raíz, el árbol actual se convierte en primer hijo
    TAGGeneros nuevo = new rep_agGeneros;
    nuevo->id = idGenero;
    strcpy(nuevo->nom, nombreGenero);
    nuevo->pH = arbolGeneros;
    nuevo->sH = NULL;
    arbolGeneros = nuevo;
  } else if (arbolGeneros->id == idGeneroPadre) {
    // Encontramos el padre, insertar como primer hijo
    TAGGeneros nuevo = new rep_agGeneros;
    nuevo->id = idGenero;
    strcpy(nuevo->nom, nombreGenero);
    nuevo->pH = NULL;
    nuevo->sH = arbolGeneros->pH;
    arbolGeneros->pH = nuevo;
  } else {
    // Buscar recursivamente en primer hijo y hermano siguiente
    if (arbolGeneros->pH != NULL) {
      insertarGeneroTAGGeneros(arbolGeneros->pH, idGeneroPadre, idGenero, nombreGenero);
    }
    if (arbolGeneros->sH != NULL) {
      insertarGeneroTAGGeneros(arbolGeneros->sH, idGeneroPadre, idGenero, nombreGenero);
    }
  }
}

void imprimirTSAGGeneros(TAGGeneros a, int k){ // preocedimiento auxiliar para imprimir los generos con indentacion proporcional a la altura
  if (a != NULL){
    for(int i = 0; i<k ; i++){
      printf("    ");
    }
    printf("%d - %s\n",a->id,a->nom);
    
    if(a->pH != NULL){
      imprimirTSAGGeneros(a->pH,k+1);
    }
    if(a->sH != NULL){
      imprimirTSAGGeneros(a->sH,k);
    }
  }
}

void imprimirTAGGeneros(TAGGeneros arbolGeneros){
  printf("Árbol de géneros:\n");
  if (! esVacio(arbolGeneros)){
    imprimirTSAGGeneros(arbolGeneros,0); 
  }
}

void liberarTAGGeneros(TAGGeneros &arbolGeneros){
  if (arbolGeneros != NULL){// si no es vacio
    liberarTAGGeneros(arbolGeneros->pH);
    liberarTAGGeneros(arbolGeneros->sH);
    delete arbolGeneros;
    arbolGeneros = NULL;  
  }
  
}

bool existeGeneroTAGGeneros(TAGGeneros arbolGeneros, int idGenero){
    if(! esVacio(arbolGeneros)){
      if (arbolGeneros->id == idGenero){
        return true;
      } else {
        return existeGeneroTAGGeneros(arbolGeneros->pH,idGenero) || existeGeneroTAGGeneros(arbolGeneros->sH,idGenero);
      }
    } else {
      return false;
    }
}

char* nombreGeneroTAGGeneros(TAGGeneros arbolGeneros, int idGenero){
  if (!esVacio(arbolGeneros)){
    if (arbolGeneros->id == idGenero){
      return arbolGeneros->nom; // si id esta en la raiz | esta en el nodo actual
    } else {
      char* nom = nombreGeneroTAGGeneros(arbolGeneros->pH,idGenero); // sino busco en los hijos
      if (nom != NULL){ // si lo encontre lo retorno
        return nom;
      } else { // y sino lo busco en elos hermanos
        return nombreGeneroTAGGeneros(arbolGeneros->sH,idGenero);
      }
    }
  } else { // si está vacio retorna NULL;
    return NULL;
  }
}
nat max(nat a, nat b){ // funcion auxiliar par aobtener el maximo de dos naturales
  return (a > b) ? a : b;
}

nat alturaTAGGeneros(TAGGeneros arbolGeneros){
  if (arbolGeneros == NULL) {
    return 0;
  } else {
    return max( 1 + alturaTAGGeneros(arbolGeneros->pH), alturaTAGGeneros(arbolGeneros->sH));
  }
}

nat cantidadTAGGeneros(TAGGeneros arbolGeneros){
  nat cant = 0;
  if (! esVacio(arbolGeneros)){
    cant = 1 + cantidadTAGGeneros(arbolGeneros->pH) + cantidadTAGGeneros(arbolGeneros->sH);
  }
  return cant;
}
// Función para obtener un subarbol de géneros dado.
// Retorna el subárbol cuya raíz tiene el idGenero pasado por parámetro
// PRE: existeGeneroTAGGeneros(arbolGeneros, idGenero) == true
// Debe ejecutar en O(n) peor caso, siendo n la cantidad de géneros en el árbol.
TAGGeneros obtenerSubarbolTAGGeneros(TAGGeneros arbolGeneros, int idGenero) {
  if (arbolGeneros == NULL) {
    return NULL;
  } else if (arbolGeneros->id == idGenero){
    return arbolGeneros; // si el subarbol es el actual
  } else {
    TAGGeneros sub = obtenerSubarbolTAGGeneros(arbolGeneros->pH,idGenero); // sino busco en los hijos
    if (sub != NULL){ // si lo encontre lo retorno
      return sub;
    } else { // y sino lo busco en elos hermanos
      return obtenerSubarbolTAGGeneros(arbolGeneros->sH,idGenero);
    }
  }
}

void cargarConj(TConjuntoGeneros &c,TAGGeneros a){
  if (a != NULL){ // si el arbol no es vacio inserto el genero actual y despues los generos hermanos e hijos
    insertarTConjuntoGeneros(c,a->id);
    cargarConj(c,a->pH);
    cargarConj(c,a->sH);
  }
}

TConjuntoGeneros obtenerConjuntoGeneros(TAGGeneros arbolGeneros, int idGenero) {
    TAGGeneros AGid = obtenerSubarbolTAGGeneros(arbolGeneros, idGenero);  // obtengo el subarbol
  
    
    int cmax = obtenerMaxTAGGeneros(AGid); // la cantidad de géneros en el subárbol
    TConjuntoGeneros conj = crearTConjuntoGeneros(cmax+1); // creo el conjunto
    cargarConj(conj, AGid); // le inserto todos los generos que tienen a idgenero como raiz o los hijos de idgenero
    return conj;
   
}

int obtenerMaxTAGGeneros(TAGGeneros arbolGeneros) {
  if(arbolGeneros != NULL) {
    int idmax = arbolGeneros->id; // tomo como base el nodo actual
     
    int idmaxP = obtenerMaxTAGGeneros(arbolGeneros->pH); // si tiene hijos lo comparo con el maximo de los hijos
    idmax =  (idmax > idmaxP) ? idmax : idmaxP;
    
    int idmaxS = obtenerMaxTAGGeneros(arbolGeneros->sH);  // si tiene hermanos lo comparo con el maximo de los hermanos
    idmax = (idmax > idmaxS) ? idmax : idmaxS;
    
    return idmax;
  } else {
    return 0;
  }
  
} 

void removerSubTAGGeneros(TAGGeneros &a){ // funcion auxiliar que borra todo de un subarbol de generos
  if (a != NULL){
    removerSubTAGGeneros(a->pH);
    removerSubTAGGeneros(a->sH);
    delete a;
    a = NULL;
  }
}

void removerGeneroTAGGeneros(TAGGeneros &arbolGeneros, int idGenero){
  if(arbolGeneros !=  NULL){
    if (arbolGeneros->id == idGenero){// si el subarbol es el actual lo borro
      TAGGeneros temp = arbolGeneros;
      arbolGeneros = arbolGeneros->sH;
      removerSubTAGGeneros(temp->pH);// si tiene hijos los borro
      delete temp;
      temp = NULL;
    } else {
        removerGeneroTAGGeneros(arbolGeneros->pH,idGenero); 
      if (arbolGeneros->sH != NULL){
        removerGeneroTAGGeneros(arbolGeneros->sH,idGenero);
      }
    }
  }
}
