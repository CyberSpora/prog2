#include "../include/colaReservas.h"

struct nodoReserva {
  TReserva re;
  nodoReserva *sig;
};

struct rep_colaReservas {
  nodoReserva* primero, *ultimo;
  nat cant;
};

TColaReservas crearTColaReservas(){
  TColaReservas nuevo = new rep_colaReservas;
  nuevo->ultimo = NULL;
  nuevo->primero = NULL;
  nuevo->cant = 0;
  return nuevo;
}

void encolarTColaReservas(TColaReservas &colaReservas, TReserva reserva){
  nodoReserva* nuevo = new nodoReserva;
  nuevo->re = reserva;
  nuevo->sig = NULL;

  if(colaReservas->primero == NULL){ // si la cola no es vacía
    colaReservas->primero = nuevo;
    colaReservas->ultimo = nuevo; // inserto la cola al final
  }else{ // si es vacía
    colaReservas->ultimo->sig = nuevo;
    colaReservas->ultimo = nuevo;
  }
  colaReservas->cant++;
}

void desencolarTColaReservas(TColaReservas &colaReservas) {
  nodoReserva* aborrar = colaReservas->primero; 
  colaReservas->primero = colaReservas->primero->sig;
  liberarTReserva(aborrar->re);
  delete aborrar;
  aborrar = NULL;
  colaReservas->cant--;
}

TReserva frenteTColaReservas(TColaReservas colaReservas) {
    return colaReservas->primero->re;
}

nat cantidadTColaReservas(TColaReservas colaReservas){
    return colaReservas->cant;
}

void imprimirTColaReservas(TColaReservas colaReservas){
  printf("Cola de Reservas:\n");
  if (colaReservas->primero != NULL){
    nodoReserva* aux = colaReservas->primero;
    while (aux != NULL){
      imprimirTReserva(aux->re);
      aux= aux->sig;
    }
  }
}

void liberarTColaReservas(TColaReservas &colaReservas){
  if (colaReservas != NULL){
    while (colaReservas->primero != NULL){
      liberarTReserva(colaReservas->primero->re);
      nodoReserva* aux = colaReservas->primero;
      colaReservas->primero = colaReservas->primero->sig;
      delete aux;
      aux = NULL;
    }
    delete colaReservas;
    colaReservas = NULL;
  }
}

TReserva extraerFrenteTColaReservas(TColaReservas &colaReservas) {
  TReserva res = NULL;
  if(colaReservas->primero != NULL){ // si tiene frente guardo la reserva y libero el nodo
    res = colaReservas->primero->re; 
    nodoReserva* aux = colaReservas->primero;
      colaReservas->primero = colaReservas->primero->sig;
      delete aux;
      aux = NULL;    
  }
  return res;
}

void liberarTColaReservasSoloEstructura(TColaReservas &colaReservas){
 if (colaReservas != NULL){
    while (colaReservas->primero != NULL){
      nodoReserva* aux = colaReservas->primero;
      colaReservas->primero = colaReservas->primero->sig;
      delete aux;
      aux = NULL;
    }
  } 
}