
#include "../include/prestamo.h"

struct rep_prestamo {
  TSocio s;
  TLibro l;
  TFecha fret;
  TFecha fdev;
};

TPrestamo crearTPrestamo(TSocio socio, TLibro libro, TFecha fechaRetiro){
  TPrestamo nuevo = new rep_prestamo;
  nuevo->s = socio;
  nuevo->l = libro;
  nuevo->fret = fechaRetiro;
  nuevo->fdev = NULL;

  return nuevo;
}
 
void imprimirTPrestamo(TPrestamo prestamo){
  printf("Préstamo de libro %s a %s %s.\n", tituloTLibro(prestamo->l), nombreTSocio(prestamo->s), apellidoTSocio(prestamo->s));
  imprimirTFecha(prestamo->fret);
  if(prestamo->fdev != NULL){
    imprimirTFecha(prestamo->fdev);
  } else {
    printf("No retornado\n");
  }
}

void liberarTPrestamo(TPrestamo &prestamo){
  if (prestamo->fdev != NULL) {
    liberarTFecha(prestamo->fdev);
  }
  liberarTFecha(prestamo->fret);
  liberarTLibro(prestamo->l);
  liberarTSocio(prestamo->s);
  delete prestamo;
  prestamo = NULL;
}

TSocio socioTPrestamo(TPrestamo prestamo){
  return prestamo->s;
}

 
TFecha fechaRetiroTPrestamo(TPrestamo prestamo){
  return prestamo->fret;
}
 
TFecha fechaDevolucionTPrestamo(TPrestamo prestamo){
  return prestamo->fdev;
}

TLibro libroTPrestamo(TPrestamo prestamo){
  return prestamo->l;
}

bool fueRetornadoTPrestamo(TPrestamo prestamo){
  return prestamo->fdev != NULL;
}

void actualizarFechaDevolucionTPrestamo(TPrestamo prestamo, TFecha fechaDevolucion){
  prestamo->fdev = fechaDevolucion;
}

TPrestamo copiarTPrestamo(TPrestamo prestamo){
  TPrestamo copia = crearTPrestamo(copiarTSocio(prestamo->s), copiarTLibro(prestamo->l), copiarTFecha(prestamo->fret));
  if (prestamo->fdev != NULL) {
    copia->fdev = copiarTFecha(prestamo->fdev);
  } else {
    copia->fdev = NULL;
  }
  return copia;

}

void liberarTPrestamoSoloEstructura(TPrestamo &prestamo){
  liberarTFecha(prestamo->fdev);
  liberarTFecha(prestamo->fret);
  prestamo->fdev = prestamo->fret = NULL;
  delete prestamo;
  prestamo = NULL; 
}