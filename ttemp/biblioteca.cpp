#include "../include/biblioteca.h"
#include <assert.h>

struct rep_biblioteca {
  TABBLibros ABLibros;
  TLSESocios LSsocios;
  TLDEPrestamos LDprestamos;
  TAGGeneros AGgeneros;
  TColaReservas COeservas;
};

TBiblioteca crearTBiblioteca(){
  TBiblioteca bib = new rep_biblioteca;
  bib->ABLibros = crearTABBLibrosVacio();
  bib->LSsocios = crearTLSESociosVacia();
  bib->LDprestamos = crearTLDEPrestamosVacia();
  bib->AGgeneros = crearTAGGeneros();
  bib->COeservas = crearTColaReservas();
  return bib;
}

void agregarLibroTBiblioteca(TBiblioteca biblioteca, TLibro libro){
  
    insertarLibroTABBLibros(biblioteca->ABLibros,libro);
  
}

void agregarSocioTBiblioteca(TBiblioteca biblioteca, TSocio socio){
  
    insertarTLSESocios(biblioteca->LSsocios,socio);
}

void prestarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo){
    TLibro l = obtenerLibroTABBLibros(biblioteca->ABLibros,isbnLibro);
    TSocio s = obtenerSocioTLSESocios(biblioteca->LSsocios,ciSocio);
    insertarTLDEPrestamos(biblioteca->LDprestamos, crearTPrestamo(s,l,fechaPrestamo));
}


bool disponibleLibroTBiblioteca(TBiblioteca biblioteca, int isbnLibro){
    bool estabib = existeLibroTABBLibros(biblioteca->ABLibros,isbnLibro);
    if( estabib){ // si esta el libro
      bool nopres = true;
      nat cantp = cantidadTLDEPrestamos(biblioteca->LDprestamos); 
      nat i = 1;
      while ( i <= cantp && nopres){ // busco en la lista de prestamos mientras el libro no esté prestado
        nopres = ( isbnLibro != isbnTLibro(libroTPrestamo(obtenerNesimoTLDEPrestamos(biblioteca->LDprestamos,i)))); // devuelve true si no está prestado
        i++;
      }
      return nopres; // retorna si no fue prestado
    } else { 
      return false; // si no está en la biblioteca no está disponible
    }
  }
void reservarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro){
}

void devolverLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo, TFecha fechaDevolucion){
}

void imprimirSociosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLSESocios(biblioteca->LSsocios);
}

void imprimirLibrosTBiblioteca(TBiblioteca biblioteca){
  imprimirTABBLibros(biblioteca->ABLibros);

}

void imprimirReservasTBiblioteca(TBiblioteca biblioteca){
  imprimirTColaReservas(biblioteca->COeservas);
}

void imprimirPrestamosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLDEPrestamos(biblioteca->LDprestamos);
}

void agregarGeneroABiblioteca(TBiblioteca biblioteca, int idGeneroPadre, int idGenero, const char nombreGenero[MAX_NOMBRE]) {
  insertarGeneroTAGGeneros(biblioteca->AGgeneros,idGeneroPadre,idGenero,nombreGenero);
}

TABBLibros obtenerLibrosDeGenero(TBiblioteca biblioteca, int idGenero) {
  return NULL;
}

void liberarTBiblioteca(TBiblioteca &biblioteca) {
  if (biblioteca != NULL){
    // Liberar TODOS los componentes, no usar else if
    if(biblioteca->ABLibros != NULL){
      liberarTABBLibros(biblioteca->ABLibros);
    }
    if(biblioteca->COeservas != NULL){
      liberarTColaReservas(biblioteca->COeservas);
    }
    if(biblioteca->AGgeneros != NULL){
      liberarTAGGeneros(biblioteca->AGgeneros);
    }
    if(biblioteca->LDprestamos != NULL){
      liberarTLDEPrestamos(biblioteca->LDprestamos);
    }
    if(biblioteca->LSsocios != NULL){
      liberarTLSESocios(biblioteca->LSsocios);
    }

    delete biblioteca;
    biblioteca = NULL;
  }
}

