
#include "../include/reserva.h"

struct rep_reserva {
  TLibro l;
  TSocio s;
};

TReserva crearTReserva(TSocio socio, TLibro libro){
  TReserva nuevo = new rep_reserva;
  nuevo->s = socio;
  nuevo->l = libro;
  return nuevo;
}

void imprimirTReserva(TReserva reserva){
  printf("Reserva de libro %s por %s %s.\n",tituloTLibro(reserva->l),nombreTSocio(reserva->s),apellidoTSocio(reserva->s));
}

void liberarTReserva(TReserva &reserva){
  liberarTSocio(reserva->s);
  liberarTLibro(reserva->l);
  delete reserva;
  reserva = NULL;
}

TSocio socioTReserva(TReserva reserva){
  return reserva->s;
}

TLibro libroTReserva(TReserva reserva){
  return reserva->l;
}

TReserva copiarTReserva(TReserva reserva){
  TReserva copia = crearTReserva(copiarTSocio(reserva->s),copiarTLibro(reserva->l));
  return copia;
}

void liberarTReservaSoloEstructura(TReserva &reserva) {
  delete reserva;
  reserva = NULL;
}
