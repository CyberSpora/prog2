#include "../include/conjuntoGeneros.h"

/*struct nodoid{
  int id;           no se usa hashing acá, preferible arreglo binario [1,0,1,1,0,1,1,0,1,1,0,1,0]
  nodoid *sig;
};*/

struct rep_conjuntogeneros{
  int cmax;
  int* conj; // arreglo de booleanos (0,1) de tamaño a definir
  int cant;
  
};

TConjuntoGeneros crearTConjuntoGeneros(int cantMax){
  TConjuntoGeneros nuevo = new rep_conjuntogeneros;
  nuevo->conj = new int[cantMax]; // arreglo de booleanos
  for (int i = 0; i < cantMax; i++){
    nuevo->conj[i] = 0; // inicializo en 0 (falso)
  }
  nuevo->cant = 0;
  nuevo->cmax = cantMax;
  return nuevo;
}

bool esVacioTConjuntoGeneros(TConjuntoGeneros c){
  return c->cant == 0;
}

void insertarTConjuntoGeneros(TConjuntoGeneros &c, int id){
  if (c->cant != c->cmax){ // si el conj no está lleno  
    if(id >= 0 && id < c->cmax && !perteneceTConjuntoGeneros(c,id)){// si esta en el rango y no pertence
      c->conj[id] = 1; // pongo en 1 (true)
      c->cant++;
    }
  }
}

void borrarDeTConjuntoGeneros(TConjuntoGeneros &c, int id){
  if (id >= 0 && id < c->cmax && perteneceTConjuntoGeneros(c, id)){
    c->conj[id] = 0; // pongo en 0 (false)
    c->cant--;
  }
}

bool perteneceTConjuntoGeneros(TConjuntoGeneros c, int id){
  if (!esVacioTConjuntoGeneros(c) && 0 <= id && id < c->cmax ){
    return  c->conj[id] == 1; // si es 1 (true) pertenece, si es 0 (false) no pertenece
  } else {
    return false;
  }
}

int cardinalTConjuntoGeneros(TConjuntoGeneros c){
  return c->cant;
}

int cantMaxTConjuntoGeneros(TConjuntoGeneros c){
  return c->cmax;
}

void imprimirTConjuntoGeneros(TConjuntoGeneros c){
  if(!esVacioTConjuntoGeneros(c)){
    bool primero = true;
    for (int i = 0; i < c->cmax; i++){
      if (perteneceTConjuntoGeneros(c, i)){
        if (!primero) printf(" ");
        printf("%d", i);
        primero = false;
      }
    }
  }
  printf("\n"); // Siempre imprime salto de línea, incluso si está vacío
}

void liberarTConjuntoGeneros(TConjuntoGeneros &c){
  if (c != NULL){
    delete[] c->conj; // libero el arreglo
    delete c;
    c = NULL;
  }
}

TConjuntoGeneros unionTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  TConjuntoGeneros uni = crearTConjuntoGeneros(c1->cmax);
  for (int i = 0; i < c1->cmax; i++) {
    if (perteneceTConjuntoGeneros(c1,i) || perteneceTConjuntoGeneros(c2,i)){      
      insertarTConjuntoGeneros(uni,i);
    }
  }
  return uni;
}

TConjuntoGeneros interseccionTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  TConjuntoGeneros inter = crearTConjuntoGeneros(c1->cmax);

  for (int i = 0; i < c1->cmax; i++) {
    if (perteneceTConjuntoGeneros(c1, i) && perteneceTConjuntoGeneros(c2, i)) {
      insertarTConjuntoGeneros(inter, i);
    }
  }
  return inter;
}

TConjuntoGeneros diferenciaTConjuntoGeneros(TConjuntoGeneros c1, TConjuntoGeneros c2){
  TConjuntoGeneros diff = crearTConjuntoGeneros(c1->cmax);

  for (int i = 0; i < c1->cmax; i++) {
    if (perteneceTConjuntoGeneros(c1, i) && ! perteneceTConjuntoGeneros(c2, i)) {
      insertarTConjuntoGeneros(diff, i);
    }
  }
  return diff;
}
